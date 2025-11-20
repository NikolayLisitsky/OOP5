#pragma once

#include <memory_resource>
#include <list>
#include <cstddef>

namespace lab5 {

struct BlockInfo {
    void* ptr;
    std::size_t bytes;
    std::size_t alignment;

    BlockInfo(void* p, std::size_t b, std::size_t a) : ptr(p), bytes(b), alignment(a) {}
};

class DynamicMemoryResource : public std::pmr::memory_resource {
private:
    std::list<BlockInfo> allocated_blocks;

protected:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

public:
    ~DynamicMemoryResource() override;
};

}