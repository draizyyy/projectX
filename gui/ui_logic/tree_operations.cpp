#include "tree_operations.h"

#include <climits>
#include <random>
#include <stdexcept>
#include <utility>

namespace {
    int CheckedInt(long long value) {
        if (value < INT_MIN || value > INT_MAX) {
            throw std::overflow_error("Переполнение int");
        }

        return value;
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
 // map
    template <typename OutT, typename T, typename Func>
    TernaryTree<OutT> Map(
        const TernaryTree<T>& tree, Func func
    ) {
        TernaryTree<OutT> result;

        tree.ForEach([&](const T& value) {
            result.Insert(func(value));
        });

        return result;
    }

    template <typename T, typename Func>
    TernaryTree<T> Where(
        const TernaryTree<T>& tree, Func predicate
    ) {
        TernaryTree<T> result;

        tree.ForEach([&](const T& value) {
            if (predicate(value)) {
                result.Insert(value);
            }
        });

        return result;
    }

    template <typename T, typename Acc, typename Func>
    Acc Reduce(
        const TernaryTree<T>& tree,
        Acc result,
        Func func,
        TraversalOrder order = TraversalOrder::InOrder
    ) {
        tree.ForEach([&](const T& value) {
            result = func(std::move(result), value);
        }, order);

        return result;
    }
}

namespace operations {

    bool Insert(TernaryTree<int>& tree, int value) {
        std::size_t old_size = tree.size();

        tree.Insert(value);

        return tree.size() > old_size;
    }

    void FillAuto(
        TernaryTree<int>& tree,
        int n, int lo, int hi, int seed
    ) {
        if (n <= 0 || lo > hi) {
            throw std::invalid_argument(
                "Некорректные параметры"
            );
        }

        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> dist(lo, hi);

        for (int i = 0; i < n; ++i) {
            tree.Insert(dist(rng));
        }
    }

    // перенести в консоль
    TernaryTree<int> MapInt(
        const TernaryTree<int>& tree, int kind
    ) {
        switch (kind) {
            case 1:
                return Map<int>(tree, [](int x) {
                    long long y = x;
                    return CheckedInt(y * 2);
                });

            case 2:
                return Map<int>(tree, [](int x) {
                    long long y = x;
                    return CheckedInt(y + 10);
                });

            case 3:
                return Map<int>(tree, [](int x) {
                    long long y = x;
                    return CheckedInt(-y);
                });

            case 5:
                return Map<int>(tree, [](int x) {
                    int y = x / 1000;

                    if (y < 0) {
                        y = -y;
                    }

                    return y;
                });

            default:
                throw std::invalid_argument(
                    "Неизвестное преобразование"
                );
        }
    }

    TernaryTree<long long> MapSquare(
        const TernaryTree<int>& tree
    ) {
        return Map<long long>(tree, [](int x) {
            long long y = x;
            return y * y;
        });
    }

    TernaryTree<int> Filter(
        const TernaryTree<int>& tree,
        int kind, int x
    ) {
        switch (kind) {
            case 1:
                return Where(tree, [](int value) {
                    return value % 2 == 0;
                });

            case 2:
                return Where(tree, [x](int value) {
                    return value > x;
                });

            case 3:
                return Where(tree, [x](int value) {
                    return value < x;
                });

            case 4:
                return Where(tree, [](int value) {
                    return value % 3 == 0;
                });

            default:
                throw std::invalid_argument(
                    "Неизвестное условие"
                );
        }
    }

    long long Sum(
        const TernaryTree<int>& tree,
        TraversalOrder order
    ) {
        return Reduce(tree, 0LL,
            [](long long result, int value) {
                return result + value;
            }, order
        );
    }

    std::optional<int> Max(
        const TernaryTree<int>& tree,
        TraversalOrder order
    ) {
        return Reduce(tree, std::optional<int>{},
            [](std::optional<int> result, int value) {
                if (!result || value > *result) {
                    result = value;
                }

                return result;
            }, order
        );
    }

    long long Product(const TernaryTree<int>& tree) {
        if (tree.Contains(0)) {
            return 0;
        }

        return Reduce(tree, 1LL, CheckedMultiply);
    }

    std::size_t Count(const TernaryTree<int>& tree) {
        return Reduce(tree, std::size_t{0},
            [](std::size_t result, int) {
                return result + 1;
            }
        );
    }

    std::string Join(const TernaryTree<int>& tree) {
        return Reduce(tree, std::string{},
            [](std::string result, int value) {
                if (!result.empty()) {
                    result += " ";
                }

                result += std::to_string(value);

                return result;
            }
        );
    }
}