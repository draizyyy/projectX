#include "test_helpers.h"
#include <gtest/gtest.h>
#include "tree_lib/ternary_tree.h"

TEST(ternary_tree_basic, insert_and_contains) {
    TernaryTree<int> tree;
    tree.Insert(42);
    ASSERT_EQ(tree.size(), 1u);
    ASSERT_TRUE(tree.Contains(42));
    ASSERT_FALSE(tree.Contains(43));
}

TEST(ternary_tree_basic, duplicate_ignored) {
    TernaryTree<int> tree;
    tree.Insert(7);
    tree.Insert(7);
    ASSERT_EQ(tree.size(), 1u);
}

TEST(ternary_tree_basic, size_matches_inserts) {
    TernaryTree<int> tree;
    for (int i = 1; i <= 100; ++i) {
        tree.Insert(i);
        ASSERT_EQ(tree.size(), static_cast<std::size_t>(i));
    }
    for (int i = 1; i <= 100; ++i) ASSERT_TRUE(tree.Contains(i));
}

TEST(ternary_tree_basic, remove_missing_returns_false) {
    TernaryTree<int> tree;
    tree.Insert(1);
    ASSERT_FALSE(tree.Remove(999));
    ASSERT_EQ(tree.size(), 1u);
}

TEST(ternary_tree_basic, duplicate_internal_key) {
    TernaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);
    tree.Insert(30);

    tree.Insert(20);

    ASSERT_EQ(tree.size(), 3u);
    ASSERT_TRUE(tree.Contains(20));
}