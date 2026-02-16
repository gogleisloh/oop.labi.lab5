#ifndef STACK_ITERATOR_HPP
#define STACK_ITERATOR_HPP

#include <iterator>
#include <stdexcept>

template<typename T>
class Stack;

template<typename T>
class StackIterator {
private:
    typename Stack<T>::Node* current_;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    explicit StackIterator(typename Stack<T>::Node* node = nullptr) : current_(node) {}
    
    reference operator*() const { 
        if (!current_) throw std::runtime_error("Dereferencing null iterator");
        return current_->data; 
    }
    
    pointer operator->() const { 
        if (!current_) throw std::runtime_error("Accessing through null iterator");
        return &current_->data; 
    }

    StackIterator& operator++() {
        if (current_) current_ = current_->next;
        return *this;
    }

    StackIterator operator++(int) {
        StackIterator temp = *this;
        ++(*this);
        return temp;
    }

    bool operator==(const StackIterator& other) const { 
        return current_ == other.current_; 
    }
    
    bool operator!=(const StackIterator& other) const { 
        return current_ != other.current_; 
    }
    
    explicit operator bool() const {
        return current_ != nullptr;
    }
};

#endif 