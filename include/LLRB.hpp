#pragma once

#include <stdexcept>

template <typename T>
class LLRB {
private:
    struct Node {
        T value;
        bool is_red;
        Node* left;
        Node* right;
    };

    Node* root_;
    bool is_red(const Node* node) const;
    void flip_colors(Node* node);
    Node* rotate_left(Node* node);
    Node* rotate_right(Node* node);
    Node* insert_helper(Node* node, const T& value);
    void clear(Node* node);

    friend struct LLRBTest;

public:
    LLRB();
    ~LLRB();

    void insert(const T& value);

    LLRB(const LLRB&) = delete;
    LLRB& operator=(const LLRB&) = delete;
};

template <typename T>
LLRB<T>::LLRB(): root_(nullptr){}

template <typename T>
LLRB<T>::~LLRB(){
    clear(root_);
}

template <typename T>
bool LLRB<T>::is_red(const Node* node) const{
    return node && node->is_red;
}

template <typename T>
void LLRB<T>::flip_colors(Node* node){
    node->is_red = !node->is_red;
    node->left->is_red = !node->left->is_red;
    node->right->is_red = !node->right->is_red;
}

template <typename T>
typename LLRB<T>::Node* LLRB<T>::rotate_left(Node* node){
    Node* tmp = node->right;
    node->right = tmp->left;
    tmp->left = node;
    tmp->is_red = node->is_red;
    node->is_red = true;
    return tmp;
}

template <typename T>
typename LLRB<T>::Node* LLRB<T>::rotate_right(Node* node){
    Node* tmp = node->left;
    node->left = tmp->right;
    tmp->right = node;
    tmp->is_red = node->is_red;
    node->is_red = true;
    return tmp;
}

template <typename T>
typename LLRB<T>::Node* LLRB<T>::insert_helper(Node* node, const T& value){
    if(!node){
        Node* result = new Node{value, true, nullptr, nullptr};
        return result;
    }
    else if (value < node->value) node->left = insert_helper(node->left, value);
    else if (value > node->value) node->right = insert_helper(node->right, value);
    else return node;


    if(is_red(node->right) && !is_red(node->left)) node = rotate_left(node);
    if(is_red(node->left) && is_red(node->left->left)) node = rotate_right(node);
    if(is_red(node->left) && is_red(node->right)) flip_colors(node);

    return node;
}

template <typename T>
void LLRB<T>::clear(Node* node){
    if(!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

template <typename T>
void LLRB<T>::insert(const T& value){
    root_ = insert_helper(root_, value);
    root_->is_red = false;
}