/*
 * Producer-Consumer Pattern Implementation
 *
 * This program demonstrates the classic producer-consumer problem
 * using C++ threading primitives. A producer thread generates data
 * and a consumer thread processes it through a shared bounded buffer.
 */

#include "Buffer.h"

#include <thread>
#include <chrono>
#include <iostream>

int main() {
    // Create a thread-safe buffer with capacity of 5 elements
    Buffer buffer(5);

    // Producer thread: generates integers 1 through 10
    // Produces at a rate of one item every 300ms
    std::thread producer([&]() {
        for (int i = 1; i <= 10; ++i) {
            buffer.produce(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }
        });

    // Consumer thread: retrieves and processes data from buffer
    // Consumes at a slower rate (500ms) than producer
    std::thread consumer([&]() {
        int value;
        while (buffer.consume(value)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        });

    // Wait for producer to finish generating all items
    producer.join();

    // Signal that no more items will be produced
    buffer.close();

    // Wait for consumer to finish processing remaining items
    consumer.join();

    std::cout << "Done.\n";
    return 0;
}
