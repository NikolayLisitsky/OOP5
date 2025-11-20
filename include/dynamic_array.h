#pragma once

#include "dynamic_array_iterator.h"
#include <memory_resource>
#include <stdexcept>

namespace lab5 {

template<typename T>
class DynamicArray {
private:
    T* data = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    std::pmr::polymorphic_allocator<T> alloc;

public:
    using iterator = DynamicArrayIterator<T>;
    using const_iterator = DynamicArrayConstIterator<T>;

    explicit DynamicArray(const std::pmr::polymorphic_allocator<T>& alloc = {});
    ~DynamicArray();

    void push_back(const T& value);
    void push_back(T&& value);
    void pop_back();
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    T& operator[](std::size_t index);
    const T& operator[](std::size_t index) const;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

private:
    void reserve(std::size_t new_cap);
};

// Реализация шаблонных методов

template<typename T>
DynamicArray<T>::DynamicArray(const std::pmr::polymorphic_allocator<T>& alloc)
    : alloc(alloc) {}

template<typename T>
DynamicArray<T>::~DynamicArray() {
    for (std::size_t i = 0; i < size_; ++i) {
        alloc.destroy(data + i);
    }
    if (data) {
        alloc.deallocate(data, capacity_);
    }
}

template<typename T>
void DynamicArray<T>::push_back(const T& value) {
    if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    alloc.construct(data + size_, value);
    ++size_;
}

template<typename T>
void DynamicArray<T>::push_back(T&& value) {
    if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    alloc.construct(data + size_, std::move(value));
    ++size_;
}

template<typename T>
void DynamicArray<T>::pop_back() {
    if (size_ > 0) {
        --size_;
        alloc.destroy(data + size_);
    }
}

template<typename T>
T& DynamicArray<T>::operator[](std::size_t index) {
    if (index >= size_) throw std::out_of_range("Index out of range");
    return data[index];
}

template<typename T>
const T& DynamicArray<T>::operator[](std::size_t index) const {
    if (index >= size_) throw std::out_of_range("Index out of range");
    return data[index];
}

template<typename T>
void DynamicArray<T>::reserve(std::size_t new_cap) {
    if (new_cap <= capacity_) return;

    T* new_data = alloc.allocate(new_cap);
    for (std::size_t i = 0; i < size_; ++i) {
        alloc.construct(new_data + i, std::move(data[i]));
        alloc.destroy(data + i);
    }
    if (data) {
        alloc.deallocate(data, capacity_);
    }
    data = new_data;
    capacity_ = new_cap;
}

template<typename T>
typename DynamicArray<T>::iterator DynamicArray<T>::begin() {
    return DynamicArrayIterator<T>(data);
}

template<typename T>
typename DynamicArray<T>::iterator DynamicArray<T>::end() {
    return DynamicArrayIterator<T>(data + size_);
}

template<typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::begin() const {
    return DynamicArrayConstIterator<T>(data);
}

template<typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::end() const {
    return DynamicArrayConstIterator<T>(data + size_);
}

template<typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::cbegin() const {
    return begin();
}

template<typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::cend() const {
    return end();
}

} // namespace lab5