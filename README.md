# Multithreaded Client-Server Application

A C++17-based TCP client-server application demonstrating socket programming and concurrent client handling using multithreading.

## Overview

Client-server architecture enables multiple clients to communicate with a centralized server over a network.

This project implements a TCP server that accepts incoming client connections and handles each connected client using an independent execution thread. Clients can send messages to the server and receive responses.

**Project Status:** Initial Development

## Objectives

- Understand TCP socket programming.
- Implement client-server communication.
- Handle multiple client connections concurrently.
- Explore thread creation and management in C++.
- Understand network communication and connection handling.
- Develop modular networking components.

## Planned Features

- TCP socket communication.
- Multiple simultaneous client connections.
- Thread-per-client request handling.
- Message transmission and server responses.
- Client connection and disconnection handling.
- Server-side connection logging.
- Configurable server IP address and port.

## Technology Stack

| Category | Technologies |
|---|---|
| Programming Language | C++ |
| Standard | C++17 |
| Networking | TCP/IP, POSIX Sockets |
| Concurrency | C++ std::thread |
| Build System | CMake |
| Operating Systems | macOS / Linux |

## Project Structure

```text
.
├── include/
│   ├── server.hpp
│   ├── client.hpp
│   └── socket_utils.hpp
├── src/
│   ├── server/
│   │   ├── server.cpp
│   │   └── server_main.cpp
│   ├── client/
│   │   ├── client.cpp
│   │   └── client_main.cpp
│   └── common/
│       └── socket_utils.cpp
├── tests/
├── docs/
├── examples/
│   └── sample_messages.txt
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Getting Started

### Prerequisites

- C++17-compatible compiler
- CMake 3.16 or later
- macOS or Linux environment

### 1. Clone the Repository

```bash
git clone https://github.com/Yug2812/Multithreaded-Client-Server-Application.git

cd Multithreaded-Client-Server-Application
```

### 2. Build the Project

```bash
cmake -S . -B build
cmake --build build
```

### 3. Start the Server

```bash
./build/server 8080
```

The server listens on port 8080 by default.

### 4. Start a Client

Open another terminal window:

```bash
./build/client 127.0.0.1 8080
```

### 5. Connect Multiple Clients

Open additional terminal windows and execute the client command again.

Each client connection is handled by a separate server thread.

### 6. Send Messages

Enter a message in the client terminal. The server responds with the received message.

Use the following command to disconnect:

```text
/quit
```

## Architecture

1. The server creates a TCP socket.
2. The server binds to a specified port and starts listening.
3. Clients establish TCP connections.
4. The server accepts incoming connections.
5. A separate thread handles each client.
6. Clients exchange messages with the server.
7. Connections are closed when clients disconnect.

## Development Roadmap

- [x] Initialize project structure.
- [x] Implement socket utility functions.
- [x] Develop TCP server.
- [x] Develop TCP client.
- [x] Implement thread-per-client handling.
- [ ] Test multiple simultaneous clients.
- [ ] Add automated networking tests.
- [ ] Implement graceful server shutdown.
- [ ] Explore thread pool architecture.
- [ ] Improve error handling and connection management.

## Concepts Demonstrated

- Computer Networks
- TCP/IP Communication
- Socket Programming
- Client-Server Architecture
- Multithreading
- Concurrent Request Handling
- Thread Lifecycle Management
- C++ Resource Management

## Limitations

This is an educational networking project. The current implementation uses one detached thread per connected client and does not yet include a bounded thread pool, authentication, encryption, or production-grade connection management.

## Author

**Yug Hiranandani**

GitHub: [@Yug2812](https://github.com/Yug2812)

---

*Built with C++17, TCP/IP sockets, and multithreading.*