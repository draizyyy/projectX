#include <algorithm>
#include <chrono>
#include <climits>
#include <functional>
#include <iostream>
#include <numeric>
#include <optional>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "base/adt/ternary_tree.h"
#include "base/traversal/traversal_strategies.h"
#include "base/traversal/visitors.h"
#include "gui/tree_visualizer.h"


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


int CheckedInt(long long value) {
    if (value < INT_MIN || value > INT_MAX) {
        throw std::overflow_error("Переполнение int");
    }

    return value;
}


long long Add(long long a, int b) {
    return a + b;
}


long long CheckedMultiply(long long a, int b) {
    if (b == 0) {
        return 0;
    }

    if (b == -1) {
        if (a == LLONG_MIN) {
            throw std::overflow_error("Переполнение");
        }

        return -a;
    }

    if (b > 0) {
        if (a > LLONG_MAX / b || a < LLONG_MIN / b) {
            throw std::overflow_error("Переполнение");
        }
    } else {
        if (a > LLONG_MIN / b || a < LLONG_MAX / b) {
            throw std::overflow_error("Переполнение");
        }
    }

    return a * b;
}


template <typename T>
void ShowTree(TernaryTree<T>& tree) {
    if (tree.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }

    gui::DrawTree(tree.ToString());
}


void PrintMenu(const TernaryTree<int>& tree) {
    std::cout << "\n======== 2-3 ДЕРЕВО ========\n";
    std::cout << "Количество ключей: " << tree.size() << "\n";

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
    std::cout << "12. Тест производительности\n";
    std::cout << "13. Очистить дерево\n";
    std::cout << "14. Десериализация\n";
    std::cout << "15. Извлечь поддерево\n";
    std::cout << "16. Найти поддерево\n";
    std::cout << "0. Выход\n";
}


void FillManual(TernaryTree<int>& tree) {
    int n = ReadInt("Количество элементов: ");

    if (n <= 0) {
        throw std::invalid_argument("Количество должно быть больше нуля");
    }

    for (int i = 0; i < n; ++i) {
        int x = ReadInt("Элемент: ");
        tree.Insert(x);
    }
}


void FillAuto(TernaryTree<int>& tree) {
    int n = ReadInt("Количество элементов: ");
    int lo = ReadInt("Минимальное значение: ");
    int hi = ReadInt("Максимальное значение: ");
    int seed = ReadInt("Seed: ");

    if (n <= 0 || lo > hi) {
        throw std::invalid_argument("Некорректные параметры");
    }

    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(lo, hi);

    for (int i = 0; i < n; ++i) {
        tree.Insert(dist(rng));
    }

    std::cout << "Размер дерева: " << tree.size() << "\n";
}


void TraverseMenu(const TernaryTree<int>& tree) {
    if (tree.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }

    PreOrderTraversal<int> preorder;
    InOrderTraversal<int> inorder;
    PostOrderTraversal<int> postorder;

    ITraversalStrategy<int>* strategy;

    int s = ReadInt("Обход (1-КЛП, 2-ЛКП, 3-ПКЛ): ");

    switch (s) {
        case 1:
            strategy = &preorder;
            break;

        case 2:
            strategy = &inorder;
            break;

        case 3:
            strategy = &postorder;
            break;

        default:
            std::cout << "Неизвестный обход.\n";
            return;
    }

    int action = ReadInt("1-Печать, 2-Сумма, 3-Максимум: ");

    switch (action) {
        case 1: {
            PrintVisitor<int> visitor;

            tree.Traverse(*strategy, visitor);

            std::cout << "\n";
            break;
        }

        case 2: {
            ReduceVisitor<int, long long> visitor(Add, 0);

            tree.Traverse(*strategy, visitor);

            std::cout << "Сумма: "
                      << visitor.GetResult() << "\n";

            break;
        }

        case 3: {
            MaxVisitor<int> visitor;

            tree.Traverse(*strategy, visitor);

            std::optional<int> result = visitor.GetResult();

            if (result) {
                std::cout << "Максимум: " << *result << "\n";
            }

            break;
        }

        default:
            std::cout << "Неизвестное действие.\n";
    }
}


void MapMenu(const TernaryTree<int>& src) {
    if (src.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }

    std::cout << "1. x * 2\n";
    std::cout << "2. x + 10\n";
    std::cout << "3. -x\n";
    std::cout << "4. x * x\n";
    std::cout << "5. |x| / 1000\n";

    int kind = ReadInt("Преобразование: ");

    InOrderTraversal<int> inorder;

    if (kind == 4) {
        MapVisitor<int, long long> visitor(
            [](int x) {
                long long y = x;
                return y * y;
            }
        );

        src.Traverse(inorder, visitor);

        TernaryTree<long long> result = visitor.GetResult();

        ShowTree(result);
        return;
    }

    std::function<int(const int&)> f;

    switch (kind) {
        case 1:
            f = [](int x) {
                long long y = x;
                return CheckedInt(y * 2);
            };
            break;

        case 2:
            f = [](int x) {
                long long y = x;
                return CheckedInt(y + 10);
            };
            break;

        case 3:
            f = [](int x) {
                long long y = x;
                return CheckedInt(-y);
            };
            break;

        case 5:
            f = [](int x) {
                int y = x / 1000;

                if (y < 0) {
                    y = -y;
                }

                return y;
            };
            break;

        default:
            std::cout << "Неизвестное преобразование.\n";
            return;
    }

    MapVisitor<int, int> visitor(f);

    src.Traverse(inorder, visitor);

    TernaryTree<int> result = visitor.GetResult();

    ShowTree(result);
}


void WhereMenu(const TernaryTree<int>& src) {
    if (src.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }

    std::cout << "1. Чётные\n";
    std::cout << "2. Больше X\n";
    std::cout << "3. Меньше X\n";
    std::cout << "4. Кратные трём\n";

    int kind = ReadInt("Условие: ");

    std::function<bool(const int&)> pred;

    switch (kind) {
        case 1:
            pred = [](int x) {
                return x % 2 == 0;
            };
            break;

        case 2: {
            int x = ReadInt("X: ");

            pred = [x](int value) {
                return value > x;
            };

            break;
        }

        case 3: {
            int x = ReadInt("X: ");

            pred = [x](int value) {
                return value < x;
            };

            break;
        }

        case 4:
            pred = [](int x) {
                return x % 3 == 0;
            };
            break;

        default:
            std::cout << "Неизвестное условие.\n";
            return;
    }

    WhereVisitor<int> visitor(pred);
    InOrderTraversal<int> inorder;

    src.Traverse(inorder, visitor);

    TernaryTree<int> result = visitor.GetResult();

    ShowTree(result);
}


void ReduceMenu(const TernaryTree<int>& src) {
    if (src.empty()) {
        std::cout << "Дерево пусто.\n";
        return;
    }

    std::cout << "1. Сумма\n";
    std::cout << "2. Произведение\n";
    std::cout << "3. Количество\n";
    std::cout << "4. Строка\n";

    int kind = ReadInt("Операция: ");

    InOrderTraversal<int> inorder;

    switch (kind) {
        case 1: {
            ReduceVisitor<int, long long> visitor(Add, 0);

            src.Traverse(inorder, visitor);

            std::cout << "Сумма: "
                      << visitor.GetResult() << "\n";

            break;
        }

        case 2: {
            if (src.Contains(0)) {
                std::cout << "Произведение: 0\n";
                break;
            }

            ReduceVisitor<int, long long> visitor(
                CheckedMultiply, 1
            );

            src.Traverse(inorder, visitor);

            std::cout << "Произведение: "
                      << visitor.GetResult() << "\n";

            break;
        }

        case 3: {
            ReduceVisitor<int, std::size_t> visitor(
                [](std::size_t count, int x) {
                    return count + 1;
                },
                0
            );

            src.Traverse(inorder, visitor);

            std::cout << "Количество: "
                      << visitor.GetResult() << "\n";

            break;
        }

        case 4: {
            ReduceVisitor<int, std::string> visitor(
                [](std::string result, int x) {
                    if (!result.empty()) {
                        result += " ";
                    }

                    result += std::to_string(x);

                    return result;
                },
                ""
            );

            src.Traverse(inorder, visitor);

            std::cout << "Строка: "
                      << visitor.GetResult() << "\n";

            break;
        }

        default:
            std::cout << "Неизвестная операция.\n";
    }
}


void RunBenchmark() {
    int n = ReadInt("Количество элементов (1..1000000): ");

    if (n <= 0 || n > 1000000) {
        throw std::invalid_argument("Некорректное количество");
    }

    std::vector<int> keys(n);

    std::iota(keys.begin(), keys.end(), 1);

    std::mt19937 rng(12345);
    std::shuffle(keys.begin(), keys.end(), rng);

    TernaryTree<int> tree;

    using Clock = std::chrono::steady_clock;

    auto start = Clock::now();

    for (int x : keys) {
        tree.Insert(x);
    }

    auto finish = Clock::now();

    double insert_ms =
        std::chrono::duration<double, std::milli>(
            finish - start
        ).count();


    int found = 0;

    start = Clock::now();

    for (int x : keys) {
        if (tree.Contains(x)) {
            ++found;
        }
    }

    finish = Clock::now();

    double search_ms =
        std::chrono::duration<double, std::milli>(
            finish - start
        ).count();


    std::shuffle(keys.begin(), keys.end(), rng);

    int removed = 0;

    start = Clock::now();

    for (int x : keys) {
        if (tree.Remove(x)) {
            ++removed;
        }
    }

    finish = Clock::now();

    double remove_ms =
        std::chrono::duration<double, std::milli>(
            finish - start
        ).count();


    if (found != n || removed != n ||
        !tree.empty() || tree.size() != 0) {
        throw std::logic_error("Ошибка в работе дерева");
    }

    std::cout << "N = " << n << "\n";
    std::cout << "Вставка: " << insert_ms << " мс\n";
    std::cout << "Поиск: " << search_ms << " мс\n";
    std::cout << "Удаление: " << remove_ms << " мс\n";

    std::cout << "Найдено: " << found << "\n";
    std::cout << "Удалено: " << removed << "\n";
}


int main() {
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
                    FillManual(tree);
                    break;

                case 2:
                    FillAuto(tree);
                    break;

                case 3:
                    ShowTree(tree);
                    break;

                case 4: {
                    int x = ReadInt("Элемент: ");

                    if (tree.Contains(x)) {
                        std::cout << "Элемент уже существует.\n";
                    } else {
                        tree.Insert(x);
                        std::cout << "Элемент вставлен.\n";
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
                    std::cout << tree.ToString() << "\n";
                    break;

                case 12:
                    RunBenchmark();
                    break;

                case 13:
                    tree = TernaryTree<int>();
                    std::cout << "Дерево очищено.\n";
                    break;

                case 14: {
                    std::string str = ReadLine("Строка дерева: ");

                    tree.FromString(str);
                    ShowTree(tree);

                    break;
                }

                case 15: {
                    int x = ReadInt("Ключ узла: ");

                    TernaryTree<int> sub = tree.ExtractSubtree(x);

                    if (sub.empty()) {
                        std::cout << "Узел не найден.\n";
                    } else {
                        ShowTree(sub);
                    }

                    break;
                }

                case 16: {
                    std::string str = ReadLine("Строка поддерева: ");

                    TernaryTree<int> sub;
                    sub.FromString(str);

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