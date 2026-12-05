#pragma once
#include "base/traversal/i_traversal_strategy.h"
#include "base/adt/ternary_tree.h"

template <typename T>
class PreOrderTraversal : public ITraversalStrategy<T> {
public:
    void Traverse(const TernaryTree<T>& tree, IVisitor<T>& visitor) const override {
        visitor.OnStart();
        tree.TraversePreOrder(visitor);
        visitor.OnFinish();
    }
    const char* GetName() const override { return "КЛП (префиксный)"; }
};

template <typename T>
class InOrderTraversal : public ITraversalStrategy<T> {
public:
    void Traverse(const TernaryTree<T>& tree, IVisitor<T>& visitor) const override {
        visitor.OnStart();
        tree.TraverseInOrder(visitor);
        visitor.OnFinish();
    }
    const char* GetName() const override { return "ЛКП (инфиксный, сортированный)"; }
};

template <typename T>
class PostOrderTraversal : public ITraversalStrategy<T> {
public:
    void Traverse(const TernaryTree<T>& tree, IVisitor<T>& visitor) const override {
        visitor.OnStart();
        tree.TraversePostOrder(visitor);
        visitor.OnFinish();
    }
    const char* GetName() const override { return "ПКЛ (постфиксный)"; }
};