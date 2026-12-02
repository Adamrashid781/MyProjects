#include "cachelab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

static pthread_mutex_t output_lock = PTHREAD_MUTEX_INITIALIZER;

/* ---------- Provided thread-safe event output ---------- */

void output_event(event_context_t *ev, const char *fmt, ...) {
    (void)ev;
    pthread_mutex_lock(&output_lock);
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    putchar('\n');
    fflush(stdout);
    pthread_mutex_unlock(&output_lock);
}

#define UNFINISHED(name) do { \
    fprintf(stderr, "TODO cache.c: implement %s\n", name); \
    exit(EXIT_FAILURE); \
} while (0)

/* ---------- Provided eviction and insertion helpers (caller holds cache lock) ---------- */

cache_entry_t *evict_fifo_select(cache_t *cache) {
    return cache->policy_head;
}

cache_entry_t *evict_clock_select(cache_t *cache) {
    if (!cache->clock_hand)
        return NULL;

    for (;;) {
        cache_entry_t *candidate = cache->clock_hand;
        cache_entry_t *succ = policy_successor(cache, candidate);

        if (candidate->reference_bit == 1) {
            candidate->reference_bit = 0;
            cache->clock_hand = succ;
            continue;
        }

        cache->clock_hand = succ;
        return candidate;
    }
}

static void evict_one(cache_t *cache, cache_entry_t *victim, event_context_t *ev) {
    output_event(ev, "EVICT req=%zu client=%d key=%s addr=%zu size=%zu",
                 ev->req_seq, ev->client_id, victim->key,
                 pool_offset(&cache->pool, victim->payload),
                 victim->requested_size);

    index_remove(cache, victim);
    policy_remove(cache, victim);
    cache->occupancy -= victim->requested_size;
    cache->evictions++;
    pool_free(&cache->pool, victim->payload, ev);
}

/* Allocate space in pool (evicting victims as needed) and insert entry.
 * Caller must hold the cache lock and ensure size <= pool.size - HEADER_SIZE. */
static int allocate_and_insert(cache_t *cache, request_t *req, size_t size,
                               event_context_t *ev) {
    void *payload = pool_try_alloc(&cache->pool, size);
    while (!payload) {
        cache_entry_t *victim = (cache->eviction_policy == EVICT_FIFO)
                                    ? evict_fifo_select(cache)
                                    : evict_clock_select(cache);
        if (!victim)
            break;
        evict_one(cache, victim, ev);
        payload = pool_try_alloc(&cache->pool, size);
    }

    if (!payload)
        return -1;

    cache_entry_t *entry = &req->entry_storage;
    memcpy(entry->key, req->key, KEY_MAX);
    entry->key[KEY_MAX] = '\0';
    entry->requested_size = size;
    entry->payload = payload;
    entry->reference_bit = 1;
    entry->active = 0;

    index_insert(cache, entry);
    policy_append(cache, entry);
    cache->occupancy += size;

    output_event(ev, "ALLOC req=%zu client=%d key=%s addr=%zu size=%zu",
                 ev->req_seq, ev->client_id, req->key,
                 pool_offset(&cache->pool, payload), size);
    return 0;
}

/* ---------- Student work: synchronization and in-flight state ---------- */
typedef enum { INFL_PENDING, INFL_OK, INFL_FAIL, INFL_REJECT, INFL_ABORT } infl_state_t;

typedef struct inflight {
    char key[KEY_BUF];
    infl_state_t state;
    int done;
    int waiters;
    pthread_cond_t cv;
    struct inflight *next;
} inflight_t;

struct cache_sync {
    /* TODO: Define your mutex, condition variable(s), in-flight table,
     * active fetch counter, and shutdown flag here. */
    pthread_mutex_t lock ;
    pthread_cond_t slot_cv;
    size_t active_fetches;
    int shutting_down;
    inflight_t* inflight;   // linked list of keys being fetched
};

/* ---------- Student work: cache lifecycle ---------- */

