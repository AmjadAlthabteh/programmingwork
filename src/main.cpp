#include "MemoryPool.h"
#include <iostream>
#include <vector>
#include <atomic>
#include <thread>

// multi thread stress tets foir emmory pool , many thread repeated x allocate and free block , shared allocator, repeated allocsted and free
// threads repeat allocate n free memory from the pool and allocator has race conditions , would crash , But thread safew 

int main() {
	constexpr std::size_t BLOCK_SIZE = 64; // bytes per block
	constexpr std::size_t BLOCK_COUNT = 1024;
	constexpr int THREAD_COUNT = 4;
	constexpr int ITERATIONS = 100000;

	MemoryPool pool(BLOCK_SIZE, BLOCK_COUNT);

	std::atomic<int> succesfulAllocs{ 0 };

	auto worker = [&]() {
		for (int i{ 0 }; i < ITERATIONS; ++i) {
			void* ptr = pool.allocate();
			if (ptr) {
				// do work with the memory
				succesfulAllocs.fetch_add(1, std::memory_order_relaxed);
				// return the block back --> to the pool ()
				pool.deallocate(ptr);
				}
			}
		};
	std::vector<std::thread> threads;
	threads.reserve(THREAD_COUNT);

	// laucch worker threas
	for (std::size_t i; i < THREAD_COUNT; ++i) {
		threads.emplace_back(worker);
	}

	for (auto& t : threads) {
		t.join();	// wait for all thread to be finished 
	}

	std::cout << "Succesful allocations() : " << succesfulAllocs.load() << "\n";

	return 0;
}