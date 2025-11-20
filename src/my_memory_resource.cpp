#include "../include/my_memory_resource.h"
#include <cstdlib>
#include <stdexcept>

namespace lab5 {

void* DynamicMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    void* ptr = std::aligned_alloc(alignment, bytes);
    if (!ptr) {
        throw std::bad_alloc();
    }
    allocated_blocks.emplace_back(ptr, bytes, alignment);
    return ptr;
}

void DynamicMemoryResource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) {
    // Не освобождать физически, а только удалять из списка
    for (auto it = allocated_blocks.begin(); it != allocated_blocks.end(); ++it) {
        if (it->ptr == p) {
            std::free(p);
            allocated_blocks.erase(it);
            return;
        }
    }
}

bool DynamicMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

DynamicMemoryResource::~DynamicMemoryResource() {
    for (const auto& block : allocated_blocks) {
        std::free(block.ptr);
    }
}

} // namespace lab5