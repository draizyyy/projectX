#pragma once

#include "ternary_tree.h"

#include <optional>
#include <string>

namespace operations {

    bool Insert(TernaryTree<int>& tree, int value);

    void FillAuto(
        TernaryTree<int>& tree,
        int n, int lo, int hi, int seed
    );

    TernaryTree<int> MapInt(
        const TernaryTree<int>& tree, int kind
    );

    TernaryTree<long long> MapSquare(
        const TernaryTree<int>& tree
    );

    TernaryTree<int> Filter(
        const TernaryTree<int>& tree,
        int kind, int x = 0
    );

    long long Sum(
        const TernaryTree<int>& tree,
        TraversalOrder order = TraversalOrder::InOrder
    );

    std::optional<int> Max(
        const TernaryTree<int>& tree,
        TraversalOrder order = TraversalOrder::InOrder
    );

    long long Product(const TernaryTree<int>& tree);

    std::size_t Count(const TernaryTree<int>& tree);

    std::string Join(const TernaryTree<int>& tree);
}