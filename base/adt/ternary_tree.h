#pragma once
#include "base/traversal/i_traversal_strategy.h"

#include <stdexcept>
#include <cctype>
#include <memory>
#include <utility>
#include <optional>
#include <iostream>
#include <sstream>
#include <string>

template <typename T>
class TernaryTree {
private:
    struct Node {
        T first_key;             
        std::optional<T> second_key;  

        std::shared_ptr<Node> left;
        std::shared_ptr<Node> middle;
        std::shared_ptr<Node> right;

        Node(T k1) : first_key(std::move(k1)) {}

        Node(T k1, T k2) : first_key(std::move(k1)),second_key(std::move(k2)) {}
    };

    std::shared_ptr<Node> root_;
    std::size_t size_ = 0;

    std::shared_ptr<Node> Split(std::shared_ptr<Node>& current, T new_key, 
        std::shared_ptr<Node> left_new = nullptr, std::shared_ptr<Node> right_new = nullptr) 
    {
        T keys[3] = {current->first_key, *current->second_key, new_key};
        if (keys[1] > keys[2]) {
            std::swap(keys[1], keys[2]);
        }
        if (keys[0] > keys[1]) {
            std::swap(keys[0], keys[1]);
        }   

        T min = keys[0], mid = keys[1], max = keys[2];
        auto up_node = std::make_shared<Node>(mid);
        auto right_node = std::make_shared<Node>(max);

        std::shared_ptr<Node> sons[4];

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

    std::shared_ptr<Node> InsertRecursive(std::shared_ptr<Node>& current, T value) {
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
        
        std::shared_ptr<Node> promoted = nullptr;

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

    void ToStringRecursive(const Node* current, std::stringstream& s) const {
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

    const Node* FindNodeRecursive(const Node* current, const T& value) const {
        if (!current) return nullptr;
        if (current->first_key == value || (current->second_key && *current->second_key == value))
            return current;
        if (value < current->first_key) return FindNodeRecursive(current->left.get(), value);
        if (current->second_key && value < *current->second_key)
            return FindNodeRecursive(current->middle.get(), value);
        return FindNodeRecursive(current->right.get(), value);
    }

    std::shared_ptr<Node> CloneRecursive(const Node* current) const {
        if (!current) return nullptr;
        auto copy = current->second_key ? std::make_shared<Node>(current->first_key, *current->second_key)
            : std::make_shared<Node>(current->first_key);
        copy->left = CloneRecursive(current->left.get());
        copy->middle = CloneRecursive(current->middle.get());
        copy->right = CloneRecursive(current->right.get());
        return copy;
    }

    bool NodeEqualsRecursive(const Node* a, const Node* b) const {
        if (!a || !b) return a == b;
        if (!(a->first_key == b->first_key)) return false;
        if (static_cast<bool>(a->second_key) != static_cast<bool>(b->second_key)) return false;
        if (a->second_key && !(*a->second_key == *b->second_key)) return false;
        return NodeEqualsRecursive(a->left.get(), b->left.get())
            && NodeEqualsRecursive(a->middle.get(), b->middle.get())
            && NodeEqualsRecursive(a->right.get(), b->right.get());
    }
    
    const Node* FindMin(const Node* node) const {
        if (!node) {
            return nullptr;
        }
        while (node->left) {
            node = node->left.get();
        }
        return node;
    }

    bool Rebalance(std::shared_ptr<Node>& parent, int child_index) {
        if (!parent) {
            return false;
        }
        std::shared_ptr<Node> under;

        if (child_index == 0) {
            under = std::move(parent->left);
        } else if (child_index == 1) {
            under = std::move(parent->middle);
        } else {
            under = std::move(parent->right);
        }

        if (child_index == 0) {
            std::shared_ptr<Node>& donor =
                parent->second_key ? parent->middle : parent->right;

            if (!donor) {
                parent->left = std::move(under);
                return false;
            }

            if (donor->second_key) {
                T parent_key = std::move(parent->first_key);
                parent->first_key = std::move(donor->first_key);
                donor->first_key = std::move(*donor->second_key);
                donor->second_key.reset();
                if (!donor->left) {
                    parent->left = std::make_shared<Node>(std::move(parent_key));
                } else {
                    auto new_child = std::make_shared<Node>(std::move(parent_key));
                    new_child->left = std::move(under);
                    new_child->right = std::move(donor->left);
                    donor->left = std::move(donor->middle);
                    donor->middle = nullptr;
                    parent->left = std::move(new_child);
                }
                return false;
            }

            T parent_key = std::move(parent->first_key);
            if (!donor->left) {
                auto new_leaf = std::make_shared<Node>(std::move(parent_key),
                std::move(donor->first_key));

                if (parent->second_key) {
                    parent->first_key = std::move(*parent->second_key);
                    parent->second_key.reset();
                    parent->left = std::move(new_leaf);
                    parent->middle = nullptr;
                    return false;
                } else {
                    parent = std::move(new_leaf);
                    return true;
                }
            } else {
                auto new_leaf = std::make_shared<Node>(std::move(parent_key),
                std::move(donor->first_key));
                new_leaf->left = std::move(under);
                new_leaf->middle = std::move(donor->left);
                new_leaf->right = std::move(donor->right);
                if (parent->second_key) {
                    parent->first_key = std::move(*parent->second_key);
                    parent->second_key.reset();
                    parent->left = std::move(new_leaf);
                    parent->middle = nullptr;
                    return false;
                } else {
                    parent = std::move(new_leaf);
                    return true;
                }
            }
        }

        if (child_index == 2) {
            std::shared_ptr<Node>& donor =
            parent->second_key ? parent->middle : parent->left;
            if (!donor) {
                parent->right = std::move(under);
                return false;
            }
            if (donor->second_key) {
                T parent_key;
                if (parent->second_key) {
                    parent_key = std::move(*parent->second_key);
                    parent->second_key = std::move(*donor->second_key);
                } else {
                    parent_key = std::move(parent->first_key);
                    parent->first_key = std::move(*donor->second_key);
                }
                donor->second_key.reset();
                if (!donor->left) {
                    parent->right = std::make_shared<Node>(std::move(parent_key));
                } else {
                    auto new_child = std::make_shared<Node>(std::move(parent_key));
                    new_child->left = std::move(donor->right);
                    new_child->right = std::move(under);
                    donor->right = std::move(donor->middle);
                    donor->middle = nullptr;
                    parent->right = std::move(new_child);
                }
                return false;
            }
            T parent_key;

            if (parent->second_key) {
                parent_key = std::move(*parent->second_key);
            } else {
                parent_key = std::move(parent->first_key);
            }
            if (!donor->left) {
                auto new_leaf = std::make_shared<Node>(std::move(donor->first_key),
                std::move(parent_key));
                if (parent->second_key) {
                    parent->second_key.reset();
                    parent->right = std::move(new_leaf);
                    parent->middle = nullptr;
                    return false;
                } else {
                    parent = std::move(new_leaf);
                    return true;
                }
            } else {
                auto new_leaf = std::make_shared<Node>(
                    std::move(donor->first_key),
                    std::move(parent_key)
                );
                new_leaf->left = std::move(donor->left);
                new_leaf->middle = std::move(donor->right);
                new_leaf->right = std::move(under);

                if (parent->second_key) {
                    parent->second_key.reset();
                    parent->right = std::move(new_leaf);
                    parent->middle = nullptr;
                    return false;
                } else {
                    parent = std::move(new_leaf);
                    return true;
                }
            }
        }

        if (child_index == 1) {
            if (!parent->second_key) {
                parent->middle = std::move(under);
                return false;
            }
            std::shared_ptr<Node>& left = parent->left;
            std::shared_ptr<Node>& right = parent->right;
            if (!left || !right) {
                parent->middle = std::move(under);
                return false;
            }

            if (left->second_key) {
                T parent_key = std::move(parent->first_key);
                parent->first_key = std::move(*left->second_key);
                left->second_key.reset();
                if (!left->left) {
                    parent->middle = std::make_shared<Node>(std::move(parent_key));
                } else {
                    auto new_middle = std::make_shared<Node>(std::move(parent_key));
                    new_middle->left = std::move(left->right);
                    new_middle->right = std::move(under);
                    left->right = std::move(left->middle);
                    left->middle = nullptr;
                    parent->middle = std::move(new_middle);
                }
                return false;
            }

            if (right->second_key) {
                T parent_key = std::move(*parent->second_key);
                parent->second_key = std::move(right->first_key);
                right->first_key = std::move(*right->second_key);
                right->second_key.reset();

                if (!right->left) {
                    parent->middle = std::make_shared<Node>(std::move(parent_key));
                } else {
                    auto new_middle = std::make_shared<Node>(std::move(parent_key));
                    new_middle->left = std::move(under);
                    new_middle->right = std::move(right->left);
                    right->left = std::move(right->middle);
                    right->middle = nullptr;
                    parent->middle = std::move(new_middle);
                }
                return false;
            }

            T parent_key = std::move(parent->first_key);

            if (!left->left) {
                auto new_leaf = std::make_shared<Node>(std::move(left->first_key), 
                std::move(parent_key));

                parent->first_key = std::move(*parent->second_key);
                parent->second_key.reset();
                parent->left = std::move(new_leaf);
                parent->middle = nullptr;
                return false;
            } else {
                auto new_leaf = std::make_shared<Node>(
                    std::move(left->first_key),
                    std::move(parent_key)
                );
                new_leaf->left = std::move(left->left);
                new_leaf->middle = std::move(left->right);
                new_leaf->right = std::move(under);
                parent->first_key = std::move(*parent->second_key);
                parent->second_key.reset();
                parent->left = std::move(new_leaf);
                parent->middle = nullptr;
                return false;
            }
        }
        return false;
    }

    bool RemoveRecursive(std::shared_ptr<Node>& current, T value) {
        if (!current) {
            return false;
        }

        int child_index = -1;
        bool found = false;
        bool is_second = false;

        if (value == current->first_key) {
            found = true;
        } else if (current->second_key && value == *current->second_key) {
            found = true;
            is_second = true;
        } else if (value < current->first_key) {
            child_index = 0;
        } else if (current->second_key && value < *current->second_key) {
            child_index = 1;
        } else {
            child_index = 2;
        }

        if (!current->left) {
            if (!found) {
                return false;
            }
            if (is_second) {
                current->second_key.reset();
                return false;
            }
            if (current->second_key) {
                current->first_key = std::move(*current->second_key);
                current->second_key.reset();
                return false;
            }
            current.reset();
            return true;
        }

        if (found) {
            std::shared_ptr<Node>* subtree = nullptr;
            int target_index = -1;

            if (is_second) {
                subtree = &current->right;
                target_index = 2;
            } else if (current->second_key) {
                subtree = &current->middle;
                target_index = 1;
            } else {
                subtree = &current->right;
                target_index = 2;
            }
            const Node* next_node = FindMin(subtree->get());
            if (!next_node) {
                return false;
            }
            T next_key = next_node->first_key;
            if (is_second) {
                current->second_key = next_key;
            } else {
                current->first_key = next_key;
            }
            bool needs_rebalance = RemoveRecursive(*subtree, next_key);
            if (needs_rebalance) {
                return Rebalance(current, target_index);
            }
            return false;
        }

        std::shared_ptr<Node>* child = nullptr;
        if (child_index == 0) {
            child = &current->left;
        } else if (child_index == 1) {
            child = &current->middle;
        } else {
            child = &current->right;
        }
        bool needs_rebalance = RemoveRecursive(*child, value);
        if (needs_rebalance) {
            return Rebalance(current, child_index);
        }
        return false;
    }

    void PreOrderRecursive(const Node* node, IVisitor<T>& visitor) const {
        if (!node) return;

        visitor.Visit(node->first_key);
        if (node->second_key)
            visitor.Visit(*node->second_key);

        PreOrderRecursive(node->left.get(), visitor);
        PreOrderRecursive(node->middle.get(), visitor);
        PreOrderRecursive(node->right.get(), visitor);
    }

    void InOrderRecursive(const Node* node, IVisitor<T>& visitor) const {
        if (!node) return;
        InOrderRecursive(node->left.get(), visitor);
        visitor.Visit(node->first_key);
        if (node->second_key) {
            InOrderRecursive(node->middle.get(), visitor);
            visitor.Visit(*node->second_key);
        }
        InOrderRecursive(node->right.get(), visitor);
    }

    void PostOrderRecursive(const Node* node, IVisitor<T>& visitor) const {
        if (!node) return;
        PostOrderRecursive(node->left.get(), visitor);
        if (node->second_key) {
            PostOrderRecursive(node->middle.get(), visitor);
        }
        PostOrderRecursive(node->right.get(), visitor);
        visitor.Visit(node->first_key);
        if (node->second_key) {
            visitor.Visit(*node->second_key);
        }
    }

    void SkipSpaces(const std::string& s, std::size_t& pos) const {
        while (pos < s.size() && std::isspace(static_cast<unsigned char>(s[pos]))) ++pos;
    }

    T ReadKey(const std::string& s, std::size_t& pos) const {
        SkipSpaces(s, pos);
        std::size_t end = pos;
        while (end < s.size() && s[end] != ',' && s[end] != ']') ++end;
        const std::string token = s.substr(pos, end - pos);
        pos = end;
        std::istringstream iss(token);
        T value{};
        if (!(iss >> value)) throw std::invalid_argument("FromString: пустой или некорректный ключ");
        iss >> std::ws;
        if (!iss.eof()) throw std::invalid_argument("FromString: мусор в ключе '" + token + "'");
        return value;
    }

    std::shared_ptr<Node> ReadChild(const std::string& s, std::size_t& pos,
                                    int depth, int& leaf_depth) const {
        SkipSpaces(s, pos);
        if (pos >= s.size() || s[pos] != '(') throw std::invalid_argument("FromString: ожидался '('");
        ++pos;
        auto child = FromStringRecursive(s, pos, depth + 1, leaf_depth);
        SkipSpaces(s, pos);
        if (pos >= s.size() || s[pos] != ')') throw std::invalid_argument("FromString: ожидался ')'");
        ++pos;
        return child;
    }

    std::shared_ptr<Node> FromStringRecursive(const std::string& s, std::size_t& pos,
                                              int depth, int& leaf_depth) const {
        SkipSpaces(s, pos);
        if (pos >= s.size()) throw std::invalid_argument("FromString: неожиданный конец строки");
        if (s[pos] == '_') { ++pos; return nullptr; }
        if (s[pos] != '[') throw std::invalid_argument("FromString: ожидался '[' или '_'");
        ++pos;

        T first = ReadKey(s, pos);
        std::optional<T> second;
        SkipSpaces(s, pos);
        if (pos < s.size() && s[pos] == ',') { ++pos; second = ReadKey(s, pos); SkipSpaces(s, pos); }
        if (pos >= s.size() || s[pos] != ']') throw std::invalid_argument("FromString: ожидался ']'");
        ++pos;

        auto node = second ? std::make_shared<Node>(std::move(first), std::move(*second))
                           : std::make_shared<Node>(std::move(first));
        if (node->second_key && !(node->first_key < *node->second_key))
            throw std::invalid_argument("FromString: ключи узла не по возрастанию");

        node->left = ReadChild(s, pos, depth, leaf_depth);
        if (node->second_key) node->middle = ReadChild(s, pos, depth, leaf_depth);
        node->right = ReadChild(s, pos, depth, leaf_depth);

        const bool is_leaf = !node->left && !node->middle && !node->right;
        if (!is_leaf && (!node->left || !node->right || (node->second_key && !node->middle)))
            throw std::invalid_argument("FromString: неполный внутренний узел");
        if (is_leaf) {
            if (leaf_depth == -1) leaf_depth = depth;
            else if (leaf_depth != depth)
                throw std::invalid_argument("FromString: листья на разных уровнях");
        }
        return node;
    }

    bool CheckOrderRecursive(const Node* current, std::optional<T> lower,
                             std::optional<T> upper) const {
        if (!current) return true;
        const T& k1 = current->first_key;
        if (lower && !(*lower < k1)) return false;
        if (upper && !(k1 < *upper)) return false;
        if (!current->second_key) {
            return CheckOrderRecursive(current->left.get(), lower, k1)
                && CheckOrderRecursive(current->right.get(), k1, upper);
        }
        const T& k2 = *current->second_key;
        if (!(k1 < k2)) return false;
        if (lower && !(*lower < k2)) return false;
        if (upper && !(k2 < *upper)) return false;
        return CheckOrderRecursive(current->left.get(), lower, k1)
            && CheckOrderRecursive(current->middle.get(), k1, k2)
            && CheckOrderRecursive(current->right.get(), k2, upper);
    }

    std::size_t CountKeysRecursive(const Node* current) const {
        if (!current) return 0;
        return 1 + (current->second_key ? 1 : 0)
             + CountKeysRecursive(current->left.get())
             + CountKeysRecursive(current->middle.get())
             + CountKeysRecursive(current->right.get());
    }
public:
    TernaryTree() = default;
    TernaryTree(const TernaryTree& other)
        : root_(CloneRecursive(other.root_.get())), size_(other.size_) {}
    TernaryTree(TernaryTree&& other) noexcept
        : root_(std::move(other.root_)), size_(other.size_) {
        other.size_ = 0;
    }

    TernaryTree& operator=(const TernaryTree& other) {
        if (this != &other) {
            root_ = CloneRecursive(other.root_.get());
            size_ = other.size_;
        }
        return *this;
    }
    TernaryTree& operator=(TernaryTree&& other) noexcept {
        if (this != &other) {
            root_ = std::move(other.root_);
            size_ = other.size_;
            other.size_ = 0;
        }
        return *this;
    }

    bool operator==(const TernaryTree& other) const {
        return NodeEqualsRecursive(root_.get(), other.root_.get());
    }
    bool operator!=(const TernaryTree& other) const { return !(*this == other); }

    TernaryTree ExtractSubtree(const T& value) const {    
        TernaryTree result;
        result.root_ = CloneRecursive(FindNodeRecursive(root_.get(), value));
        result.size_ = CountKeysRecursive(result.root_.get());
        return result;
    }

    bool ContainsSubtree(const TernaryTree& other) const {
        if (!other.root_) return true;
        const Node* candidate = FindNodeRecursive(root_.get(), other.root_->first_key);
        return NodeEqualsRecursive(candidate, other.root_.get());
    }


    bool Contains(const T& value) const {
        return ContainsRecursive(root_.get(), value);
    }
    void Insert(T value) {
        if (Contains(value)) {
            return;
        }
        size_++;

        if (!root_) {
            root_ = std::make_shared<Node>(std::move(value));
            return;
        }
        auto promoted_node = InsertRecursive(root_, std::move(value));
        if (promoted_node) {
            root_ = std::move(promoted_node);
        }
    }

    bool Remove(T value) {
        if (!Contains(value)) {
            return false;
        }

        --size_;
        RemoveRecursive(root_, std::move(value));

        return true;
    }

    std::size_t size() const { 
        return size_; 
    }

    bool empty() const { 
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

    void FromString(const std::string& s) {
        const std::size_t begin = s.find_first_not_of(" \t\r\n");
        if (begin == std::string::npos) { root_ = nullptr; size_ = 0; return; }
        const std::size_t end = s.find_last_not_of(" \t\r\n");
        const std::string t = s.substr(begin, end - begin + 1);
        if (t == "{}") { root_ = nullptr; size_ = 0; return; }

        std::size_t pos = 0;
        int leaf_depth = -1;
        auto new_root = FromStringRecursive(t, pos, 0, leaf_depth);
        SkipSpaces(t, pos);
        if (pos != t.size()) throw std::invalid_argument("FromString: лишние символы в конце");
        if (new_root && !CheckOrderRecursive(new_root.get(), std::nullopt, std::nullopt))
            throw std::invalid_argument("FromString: нарушен порядок ключей");

        size_ = CountKeysRecursive(new_root.get());
        root_ = std::move(new_root);
    }

    void Traverse(ITraversalStrategy<T>& strategy, IVisitor<T>& visitor) const {
        strategy.Traverse(*this, visitor);
    }
    
    void TraverseInOrder(IVisitor<T>& visitor) const { InOrderRecursive(root_.get(), visitor); }
    void TraversePreOrder(IVisitor<T>& visitor) const { PreOrderRecursive(root_.get(), visitor); }
    void TraversePostOrder(IVisitor<T>& visitor) const { PostOrderRecursive(root_.get(), visitor); }
};