#include <gtest/gtest.h>
#include <stdexcept>
#include "test_helpers.h"

TEST(ternary_tree_serialization, serialize_empty) {
    TernaryTree<int> tree;

    ASSERT_EQ(SerializeText(tree), "{}");
}

TEST(ternary_tree_serialization, round_trip) {
    TernaryTree<int> tree;

    for (int x : {10, 5, 20, 15, 30, 1, 7})
        tree.Insert(x);

    std::stringstream stream;

    TreeSerializer<int>::Serialize(tree, stream);

    auto restored = TreeSerializer<int>::Deserialize(stream);

    ASSERT_EQ(restored.size(), tree.size());
    ASSERT_TRUE(restored == tree);
    ASSERT_EQ(SerializeText(restored), SerializeText(tree));
}

TEST(ternary_tree_serialization, manual_valid_string) {
    auto tree = DeserializeText(
        "[10, 20]([5](_)(_))([15](_)(_))([30](_)(_))"
    );

    ASSERT_EQ(tree.size(), 5u);

    ASSERT_EQ(InOrderValues(tree),
              std::vector<int>({5, 10, 15, 20, 30}));
}

TEST(ternary_tree_serialization, empty_variants) {
    TernaryTree<int> tree;
    tree.Insert(1);

    tree = DeserializeText("{}");
    ASSERT_TRUE(tree.empty());

    tree = DeserializeText("   ");
    ASSERT_TRUE(tree.empty());

    tree = DeserializeText("_");
    ASSERT_TRUE(tree.empty());
}

TEST(ternary_tree_serialization, truncated) {
    ASSERT_THROW(
        DeserializeText("[5]("),
        std::invalid_argument
    );

    ASSERT_THROW(
        DeserializeText("[5](_)"),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, keys_not_ascending) {
    ASSERT_THROW(
        DeserializeText("[10, 5](_)(_)(_)"),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, bst_order_violation) {
    ASSERT_THROW(
        DeserializeText("[5]([9](_)(_))([10](_)(_))"),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, incomplete_internal_node) {
    ASSERT_THROW(
        DeserializeText("[5]([3](_)(_))(_)"),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, leaves_on_different_levels) {
    ASSERT_THROW(
        DeserializeText(
            "[5]([3](_)(_))([7]([6](_)(_))([8](_)(_)))"
        ),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, trailing_garbage) {
    ASSERT_THROW(
        DeserializeText("[5](_)(_)trash"),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, non_numeric_key) {
    ASSERT_THROW(
        DeserializeText("[abc](_)(_)"),
        std::invalid_argument
    );
}

TEST(ternary_tree_serialization, tree_unchanged_after_throw) {
    TernaryTree<int> tree;
    tree.Insert(1);

    ASSERT_THROW(
        tree = DeserializeText("[5]("),
        std::invalid_argument
    );

    ASSERT_EQ(tree.size(), 1u);
    ASSERT_TRUE(tree.Contains(1));
}

TEST(ternary_tree_serialization, generic_round_trip) {
    TernaryTree<double> d;

    for (double x : {1.5, -2.25, 3.75})
        d.Insert(x);

    auto dr = DeserializeText<double>(SerializeText(d));

    ASSERT_TRUE(dr == d);

    TernaryTree<std::string> s;

    for (const auto& x : {"banana", "apple", "cherry"})
        s.Insert(x);

    auto sr = DeserializeText<std::string>(SerializeText(s));

    ASSERT_TRUE(sr == s);
}