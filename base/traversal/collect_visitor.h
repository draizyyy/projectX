#pragma once
#include <vector>
#include "base/adt/ternary_tree.h"
#include "base/traversal/i_visitor.h"

template <typename T>
class CollectVisitor : public IVisitor<T> {
public:
    std::vector<T> values;
    void Visit(const T& value) override { 
        values.push_back(value); 
    }
};

template <typename T>
std::vector<T> InOrderValues(const TernaryTree<T>& tree) {
    CollectVisitor<T> visitor;
    tree.TraverseInOrder(visitor);
    return visitor.values;
}