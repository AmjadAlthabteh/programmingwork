#include "MemoryPool.h"
#include <cstdlib>
#include <new> // for bad_alloc
#include <cassert>

// Memory pool, allocates 1 block of memroy at constructionuse singly linekd free list  fo alloc and dealloc, also trhead safe -> mutex and protected the freeList
// no heap alloc

MemoryPool::MemoryPool(std::size_t blockSize, std::size_t blockCount)
	: blockSize_(blockSize), blockCount_(blockCount), memory_(nullptr), freeList(nullptr)
{
	// block size MUST be largere to store a FreeNode, extra safe and prevents memory corruptions 
	assert(blockSize_ >= sizeof(FreeNode));
	
	// Allocate largee chunk of memory
	memory_ = std::malloc(blockSize_ * blockCount_);
	if (!memory_) {
		throw std::bad_alloc();
	}

	// build freeList from the allocated memeory
	char* base = static_cast<char*>(memory_);
	for (std::size_t i = 0; i < blockCount_; i++) {
		auto* node = reinterpret_cast<FreeNode*>(base + i * blockSize_);

		node->next = freeList;
		freeList = node;
	}
}

MemoryPool::~MemoryPool() {
	std::free(memory_);
	// pool owns all the memory it has allocated !
}

void* MemoryPool::allocate() {
	std::lock_guard<std::mutex> lock(mutex_);
	if (!freeList) {
		return nullptr;
	}
	
	// pop a block from the freeList
	FreeNode* node = freeList;
	freeList = node->next;

	return node;
}

void MemoryPool::deallocate(void* ptr) {
	if (!ptr) return;

	std::lock_guard<std::mutex> lock(mutex_);

	// push the block back onto tje freeList
	FreeNode* node = static_cast<FreeNode*>(ptr);
	node->next = freeList;
	freeList = node;
}