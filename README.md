# KVStore — Redis-like In-Memory Key-Value Store

A lightweight, multithreaded TCP key-value store written in C++, inspired by Redis. Supports string storage, key expiry (TTL), and multiple concurrent clients.

---

## Features

- `SET`, `GET`, `DEL`, `EXISTS`, `KEYS`, `PING` commands
- Key expiry with `EX seconds` (TTL)
- Concurrent clients via multithreading
- Thread-safe store using Windows Critical Sections
- Simple text-based protocol over TCP

---

## Build

Requires **g++ (MinGW)** on Windows.

```bash
# Server
g++ -std=c++14 -Wall -O2 -D_WIN32_WINNT=0x0600 -o server.exe src/server.cpp src/store.cpp src/handler.cpp -lws2_32

# Client
g++ -std=c++14 -Wall -O2 -D_WIN32_WINNT=0x0600 -o client.exe src/client.cpp -lws2_32
```

Or just run `make` if you have it installed.

---

## Run

**Terminal 1 — start the server:**
```bash
.\server.exe
# kvstore listening on port 6379
```

**Terminal 2 — connect a client:**
```bash
.\client.exe
# Connected to kvstore at 127.0.0.1:6379
```

Custom port:
```bash
.\server.exe 9000
.\client.exe 127.0.0.1 9000
```

---

## Commands

| Command | Description | Example |
|---|---|---|
| `SET key value` | Store a key | `SET name Alice` |
| `SET key value EX seconds` | Store with expiry | `SET token abc EX 60` |
| `GET key` | Retrieve a value | `GET name` |
| `DEL key` | Delete a key | `DEL name` |
| `EXISTS key` | Check if key exists | `EXISTS name` |
| `KEYS` | List all active keys | `KEYS` |
| `PING` | Health check | `PING` |
| `QUIT` | Disconnect | `QUIT` |

---

## Example Session

```
> SET name Saminur
+OK
> GET name
+Saminur
> SET session abc123 EX 10
+OK
> EXISTS session
:1
> KEYS
name
session
> DEL name
:1
> PING
+PONG
> QUIT
+BYE
```

---

## Response Format

| Prefix | Meaning | Example |
|---|---|---|
| `+` | Success / string value | `+OK`, `+Alice` |
| `:` | Integer (1 = true, 0 = false) | `:1`, `:0` |
| `-ERR` | Error | `-ERR key not found` |

---

## Stress Test

Requires Python 3.

```bash
python test.py
```

Runs three test suites:
- **Correctness** — verifies all commands and edge cases
- **Stress** — 1000 SET/GET pairs, single client (~1600 req/sec)
- **Concurrency** — 10 simultaneous clients, 200 ops each

```
==================================================
OVERALL: ALL PASSED
==================================================
```

---

## Project Structure

```
kvstore/
├── src/
│   ├── store.h / store.cpp      # In-memory store with TTL and locking
│   ├── handler.h / handler.cpp  # Command parser and dispatcher
│   ├── server.cpp               # TCP server, thread per client
│   └── client.cpp               # Interactive CLI client
├── test.py                      # Correctness + stress + concurrency tests
└── Makefile
```

---

## How It Works

1. Server listens on TCP port 6379
2. Each client connection gets its own thread
3. Commands are newline-delimited and parsed by the handler
4. The store uses a `std::unordered_map` protected by a Critical Section
5. TTL expiry is checked lazily on access — expired keys are deleted on read

---

## Tech Stack

- **Language:** C++14
- **Networking:** Winsock2 (Windows)
- **Concurrency:** Win32 threads + Critical Sections
- **Build:** g++ / MinGW / Makefile
