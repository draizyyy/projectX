#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "ternary_tree.h"

using Clock = std::chrono::steady_clock;

struct Times {
    double insert = 0;
    double search = 0;
    double remove = 0;

    double insert_near = 0;
    double remove_near = 0;

    void Add(const Times& other) {
        insert += other.insert;
        search += other.search;
        remove += other.remove;

        insert_near += other.insert_near;
        remove_near += other.remove_near;
    }

    void Divide(int count) {
        insert /= count;
        search /= count;
        remove /= count;

        insert_near /= count;
        remove_near /= count;
    }
};

template <typename Func>
double Measure(Func func) {
    auto start = Clock::now();

    func();

    auto finish = Clock::now();

    return std::chrono::duration<double, std::milli>(finish - start).count();
}

std::vector<std::size_t> MakeCounts() {
    std::vector<std::size_t> counts;

    const int points = 20;

    for (int i = 0; i < points; ++i) {
        double exponent = 4.0 + 2.0 * i / (points - 1);

        counts.push_back(
            static_cast<std::size_t>(
                std::round(std::pow(10.0, exponent))
            )
        );
    }

    return counts;
}

Times BenchmarkTree(
    const std::vector<int>& insert_keys,
    const std::vector<int>& search_keys,
    const std::vector<int>& remove_keys,
    const std::vector<int>& extra_keys
) {
    TernaryTree<int> tree;
    Times result;

    std::size_t n = insert_keys.size();
    std::size_t m = extra_keys.size();

    result.insert = Measure([&]() {
        for (int key : insert_keys) {
            tree.Insert(key);
        }
    });

    if (tree.size() != n) {
        throw std::logic_error("Ошибка вставки в дерево");
    }

    std::size_t found = 0;

    result.search = Measure([&]() {
        for (int key : search_keys) {
            if (tree.Contains(key)) {
                ++found;
            }
        }
    });

    if (found != n) {
        throw std::logic_error("Ошибка поиска в дереве");
    }

    std::size_t removed = 0;

    result.remove_near = Measure([&]() {
        for (std::size_t i = 0; i < m; ++i) {
            if (tree.Remove(remove_keys[i])) {
                ++removed;
            }
        }
    });

    double remaining_remove = Measure([&]() {
        for (std::size_t i = m; i < n; ++i) {
            if (tree.Remove(remove_keys[i])) {
                ++removed;
            }
        }
    });

    result.remove = result.remove_near + remaining_remove;

    if (removed != n || !tree.empty()) {
        throw std::logic_error("Ошибка удаления из дерева");
    }

    for (int key : insert_keys) {
        tree.Insert(key);
    }

    result.insert_near = Measure([&]() {
        for (int key : extra_keys) {
            tree.Insert(key);
        }
    });

    if (tree.size() != n + m) {
        throw std::logic_error("Ошибка дополнительной вставки");
    }

    return result;
}

