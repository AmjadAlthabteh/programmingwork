/*
 * Buffer Implementation
 *
 * Thread-safe bounded buffer for producer-consumer pattern.
 * Uses mutex and condition variables for synchronization.
 */

#include "Buffer.h"
#include <iostream>

// Constructor: initializes the buffer with maximum capacity and open state
Buffer::Buffer(size_t maxCap)
	: cap(maxCap), closed(false) { }

// Producer method: waits if buffer is full, then adds value when space is available
void Buffer::produce(int value) {
	std::unique_lock<std::mutex> lock(mtx);

	// Block while buffer is full and still open
	cv.wait(lock, [this]() {return buffer.size() < cap || closed; });

	// If buffer is closed, don't accept new data
	if (closed) return;

	// Add item to buffer
	buffer.push_back(value);
	std::cout << "Producer has produced: " << value << "\n";

	// Notify one waiting consumer that data is available
	cv.notify_one();
}

// Consumer method: waits until buffer is not empty, returns false if buffer is closed and empty
bool Buffer::consume(int& outValue) {
	std::unique_lock<std::mutex> lock(mtx);

	// Block while the buffer is empty and still open
	cv.wait(lock, [this]() {return !buffer.empty() || closed; });

	// If closed and no data remained, stop consuming
	if (buffer.empty()) return false;

	// Retrieve and remove item from front of buffer
	outValue = buffer.front();
	buffer.pop_front();
	std::cout << "Consumer has consumed: " << outValue << "\n";

	// Wake up one waiting producer that space is available
	cv.notify_one();
	return true;
}

// Returns the current number of elements in the buffer
size_t Buffer::size() const {
	std::lock_guard<std::mutex> lock(mtx);
	return buffer.size();
}

// Checks if the buffer is empty
bool Buffer::empty() const {
	std::lock_guard<std::mutex> lock(mtx);
	return buffer.empty();
}

// Closes the buffer and stops accepting new data, wakes all waiting threads
void Buffer::close() {
	std::lock_guard<std::mutex> lock(mtx);
	closed = true;
	cv.notify_all();
}