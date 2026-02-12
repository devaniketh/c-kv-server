🗄️ C KV Backend --- Tiny Key-Value Database Serverm
=================================================

A lightweight, minimal, and educational **key-value store backend written in pure C**, accessible over TCP using simple text-based commands. This project demonstrates core systems programming concepts including sockets, in-memory data structures, and server design.

* * * * *

 What This Is
---------------

This project implements a **mini Redis-like server** that supports three basic commands over a TCP connection:

```
SET key value
GET key
DEL key

```

Clients can interact with the server using tools like `nc` (netcat).

* * * * *

🏗️ Architecture
----------------

The project consists of two main components:

### 1️⃣ **Server (`server.c`) --- The Backend Layer**

Responsible for:

-   Creating a TCP server on port **8080**

-   Accepting client connections

-   Parsing incoming text commands

-   Calling the storage layer

-   Sending responses back to the client

### 2️⃣ **Storage (`storage.c`) --- The Database Engine**

Implements:

-   An **in-memory key-value store**

-   Backed by a **singly linked list**

-   Functions:

    -   `storage_init()`

    -   `set_value(key, value)`

    -   `get_value(key)`

    -   `delete_value(key)`

* * * * *

 Project Structure
--------------------

```
c_kv_backend/
├── server.c
├── storage.c
├── storage.h
├── Makefile
└── README.md

```

* * * * *

 Build & Run
---------------

### Compile the server:

```
make

```

### Run the server:

```
make run

```

You should see:

```
Server running on port 8080...

```

* * * * *

 Using the Server
-------------------

Open another terminal and connect via netcat:

```
nc localhost 8080

```

Example session:

```
SET age 21
OK

GET age
21

DEL age
OK

GET age
NOT_FOUND

```

* * * * *

 Current Features
------------------

-   ✔ TCP-based communication

-   ✔ Simple text protocol

-   ✔ In-memory key-value storage

-   ✔ Persistent connection per client

-   ✔ Minimal and easy-to-understand C code

* * * * *

 Limitations (for now)
------------------------

-    No persistence to disk (data is lost on restart)

-    Single-client at a time (no concurrency)

-    Uses linked list (not optimal for performance)

* * * * *

Future Improvements
----------------------

Planned enhancements:

-   Add persistence to disk

-    Support multiple concurrent clients

-    Replace linked list with a hash table

-    Improve command parsing and error handling

* * * * *



📜 License
----------

MIT License --- feel free to use, modify, and learn from this project.
