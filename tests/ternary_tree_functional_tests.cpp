#include <gtest/gtest.h>
#include "base/adt/ternary_tree.h"
#include "base/traversal/traversal_strategies.h"
#include "base/traversal/visitors.h"
#include "base/traversal/collect_visitor.h"

TEST(ternary_tree_functional, sum_visitor) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    SumVisitor<int> visitor;
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_EQ(visitor.GetResult(), 21);
}

TEST(ternary_tree_functional, max_visitor) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    MaxVisitor<int> visitor;
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_TRUE(visitor.GetResult().has_value());
    ASSERT_EQ(*visitor.GetResult(), 12);
}

TEST(ternary_tree_functional, max_empty) {
    TernaryTree<int> tree;
    MaxVisitor<int> visitor;
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_FALSE(visitor.GetResult().has_value());
}

TEST(ternary_tree_functional, where_even) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    WhereVisitor<int> visitor([](const int& x) { return x % 2 == 0; });
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_EQ(InOrderValues(visitor.GetResult()), std::vector<int>({0, 12}));
}

TEST(ternary_tree_functional, map_square_type_change) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    MapVisitor<int, long long> visitor([](const int& x) { return static_cast<long long>(x) * x; });
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_EQ(InOrderValues(visitor.GetResult()), std::vector<long long>({0, 9, 25, 49, 144}));
}

TEST(ternary_tree_functional, map_collisions_dedup) {
    TernaryTree<int> tree;
    tree.Insert(-2);
    tree.Insert(2);
    MapVisitor<int, int> visitor([](const int& x) { return x < 0 ? -x : x; });
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_EQ(visitor.GetResult().size(), 1u);
}

TEST(ternary_tree_functional, reduce_product) {
    TernaryTree<int> tree;
    for (int x : {1, 2, 3, 4}) tree.Insert(x);
    ReduceVisitor<int, long long> visitor(
        [](const long long& acc, const int& x) { return acc * x; }, 1LL);
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_EQ(visitor.GetResult(), 24LL);
}

TEST(ternary_tree_functional, reduce_to_string) {
    TernaryTree<int> tree;
    for (int x : {5, -3, 12, 7, 0}) tree.Insert(x);
    ReduceVisitor<int, std::string> visitor(
        [](const std::string& acc, const int& x) {
            return acc.empty() ? std::to_string(x) : acc + "," + std::to_string(x);
        }, std::string{});
    InOrderTraversal<int> order;
    tree.Traverse(order, visitor);
    ASSERT_EQ(visitor.GetResult(), "-3,0,5,7,12");
}