int cache_init(cache_t *cache, size_t pool_size, size_t max_fetches,
               alloc_policy_t alloc_pol, eviction_policy_t evict_pol) {
    /* TODO: Zero cache, initialize cache->pool via pool_init, allocate
     * BUCKET_COUNT hash_buckets, set bucket_count, allocation_policy,
     * eviction_policy, and max_fetches (at least 1), and allocate and
     * initialize cache->sync. Return 0 on success or -1 on error. */
    memset(cache, 0 , sizeof* cache);

    if(pool_init(&cache->pool, pool_size, alloc_pol)!= 0 ){
        return -1;
    }

    cache->hash_buckets = calloc(BUCKET_COUNT, sizeof(cache_entry_t *));
    if(!cache->hash_buckets){
        pool_destroy(&cache->pool);
        return -1;
    }
    cache->bucket_count = BUCKET_COUNT;
    cache->allocation_policy = alloc_pol;
    cache->eviction_policy = evict_pol;
    cache->max_fetches = max_fetches ? max_fetches : 1;
    /* ternary operator is doing this
     * if (max_fetches != 0)
        cache->max_fetches = max_fetches;
    else
        cache->max_fetches = 1; */

    cache->sync = calloc(1, sizeof* cache->sync);
    if(!cache->sync){
        free(cache->hash_buckets);
        pool_destroy(&cache->pool);
        return -1;
    }

    pthread_mutex_init(&cache->sync->lock, NULL);
    pthread_cond_init(&cache->sync->slot_cv, NULL);
    return 0;



}

void cache_shutdown(cache_t *cache, event_context_t *ev) {
    /* TODO: Under your synchronization lock, mark the cache as shutting
     * down, emit SHUTDOWN, and broadcast to all threads waiting on the
     * fetch throttle or any in-flight key condition variable. */
    struct cache_sync* s = cache->sync;

    pthread_mutex_lock(&s->lock);

    s->shutting_down = 1;
    output_event(ev, "SHUTDOWN req=%zu client=%d", ev->req_seq, ev->client_id);

    pthread_cond_broadcast(&s->slot_cv);
    for(inflight_t* f = s->inflight; f != NULL; f = f->next)
        pthread_cond_broadcast(&f->cv);

    pthread_mutex_unlock(&s->lock);
}

void cache_destroy(cache_t *cache) {
    /* TODO: Destroy and free all synchronization primitives and any
     * remaining in-flight entries in cache->sync, call pool_destroy,
     * and free cache->hash_buckets. */
    struct cache_sync* s = cache->sync;

    if(s){
        inflight_t* f = s->inflight;
        while(f != NULL){
            inflight_t* next = f->next;
            pthread_cond_destroy(&f->cv);
            free(f);
            f=next;
        }
        pthread_cond_destroy(&s->slot_cv);
        pthread_mutex_destroy(&s->lock);
        free(s);
        cache->sync = NULL;
    }

    pool_destroy(&cache->pool);
    free(cache->hash_buckets);
    cache->hash_buckets = NULL;


}

/* ---------- Student work: GET request handler ---------- */

