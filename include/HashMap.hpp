#pragma once

#include <cstddef>

template <typename K, typename V>
class HashMap {
private:
    struct Bucket {
        std::size_t index;
        Node* first;
    };

    struct Entry {
        K key;
        V value;
        Node* next;
    };

    std::size_t size_;
    std::size_t capacity_;
    double MaxLoadFactor_;
    std::size_t hash(const K& key) const;
    void rehash();

public:
    HashMap();
    explicit HashMap(std::size_t init_capacity);
    explicit HashMap(std::size_t init_capacity, double MaxLoadFactor);
    ~HashMap();

    void put(const K& key, const V& value);
    void get(const K& key);
    bool containKey(const K& key);
    std::size_t size();
    void clear();
};

template <typename K, typename V>
std::size_t HashMap<K, V>::hash(const K& key) const{
    return std::hash<K>{}(key) % capacity_;
}

template <typename K, typename V>
HashMap<K, V>::HashMap(){
    size_ = 0;
    capacity_ = 16;
    MaxLoadFactor_ = 0.75;
}

template <typename K, typename V>
HashMap<K, V>::HashMap(std::size_t init_capacity){
    if(init_capacity <= 0) 
    
    size_ = 0;
    capacity_ = init_capacity;
    MaxLoadFactor_ = 0.75;
}

template <typename K, typename V>
HashMap<K, V>::HashMap(std::size_t init_capacity, double MaxLoadFactor){
    if(init_capacity <= 0) 
    if(MaxLoadFactor <= 0) 
    
    size_ = 0;
    capacity_ = init_capacity;
    MaxLoadFactor_ = MaxLoadFactor;
}

template <typename K, typename V>
HashMap<K, V>::~HashMap(){

}

template <typename K, typename V>
void HashMap<K, V>::put(const K& key, const V& value){

}

template <typename K, typename V>
void HashMap<K, V>::get(const K& key){

}

template <typename K, typename V>
bool HashMap<K, V>::containKey(const K& key){

}

template <typename K, typename V>
std::size_t HashMap<K, V>::size(){

}

template <typename K, typename V>
void HashMap<K, V>::clear(){

}