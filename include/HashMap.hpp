#pragma once

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <cmath>

template <typename K, typename V>
class HashMap {
private:
    struct Entry {
        K key;
        V value;
        Entry* next;
    };

    std::size_t size_;
    std::size_t capacity_;
    double max_load_factor_;
    Entry** buckets_;
    std::size_t hash(const K& key) const;
    void rehash();
    Entry* find(const K& key);
    const Entry* find(const K& key) const;

public:
    HashMap();
    explicit HashMap(std::size_t init_capacity);
    explicit HashMap(std::size_t init_capacity, double max_load_factor);
    ~HashMap();

    void put(const K& key, const V& value);
    const V* get(const K& key) const;
    bool containsKey(const K& key) const;
    std::size_t size() const;
    void clear();

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;
};

template <typename K, typename V>
void HashMap<K, V>::rehash(){
    std::size_t old_capacity = capacity_;
    Entry** new_buckets = new Entry*[capacity_ * 2]{};
    capacity_ *= 2;
    for(std::size_t i = 0; i < old_capacity; ++i){
        Entry* cur = buckets_[i];
        while(cur){
            Entry* tmp = cur->next;
            std::size_t index = hash(cur->key);
            cur->next = new_buckets[index];
            new_buckets[index] = cur;
            cur = tmp; 
        }
    }
    delete[] buckets_;
    buckets_ = new_buckets;
}

template <typename K, typename V>
typename HashMap<K, V>::Entry* HashMap<K, V>::find(const K& key){
    std::size_t index = hash(key);
    Entry* cur = buckets_[index];
    while(cur){
        if(cur->key == key) return cur;
        cur = cur->next;
    }
    return nullptr;
}

template <typename K, typename V>
const typename HashMap<K, V>::Entry* HashMap<K, V>::find(const K& key) const{
    std::size_t index = hash(key);
    const Entry* cur = buckets_[index];
    while(cur){
        if(cur->key == key) return cur;
        cur = cur->next;
    }
    return nullptr;
}

template <typename K, typename V>
std::size_t HashMap<K, V>::hash(const K& key) const{
    return std::hash<K>{}(key) % capacity_;
}

template <typename K, typename V>
HashMap<K, V>::HashMap(): HashMap(16, 0.75){}

template <typename K, typename V>
HashMap<K, V>::HashMap(std::size_t init_capacity): HashMap(init_capacity, 0.75){}

template <typename K, typename V>
HashMap<K, V>::HashMap(std::size_t init_capacity, double max_load_factor){
    if (init_capacity == 0)
        throw std::invalid_argument("Initial capacity must be greater than zero.");
    if (!std::isfinite(max_load_factor) || max_load_factor <= 0)
        throw std::invalid_argument("Maximum load factor must be finite and positive.");
    
    size_ = 0;
    capacity_ = init_capacity;
    max_load_factor_ = max_load_factor;
    buckets_ = new Entry*[capacity_]{};
}

template <typename K, typename V>
HashMap<K, V>::~HashMap(){
    clear();
    delete[] buckets_;
}

template <typename K, typename V>
void HashMap<K, V>::put(const K& key, const V& value){
    Entry* cur = find(key);
    if(cur){
        cur->value = value;
        return;
    }
    while(static_cast<double>(size_ + 1) / capacity_ > max_load_factor_) rehash();
    std::size_t index = hash(key);
    buckets_[index] = new Entry{key, value, buckets_[index]};
    ++size_;
    return;
}

template <typename K, typename V>
const V* HashMap<K, V>::get(const K& key) const{
    const Entry* cur = find(key);
    return cur ? &cur->value : nullptr;
}

template <typename K, typename V>
bool HashMap<K, V>::containsKey(const K& key) const{
    return find(key);
}

template <typename K, typename V>
std::size_t HashMap<K, V>::size() const{
    return size_;
}

template <typename K, typename V>
void HashMap<K, V>::clear(){
    for(std::size_t i = 0; i < capacity_; ++i){
        Entry* cur = buckets_[i];
        while(cur){
            Entry* tmp = cur->next;
            delete cur;
            cur = tmp; 
        }
        buckets_[i] = nullptr;
    }
    size_ = 0;
}