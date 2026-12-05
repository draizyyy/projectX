#pragma once
#include "base/traversal/i_visitor.h"

template <typename T>
class TernaryTree;

template <typename T>
class ITraversalStrategy {
public:
    virtual ~ITraversalStrategy() = default;
    virtual void Traverse(const TernaryTree<T>& tree, IVisitor<T>& visitor) const = 0;
    virtual const char* GetName() const = 0;
};