#include <gtest/gtest.h>
#include "base/adt/ternary_tree.h"
#include "base/traversal/collect_visitor.h" 

TEST(ternary_tree_subtree, extract_internal) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20, 15, 30, 1, 7}) tree.Insert(x);
    TernaryTree<int> sub = tree.ExtractSubtree(20);
    ASSERT_EQ(sub.size(), 3u);
    ASSERT_EQ(InOrderValues(sub), std::vector<int>({15, 20, 30}));
}

TEST(ternary_tree_subtree, extract_missing_is_empty) {
    TernaryTree<int> tree;
    tree.Insert(1);
    ASSERT_TRUE(tree.ExtractSubtree(999).empty());
}

TEST(ternary_tree_subtree, extract_is_valid_tree) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20, 15, 30, 1, 7}) tree.Insert(x);
    TernaryTree<int> sub = tree.ExtractSubtree(20);
    TernaryTree<int> reparsed;
    reparsed.FromString(sub.ToString());  
    ASSERT_TRUE(reparsed == sub);
}

TEST(ternary_tree_subtree, contains_extracted) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20, 15, 30, 1, 7}) tree.Insert(x);
    ASSERT_TRUE(tree.ContainsSubtree(tree.ExtractSubtree(20)));
    ASSERT_TRUE(tree.ContainsSubtree(tree.ExtractSubtree(5)));
}

TEST(ternary_tree_subtree, contains_modified_is_false) {
    TernaryTree<int> tree;
    for (int x : {10, 5, 20, 15, 30}) tree.Insert(x);
    TernaryTree<int> sub = tree.ExtractSubtree(20);
    sub.Insert(99);
    ASSERT_FALSE(tree.ContainsSubtree(sub));
}

TEST(ternary_tree_subtree, empty_subtree_always_contained) {
    TernaryTree<int> tree;
    tree.Insert(1);
    ASSERT_TRUE(tree.ContainsSubtree(TernaryTree<int>{}));
}

TEST(ternary_tree_subtree, equality_operators) {
    TernaryTree<int> a, b;
    for (int x : {10, 5, 20}) { a.Insert(x); b.Insert(x); }
    ASSERT_TRUE(a == b);
    ASSERT_FALSE(a != b);
    b.Insert(99);
    ASSERT_TRUE(a != b);
}