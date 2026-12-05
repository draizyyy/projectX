#include <gtest/gtest.h>
#include <utility>
#include "base/adt/ternary_tree.h"
#include "base/traversal/collect_visitor.h"

TEST(ternary_tree_memory, default_constructor) {
    TernaryTree<int> tree;
    ASSERT_TRUE(tree.empty());
    ASSERT_EQ(tree.size(), 0u);
}

TEST(ternary_tree_memory, copy_constructor) {
    TernaryTree<int> source;
    for (int x : {10, 5, 20, 15, 30}) source.Insert(x);
    TernaryTree<int> copy(source);
    ASSERT_EQ(copy.size(), source.size());
    ASSERT_TRUE(copy == source);
}

TEST(ternary_tree_memory, copy_is_independent) {
    TernaryTree<int> source;
    for (int x : {10, 5, 20}) source.Insert(x);
    TernaryTree<int> copy(source);
    copy.Insert(99);
    copy.Remove(5);
    ASSERT_TRUE(source.Contains(5));
    ASSERT_FALSE(source.Contains(99));
    ASSERT_FALSE(copy.Contains(5));
    ASSERT_TRUE(copy.Contains(99));
}

TEST(ternary_tree_memory, copy_assignment) {
    TernaryTree<int> first;
    for (int x : {1, 2, 3}) first.Insert(x);
    TernaryTree<int> second;
    second.Insert(42);
    second = first;
    ASSERT_TRUE(second == first);
    second.Insert(7);
    ASSERT_FALSE(first.Contains(7));
}

TEST(ternary_tree_memory, self_assignment) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20}) tree.Insert(x);
    TernaryTree<int>& alias = tree;
    tree = alias;
    ASSERT_EQ(tree.size(), 3u);
    ASSERT_TRUE(tree.Contains(20));
}

TEST(ternary_tree_memory, move_constructor) {
    TernaryTree<int> source;
    for (int x : {10, 5, 20, 15, 30}) source.Insert(x);
    TernaryTree<int> moved(std::move(source));
    ASSERT_TRUE(source.empty());
    ASSERT_EQ(source.size(), 0u);
    ASSERT_EQ(moved.size(), 5u);
    ASSERT_TRUE(moved.Contains(20));
}

TEST(ternary_tree_memory, move_assignment) {
    TernaryTree<int> first;
    for (int x : {1, 2, 3}) first.Insert(x);
    TernaryTree<int> second;
    second.Insert(42);
    second = std::move(first);
    ASSERT_TRUE(first.empty());
    ASSERT_EQ(first.size(), 0u);
    ASSERT_EQ(second.size(), 3u);
    ASSERT_TRUE(second.Contains(2));
}

TEST(ternary_tree_memory, clear_via_from_string) {
    TernaryTree<int> tree;
    for (int x : {1, 2, 3}) tree.Insert(x);
    tree.FromString("{}");
    ASSERT_TRUE(tree.empty());
    ASSERT_EQ(tree.size(), 0u);
}