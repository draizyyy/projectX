
#include "tree_visualizer.h"

#include <iostream>
#include <memory>
#include <string>
#include <stdexcept>

namespace gui {

    struct RenderNode {
        std::string val;
        std::unique_ptr<RenderNode> children[3];
        int child_count = 0;
    };

 // поток
    std::unique_ptr<RenderNode> ParseStream(std::istream& input) {
        input >> std::ws;

        int ch = input.peek();

        if (ch == std::char_traits<char>::eof()) {
            throw std::invalid_argument("Неожиданный конец потока");
        }

        if (ch == '_') {
            input.get();
            return nullptr;
        }

        if (ch != '[') {
            throw std::invalid_argument("Ожидался символ '['");
        }

        input.get();

        auto node = std::make_unique<RenderNode>();

        if (!std::getline(input, node->val, ']')) {
            throw std::invalid_argument("Некорректный узел");
        }

        int child_index = 0;

        while (input.peek() == '(' && child_index < 3) {
            input.get();

            auto child = ParseStream(input);

            if (child != nullptr) {
                node->children[child_index++] = std::move(child);
            }

            if (input.get() != ')') {
                throw std::invalid_argument(
                    "Ожидалась закрывающая скобка"
                );
            }
        }

        node->child_count = child_index;

        return node;
    }

    void PrintTree(
        const RenderNode* node,
        std::string prefix,
        bool is_last,
        bool is_root = false
    ) {
        if (!node) {
            return;
        }

        std::cout << prefix;

        if (!is_root) {
            if (is_last) {
                std::cout << "└── ";
                prefix += "    ";
            } else {
                std::cout << "├── ";
                prefix += "│   ";
            }
        }

        std::cout << "[" << node->val << "]\n";

        for (int i = 0; i < node->child_count; ++i) {
            PrintTree(
                node->children[i].get(),
                prefix,
                i == node->child_count - 1
            );
        }
    }

    void DrawTree(std::istream& input) {
        input >> std::ws;

        if (input.peek() == std::char_traits<char>::eof()) {
            std::cout << "Дерево пусто.\n";
            return;
        }

        if (input.peek() == '{') {
            input.get();

            if (input.get() != '}') {
                throw std::invalid_argument(
                    "Некорректное представление пустого дерева"
                );
            }

            std::cout << "Дерево пусто.\n";
            return;
        }

        auto root = ParseStream(input);

        input >> std::ws;

        if (input.peek() != std::char_traits<char>::eof()) {
            throw std::invalid_argument(
                "Лишние символы в потоке"
            );
        }

        std::cout << "------------------------\n";
        PrintTree(root.get(), "", true, true);
        std::cout << "------------------------\n";
    }

}
