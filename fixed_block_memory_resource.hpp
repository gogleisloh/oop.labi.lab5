#ifndef FIXED_BLOCK_MEMORY_RESOURCE_HPP
#define FIXED_BLOCK_MEMORY_RESOURCE_HPP

#include <memory_resource>
#include <vector>
#include <cstddef>
#include <algorithm>

class FixedBlockMemoryResource : public std::pmr::memory_resource {
private:
    std::byte* block_;
    size_t size_;
    size_t offset_;
    std::vector<std::pair<void*, size_t>> allocations_;

public:
    explicit FixedBlockMemoryResource(size_t total_size);
    ~FixedBlockMemoryResource();
    
    FixedBlockMemoryResource(const FixedBlockMemoryResource&) = delete;
    FixedBlockMemoryResource& operator=(const FixedBlockMemoryResource&) = delete;
    
    size_t allocated_size() const { return offset_; }
    size_t free_size() const { return size_ - offset_; }
    size_t allocation_count() const { return allocations_.size(); }

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const memory_resource& other) const noexcept override;
};

#endif 