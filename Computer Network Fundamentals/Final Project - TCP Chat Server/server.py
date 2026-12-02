# server.py
# Name: Adam Rashid
# Course: CSC138 - Computer Network Fundamentals
# Date: May 2026
# Description: Multi-threaded TCP chat server. Clients connect and register with
#              a username via JOIN, then can LIST active users, send private MESG,
#              broadcast with BCST, review chat history with LOG, and leave with QUIT.
#              Idle clients are automatically disconnected after 60 seconds.

import socket       # TCP/IP socket API
import threading    # One thread per connected client
import sys          # Command-line arguments and exit
import os           # File I/O for per-user log files
import time         # Timestamp for last-activity tracking
from datetime import datetime   # Human-readable timestamps in log entries

# ── Constants ────────────────────────────────────────────────────────────────

MAX_CLIENTS  = 10           # Maximum simultaneously registered users
IDLE_TIMEOUT = 60           # Seconds of inactivity before forced disconnect
LOG_DIR      = "chat_logs"  # Directory that holds per-user message history files

# ── Shared state (protected by clients_lock) ─────────────────────────────────

clients_lock      = threading.Lock()   # Guards all access to registered_clients
registered_clients = {}                # username -> {'socket', 'addr', 'last_activity'}

# ── Helpers ───────────────────────────────────────────────────────────────────

def get_log_path(username):
    """Return the filesystem path for a user's persistent log file."""
    return os.path.join(LOG_DIR, f"{username}.log")


def append_log(username, entry):
    """Append one timestamped line to the user's log file, creating it if needed."""
    os.makedirs(LOG_DIR, exist_ok=True)
    with open(get_log_path(username), 'a') as f:
        f.write(entry + '\n')


def send_msg(conn, text):
    """Send a newline-terminated ASCII message to a client; silently ignore send errors."""
    try:
        conn.sendall((text + '\n').encode('ascii'))
    except Exception:
        pass


def broadcast(message, exclude=None):
    """
    Send message to every registered client except the one named by exclude.
    Takes a snapshot of the client list before releasing the lock so that
    sends happen outside the lock (avoids holding the lock during slow I/O).
    """
    with clients_lock:
        targets = [
            (u, info['socket'])
            for u, info in registered_clients.items()
            if u != exclude
        ]
    for _, sock in targets:
        send_msg(sock, message)

# ── Per-client thread ─────────────────────────────────────────────────────────

