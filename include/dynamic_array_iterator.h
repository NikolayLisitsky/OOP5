#pragma once

#include <iterator>

namespace lab5 {

template<typename T>
class DynamicArray;

template<typename T>
class DynamicArrayIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    explicit DynamicArrayIterator(T* ptr) : ptr_(ptr) {}

    reference operator*() const { return *ptr_; }
    pointer operator->() { return ptr_; }

    DynamicArrayIterator& operator++() {
        ++ptr_;
        return *this;
    }

    DynamicArrayIterator operator++(int) {
        DynamicArrayIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    friend bool operator==(const DynamicArrayIterator& a, const DynamicArrayIterator& b) {
        return a.ptr_ == b.ptr_;
    }

    friend bool operator!=(const DynamicArrayIterator& a, const DynamicArrayIterator& b) {
        return !(a == b);
    }

private:
    T* ptr_;
};

template<typename T>
class DynamicArrayConstIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    explicit DynamicArrayConstIterator(const T* ptr) : ptr_(ptr) {}

    reference operator*() const { return *ptr_; }
    pointer operator->() { return ptr_; }

    DynamicArrayConstIterator& operator++() {
        ++ptr_;
        return *this;
    }

    DynamicArrayConstIterator operator++(int) {
        DynamicArrayConstIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    friend bool operator==(const DynamicArrayConstIterator& a, const DynamicArrayConstIterator& b) {
        return a.ptr_ == b.ptr_;
    }

    friend bool operator!=(const DynamicArrayConstIterator& a, const DynamicArrayConstIterator& b) {
        return !(a == b);
    }

private:
    const T* ptr_;
};

}