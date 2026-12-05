#include "gui/tree_visualizer.h"
#include <iostream>
#include <memory>
#include <string>

namespace gui {
    struct RenderNode {
        std::string val;
        std::unique_ptr<RenderNode> children[3]; 
        int child_count = 0;
    };

    std::unique_ptr<RenderNode> ParseString(const std::string& s, std::size_t& i) {
        if (i >= s.size() || s[i] == '_') {
            i++;
            return nullptr;
        }
        
        auto node = std::make_unique<RenderNode>();
        if (s[i] == '[') {
            std::size_t end = s.find(']', i);
            if (end == std::string::npos) {
                return nullptr; 
            }
            
            node->val = s.substr(i + 1, end - i - 1);
            i = end + 1;
            int child_index = 0;
            while (i < s.size() && s[i] == '(' && child_index < 3) {
                i++;
                auto child = ParseString(s, i);   
                if (child != nullptr) {
                    node->children[child_index] = std::move(child);
                    child_index++;
                }
                if (i < s.size() && s[i] == ')') {
                    i++;
                }
            }
            node->child_count = child_index;
        }
        return node;
    }

    void PrintTree(const RenderNode* node, std::string prefix, bool is_last, 
        bool is_root = false) 
    {
        if (node == nullptr) {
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
            PrintTree(node->children[i].get(), prefix, i == node->child_count - 1, false);
        }
    }

    void DrawTree(const std::string& tree_string) {
        if (tree_string == "{}" || tree_string.empty()) {
            std::cout << "Дерево пусто.\n";
            return;
        }
        std::size_t i = 0;
        auto root = ParseString(tree_string, i);
        std::cout << "------------------------\n";
        PrintTree(root.get(), "", true, true);
        std::cout << "------------------------\n";
    }

}