#pragma once
#include "i_visitor.h"
#include "base/adt/ternary_tree.h"
#include <functional>
#include <iostream>
#include <optional>
#include <utility>

template <typename T>
class PrintVisitor : public IVisitor<T> {
public:
    void Visit(const T& value) override { std::cout << value << " "; }
};

template <typename T>
class SumVisitor : public IVisitor<T> {
private:
    T sum_{};
public:
    void OnStart() override {
        sum_ = T{};
    }
    void Visit(const T& value) override { sum_ = sum_ + value; }
    T GetResult() const { return sum_; }
};

template <typename T>
class MaxVisitor : public IVisitor<T> {
private:
    std::optional<T> max_;
public:
    void OnStart() override {
        max_.reset();
    }
    void Visit(const T& value) override {
        if (!max_ || value > *max_) max_ = value;
    }
    std::optional<T> GetResult() const { return max_; }
};

template <typename T>
class WhereVisitor : public IVisitor<T> {
private:
    std::function<bool(const T&)> predicate_;
    TernaryTree<T> new_tree_;
public:
    void OnStart() override {
        new_tree_ = TernaryTree<T>();
    }
    WhereVisitor(std::function<bool(const T&)> pred)
        : predicate_(std::move(pred)) {}
    void Visit(const T& value) override {
        if (predicate_(value)) new_tree_.Insert(value);
    }
    TernaryTree<T> GetResult() { return std::move(new_tree_); }
};

template <typename InT, typename OutT>
class MapVisitor : public IVisitor<InT> {
private:
    std::function<OutT(const InT&)> transform_;
    TernaryTree<OutT> new_tree_;
public:
    void OnStart() override {
        new_tree_ = TernaryTree<OutT>();
    }
    MapVisitor(std::function<OutT(const InT&)> func)
        : transform_(std::move(func)) {}
    void Visit(const InT& value) override {
        new_tree_.Insert(transform_(value));
    }
    TernaryTree<OutT> GetResult() { return std::move(new_tree_); }
};

template <typename T, typename AccT>
class ReduceVisitor : public IVisitor<T> {
private:
    std::function<AccT(const AccT&, const T&)> reducer_;
    AccT initial_;
    AccT acc_;
public:
    ReduceVisitor(
        std::function<AccT(const AccT&, const T&)> func,
        AccT initial
    ) : reducer_(func), initial_(initial), acc_(initial) {}

    void OnStart() override {
        acc_ = initial_;
    }

    void Visit(const T& value) override {
        acc_ = reducer_(acc_, value);
    }

    AccT GetResult() const {
        return acc_;
    }
};