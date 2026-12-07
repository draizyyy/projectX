#include <gtest/gtest.h>
#include <stdexcept>
#include <climits>
#include "test_helpers.h"
#include "gui/ui_logic/tree_operations.h"

TEST(ternary_tree_functional, sum) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    ASSERT_EQ(operations::Sum(tree), 21LL);
}

TEST(ternary_tree_functional, max) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    auto result = operations::Max(tree);

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(*result, 12);
}

TEST(ternary_tree_functional, max_empty) {
    TernaryTree<int> tree;

    ASSERT_FALSE(operations::Max(tree).has_value());
}

TEST(ternary_tree_functional, where_even) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    auto result = operations::Filter(tree, 1);

    ASSERT_EQ(InOrderValues(result),
              std::vector<int>({0, 12}));
}

TEST(ternary_tree_functional, map_square_type_change) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    TernaryTree<long long> result =
        operations::MapSquare(tree);

    ASSERT_EQ(InOrderValues(result),
              std::vector<long long>({0, 9, 25, 49, 144}));
}

TEST(ternary_tree_functional, map_collisions_dedup) {
    TernaryTree<int> tree;

    tree.Insert(-2000);
    tree.Insert(2000);

    auto result = operations::MapInt(tree, 5);

    ASSERT_EQ(result.size(), 1u);
    ASSERT_TRUE(result.Contains(2));
}

TEST(ternary_tree_functional, reduce_product) {
    TernaryTree<int> tree;

    for (int x : {1, 2, 3, 4})
        tree.Insert(x);

    ASSERT_EQ(operations::Product(tree), 24LL);
}

TEST(ternary_tree_functional, reduce_to_string) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    ASSERT_EQ(operations::Join(tree), "-3 0 5 7 12");
}

TEST(ternary_tree_functional, reduce_count) {
    TernaryTree<int> tree;

    for (int x : {5, -3, 12, 7, 0})
        tree.Insert(x);

    ASSERT_EQ(operations::Count(tree), 5u);
}

TEST(ternary_tree_functional, reduce_product_zero) {
    TernaryTree<int> tree;

    for (int x : {1, 2, 3, 0})
        tree.Insert(x);

    ASSERT_EQ(operations::Product(tree), 0LL);
}

TEST(ternary_tree_functional, map_overflow) {
    TernaryTree<int> tree;

    tree.Insert(INT_MAX);

    ASSERT_THROW(
        operations::MapInt(tree, 1),
        std::overflow_error
    );
}