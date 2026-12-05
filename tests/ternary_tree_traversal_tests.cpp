#include <gtest/gtest.h>
#include <algorithm>
#include "base/adt/ternary_tree.h"
#include "base/traversal/traversal_strategies.h"
#include "base/traversal/collect_visitor.h"

TEST(ternary_tree_traversal, inorder_sorted) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    ASSERT_EQ(InOrderValues(tree), std::vector<int>({-3, 0, 5, 7, 12}));
}

TEST(ternary_tree_traversal, preorder_exact) {
    TernaryTree<int> tree;
    tree.Insert(10); tree.Insert(20); tree.Insert(30);
    CollectVisitor<int> visitor;
    tree.TraversePreOrder(visitor);
    ASSERT_EQ(visitor.values, std::vector<int>({20, 10, 30}));
}

TEST(ternary_tree_traversal, postorder_exact) {
    TernaryTree<int> tree;
    tree.Insert(10); tree.Insert(20); tree.Insert(30);
    CollectVisitor<int> visitor;
    tree.TraversePostOrder(visitor);
    ASSERT_EQ(visitor.values, std::vector<int>({10, 30, 20}));
}

TEST(ternary_tree_traversal, strategy_matches_direct) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    CollectVisitor<int> via_strategy;
    InOrderTraversal<int> strategy;
    tree.Traverse(strategy, via_strategy);
    ASSERT_EQ(via_strategy.values, InOrderValues(tree));
}

TEST(ternary_tree_traversal, all_orders_same_elements) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    CollectVisitor<int> pre, post;
    tree.TraversePreOrder(pre);
    tree.TraversePostOrder(post);
    std::sort(pre.values.begin(), pre.values.end());
    std::sort(post.values.begin(), post.values.end());
    ASSERT_EQ(pre.values, InOrderValues(tree));
    ASSERT_EQ(post.values, InOrderValues(tree));
}

TEST(ternary_tree_traversal, generic_double) {
    TernaryTree<double> tree;
    for (double x : {1.5, -2.25, 3.75, 0.0}) tree.Insert(x);
    ASSERT_EQ(InOrderValues(tree), std::vector<double>({-2.25, 0.0, 1.5, 3.75}));
}

TEST(ternary_tree_traversal, generic_string) {
    TernaryTree<std::string> tree;
    for (const auto& x : {"banana", "apple", "cherry"}) tree.Insert(x);
    ASSERT_EQ(InOrderValues(tree), std::vector<std::string>({"apple", "banana", "cherry"}));
}