# Adam Rashid — Programming Portfolio

Coursework and projects from my Computer Science studies at [Sacramento State (CSUS)](https://www.csus.edu/), where I am graduating in May 2027.

This repository collects programming work from introductory courses through systems, graphics, networking, and a team web application. Each folder is named after the course and contains one project per assignment.

**GitHub:** [github.com/Adamrashid781](https://github.com/Adamrashid781)

## Skills

Drawn from the languages and tools actually used in this repo:

| Area | Technologies |
| --- | --- |
| Languages | C, C++, Java, Python, JavaScript, x86 assembly (Intel syntax), GLSL |
| Systems | POSIX processes, pthreads, custom memory allocators, cache policies, a read-only filesystem inspector, Makefiles, gcc |
| Web | React, Node.js, Express, MongoDB / Mongoose, JWT authentication, REST APIs |
| Graphics & architecture | OpenGL and LWJGL, GLFW, JOML, Gradle, Logisim-evolution, a custom ISA assembler/simulator |
| Networking | Python sockets, TCP and UDP, a simple FTP protocol, a multithreaded chat server |
| Core CS | Data structures, OOP and inheritance, file I/O, input validation |

## Highlights

- **[Zeus Volunteers](Computer%20Software%20Engineering/Zeus%20Volunteers/CSC-131-Zeus-Volunteers)** — Five-person CSC 131 team project: a MERN volunteering platform with accounts, event browsing and creation, admin review, reminders, and a calendar.
- **[Operating System Principles (CSC 139)](#operating-system-principles-csc-139)** — C systems work: process forking and zombie reaping, a variable-size cache with first-fit/best-fit allocation and FIFO/clock eviction, a concurrent fetch-on-miss cache, and a read-only VSFS image inspector.
- **[Object-Oriented Computer Graphics (CSC 133)](#object-oriented-computer-graphics-csc-133)** — A Java/OpenGL renderer built up over a semester: window management, vertex data, cameras, GLSL shaders, a polygon grid, and Conway's Game of Life.
- **[NineNineNine-SP26 CPU](Computer%20Organization%20/CPU%20Project%20-%20NineNineNine-SP26%20Logisim%20CPU)** — A Logisim-evolution implementation of a 10-bit teaching CPU, with test programs and the course assembler and simulator.
- **[TCP Chat Server](Computer%20Network%20Fundamentals/Final%20Project%20-%20TCP%20Chat%20Server)** — A multithreaded Python chat server with private messages, broadcasts, per-user logs, and idle disconnects.

## Table of Contents

- [Intro to Structured Programming in C++ (CISP 360)](#intro-to-structured-programming-in-c-cisp-360)
- [Object-Oriented Programming with C++ (CISP 400)](#object-oriented-programming-with-c-cisp-400)
- [Programming Concepts & Methodology II (CSC 20)](#programming-concepts--methodology-ii-csc-20)
- [Intro to Computer Architecture (CSC 35)](#intro-to-computer-architecture-csc-35)
- [Data Structures and Algorithm Analysis (CSC 130)](#data-structures-and-algorithm-analysis-csc-130)
- [Computer Software Engineering (CSC 131)](#computer-software-engineering-csc-131)
- [Object-Oriented Computer Graphics (CSC 133)](#object-oriented-computer-graphics-csc-133)
- [Computer Organization (CSC 137)](#computer-organization-csc-137)
- [Computer Network Fundamentals (CSC 138)](#computer-network-fundamentals-csc-138)
- [Operating System Principles (CSC 139)](#operating-system-principles-csc-139)
- [Build and run notes](#build-and-run-notes)

---

## Intro to Structured Programming in C++ (CISP 360)

Introductory C++ programs from 2022.

### [Drake Equation Calculator](Intro%20to%20Structured%20Programming%20in%20C++/Drake%20Equation%20Calculator)

A console program that computes the Drake equation from a fixed set of factors, then prints the estimate along with twice and half of the result.

**Tech:** C++

### [Tic Tac Toe](Intro%20to%20Structured%20Programming%20in%20C++/Tic%20Tac%20Toe)

A text-based Tic-Tac-Toe game against a simple computer opponent, with a start menu, rules screen, random first-move selection, and move validation.

**Tech:** C++

---

## Object-Oriented Programming with C++ (CISP 400)

Object-oriented C++ projects covering classes, operator overloading, dynamic arrays, file I/O, and a genetic-algorithm final project.

### [PIG Dice Game](Object%20Oriented%20Programming%20with%20C++/Project%201%20-%20PIG%20Dice%20Game)

A two-player Pig game against a computer opponent. Players can roll or hold, a roll of 1 ends the turn, and the program tracks temporary and permanent scores plus a high score on the heap.

**Tech:** C++

### [GPA Calculator](Object%20Oriented%20Programming%20with%20C++/Project%202%20-%20GPA%20Calculator)

A menu-driven gradebook that stores scores in a dynamic array, maps them to letter grades, highlights failing marks, and computes a GPA. Includes a Date class and ANSI color output.

**Tech:** C++

### [Inventory Inquisitor (InvInq)](Object%20Oriented%20Programming%20with%20C++/Project%203%20-%20Inventory%20Inquisitor%20(InvInq))

An inventory manager with validated item IDs, quantities, and costs. Entries live in a resizable dynamic array and can be added or edited from an alphabetic menu. Uses a Date class and a singleton random-number helper.

**Tech:** C++

### [To-Do List](Object%20Oriented%20Programming%20with%20C++/To-Do%20List%20-%20Task%20Manager%20with%20File%20IO)

A task list that adds, displays, and removes items (`+`, `?`, and `-`), timestamps each entry, and saves visible tasks to a file so the list persists between runs. Overloads constructors and stream operators.

**Tech:** C++

### [Hokeemon Virtual Pet](Object%20Oriented%20Programming%20with%20C++/Project%206%20-%20Hokeemon%20Virtual%20Pet)

A virtual-pet program built around a creature base class and derived "kid" classes. Pets have hunger and boredom that change as time passes, with a menu for interacting with them and unit tests for the class design.

**Tech:** C++

### [Genetic Algorithm Robot](Object%20Oriented%20Programming%20with%20C++/Final%20Project%20-%20Genetic%20Algorithm%20Robot)

A final project that evolves a population of robots on a 12×12 map with walls. Each robot has a gene sequence, sensors, and movement rules; fitter robots are selected to survive into later generations. A longer test build is included alongside the main program.

**Tech:** C++

---

## Programming Concepts & Methodology II (CSC 20)

Java assignments on classes, inheritance, linked lists, and input validation.

### [Airplane](Programming%20Concepts%20%26%20Methodology%20II/Airplane%20Assignment%20-%20Classes%20%26%20Objects)

Models people and passengers, then an airplane that implements a list interface: add or remove passengers, print last names, and take off once the plane is closed to new boarding.

**Tech:** Java

### [Package Delivery Service](Programming%20Concepts%20%26%20Methodology%20II/Assignment%202%20-%20Package%20Delivery%20Service%20(Inheritance))

A shipping-cost calculator with a base `Package` class and `TwoDayPackage` and `OvernightPackage` subclasses that add their own fees on top of a per-ounce rate.

**Tech:** Java

### [Email Application](Programming%20Concepts%20%26%20Methodology%20II/Email%20Assignment%20-%20Email%20Application%20(Inheritance))

An `Email` class that extends `Document`, with sender, recipient, subject, and CC fields. Supports send, edit (until sent), search, word and character counts, and forwarding.

**Tech:** Java

### [Hot Dog Stand](Programming%20Concepts%20%26%20Methodology%20II/Hot%20Dog%20Stand%20Assignment%20-%20Classes%20%26%20Objects)

Creates several hot-dog stand objects, each with an owner, address, ID, sales count, and income, then reports totals across all stands.

**Tech:** Java

### [House Listing (Zillow-style)](Programming%20Concepts%20%26%20Methodology%20II/House%20Listing%20Assignment%20-%20Zillow%20House%20Listing%20App)

A linked-list listing app for houses (rooms, baths, price, area, address, zip). Houses can be added, removed, compared, and searched by rooms, baths, or zip code.

**Tech:** Java

### [Instagram Followers](Programming%20Concepts%20%26%20Methodology%20II/Instagram%20Assignment%20-%20Follower%20Class)

A follower list for `User` objects, with follow, follow-back, unfollow, search, and counts of followers versus accounts you follow.

**Tech:** Java

### [Letters](Programming%20Concepts%20%26%20Methodology%20II/Letters%20Assignment%20-%20Input%20Validation%20%26%20Char%20Arrays)

Prompts for five unique letters, validates that each input is a single A–Z character (case-insensitive), rejects duplicates, and prints the resulting character array.

**Tech:** Java

### [Train Cars](Programming%20Concepts%20%26%20Methodology%20II/Train%20Cars%20Assignment%20-%20Linked%20List%20of%20Train%20Cars)

A linked list of train cars kept in position order. Cars can be attached, found, reordered, displayed, and merged from a second train. A file-based constructor reads car records from a text file.

**Tech:** Java

### [Linked Int List](Programming%20Concepts%20%26%20Methodology%20II/Assignment%209%20-%20Linked%20Int%20List)

A singly linked list of integers with exercises such as `min`, `isSorted`, `lastIndexOf`, `countDuplicates`, `hasTwoConsecutive`, `deleteBack`, `stutter`, `compress`, and `split`.

**Tech:** Java

---

## Intro to Computer Architecture (CSC 35)

x86 assembly labs (Intel syntax) using a course I/O library for most programs, and Linux system calls in the last lab.

### [Pet Finder](Intro%20to%20Computer%20Architecture%20/lab3%20-%20Pet%20Finder%20(If%20Statements).asm)

A short questionnaire that branches on yes/no answers and recommends a hamster, dog, fish, or cat.

**Tech:** x86 assembly

### [Secret Number Game](Intro%20to%20Computer%20Architecture%20/lab4%20-%20Secret%20Number%20Game%20(While%20Loops).asm)

A guessing game with a random target, a limited number of tries, and "too high" / "too low" feedback in a loop.

**Tech:** x86 assembly

### [Pizza Party](Intro%20to%20Computer%20Architecture%20/lab5%20-%20Pizza%20Party%20(Arithmetic%20%26%20Division).asm)

Asks how many pizzas and slices were bought and how many people are sharing, then uses multiply and divide to report slices per person.

**Tech:** x86 assembly

### [Vending Machine](Intro%20to%20Computer%20Architecture%20/lab6%20-%20Vending%20Machine%20(Menu%20%26%20Change).asm)

A Fluff-a-matic vending machine: pick an item, check that enough cents were entered, and dispense change in quarters, dimes, nickels, and pennies.

**Tech:** x86 assembly

### [Hello World with Subroutines](Intro%20to%20Computer%20Architecture%20/lab7%20-%20Hello%20World%20with%20Subroutines.asm)

Prints a greeting and short messages through `write` and `exit` subroutines built around Linux system calls.

**Tech:** x86 assembly

---

## Data Structures and Algorithm Analysis (CSC 130)

From-scratch Java data structures, tested against key–value text files.

### [Basic Linked List](Data%20Structure%20+%20Algorithym%20Analysis/Assignment%201%20-%20Basic%20Linked%20List)

A singly linked list with `AddHead`, `AddTail`, and `ToList`, plus unit tests. A driver loads lines from a test file into lists built from the head and from the tail.

**Tech:** Java

### [Stack and Queue](Data%20Structure%20+%20Algorithym%20Analysis/Assignment%202%20-%20Stack%20and%20Queue)

Stack and queue ADTs on top of a key–value linked list (`Push`/`Pop`, `Enqueue`/`Dequeue`). The driver loads `key:value` records from test files, then empties both structures.

**Tech:** Java

### [Binary Search Trees](Data%20Structure%20+%20Algorithym%20Analysis/Assignment%203%20-%20Binary%20Search%20Trees)

A binary search tree of integer keys and string values, with insertion, an ASCII tree print, and an infix traversal. The driver builds a tree from the course test files.

**Tech:** Java

---

## Computer Software Engineering (CSC 131)

### [Zeus Volunteers](Computer%20Software%20Engineering/Zeus%20Volunteers/CSC-131-Zeus-Volunteers)

A team volunteering website (MERN stack) for browsing and creating local events such as cultural, medical, and environmental activities. The app includes account registration and login (JWT), volunteer and organizer flows, event search and categories, sign-up and attendance, admin approve/deny review, contact forms, reminders (including a scheduled job), email notifications, maps/location autocomplete, and a FullCalendar view.

The project's own README lists collaborators Pierce, Valentino, Natalie, Reese, and Sadam (Adam). Upstream repo: [CSC-131-Zeus-Volunteers](https://github.com/Techmaster999/CSC-131-Zeus-Volunteers).

**Tech:** MongoDB, Express, React, Node.js, Mongoose, JWT, FullCalendar

---

## Object-Oriented Computer Graphics (CSC 133)

A semester-long Java graphics stack using LWJGL (OpenGL, GLFW, STB) and JOML, built with Gradle. Later assignments reuse earlier packages and add a new piece of the pipeline each time.

### [Tic Tac Toe](Object%20Oriented%20Computer%20Graphics/Assignment%202%20-%20Tic%20Tac%20Toe)

A playable Tic-Tac-Toe game with board state, I/O, a machine player, and an OpenGL triangle-mesh renderer for the board.

**Tech:** Java, LWJGL, OpenGL, Gradle

### [Window Manager & Triangle Renderer](Object%20Oriented%20Computer%20Graphics/Assignment%203%20-%20Window%20Manager%20%26%20Triangle%20Renderer)

Introduces a singleton GLFW window manager (resize and viewport handling) and a shape builder that draws rectangles and triangles. The driver renders a large batch of triangles.

**Tech:** Java, LWJGL, OpenGL, Gradle

### [IntArray Class](Object%20Oriented%20Computer%20Graphics/Assignment%204%20-%20IntArray%20Class)

A 2D integer array utility that loads data from a file and computes next-nearest neighbors for a cell — groundwork for the Game of Life assignments.

**Tech:** Java, Gradle

### [Game of Life Ping-Pong Array](Object%20Oriented%20Computer%20Graphics/Assignment%205%20-%20Game%20of%20Life%20Ping-Pong%20Array)

Conway's Game of Life on a double-buffered ("ping-pong") array. The driver loads `gol_input.txt` and advances the board for a fixed number of ticks using the standard survival, birth, and death rules.

**Tech:** Java, Gradle

### [Vertex Data Manager](Object%20Oriented%20Computer%20Graphics/Assignment%206%20-%20Vertex%20Data%20Manager)

A vertex and index-buffer manager that packs position and color data and uploads it to OpenGL VBOs/IBOs. A landscape-style renderer (`SrLMRenderer`) draws the scene.

**Tech:** Java, LWJGL, OpenGL, Gradle

### [Camera & Shader Object](Object%20Oriented%20Computer%20Graphics/Assignment%207%20-%20Camera%20%26%20Shader%20Object)

Adds an orthographic camera (view and projection matrices) and a shader object that compiles and links GLSL vertex and fragment shaders, including textured variants. Scene data can be loaded from a vertex-data file.

**Tech:** Java, LWJGL, OpenGL, GLSL, JOML, Gradle

### [Kalos Polygon Grid Renderer](Object%20Oriented%20Computer%20Graphics/Assignment%208%20-%20Kalos%20Polygon%20Grid%20Renderer)

Renders a 10×10 grid of polygons whose side counts change over time (triangles up toward many-sided shapes), using the camera, shader, and vertex-manager stack from earlier assignments.

**Tech:** Java, LWJGL, OpenGL, GLSL, Gradle

### Assignments 1 and 9

The folders [Assignment 1 - Tile Board Renderer](Object%20Oriented%20Computer%20Graphics/Assignment%201%20-%20Tile%20Board%20Renderer) and [Assignment 9 - Game of Life Visualizer](Object%20Oriented%20Computer%20Graphics/Assignment%209%20-%20Game%20of%20Life%20Visualizer) are in the repo, but their `src` trees are empty. Assignment 1 still has a Gradle wrapper; Assignment 9 still has Game of Life and Mondrian-style input files. The Java sources for those two assignments are not present here.

---

## Computer Organization (CSC 137)

### [FISC Counter Program](Computer%20Organization%20/Assignment%207%20-%20FISC%20Counter%20Program)

An assembly program for the 8-bit FISC teaching CPU (four registers, `ADD`/`AND`/`NOT`/`BNZ`) that counts and then halts. The folder also includes the course assembler (`fiscas.py`) and behavioral simulator (`fiscsim.py`), which emit and run Logisim raw hex.

**Tech:** FISC assembly, Python

### [NineNineNine-SP26 Logisim CPU](Computer%20Organization%20/CPU%20Project%20-%20NineNineNine-SP26%20Logisim%20CPU)

A Logisim-evolution (`g999_SP26.circ`) implementation of the NineNineNine-SP26 CPU: 10-bit instructions, 128-word instruction memory, four 8-bit registers, Z and C flags, and four input/output ports. The folder includes the course assembler (`as999.py`), simulator (`sim999.py`), a terminal runner for a 999-style game (`g999.py`), machine-code images, and short test programs (`test1.s`, `test2.s`).

**Tech:** Logisim-evolution, NineNineNine-SP26 assembly, Python

---

## Computer Network Fundamentals (CSC 138)

Python socket programs, from a ping-style echo service through a multithreaded chat server.

### [Ping Client & Server](Computer%20Network%20Fundamentals/Assignment%201%20-%20UDP%20Ping%20Client%20%26%20Server)

A client sends ten `ECHO-REQUEST` messages to a server, which replies with `ECHO-RESPONSE` or drops about 30% of packets to simulate loss. The client reports received/lost counts and minimum, average, and maximum RTT. Implemented with TCP sockets.

**Tech:** Python, sockets

### [TCP & UDP Port Scanner](Computer%20Network%20Fundamentals/Assignment%202%20-%20TCP%20%26%20UDP%20Port%20Scanner)

A command-line scanner for a host and port range over TCP or UDP. Open TCP ports are detected with `connect_ex`; UDP ports are probed with a datagram. Open ports are labeled with IANA service names when available.

**Tech:** Python, sockets

### [FTP Client & Server](Computer%20Network%20Fundamentals/Assignment%203%20-%20FTP%20Client%20%26%20Server)

A small FTP-style file service over TCP. The server lists files in `server_files` and sends requested files; the client supports `LIST`, `GET <filename>`, and `QUIT`, and saves downloads under `client_files`. The server handles clients on background threads.

**Tech:** Python, sockets, threading

### [TCP Chat Server](Computer%20Network%20Fundamentals/Final%20Project%20-%20TCP%20Chat%20Server)

A multithreaded chat server (up to ten registered users) with `JOIN`, `LIST`, private `MESG`, broadcast `BCST`, `LOG` history, and `QUIT`. Idle clients are disconnected after 60 seconds. The client uses a background receive thread so incoming messages print while the user is typing. Chat history is stored in per-user log files.

**Tech:** Python, sockets, threading

---

## Operating System Principles (CSC 139)

C systems programming with Makefiles, written to compile under `gcc` with strict warnings. Later projects include Valgrind (and, for the concurrent cache, Helgrind) test targets.

### [Process Lab (Fork, Wait & Zombies)](Operating%20System%20Principles%20/P1%20-%20Process%20Lab%20(Fork,%20Wait%20%26%20Zombies))

`proclab` forks up to 20 worker processes, each of which exits with a given code. It checks `/proc` for zombie state, waits for children, and reports whether each worker exited as expected.

**Tech:** C, POSIX, Makefile

### [Variable-Size Cache Manager](Operating%20System%20Principles%20/P2%20-%20Variable-Size%20Cache%20Manager)

A cache over a custom memory pool with an embedded free-block list. Allocation can use first-fit or best-fit; eviction can use FIFO or clock. GET/PUT requests are dispatched to worker threads. Build with `make` in `cachelab/`.

**Tech:** C, pthreads, Makefile

### [Concurrent Fetch-On-Miss Cache](Operating%20System%20Principles%20/P3%20-%20Concurrent%20Fetch-On-Miss%20Cache)

Extends the cache with a backing-store fetch on miss, a cap on in-flight fetches, and logic to avoid a thundering herd when many threads miss the same key. `make test` runs the project checker; Valgrind and Helgrind targets are included.

**Tech:** C, pthreads, Makefile

### [Read-Only VSFS Inspector (statimg)](Operating%20System%20Principles%20/P4%20-%20Read-Only%20VSFS%20Inspector%20(statimg))

A read-only inspector for a teaching filesystem (VSFS): 1 KB blocks, a superblock, inode and data bitmaps, and inodes with direct plus indirect pointers. It walks the directory tree, checks block pointers and bitmaps, and reports errors such as unmarked, duplicate, or leaked blocks.

```sh
cd "Operating System Principles /P4 - Read-Only VSFS Inspector (statimg)/OS-P4-distrib"
make
./statimg test_imgs/clean.img
```

**Tech:** C, Makefile

---

## Build and run notes

Exact commands vary by project, but the patterns below apply where a build file is present.

- **C (CSC 139):** `make` in the project directory (`P1`, `cachelab/`, `P3/`, or `OS-P4-distrib/`). P3 and P4 also define `make test` and `make test-valgrind`.
- **Java graphics (CSC 133):** from an assignment's `CSC133SR` folder, `./gradlew run` (main class `pkgDriver.Driver`). Needs a JDK and the LWJGL natives Gradle downloads for your OS. On macOS the Gradle file already passes `-XstartOnFirstThread`.
- **Zeus Volunteers:** from `CSC-131-Zeus-Volunteers`, `npm install` and `npm run dev` start the Express API; in `frontend/`, `npm start` runs the React app. A MongoDB instance and the project's environment variables are required for a full run.
- **Python networking (CSC 138):** `python3 server.py <port>` (or the file's own name) and a matching client command, as noted in each program's header.
- **Logisim CPU (CSC 137):** open `g999_SP26.circ` in [Logisim-evolution](https://github.com/logisim-evolution/logisim-evolution) 4.1. The Python assembler and simulator are run as `python3 as999.py` / `python3 sim999.py`.
- **C++ (CISP 360 / 400):** compile the `.cpp` file in the assignment folder with a C++ compiler, for example `g++ -o program *.cpp`.