void handle_get(cache_t *cache, request_t *req, event_context_t *ev) {
    /* TODO: Under your cache lock:
     * 1. If shutting down, emit ABORT and return.
     * 2. Fast path: if index_find locates req->key, set reference_bit = 1,
     *    increment hits, emit HIT, unlock, and return.
     * 3. Coalesced path: if req->key is already in flight, emit
     *    COALESCED_WAIT and wait on its condition variable until the fetch
     *    completes or shutdown occurs. Then emit ABORT (on shutdown),
     *    COALESCED_HIT (and increment coalesced_hits / set reference_bit),
     *    or COALESCED_FAIL (if the fetch failed or was rejected).
     * 4. Fetcher path: increment misses, emit MISS, register req->key as
     *    in-flight, and wait on the throttle condition variable while
     *    active_fetches >= cache->max_fetches (checking for shutdown).
     *    Once a slot is claimed, increment active_fetches and fetches,
     *    update peak_fetches, emit FETCH_START, and UNLOCK the cache
     *    before calling backing_fetch(req->key, &fetched_size).
     *    Re-lock after backing_fetch returns, decrement active_fetches,
     *    signal the throttle CV, unlink the in-flight entry, handle
     *    shutdown (ABORT), fetch failure (FETCH_FAIL + fetch_fails++), or
     *    success (FETCH_DONE + size check: REJECT + rejects++ if 0 or
     *    > pool.size - HEADER_SIZE, else allocate_and_insert), broadcast
     *    to coalesced waiters, and unlock. */

    struct cache_sync* s = cache->sync;

    pthread_mutex_lock(&s->lock);

    /* 1. Shutdown check */
    if(s->shutting_down){
        output_event(ev, "ABORT req=%zu client=%d key=%s",
            ev->req_seq, ev->client_id, req->key);
        pthread_mutex_unlock(&s->lock);
        return;
    }


    /* 2.  Fast Path: already cached  */
    cache_entry_t* e= index_find(cache, req->key);
    if(e){
        e->reference_bit = 1;
        cache->hits++;
        output_event(ev, "HIT req=%zu client=%d key=%s",
            ev->req_seq, ev->client_id, req->key);
        pthread_mutex_unlock(&s->lock);
        return;
    }
    inflight_t* f = s->inflight;
    while(f != NULL && strcmp(f->key, req->key) != 0){
        f = f->next;
    }

    if(f != NULL){
        f->waiters++;
        output_event(ev, "COALESCED_WAIT req=%zu client=%d key=%s", ev->req_seq, ev->client_id, req->key);

        while(!f->done && !s->shutting_down){
            pthread_cond_wait(&f->cv, &s->lock);
        }

        if(s->shutting_down || f->state == INFL_ABORT){
            output_event(ev, "ABORT req=%zu client=%d key=%s",
                         ev->req_seq, ev->client_id, req->key);
        }
        else if (f->state == INFL_OK){
            cache->coalesced_hits++;

            cache_entry_t* entry = index_find(cache, req->key);
            if(entry != NULL){
                entry->reference_bit = 1;
            }
            output_event(ev, "COALESCED_HIT req=%zu client=%d key=%s",
                                     ev->req_seq, ev->client_id, req->key);
        }
        else {
            output_event(ev, "COALESCED_FAIL req=%zu client=%d key=%s",
                            ev->req_seq, ev->client_id, req->key);
        }

        f->waiters--;
        if(f->done && f->waiters == 0){
            pthread_cond_destroy(&f->cv);
            free(f);
        }

        pthread_mutex_unlock(&s->lock);
        return;
    }

    cache->misses++;
    output_event(ev, "MISS req=%zu client=%d key=%s",
                     ev->req_seq, ev->client_id, req->key);

    f = calloc(1, sizeof(*f));
    if(f == NULL){
        cache->fetch_fails++;
        output_event(ev, "FETCH_FAIL req=%zu client=%d key=%s",
                             ev->req_seq, ev->client_id, req->key);
        pthread_mutex_unlock(&s->lock);
        return;
    }

    strcpy(f->key, req->key);
    f->state = INFL_PENDING;

    if (pthread_cond_init(&f->cv, NULL) != 0) {
            free(f);
            cache->fetch_fails++;
            output_event(ev, "FETCH_FAIL req=%zu client=%d key=%s",
                         ev->req_seq, ev->client_id, req->key);
            pthread_mutex_unlock(&s->lock);
            return;
    }

    f->next = s->inflight;
    s->inflight = f;

    while(s->active_fetches >= cache->max_fetches && !s->shutting_down){
        pthread_cond_wait(&s->slot_cv, &s->lock);
    }

    if(s->shutting_down){
        inflight_t** link = &s->inflight;
        while(*link != NULL && *link != f){
            link = &(*link)->next;
        }
        if(*link == f){
            *link = f->next;
        }

        f->state = INFL_ABORT;
        f->done = 1;
        pthread_cond_broadcast(&f->cv);

        output_event(ev, "ABORT req=%zu client=%d key=%s",
                             ev->req_seq, ev->client_id, req->key);
        if(f->waiters == 0){
            pthread_cond_destroy(&f->cv);
            free(f);
        }
        pthread_mutex_unlock(&s->lock);
        return;
    }

    s->active_fetches++;
    cache->fetches++;

    if(s->active_fetches > cache->peak_fetches){
        cache->peak_fetches = s->active_fetches;
    }

    output_event(ev,
                     "FETCH_START req=%zu client=%d key=%s active=%zu/%zu",
                     ev->req_seq, ev->client_id, req->key,
                     s->active_fetches, cache->max_fetches);

    size_t fetched_size = 0;

    pthread_mutex_unlock(&s->lock);
    int fetch_result = backing_fetch(req->key, &fetched_size);
    pthread_mutex_lock(&s->lock);

    s->active_fetches--;
    pthread_cond_signal(&s->slot_cv);


    inflight_t **link = &s->inflight;
    while(*link != NULL && *link != f){
        link = &(*link)->next;
    }
    if(*link == f){
        *link = f->next;
    }

    if(s->shutting_down){
        f->state = INFL_ABORT;
        output_event(ev, "ABORT req=%zu client=%d key=%s",
                             ev->req_seq, ev->client_id, req->key);
    }
    else if(fetch_result != 0){
        f->state = INFL_FAIL;
        cache->fetch_fails++;
        output_event(ev, "FETCH_FAIL req=%zu client=%d key=%s",
                             ev->req_seq, ev->client_id, req->key);
    }
    else{
        output_event(ev, "FETCH_DONE req=%zu client=%d key=%s size=%zu",
                            ev->req_seq, ev->client_id, req->key, fetched_size);

        if(fetched_size == 0 || fetched_size > cache->pool.size - HEADER_SIZE){
            f->state = INFL_REJECT;
            cache->rejects++;
            output_event(ev, "REJECT req=%zu client=%d key=%s size=%zu",
                                     ev->req_seq, ev->client_id, req->key, fetched_size);
        }
        else if(allocate_and_insert(cache, req, fetched_size, ev) == 0 )
            f->state = INFL_OK;

        else{
            f->state = INFL_FAIL;
            cache->fetch_fails++;
            output_event(ev, "FETCH_FAIL req=%zu client=%d key=%s",
                                     ev->req_seq, ev->client_id, req->key);
        }
    }

        f->done = 1;
        pthread_cond_broadcast(&f->cv);

        if(f->waiters == 0){
            pthread_cond_destroy(&f->cv);
            free(f);
        }
        pthread_mutex_unlock(&s->lock);



}

