#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "base/adt/ternary_tree.h"

using clock_type = std::chrono::high_resolution_clock;

std::vector<int> make_keys(std::size_t n, unsigned seed) {
    std::vector<int> keys(n);
    std::iota(keys.begin(), keys.end(), 1);
    std::mt19937 rng(seed);
    std::shuffle(keys.begin(), keys.end(), rng);
    return keys;
}

double tree_insert(const std::vector<int>& keys, TernaryTree<int>& tree) {
    const auto start = clock_type::now();
    for (int k : keys) tree.Insert(k);         
    const auto end = clock_type::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double tree_search(const TernaryTree<int>& tree, const std::vector<int>& keys) {
    std::size_t found = 0;
    const auto start = clock_type::now();
    for (int k : keys)
        if (tree.Contains(k)) ++found;
    const auto end = clock_type::now();
    if (found != keys.size()) std::cerr << "[!] search: найдено не всё\n";
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double tree_remove(TernaryTree<int>& tree, std::vector<int> keys) {
    std::mt19937 rng(424242);
    std::shuffle(keys.begin(), keys.end(), rng);
    const auto start = clock_type::now();
    for (int k : keys) tree.Remove(k);
    const auto end = clock_type::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double set_insert(const std::vector<int>& keys, std::set<int>& s) {
    const auto start = clock_type::now();
    for (int k : keys) s.insert(k);
    const auto end = clock_type::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double set_search(const std::set<int>& s, const std::vector<int>& keys) {
    std::size_t found = 0;
    const auto start = clock_type::now();
    for (int k : keys)
        if (s.count(k)) ++found;
    const auto end = clock_type::now();
    if (found != keys.size()) std::cerr << "[!] set search: найдено не всё\n";
    return std::chrono::duration<double, std::milli>(end - start).count();
}

double set_remove(std::set<int>& s, std::vector<int> keys) {
    std::mt19937 rng(424242);
    std::shuffle(keys.begin(), keys.end(), rng);
    const auto start = clock_type::now();
    for (int k : keys) s.erase(k);
    const auto end = clock_type::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const std::size_t counts[] = {10000, 100000, 1000000}; 

    std::ofstream csv("benchmark.csv");
    csv << "N,tree_insert_ms,tree_search_ms,tree_remove_ms,set_insert_ms,set_search_ms,set_remove_ms\n";

    for (std::size_t n : counts) {
        const auto keys = make_keys(n, 12345u);

        TernaryTree<int> tree;
        const double t_ti = tree_insert(keys, tree);
        const double t_ts = tree_search(tree, keys);
        const double t_tr = tree_remove(tree, keys);

        std::set<int> s;
        const double s_ti = set_insert(keys, s);
        const double s_ts = set_search(s, keys);
        const double s_tr = set_remove(s, keys);

        std::cout
            << "N = " << n << "\n"
            << "  2-3 дерево: insert " << t_ti << " мс, search " << t_ts
            << " мс, remove " << t_tr << " мс\n"
            << "  std::set  : insert " << s_ti << " мс, search " << s_ts
            << " мс, remove " << s_tr << " мс\n\n";

        csv << n << "," << t_ti << "," << t_ts << "," << t_tr << ","
            << s_ti << "," << s_ts << "," << s_tr << "\n";
    }
    return 0;
}