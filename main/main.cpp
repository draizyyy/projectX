#include <iostream>
#include "base/ternary_tree.h"
#include "gui/tree_visualizer.hpp"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8); 

    TernaryTree<int> tree;
    
    int values[] = {10, 20, 30, 40, 50, 25, 5, 15, 22, 27, 35};
    for (int val : values) {
        tree.Insert(val);
    }

    gui::DrawTree(tree.ToString());

    return 0;
}