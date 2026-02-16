#include "fixed_block_memory_resource.hpp"
#include "stack.hpp"
#include "stack_iterator.hpp"
#include "complex_type.hpp"
#include <gtest/gtest.h>
#include <vector>

TEST(StackTest, EmptyStack) {
    FixedBlockMemoryResource mr(1024);
    Stack<int> stack(&mr);
    
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.get_top(), nullptr);
    
    EXPECT_THROW(stack.top(), std::runtime_error);
}

TEST(StackTest, PushPopOperations) {
    FixedBlockMemoryResource mr(1024);
    Stack<int> stack(&mr);
    
    stack.push(1);
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.top(), 1);
    
    stack.push(2);
    EXPECT_EQ(stack.top(), 2);
    
    stack.pop();
    EXPECT_EQ(stack.top(), 1);
    
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

// Тест 3: Итератор на пустом стеке
TEST(StackTest, IteratorOnEmptyStack) {
    FixedBlockMemoryResource mr(1024);
    Stack<int> stack(&mr);
    
    StackIterator<int> begin_it(stack.get_top());
    StackIterator<int> end_it(nullptr);
    
    EXPECT_EQ(begin_it, end_it);
    EXPECT_FALSE(static_cast<bool>(begin_it));
}

TEST(StackTest, MemoryExhaustion) {
    FixedBlockMemoryResource mr(64);  
    Stack<int> stack(&mr);
    
    EXPECT_THROW({
        for (int i = 0; i < 100; ++i) {
            stack.push(i);
        }
    }, std::bad_alloc);
}


TEST(StackTest, ComplexTypeOperations) {
    FixedBlockMemoryResource mr(2048);
    Stack<ComplexType> stack(&mr);
    
    ComplexType obj1(1, 3.14, "Pi");
    ComplexType obj2(2, 2.71, "E");
    
    stack.push(obj1);
    stack.push(obj2);
    
    EXPECT_EQ(stack.top().id, 2);
    EXPECT_EQ(stack.top().name, "E");
    
    stack.pop();
    EXPECT_EQ(stack.top().id, 1);
    EXPECT_EQ(stack.top().value, 3.14);
}

TEST(StackTest, MoveSemantics) {
    FixedBlockMemoryResource mr(1024);
    
    Stack<int> stack1(&mr);
    stack1.push(10);
    stack1.push(20);
    stack1.push(30);
    
    Stack<int> stack2 = std::move(stack1);
    
    EXPECT_TRUE(stack1.empty());
    EXPECT_FALSE(stack2.empty());
    EXPECT_EQ(stack2.top(), 30);
}

TEST(MemoryResourceTest, CleanupOnDestruction) {
    {
        FixedBlockMemoryResource mr(1024);
        Stack<int> stack(&mr);
        
        for (int i = 0; i < 10; ++i) {
            stack.push(i);
        }
        
        EXPECT_GT(mr.allocated_size(), 0);
    }
}

TEST(StackTest, MemoryReuse) {
    FixedBlockMemoryResource mr(512);
    Stack<int> stack(&mr);
    
    for (int i = 0; i < 10; ++i) {
        stack.push(i);
    }
    
    while (!stack.empty()) {
        stack.pop();
    }
    
    for (int i = 10; i < 20; ++i) {
        stack.push(i);
    }
    
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.top(), 19);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
