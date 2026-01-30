// so buffer interface and buffer implementations an
// threads w program flow
# Producer–Consumer 
This project demonstrates the classic Producer–Consumer problem
using modern C++ threading tools.

The goal is to safely share data between threads without race
conditions or busy waiting.

---

## Concepts Used

- std::thread
- std::mutex
- std::condition_variable
- std::deque
- Thread synchronization
- Blocking instead of spinning
---
## How It Works

- The Producer:
  - Waits if the buffer is full
  - Pushes data into the buffer
  - Notifies waiting threads

- The Consumer:
  - Waits if the buffer is empty
  - Removes data from the buffer
  - Notifies waiting threads

- A mutex protects shared memory
- A condition variable blocks threads efficiently

---

## Why This Design

- Simple and readable
- No unnecessary abstractions
- Matches real interview expectations
- Demonstrates correct multithreading fundamentals

---

## Build & Run

Compile:

