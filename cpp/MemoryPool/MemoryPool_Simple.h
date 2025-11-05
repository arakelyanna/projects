#pragma once
#include <iostream>
#include <mutex>
#include <vector>
#include <cstddef>

template <typename T>
class MemoryPool {
public:
    MemoryPool(size_t blockCount) : blockCount(blockCount) {
        for (size_t i = 0; i < blockCount; i++)
        {
            freeBlocks.push_back(new T(blockCount * sizeof(T)));
        }
    }
    ~MemoryPool() {
        for (auto block : freeBlocks)
        {
            delete block;
        }
    }
    void* allocate() {
        std::lock_guard<std::mutex> lock(mtx);

        if (freeBlocks.empty()) {
            throw std::bad_alloc();
        }
        void* block = freeBlocks.back();
        freeBlocks.pop_back();
        return block;
    }

    void deallocate(void* block) {
        std::lock_guard<std::mutex> lock(mtx);
        freeBlocks.push_back(static_cast<T*>(block));
    }
private:
    size_t blockCount;
    std::vector<T*> freeBlocks;
    std::mutex mtx;
};