/* ---------- Student work: PUT request handler ---------- */

void handle_put(cache_t *cache, request_t *req, event_context_t *ev) {
    /* TODO: Under your cache lock, if an in-flight fetch for req->key is
     * currently active, wait for it to finish (or for shutdown) before
     * mutating the key. If shutting down, emit ABORT and return.
     * Otherwise emit PUT, reject sizes > pool.size - HEADER_SIZE (emit
     * REJECT and increment rejects before touching any existing entry),
     * handle UPDATE if index_find locates an existing entry (emit UPDATE,
     * subtract occupancy, unlink from index and policy list, pool_free),
     * and call allocate_and_insert(cache, req, req->size, ev). */
    struct cache_sync* s = cache->sync;
    pthread_mutex_lock(&s->lock);

    while(!s->shutting_down){
        inflight_t* f = s->inflight;
        while(f != NULL && strcmp(f->key, req->key) != 0){
            f = f->next;
        }
        if(f == NULL){
            break;
        }
        f->waiters++;
        while(!f->done && !s->shutting_down){
            pthread_cond_wait(&f->cv, &s->lock);
        }

        f->waiters--;
        if(f->done && f->waiters == 0){
            pthread_cond_destroy(&f->cv);
            free(f);
        }
    }

        if(s->shutting_down){
            output_event(ev, "ABORT req=%zu client=%d key=%s",
                                 ev->req_seq, ev->client_id, req->key);
            pthread_mutex_unlock(&s->lock);
            return;
        }
        output_event(ev, "PUT req=%zu client=%d key=%s size=%zu",
                         ev->req_seq, ev->client_id, req->key, req->size);

        if (req->size > cache->pool.size - HEADER_SIZE) {
            cache->rejects++;
            output_event(ev, "REJECT req=%zu client=%d key=%s size=%zu",
                            ev->req_seq, ev->client_id, req->key, req->size);
            pthread_mutex_unlock(&s->lock);
            return;
        }

        cache_entry_t *entry = index_find(cache, req->key);
            if (entry != NULL) {
                output_event(ev,
                             "UPDATE req=%zu client=%d key=%s old_size=%zu new_size=%zu",
                             ev->req_seq, ev->client_id, req->key,
                             entry->requested_size, req->size);
                cache->occupancy -= entry->requested_size;
                index_remove(cache, entry);
                policy_remove(cache, entry);
                pool_free(&cache->pool, entry->payload, ev);
            }
            allocate_and_insert(cache, req, req->size, ev);
            pthread_mutex_unlock(&s->lock);

}
