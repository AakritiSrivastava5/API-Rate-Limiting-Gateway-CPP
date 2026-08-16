# API Rate Limiting Gateway

A modular **C++ API Rate Limiting Gateway** that simulates API request processing, authentication, multiple rate-limiting algorithms, logging, statistics, and concurrent request handling.

## Features

* API Key Authentication
* FREE, PREMIUM, and ENTERPRISE client plans
* Token Bucket Rate Limiting
* Fixed Window Rate Limiting
* Sliding Window Rate Limiting
* Concurrent Burst Simulation using `std::thread`
* Thread Safety using `std::mutex`
* Atomic Request ID generation using `std::atomic`
* Request logging
* Gateway statistics
* Persistent client storage using files
* Priority-based Request Queue
* Interactive menu-driven interface

## Rate Limiting Algorithms

### 1. Token Bucket

Used for general endpoints such as:

```text
/users
```

Tokens are refilled over time. A request is allowed only when a token is available.

### 2. Fixed Window

Used for:

```text
/payment
```

Requests are counted within a fixed time window.

### 3. Sliding Window

Used for:

```text
/analytics
```

The gateway tracks request timestamps and limits requests within a moving time window.

## Client Plans

| Plan       | Request Limit |  Refill Rate |
| ---------- | ------------: | -----------: |
| FREE       |             5 |  1 token/sec |
| PREMIUM    |            20 | 3 tokens/sec |
| ENTERPRISE |            50 | 8 tokens/sec |

The Fixed Window and Sliding Window algorithms use a 10-second window.

## Project Structure

```text
APIRateLimitingGateway/
│
├── include/
│   ├── APIKeyManager.h
│   ├── Client.h
│   ├── FixedWindow.h
│   ├── Gateway.h
│   ├── Logger.h
│   ├── RateLimiter.h
│   ├── Request.h
│   ├── RequestQueue.h
│   ├── SlidingWindow.h
│   ├── Statistics.h
│   └── TokenBucket.h
│
├── src/
│   ├── APIKeyManager.cpp
│   ├── FixedWindow.cpp
│   ├── Gateway.cpp
│   ├── Logger.cpp
│   ├── RateLimiter.cpp
│   ├── RequestQueue.cpp
│   ├── SlidingWindow.cpp
│   ├── Statistics.cpp
│   └── TokenBucket.cpp
│
├── data/
│   ├── clients.txt
│   └── config.txt
│
├── logs/
│   ├── gateway.log
│   └── requests.csv
│
├── .vscode/
│   └── tasks.json
│
├── main.cpp
└── README.md
```

## Authentication

Each request contains:

* Client ID
* API Key
* Endpoint
* HTTP Method
* Priority

The gateway validates the API key before processing the request.

Invalid requests receive:

```text
401 UNAUTHORIZED
```

Requests exceeding the configured rate limit receive:

```text
429 TOO MANY REQUESTS
```

Successful requests receive:

```text
200 OK
```

## Concurrency

The Burst Simulation feature creates multiple requests concurrently using:

```cpp
std::thread
```

Shared resources are protected using:

```cpp
std::mutex
std::lock_guard
```

Request IDs are generated safely using:

```cpp
std::atomic<long long>
```

This allows the gateway to safely handle multiple requests simultaneously.

## Build and Run

### Requirements

* C++17 compatible compiler
* MSYS2 MinGW-w64 UCRT64 GCC recommended

### Compile

From the project directory:

```powershell
& "C:\msys64\ucrt64\bin\g++.exe" -std=c++17 main.cpp src/TokenBucket.cpp src/FixedWindow.cpp src/SlidingWindow.cpp src/RateLimiter.cpp src/APIKeyManager.cpp src/Logger.cpp src/Statistics.cpp src/RequestQueue.cpp src/Gateway.cpp -I include -pthread -o APIGateway.exe
```

### Run

```powershell
.\APIGateway.exe
```

## Menu

```text
1. Send API Request
2. Run Burst Simulation
3. View Gateway Statistics
4. View Registered Clients
5. Add New Client
0. Exit
```

## Example Test

For a FREE client:

```text
Client ID: client1
API Key: KEY123
Endpoint: /users
Number of requests: 10
```

Expected behavior:

```text
5 requests  -> 200 OK
5 requests  -> 429 TOO MANY REQUESTS
```

## Concepts Demonstrated

* C++17
* Object-Oriented Programming
* STL Containers
* File Handling
* Multithreading
* Mutex Synchronization
* Atomic Operations
* API Authentication
* Rate Limiting Algorithms
* Logging
* Statistics Tracking
* Modular Software Design

## Future Improvements

* Real HTTP server integration
* REST API support
* Configurable rate limits
* Redis or database-backed distributed rate limiting
* JWT authentication
* Worker thread pool
* Web dashboard for monitoring
* Docker support

## Author

Aakriti Srivastava

Final Year B.Tech Computer Science and Engineering Student
