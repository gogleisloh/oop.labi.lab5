#include "fixed_block_memory_resource.hpp"
#include <stdexcept>

FixedBlockMemoryResource::FixedBlockMemoryResource(size_t total_size)
    : block_(new std::byte[total_size]), size_(total_size), offset_(0) {}

FixedBlockMemoryResource::~FixedBlockMemoryResource() {
    delete[] block_;
}

void* FixedBlockMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    size_t aligned_offset = (offset_ + alignment - 1) & ~(alignment - 1);
    if (aligned_offset + bytes > size_) {
        throw std::bad_alloc();
    }

    void* ptr = static_cast<void*>(block_ + aligned_offset);
    allocations_.emplace_back(ptr, bytes);
    offset_ = aligned_offset + bytes;
    return ptr;
}

void FixedBlockMemoryResource::do_deallocate(void* p, size_t bytes, size_t alignment) {
    auto it = std::remove_if(allocations_.begin(), allocations_.end(),
        [p](const auto& pair) { return pair.first == p; });
    allocations_.erase(it, allocations_.end());
}

bool FixedBlockMemoryResource::do_is_equal(const memory_resource& other) const noexcept {
    return this == &other;
}