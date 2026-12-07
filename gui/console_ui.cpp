#include "console_ui.h"
#include "tree_visualizer.h"
#include "operations/tree_operations.h"
#include "tree_serializer.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {
    std::string ReadLine(const std::string& prompt) {
        std::cout << prompt;

        std::string line;

        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Поток ввода закрыт");
        }

        return line;
    }

    int ReadInt(const std::string& prompt) {
        while (true) {
            std::istringstream input(ReadLine(prompt));
            int value;

            if (input >> value) {
                input >> std::ws;

                if (input.eof()) {
                    return value;
                }
            }

            std::cout << "Введите целое число.\n";
        }
    }

    template <typename T>
    void ShowTree(const TernaryTree<T>& tree) {
        if (tree.empty()) {
            std::cout << "Дерево пусто.\n";
            return;
        }

        std::stringstream stream;

        TreeSerializer<T>::Serialize(tree, stream);

        stream.seekg(0);

        gui::DrawTree(stream);
    }
    
    void PrintMenu(const TernaryTree<int>& tree) {
        std::cout << "\n======== 2-3 ДЕРЕВО ========\n";
        std::cout << "Количество ключей: "
                  << tree.size() << "\n";

        std::cout << "1. Ручное наполнение\n";
        std::cout << "2. Автоматическое наполнение\n";
        std::cout << "3. Показать дерево\n";
        std::cout << "4. Вставить элемент\n";
        std::cout << "5. Найти элемент\n";
        std::cout << "6. Удалить элемент\n";
        std::cout << "7. Обход дерева\n";
        std::cout << "8. Map\n";
        std::cout << "9. Where\n";
        std::cout << "10. Reduce\n";
        std::cout << "11. Сериализация\n";
        std::cout << "12. Очистить дерево\n";
        std::cout << "13. Десериализация\n";
        std::cout << "14. Извлечь поддерево\n";
        std::cout << "15. Найти поддерево\n";
        std::cout << "0. Выход\n";
    }

    void FillManualMenu(TernaryTree<int>& tree) {
        int n = ReadInt("Количество элементов: ");

        if (n <= 0) {
            throw std::invalid_argument(
                "Количество должно быть больше нуля"
            );
        }

        for (int i = 0; i < n; ++i) {
            tree.Insert(ReadInt("Элемент: "));
        }
    }

    void FillAutoMenu(TernaryTree<int>& tree) {
        int n = ReadInt("Количество элементов: ");
        int lo = ReadInt("Минимальное значение: ");
        int hi = ReadInt("Максимальное значение: ");
        int seed = ReadInt("Seed: ");

        operations::FillAuto(tree, n, lo, hi, seed);

        std::cout << "Размер дерева: "
                  << tree.size() << "\n";
    }

    TraversalOrder ReadOrder() {
        int choice = ReadInt(
            "Обход (1-Pre-order, 2-In-order, 3-Post-order): "
        );

        switch (choice) {
            case 1:
                return TraversalOrder::PreOrder;

            case 2:
                return TraversalOrder::InOrder;

            case 3:
                return TraversalOrder::PostOrder;

            default:
                throw std::invalid_argument(
                    "Неизвестный обход"
                );
        }
    }

    void TraverseMenu(const TernaryTree<int>& tree) {
        if (tree.empty()) {
            std::cout << "Дерево пусто.\n";
            return;
        }

        TraversalOrder order = ReadOrder();

        int action = ReadInt(
            "1-Печать, 2-Сумма, 3-Максимум: "
        );

        switch (action) {
            case 1:
                tree.ForEach([](const int& value) {
                    std::cout << value << " ";
                }, order);

                std::cout << "\n";
                break;

            case 2:
                std::cout << "Сумма: "
                          << operations::Sum(tree, order)
                          << "\n";
                break;

            case 3: {
                auto result = operations::Max(tree, order);

                if (result) {
                    std::cout << "Максимум: "
                              << *result << "\n";
                }

                break;
            }

            default:
                std::cout << "Неизвестное действие.\n";
        }
    }

    void MapMenu(const TernaryTree<int>& tree) {
        if (tree.empty()) {
            std::cout << "Дерево пусто.\n";
            return;
        }

        std::cout << "1. x * 2\n";
        std::cout << "2. x + 10\n";
        std::cout << "3. -x\n";
        std::cout << "4. x * x\n";
        std::cout << "5. |x| / 1000\n";

        int kind = ReadInt("Преобразование: ");

        if (kind == 4) {
            ShowTree(operations::MapSquare(tree));
        } else {
            ShowTree(operations::MapInt(tree, kind));
        }
    }

    void WhereMenu(const TernaryTree<int>& tree) {
        if (tree.empty()) {
            std::cout << "Дерево пусто.\n";
            return;
        }

        std::cout << "1. Чётные\n";
        std::cout << "2. Больше X\n";
        std::cout << "3. Меньше X\n";
        std::cout << "4. Кратные трём\n";

        int kind = ReadInt("Условие: ");
        int x = 0;

        if (kind == 2 || kind == 3) {
            x = ReadInt("X: ");
        }

        ShowTree(operations::Filter(tree, kind, x));
    }

    void ReduceMenu(const TernaryTree<int>& tree) {
        if (tree.empty()) {
            std::cout << "Дерево пусто.\n";
            return;
        }

        std::cout << "1. Сумма\n";
        std::cout << "2. Произведение\n";
        std::cout << "3. Количество\n";
        std::cout << "4. Строка\n";

        int kind = ReadInt("Операция: ");

        switch (kind) {
            case 1:
                std::cout << "Сумма: "
                          << operations::Sum(tree)
                          << "\n";
                break;

            case 2: {
                long long result = operations::Product(tree);

                std::cout << "Произведение: "
                          << result << "\n";
                break;
            }

            case 3:
                std::cout << "Количество: "
                          << operations::Count(tree)
                          << "\n";
                break;

            case 4:
                std::cout << "Строка: "
                          << operations::Join(tree)
                          << "\n";
                break;

            default:
                std::cout << "Неизвестная операция.\n";
        }
    }
}