def handle_client(conn, addr):
    """
    Entry point for the per-client thread.
    Reads commands line by line and dispatches to the appropriate handler.
    The socket timeout drives the idle-disconnect logic.
    """
    print(f"Connected with {addr}")

    username = None         # Stays None until a successful JOIN
    conn.settimeout(IDLE_TIMEOUT)   # recv() raises socket.timeout after this many idle seconds

    try:
        while True:
            # ── Receive raw bytes from client ──────────────────────────────
            try:
                raw = conn.recv(1024)
            except socket.timeout:
                # Client has been silent for IDLE_TIMEOUT seconds
                if username:
                    print(f"{username}'s session is terminated due to inactivity "
                          f"for {IDLE_TIMEOUT} seconds.")
                    send_msg(conn, "Disconnected due to inactivity.")
                    send_msg(conn, "Goodbye.")
                    with clients_lock:
                        registered_clients.pop(username, None)
                    broadcast(f"{username} left (disconnected due to inactivity)")
                    username = None
                else:
                    print(f"Unregistered client {addr} timed out due to inactivity.")
                    send_msg(conn, "Disconnected due to inactivity.")
                    send_msg(conn, "Goodbye.")
                break
            except OSError:
                break   # Socket was closed externally

            if not raw:
                break   # Client closed the connection cleanly

            # ── Decode and strip the command line ──────────────────────────
            cmd = raw.decode('ascii', errors='ignore').strip()
            if not cmd:
                continue

            # Reset idle timer for registered users
            if username:
                with clients_lock:
                    if username in registered_clients:
                        registered_clients[username]['last_activity'] = time.time()

            print(f"[fd={conn.fileno()}] Received '{cmd}' from {addr}")

            # Split into at most 3 tokens: command, first_arg, rest_of_line
            parts   = cmd.split(' ', 2)
            command = parts[0]

            # ══════════════════════════════════════════════════════════════
            # JOIN <username>
            # ══════════════════════════════════════════════════════════════
            if command == 'JOIN':
                if len(parts) < 2:
                    send_msg(conn, "Usage: JOIN <username>")
                    continue

                new_name = parts[1]

                if username is not None:
                    # Already registered — discard the duplicate JOIN
                    print(f"[fd={conn.fileno()}] Duplicate JOIN from {username} "
                          f"(requested '{new_name}')")
                    send_msg(conn, f"Already registered as {username}. "
                                   f"JOIN request discarded.")
                    continue

                with clients_lock:
                    if len(registered_clients) >= MAX_CLIENTS:
                        print(f"[fd={conn.fileno()}] Registration denied for "
                              f"'{new_name}': server full ({MAX_CLIENTS} clients)")
                        send_msg(conn, "Too Many Users")
                        return      # Close connection immediately

                    username = new_name
                    registered_clients[username] = {
                        'socket':        conn,
                        'addr':          addr,
                        'last_activity': time.time(),
                    }

                print(f"{username} Joined the Chatroom")
                send_msg(conn, f"{username} joined!Connected to server!")
                broadcast(f"{username} joined!", exclude=username)

            # ══════════════════════════════════════════════════════════════
            # LIST
            # ══════════════════════════════════════════════════════════════
            elif command == 'LIST':
                if username is None:
                    print(f"[fd={conn.fileno()}] Unregistered LIST attempt from {addr}")
                    send_msg(conn, "Unregistered User. Please JOIN first: "
                                   "JOIN <username>")
                    continue

                with clients_lock:
                    user_list = ','.join(registered_clients.keys())
                send_msg(conn, user_list)

            # ══════════════════════════════════════════════════════════════
            # MESG <username> <message>
            # ══════════════════════════════════════════════════════════════
            elif command == 'MESG':
                if username is None:
                    print(f"[fd={conn.fileno()}] Unregistered MESG attempt from {addr}")
                    send_msg(conn, "Unregistered User. Please JOIN first: "
                                   "JOIN <username>")
                    continue

                if len(parts) < 3:
                    send_msg(conn, "Usage: MESG <username> <message>")
                    continue

                recipient = parts[1]    # Target username
                text      = parts[2]    # Message body

                with clients_lock:
                    rec_info = registered_clients.get(recipient)

                if rec_info is None:
                    print(f"[fd={conn.fileno()}] {username} sent MESG to "
                          f"unknown recipient '{recipient}'")
                    send_msg(conn, "Unknown Recipient")
                    continue

                # Forward the message to the recipient
                send_msg(rec_info['socket'], f"{username}: {text}")

                # Persist to both users' log files
                ts = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
                append_log(username,
                           f"[{ts}] INFO: Message sent by {username} "
                           f"to {recipient} - \"{text}\"")
                append_log(recipient,
                           f"[{ts}] INFO: Message received by {recipient} "
                           f"from {username} - \"{text}\"")

            # ══════════════════════════════════════════════════════════════
            # BCST <message>
            # ══════════════════════════════════════════════════════════════
            elif command == 'BCST':
                if username is None:
                    print(f"[fd={conn.fileno()}] Unregistered BCST attempt from {addr}")
                    send_msg(conn, "Unregistered User. Please JOIN first: "
                                   "JOIN <username>")
                    continue

                # Re-split with limit 1 to capture the full message text
                bcst_parts = cmd.split(' ', 1)
                if len(bcst_parts) < 2 or not bcst_parts[1].strip():
                    send_msg(conn, "Usage: BCST <message>")
                    continue

                text = bcst_parts[1]
                ts   = datetime.now().strftime('%Y-%m-%d %H:%M:%S')

                # Confirm broadcast back to sender
                send_msg(conn, f"{username} is sending a broadcast")
                send_msg(conn, f"{username}: {text}")
                append_log(username,
                           f"[{ts}] INFO: Broadcast sent by {username} "
                           f"- \"{text}\"")

                # Forward to all other registered clients
                with clients_lock:
                    others = [
                        (u, info['socket'])
                        for u, info in registered_clients.items()
                        if u != username
                    ]
                for other_name, other_sock in others:
                    send_msg(other_sock, f"{username}: {text}")
                    append_log(other_name,
                               f"[{ts}] INFO: Broadcast received from "
                               f"{username} - \"{text}\"")

            # ══════════════════════════════════════════════════════════════
            # QUIT
            # ══════════════════════════════════════════════════════════════
            elif command == 'QUIT':
                if username:
                    print(f"[fd={conn.fileno()}] {username} is quitting")
                    send_msg(conn, f"{username} is quitting the chat server")
                    with clients_lock:
                        registered_clients.pop(username, None)
                    broadcast(f"{username} left")
                    username = None     # Prevents double-removal in finally
                else:
                    print(f"[fd={conn.fileno()}] Unregistered client {addr} quit")
                    send_msg(conn, "Goodbye.")
                break

            # ══════════════════════════════════════════════════════════════
            # LOG
            # ══════════════════════════════════════════════════════════════
            elif command == 'LOG':
                if username is None:
                    print(f"[fd={conn.fileno()}] Unregistered LOG attempt from {addr}")
                    send_msg(conn, "Unregistered User. Please JOIN first: "
                                   "JOIN <username>")
                    continue

                log_path = get_log_path(username)
                if os.path.exists(log_path):
                    with open(log_path, 'r') as f:
                        content = f.read().strip()
                    send_msg(conn, content if content else "No messages in log.")
                else:
                    send_msg(conn, "No messages in log.")

            # ══════════════════════════════════════════════════════════════
            # Unrecognized command
            # ══════════════════════════════════════════════════════════════
            else:
                if username:
                    print(f"[fd={conn.fileno()}] Unknown command '{command}' "
                          f"from {username}")
                else:
                    print(f"[fd={conn.fileno()}] Unknown command '{command}' "
                          f"from unregistered {addr}")
                send_msg(conn, "Unknown Message")

    except Exception as e:
        print(f"Error handling client {addr}: {e}")

    finally:
        # Clean up whether the loop exited normally or via exception
        if username:
            with clients_lock:
                registered_clients.pop(username, None)
            broadcast(f"{username} left")
            print(f"{username} disconnected from {addr}")
        else:
            print(f"Unregistered client {addr} disconnected")
        conn.close()

# ── Main ──────────────────────────────────────────────────────────────────────

def main():
    # Validate command-line usage
    if len(sys.argv) != 2:
        print("usage: python3 server.py <svr_port>")
        sys.exit(1)

    try:
        port = int(sys.argv[1])
    except ValueError:
        print("usage: python3 server.py <svr_port>")
        sys.exit(1)

    # Create TCP server socket (AF_INET = IPv4, SOCK_STREAM = TCP)
    srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)   # Allow port reuse after restart

    try:
        srv.bind(('', port))    # Bind to all interfaces on the given port
    except OSError as e:
        print(f"Bind error on port {port}: {e}")
        sys.exit(1)

    srv.listen(20)      # Backlog of 20 pending connections
    print("The Chat Server Started")

    try:
        while True:
            conn, addr = srv.accept()   # Block until a client connects
            # Spawn a daemon thread so it exits when main thread exits
            t = threading.Thread(target=handle_client, args=(conn, addr), daemon=True)
            t.start()
    except KeyboardInterrupt:
        print("\nServer shutting down.")
    finally:
        srv.close()


if __name__ == '__main__':
    main()
