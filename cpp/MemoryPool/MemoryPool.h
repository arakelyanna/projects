#pragma once
#include <iostream>
#include <vector>

template <typename T>
class MemoryPool {
	struct block {
		block* next;
	};

	std::vector<void*> pool;
	std::size_t blockSize;
	std::size_t poolSize;
	block* freelist;

	void expandPool()
	{
		std::size_t size = blockSize > sizeof(block*) ? blockSize : sizeof(block*);
		void* newBlock = malloc(size * poolSize);


		if (!newBlock) throw std::bad_alloc();

		pool.push_back(newBlock);
		for (std::size_t i = 0; i < poolSize; i++)
		{
			block* current = (block*)(static_cast<char*>(newBlock) + i * size);
			current->next = freelist;
			freelist = current;
		}
	}
public:
	MemoryPool(std::size_t size) noexcept : poolSize(size), blockSize(sizeof(T)), freelist(nullptr) {
		expandPool();
	}

	MemoryPool(const MemoryPool&) = delete;
	MemoryPool& operator=(const MemoryPool&) = delete;

	~MemoryPool() {
		for (void* ptr : pool)
		{
			free(ptr);
		}
	}
	T* allocate() {
		if (!freelist)
		{
			expandPool();
		}

		block* current = freelist;
		freelist = freelist->next;
		return reinterpret_cast<T*>(current);
	}

	void deallocate(T* ptr)
	{
		block* current = reinterpret_cast<block*>(ptr);
		current->next = freelist;
		freelist = current;
	}
	template <typename ...Args>
	void construct(T* ptr, Args&& ...args) {
		new((void*)ptr) T(std::forward<Args>(args)...);
	}

	void destruct(T* ptr) {
		ptr->~T();
	}

	template <typename ...Args>
	T* newElement(Args&& ...args) {
		T* memory = allocate();
		construct(memory, std::forward<Args>(args)...);
		return memory;
	}
	void deleteElement(T* ptr) {
		if (ptr) {
			destruct(ptr);
			deallocate(ptr);
		}
	}
};
