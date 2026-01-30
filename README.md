## FixedBlockPool

Thread-safe fixed-size memory pool for game-engine workloads in modern C++.

## What

A small, focused memory pool that pre-allocates memory once and reuses
fixed-size blocks. It's designed for allocating lots of small objects—such as
bullets, particles, or ECS components—where performance and consistency matter.

##

Games run in frames and usually have a very tight time budget (often around
16ms per frame). General-purpose allocators like new and delete can introduce
unexpected stalls, heap contention, and inconsistent performance, especially
when multiple threads are involved.

This pool intentionally trades flexibility for fast, stable, and predictable
allocation, which is often the right choice for real-time game code.

## How

Allocate one large block of memory at startup

Split it into equal-sized blocks
Track available blocks using a free list
Protect allocation and deallocation with a mutex
This keeps allocation simple, constant-time, and easy to reason about.

<!-- Tradeoffs \-->

## Pros

Fast Cache-friendly Predictable

## Cons

Fixed size wasted memory

More complex than using new

## Build

g++ -std=c++17 src/main.cpp src/MemoryPool.cpp -pthread -O0 -g
