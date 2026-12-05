#include <gtest/gtest.h>
#include "base/adt/ternary_tree.h"
#include "base/traversal/collect_visitor.h"

TEST(ternary_tree_remove, only_element) {
    TernaryTree<int> tree;
    tree.Insert(42);
    ASSERT_TRUE(tree.Remove(42));
    ASSERT_TRUE(tree.empty());
}

TEST(ternary_tree_remove, second_key_of_leaf) {
    TernaryTree<int> tree;
    tree.Insert(10);
    tree.Insert(20);
    ASSERT_TRUE(tree.Remove(20));
    ASSERT_EQ(tree.size(), 1u);
    ASSERT_TRUE(tree.Contains(10));
}

TEST(ternary_tree_remove, first_key_of_two) {
    TernaryTree<int> tree;
    tree.Insert(10);
    tree.Insert(20);
    ASSERT_TRUE(tree.Remove(10));
    ASSERT_TRUE(tree.Contains(20));
    ASSERT_FALSE(tree.Contains(10));
}

TEST(ternary_tree_remove, internal_key) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20, 15, 30, 1, 7}) tree.Insert(x);
    ASSERT_TRUE(tree.Remove(20));
    ASSERT_EQ(tree.size(), 6u);
    for (int x : {10, 5, 15, 30, 1, 7}) ASSERT_TRUE(tree.Contains(x));
    ASSERT_FALSE(tree.Contains(20));
}

TEST(ternary_tree_remove, ascending_200) {
    TernaryTree<int> tree;
    for (int i = 1; i <= 200; ++i) tree.Insert(i);
    for (int i = 1; i <= 200; ++i) ASSERT_TRUE(tree.Remove(i));
    ASSERT_TRUE(tree.empty());
}

TEST(ternary_tree_remove, descending_200) {
    TernaryTree<int> tree;
    for (int i = 200; i >= 1; --i) tree.Insert(i);
    for (int i = 200; i >= 1; --i) ASSERT_TRUE(tree.Remove(i));
    ASSERT_TRUE(tree.empty());
}