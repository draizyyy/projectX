#include <gtest/gtest.h>
#include <stdexcept>
#include "base/adt/ternary_tree.h"
#include "base/traversal/collect_visitor.h"

TEST(ternary_tree_serialization, empty_to_string) {
    TernaryTree<int> tree;
    ASSERT_EQ(tree.ToString(), "{}");
}

TEST(ternary_tree_serialization, round_trip) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20, 15, 30, 1, 7}) tree.Insert(x);
    const std::string s = tree.ToString();
    TernaryTree<int> restored;
    restored.FromString(s);
    ASSERT_EQ(restored.size(), tree.size());
    ASSERT_TRUE(restored == tree);
    ASSERT_EQ(restored.ToString(), s);
}

TEST(ternary_tree_serialization, manual_valid_string) {
    TernaryTree<int> tree;
    tree.FromString("[10, 20]([5](_)(_))([15](_)(_))([30](_)(_))");
    ASSERT_EQ(tree.size(), 5u);
    ASSERT_EQ(InOrderValues(tree), std::vector<int>({5, 10, 15, 20, 30}));
}

TEST(ternary_tree_serialization, empty_variants) {
    TernaryTree<int> tree;
    tree.Insert(1);
    tree.FromString("{}");
    ASSERT_TRUE(tree.empty());
    tree.FromString("   ");
    ASSERT_TRUE(tree.empty());
}

TEST(ternary_tree_serialization, truncated) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[5]("), std::invalid_argument);
    ASSERT_THROW(tree.FromString("[5](_)"), std::invalid_argument);
}

TEST(ternary_tree_serialization, keys_not_ascending) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[10, 5](_)(_)(_)"), std::invalid_argument);
}

TEST(ternary_tree_serialization, bst_order_violation) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[5]([9](_)(_))([10](_)(_))"), std::invalid_argument);
}

TEST(ternary_tree_serialization, incomplete_internal_node) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[5]([3](_)(_))(_)"), std::invalid_argument);
}

TEST(ternary_tree_serialization, leaves_on_different_levels) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[5]([3](_)(_))([7]([6](_)(_))([8](_)(_)))"),
                 std::invalid_argument);
}

TEST(ternary_tree_serialization, trailing_garbage) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[5](_)(_)trash"), std::invalid_argument);
}

TEST(ternary_tree_serialization, non_numeric_key) {
    TernaryTree<int> tree;
    ASSERT_THROW(tree.FromString("[abc](_)(_)"), std::invalid_argument);
}

TEST(ternary_tree_serialization, tree_unchanged_after_throw) {
    TernaryTree<int> tree;
    tree.Insert(1);
    ASSERT_THROW(tree.FromString("[5]("), std::invalid_argument);
    ASSERT_EQ(tree.size(), 1u);
    ASSERT_TRUE(tree.Contains(1));
}

TEST(ternary_tree_serialization, generic_round_trip) {
    TernaryTree<double> d;
    for (double x : {1.5, -2.25, 3.75}) d.Insert(x);
    TernaryTree<double> dr;
    dr.FromString(d.ToString());
    ASSERT_TRUE(dr == d);

    TernaryTree<std::string> s;
    for (const auto& x : {"banana", "apple", "cherry"}) s.Insert(x);
    TernaryTree<std::string> sr;
    sr.FromString(s.ToString());
    ASSERT_TRUE(sr == s);
}