#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include "test_helpers.h"

TEST(ternary_tree_traversal, inorder_sorted) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    ASSERT_EQ(InOrderValues(tree),
              std::vector<int>({-3, 0, 5, 7, 12}));
}

TEST(ternary_tree_traversal, preorder_exact) {
    TernaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);
    tree.Insert(30);

    ASSERT_EQ(
        TraversalValues(tree, TraversalOrder::PreOrder),
        std::vector<int>({20, 10, 30})
    );
}

TEST(ternary_tree_traversal, postorder_exact) {
    TernaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);
    tree.Insert(30);

    ASSERT_EQ(
        TraversalValues(tree, TraversalOrder::PostOrder),
        std::vector<int>({10, 30, 20})
    );
}

TEST(ternary_tree_traversal, default_order_is_inorder) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    std::vector<int> values;

    tree.ForEach([&](const int& x) {
        values.push_back(x);
    });

    ASSERT_EQ(values, InOrderValues(tree));
}

TEST(ternary_tree_traversal, all_orders_same_elements) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    auto pre = TraversalValues(tree, TraversalOrder::PreOrder);
    auto post = TraversalValues(tree, TraversalOrder::PostOrder);

    std::sort(pre.begin(), pre.end());
    std::sort(post.begin(), post.end());

    ASSERT_EQ(pre, InOrderValues(tree));
    ASSERT_EQ(post, InOrderValues(tree));
}

TEST(ternary_tree_traversal, generic_double) {
    TernaryTree<double> tree;

    for (double x : {1.5, -2.25, 3.75, 0.0})
        tree.Insert(x);

    ASSERT_EQ(InOrderValues(tree),
              std::vector<double>({-2.25, 0.0, 1.5, 3.75}));
}

TEST(ternary_tree_traversal, generic_string) {
    TernaryTree<std::string> tree;

    for (const auto& x : {"banana", "apple", "cherry"})
        tree.Insert(x);

    ASSERT_EQ(InOrderValues(tree),
              std::vector<std::string>({"apple", "banana", "cherry"}));
}

TEST(ternary_tree_traversal, two_keys_in_root) {
    TernaryTree<int> tree;

    for (int x : {10, 20, 30, 40, 50})
        tree.Insert(x);

    ASSERT_EQ(
        TraversalValues(tree, TraversalOrder::InOrder),
        std::vector<int>({10, 20, 30, 40, 50})
    );

    ASSERT_EQ(
        TraversalValues(tree, TraversalOrder::PreOrder),
        std::vector<int>({20, 40, 10, 30, 50})
    );

    ASSERT_EQ(
        TraversalValues(tree, TraversalOrder::PostOrder),
        std::vector<int>({10, 30, 50, 20, 40})
    );
}

TEST(ternary_tree_traversal, empty_tree) {
    TernaryTree<int> tree;

    int calls = 0;

    tree.ForEach([&](const int&) {
        ++calls;
    });

    ASSERT_EQ(calls, 0);
}