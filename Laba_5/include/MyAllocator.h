#ifndef MYALLOCATOR_H
#define MYALLOCATOR_H

#include <cstddef>
#include <iostream>
#include <vector>
#include <memory_resource>
#include <algorithm>

class MyAllocator : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* ptr;
        size_t size;

        BlockInfo(void* p, size_t s) : ptr(p), size(s) {}
    };

    std::vector<BlockInfo> allocated_blocks;
    std::vector<BlockInfo> free_blocks;
    
protected:
    void* do_allocate(size_t bytes, size_t alignment) override {
        auto it = free_blocks.begin();
        for (; it != free_blocks.end(); ++it) {
            if (it->size >= bytes) {
                break;
            }
        }
        
        if (it != free_blocks.end()) {
            void* result = it->ptr;
            size_t remaining_size = it->size - bytes;
            
            if (remaining_size > 0) {
                it->ptr = static_cast<char*>(it->ptr) + bytes;
                it->size = remaining_size;
            } else {
                free_blocks.erase(it);
            }
            
            allocated_blocks.emplace_back(result, bytes);
            return result;
        }
        
        void* new_block = ::operator new(bytes);
        allocated_blocks.emplace_back(new_block, bytes);
        return new_block;
    }
    
    void do_deallocate(void* p, size_t bytes, size_t alignment) override {
        auto it = std::find_if(allocated_blocks.begin(), allocated_blocks.end(),
                              [p](const BlockInfo& block) { return block.ptr == p; });
        
        if (it != allocated_blocks.end()) {
            free_blocks.emplace_back(p, it->size);
            allocated_blocks.erase(it);
            return;
        }
        
        throw std::runtime_error("Attempt to deallocate non-allocated block");
    }
    
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

public:
    ~MyAllocator() {
        for (const auto& block : allocated_blocks) {
            ::operator delete(block.ptr);
        }
        allocated_blocks.clear();
        
        for (const auto& block : free_blocks) {
            ::operator delete(block.ptr);
        }
        free_blocks.clear();
    }
    
    MyAllocator() = default;
    
    MyAllocator(const MyAllocator&) = delete;
    MyAllocator& operator=(const MyAllocator&) = delete;
};

#endif