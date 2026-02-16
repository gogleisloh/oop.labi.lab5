#ifndef STACK_HPP
#define STACK_HPP

#include <memory_resource>
#include <stdexcept>

template<typename T>
class Stack {
public:
    struct Node {
        T data;
        Node* next;
        
        Node(const T& val, Node* nxt) : data(val), next(nxt) {}
    };

private:
    Node* top_;
    std::pmr::memory_resource* memory_resource_;

    std::pmr::polymorphic_allocator<Node> make_allocator() const {
        return std::pmr::polymorphic_allocator<Node>(memory_resource_);
    }
    
    void clear() {
        auto alloc = make_allocator();
        while (top_) {
            Node* temp = top_;
            top_ = top_->next;
            alloc.destroy(temp);
            alloc.deallocate(temp, 1);
        }
    }

public:
    explicit Stack(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : top_(nullptr), memory_resource_(mr) {
        if (!memory_resource_) {
            memory_resource_ = std::pmr::get_default_resource();
        }
    }
    
    ~Stack() {
        clear();
    }
    
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    
    Stack(Stack&& other) noexcept 
        : top_(other.top_), memory_resource_(other.memory_resource_) {
        other.top_ = nullptr;
        other.memory_resource_ = nullptr;
    }
    
    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            clear();
            top_ = other.top_;
            memory_resource_ = other.memory_resource_;
            other.top_ = nullptr;
            other.memory_resource_ = nullptr;
        }
        return *this;
    }

    void push(const T& value) {
        auto alloc = make_allocator();
        Node* new_node = alloc.allocate(1);
        try {
            alloc.construct(new_node, value, top_);
        } catch (...) {
            alloc.deallocate(new_node, 1);
            throw;
        }
        top_ = new_node;
    }
    
    void pop() {
        if (top_) {
            auto alloc = make_allocator();
            Node* temp = top_;
            top_ = top_->next;
            alloc.destroy(temp);
            alloc.deallocate(temp, 1);
        }
    }
    
    T& top() {
        if (!top_) throw std::runtime_error("Stack is empty");
        return top_->data;
    }
    
    const T& top() const {
        if (!top_) throw std::runtime_error("Stack is empty");
        return top_->data;
    }
    
    bool empty() const {
        return top_ == nullptr;
    }
    
    Node* get_top() const { return top_; }
};

#endif 