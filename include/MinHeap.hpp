#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class MinHeap {
private:
    std::vector<T> data_;

    void swim(std::size_t i);
    void sink(std::size_t i);

    friend struct MinHeapTest;

public:
    MinHeap();

    void add(const T& value);
    const T& get_smallest() const;
    T remove_smallest();
    std::size_t size() const;
};

template <typename T>
MinHeap<T>::MinHeap(): data_(1){}

template <typename T>
void MinHeap<T>::swim(std::size_t i){
    if(i == 1) return;
    if(data_[i] < data_[i / 2]){
        std::swap(data_[i], data_[i / 2]);
        swim(i / 2);
    }
}

template <typename T>
void MinHeap<T>::sink(std::size_t i){
    if(2 * i > size()) return;

    std::size_t child = 2 *i;

    if(child < size() && data_[child + 1] < data_[child]) ++child;

    if(!(data_[child] < data_[i])) return;

    std::swap(data_[child], data_[i]);
    sink(child);
}

template <typename T>
void MinHeap<T>::add(const T& value){
    data_.push_back(value);
    swim(size());
}

template <typename T>
const T& MinHeap<T>::get_smallest() const{
    if(!size()) throw std::out_of_range("Heap is empty.");
    return data_[1];
}

template <typename T>
T MinHeap<T>::remove_smallest(){
    if(!size()) throw std::out_of_range("Heap is empty.");
    T smallest = data_[1];
    data_[1] = data_[size()];
    data_.pop_back();
    if(size()) sink(1);
    return smallest;
}

template <typename T>
std::size_t MinHeap<T>::size() const{
    return data_.size() - 1;
}