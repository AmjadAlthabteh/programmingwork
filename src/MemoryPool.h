#pragma once 

#include <cstddef>
#include <mutex>

// thread safe fixed size emmeory pool and workloads where many obects are allocated and freed frequyen 

class MemoryPool {
public:
	// Create a pool w fixed size blocked and all memroy is allocated up front
	MemoryPool(std::size_t blockSize, std::size_t blockCnt);

	~MemoryPool(); // free all memory owned by the pool and all allocated blocks returnd befiore dstr

	// allocated one bock by the pool the  
	// allocate one block from the pool and thread safe and retrun nullptr  and delalocate return sform block back top poolk threaf dafe anf ptr mjcts form pool
	void* allocate();		

	void deallocate(void* ptr); 

	MemoryPool(const MemoryPool&) = delete;
	MemoryPool& operator = (const MemoryPool&) = delete;
	// pool should not be copied 

private:
	struct FreeNode{
		FreeNode* next;
	};

	std::size_t blockSize_;
	std::size_t blockCount_;

	void* memory_; // start of the emmeory buffer
	FreeNode* freeList; // heafd of the free list 

	// protected the alloc and dealloc accross the threads
	std::mutex mutex_;
};




