#pragma once

#include <memory>
#include <utility>
#include <optional>
#include <cstddef>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

template <typename T>
class TernaryTree {
private:
    struct Node {
        T first_key;             
        std::optional<T> second_key;  

        std::unique_ptr<Node> left;
        std::unique_ptr<Node> middle;
        std::unique_ptr<Node> right;

        Node(T k1) : first_key(std::move(k1)) {}

        Node(T k1, T k2) : first_key(std::move(k1)),second_key(std::move(k2)) {}
    };

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    std::unique_ptr<Node> Split(std::unique_ptr<Node>& current, T new_key, 
        std::unique_ptr<Node> left_new = nullptr, std::unique_ptr<Node> right_new = nullptr) 
    {
        T keys[3] = {current->first_key, *current->second_key, new_key};
        if (keys[0] > keys[1]) {
            std::swap(keys[0], keys[1]);
        }
        if (keys[1] > keys[2]) {
            std::swap(keys[1], keys[2]);
        }
        if (keys[0] > keys[1]) {
            std::swap(keys[0], keys[1]);
        }   

        T min = keys[0], mid = keys[1], max = keys[2];
        auto up_node = std::make_unique<Node>(mid);
        auto right_node = std::make_unique<Node>(max);

        std::unique_ptr<Node> sons[4];

        if (new_key < current->first_key) {
            sons[0] = std::move(left_new);
            sons[1] = std::move(right_new);
            sons[2] = std::move(current->middle);
            sons[3] = std::move(current->right);
        } else if (new_key < *current->second_key) {
            sons[0] = std::move(current->left);
            sons[1] = std::move(left_new);
            sons[2] = std::move(right_new);
            sons[3] = std::move(current->right);
        }  else {
            sons[0] = std::move(current->left);
            sons[1] = std::move(current->middle);
            sons[2] = std::move(left_new);
            sons[3] = std::move(right_new);
        }

        current->first_key = min;
        current->second_key.reset();
        current->left = std::move(sons[0]);
        current->right = std::move(sons[1]);
        current->middle = nullptr;
        right_node->left = std::move(sons[2]);
        right_node->right = std::move(sons[3]);
        right_node->middle = nullptr;
        up_node->left = std::move(current);
        up_node->right = std::move(right_node);
        return up_node; 
    }

    bool ContainsRecursive(const Node* current, const T& value) const {
        if (!current) {
            return false;
        }

        if ((current->first_key == value) || (current->second_key && *current->second_key == value)) {
            return true;
        }
        
        if (value < current->first_key) {
            return ContainsRecursive(current->left.get(), value);
        } 
        if (current->second_key && value < *current->second_key) {
            return ContainsRecursive(current->middle.get(), value);
        }
        return ContainsRecursive(current->right.get(), value);
    }

    std::unique_ptr<Node> InsertRecursive(std::unique_ptr<Node>& current, T value) {
        if (!current->left) {
            if (!current->second_key) {
                if (value < current->first_key) {
                    current->second_key = std::move(current->first_key);
                    current->first_key = std::move(value);
                } else {
                    current->second_key = std::move(value);
                }
                return nullptr;
            }  
            else {
                return Split(current, std::move(value)); 
            }
        }
        
        std::unique_ptr<Node> promoted = nullptr;

        if (value < current->first_key) {
            promoted = InsertRecursive(current->left, value);
        } else if (current->second_key && value < *current->second_key) {
            promoted = InsertRecursive(current->middle, value);
        } else {
            promoted = InsertRecursive(current->right, value);
        }
        
        if (!promoted) {
            return nullptr;
        }

        if (!current->second_key) {
            if (promoted->first_key < current->first_key) {
                current->second_key = std::move(current->first_key);
                current->first_key = std::move(promoted->first_key);
                current->left = std::move(promoted->left);
                current->middle = std::move(promoted->right); 
            } else {
                current->second_key = std::move(promoted->first_key);
                current->middle = std::move(promoted->left);
                current->right = std::move(promoted->right);
            }
            return nullptr; 
        } else {
            return Split(current, promoted->first_key, std::move(promoted->left), std::move(promoted->right));
        }
    }

    void ToStringRecursive(const Node* current, std::stringstream& s) {
        if (!current) {
            s << "_";
            return;
        }
        s << "[";
        s << current->first_key;
        if (current->second_key) {
            s << ", " << *current->second_key;
        }
        s << "]";
        s << "(";
        ToStringRecursive(current->left.get(), s);
        s << ")";
        if (current->second_key) {
            s << "(";
            ToStringRecursive(current->middle.get(), s);
            s << ")";
        }
        s << "(";
        ToStringRecursive(current->right.get(), s);
        s << ")";
    }
public:
    bool Contains(const T& value) {
        return ContainsRecursive(root_.get(), value);
    }
    void Insert(T value) {
        if (Contains(value)) {
            return;
        }
        size_++;

        if (!root_) {
            root_ = std::make_unique<Node>(std::move(value));
            return;
        }

        auto promoted_node = InsertRecursive(root_, std::move(value));
        if (promoted_node) {
            auto new_root = std::make_unique<Node>(std::move(promoted_node->first_key));
            new_root->left = std::move(promoted_node->left);
            new_root->right = std::move(promoted_node->right);
            root_ = std::move(new_root);
        }
    }

    std::size_t size() { 
        return size_; 
    }

    bool empty() { 
        return !root_; 
    }

    std::string ToString() {
        if (!root_) {
            return "{}";
        }
        std::stringstream s;
        ToStringRecursive(root_.get(), s);
        return s.str();
    }
};