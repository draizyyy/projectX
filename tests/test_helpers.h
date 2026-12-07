#pragma once

#include <vector>
#include <sstream>
#include <string>

#include "ternary_tree.h"
#include "tree_serializer.h"

template <typename T>
std::vector<T> TraversalValues(
    const TernaryTree<T>& tree,
    TraversalOrder order
) {
    std::vector<T> values;

    tree.ForEach([&](const T& value) {
        values.push_back(value);
    }, order);

    return values;
}

template <typename T>
std::vector<T> InOrderValues(const TernaryTree<T>& tree) {
    return TraversalValues(tree, TraversalOrder::InOrder);
}

template <typename T>
std::string SerializeText(const TernaryTree<T>& tree) {
    std::ostringstream output;

    TreeSerializer<T>::Serialize(tree, output);

    return output.str();
}

template <typename T = int>
TernaryTree<T> DeserializeText(const std::string& text) {
    std::istringstream input(text);

    return TreeSerializer<T>::Deserialize(input);
}