Times BenchmarkSet(
    const std::vector<int>& insert_keys,
    const std::vector<int>& search_keys,
    const std::vector<int>& remove_keys,
    const std::vector<int>& extra_keys
) {
    std::set<int> tree;
    Times result;

    std::size_t n = insert_keys.size();
    std::size_t m = extra_keys.size();

    result.insert = Measure([&]() {
        for (int key : insert_keys) {
            tree.insert(key);
        }
    });

    if (tree.size() != n) {
        throw std::logic_error("Ошибка вставки в std::set");
    }

    std::size_t found = 0;

    result.search = Measure([&]() {
        for (int key : search_keys) {
            if (tree.count(key)) {
                ++found;
            }
        }
    });

    if (found != n) {
        throw std::logic_error("Ошибка поиска в std::set");
    }

    std::size_t removed = 0;

    result.remove_near = Measure([&]() {
        for (std::size_t i = 0; i < m; ++i) {
            removed += tree.erase(remove_keys[i]);
        }
    });

    double remaining_remove = Measure([&]() {
        for (std::size_t i = m; i < n; ++i) {
            removed += tree.erase(remove_keys[i]);
        }
    });

    result.remove = result.remove_near + remaining_remove;

    if (removed != n || !tree.empty()) {
        throw std::logic_error("Ошибка удаления из std::set");
    }

    for (int key : insert_keys) {
        tree.insert(key);
    }

    result.insert_near = Measure([&]() {
        for (int key : extra_keys) {
            tree.insert(key);
        }
    });

    if (tree.size() != n + m) {
        throw std::logic_error("Ошибка дополнительной вставки");
    }

    return result;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const int repeats = 5;
    const auto counts = MakeCounts();

    std::ofstream csv("benchmark.csv");

    if (!csv) {
        std::cerr << "Не удалось открыть benchmark.csv\n";
        return 1;
    }

    csv << "N,"
        << "tree_insert_ms,"
        << "tree_search_ms,"
        << "tree_remove_ms,"
        << "set_insert_ms,"
        << "set_search_ms,"
        << "set_remove_ms,"
        << "tree_insert_near_ms,"
        << "tree_remove_near_ms,"
        << "set_insert_near_ms,"
        << "set_remove_near_ms,"
        << "M,repeats\n";

    csv << std::fixed << std::setprecision(6);

    for (std::size_t i = 0; i < counts.size(); ++i) {
        std::size_t n = counts[i];

        std::size_t m = std::max<std::size_t>(1, n / 100);

        Times tree_average;
        Times set_average;

        std::cout << "\nТочка " << i + 1
                  << "/" << counts.size()
                  << ", N = " << n
                  << ", M = " << m << "\n";

        for (int run = 0; run < repeats; ++run) {
            unsigned seed = static_cast<unsigned>(
                12345 + i * repeats + run
            );

            std::mt19937 rng(seed);

            std::vector<int> insert_keys(n + m);

            std::iota(
                insert_keys.begin(),
                insert_keys.end(),
                1
            );

            std::shuffle(
                insert_keys.begin(),
                insert_keys.end(),
                rng
            );

            std::vector<int> extra_keys(
                insert_keys.begin() + n,
                insert_keys.end()
            );

            insert_keys.resize(n);

            auto search_keys = insert_keys;

            std::shuffle(
                search_keys.begin(),
                search_keys.end(),
                rng
            );

            auto remove_keys = insert_keys;

            std::shuffle(
                remove_keys.begin(),
                remove_keys.end(),
                rng
            );

            Times tree_result;
            Times set_result;

            if ((i + run) % 2 == 0) {
                tree_result = BenchmarkTree(
                    insert_keys,
                    search_keys,
                    remove_keys,
                    extra_keys
                );

                set_result = BenchmarkSet(
                    insert_keys,
                    search_keys,
                    remove_keys,
                    extra_keys
                );
            } else {
                set_result = BenchmarkSet(
                    insert_keys,
                    search_keys,
                    remove_keys,
                    extra_keys
                );

                tree_result = BenchmarkTree(
                    insert_keys,
                    search_keys,
                    remove_keys,
                    extra_keys
                );
            }

            tree_average.Add(tree_result);
            set_average.Add(set_result);

            std::cout << "  Повтор "
                      << run + 1 << "/" << repeats
                      << " завершён\n";
        }

        tree_average.Divide(repeats);
        set_average.Divide(repeats);

        csv << n << ","
            << tree_average.insert << ","
            << tree_average.search << ","
            << tree_average.remove << ","
            << set_average.insert << ","
            << set_average.search << ","
            << set_average.remove << ","
            << tree_average.insert_near << ","
            << tree_average.remove_near << ","
            << set_average.insert_near << ","
            << set_average.remove_near << ","
            << m << ","
            << repeats << "\n";

        csv.flush();
    }

    std::cout << "\nРезультаты сохранены в benchmark.csv\n";

    return 0;
}