namespace gui {

    int Run() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
#endif

        TernaryTree<int> tree;

        while (true) {
            try {
                PrintMenu(tree);

                int choice = ReadInt("> ");

                if (choice == 0) {
                    break;
                }

                switch (choice) {
                    case 1:
                        FillManualMenu(tree);
                        break;

                    case 2:
                        FillAutoMenu(tree);
                        break;

                    case 3:
                        ShowTree(tree);
                        break;

                    case 4: {
                        int x = ReadInt("Элемент: ");

                        if (operations::Insert(tree, x)) {
                            std::cout << "Элемент вставлен.\n";
                        } else {
                            std::cout << "Элемент уже существует.\n";
                        }

                        break;
                    }

                    case 5: {
                        int x = ReadInt("Элемент: ");

                        if (tree.Contains(x)) {
                            std::cout << "Элемент найден.\n";
                        } else {
                            std::cout << "Элемент не найден.\n";
                        }

                        break;
                    }

                    case 6: {
                        int x = ReadInt("Элемент: ");

                        if (tree.Remove(x)) {
                            std::cout << "Элемент удалён.\n";
                        } else {
                            std::cout << "Элемент не найден.\n";
                        }

                        break;
                    }

                    case 7:
                        TraverseMenu(tree);
                        break;

                    case 8:
                        MapMenu(tree);
                        break;

                    case 9:
                        WhereMenu(tree);
                        break;

                    case 10:
                        ReduceMenu(tree);
                        break;

                    case 11:
                        TreeSerializer<int>::Serialize(
                            tree, std::cout
                        );

                        std::cout << "\n";
                        break;

                    case 12:
                        tree = TernaryTree<int>();
                        std::cout << "Дерево очищено.\n";
                        break;

                    case 13: {
                        std::istringstream input(
                            ReadLine("Строка дерева: ")
                        );

                        tree = TreeSerializer<int>::Deserialize(
                            input
                        );

                        ShowTree(tree);
                        break;
                    }

                    case 14: {
                        int x = ReadInt("Ключ узла: ");

                        auto sub = tree.ExtractSubtree(x);

                        if (sub.empty()) {
                            std::cout << "Узел не найден.\n";
                        } else {
                            ShowTree(sub);
                        }

                        break;
                    }

                    case 15: {
                        std::istringstream input(
                            ReadLine("Строка поддерева: ")
                        );

                        auto sub =
                            TreeSerializer<int>::Deserialize(input);

                        if (tree.ContainsSubtree(sub)) {
                            std::cout << "Поддерево найдено.\n";
                        } else {
                            std::cout << "Поддерево не найдено.\n";
                        }

                        break;
                    }

                    default:
                        std::cout << "Неизвестный пункт меню.\n";
                }

            } catch (const std::exception& e) {
                if (!std::cin) {
                    break;
                }

                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }

        std::cout << "Завершение работы.\n";

        return 0;
    }
}