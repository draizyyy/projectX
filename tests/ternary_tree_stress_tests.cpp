#include <gtest/gtest.h>
#include <algorithm>
#include <numeric>
#include <random>
#include <set>
#include <vector>
#include "base/adt/ternary_tree.h"
#include "base/traversal/collect_visitor.h"

TEST(ternary_tree_stress, random_ops_vs_std_set) {
    std::mt19937 rng(20261124);
    std::uniform_int_distribution<int> key(0, 4000);
    std::uniform_int_distribution<int> op(0, 99);
    TernaryTree<int> tree;
    std::set<int> model;
    for (int i = 1; i <= 200000; ++i) {
        const int k = key(rng);
        if (op(rng) < 55) {
            model.insert(k);
            tree.Insert(k);
            ASSERT_TRUE(tree.Contains(k));
        } else {
            const bool was = model.erase(k) > 0;
            ASSERT_EQ(tree.Remove(k), was);
            ASSERT_FALSE(tree.Contains(k));
        }
        ASSERT_EQ(tree.size(), model.size());
        if (i % 1000 == 0) {
            ASSERT_EQ(InOrderValues(tree), std::vector<int>(model.begin(), model.end()));
        }
        if (i % 5000 == 0) {
            TernaryTree<int> copy;
            copy.FromString(tree.ToString());
            ASSERT_TRUE(copy == tree);
        }
    }
}

TEST(ternary_tree_stress, bulk_50000) {
    const int n = 50000;
    std::vector<int> keys(n);
    std::iota(keys.begin(), keys.end(), 1);
    std::mt19937 rng(777);
    std::shuffle(keys.begin(), keys.end(), rng);
    TernaryTree<int> tree;
    for (int x : keys) tree.Insert(x);
    ASSERT_EQ(tree.size(), static_cast<std::size_t>(n));
    for (int x = 1; x <= n; ++x) ASSERT_TRUE(tree.Contains(x));
    std::shuffle(keys.begin(), keys.end(), rng);
    int remaining = n;
    for (int x : keys) {
        ASSERT_TRUE(tree.Remove(x));
        --remaining;
        ASSERT_EQ(tree.size(), static_cast<std::size_t>(remaining));
    }
    ASSERT_TRUE(tree.empty());
}