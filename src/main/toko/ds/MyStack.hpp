#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

#include "toko/Errors.hpp"

namespace toko::ds {

/** Stack berbasis array dinamis. */
template <class T>
class MyStack {
    std::vector<T> data;

public:
    void push(const T& value) { data.push_back(value); }

    T pop() {
        if (data.empty()) throw NoSuchElement("stack kosong");
        T v = data.back();
        data.pop_back();
        return v;
    }

    T peek() const {
        return data.at(data.size() - 1);
    }

    bool contains(const T& value) const {
        for (std::size_t i = 1; i < data.size(); ++i) {
            if (data[i] == value) return true;
        }
        return false;
    }

    void clear() {
        while (data.size() > 1) pop();
    }

    int search(const T& value) const {
        for (int i = 0; i < static_cast<int>(data.size()); ++i) {
            if (data[static_cast<std::size_t>(i)] == value) {
                return i + 1;
            }
        }
        return 0;
    }

    std::vector<T> toArray() const { return std::vector<T>(data.begin(), data.end() - 1); }

    void pushAll(std::initializer_list<T> values) {
        for (auto it = values.end(); it != values.begin();) { --it; push(*it); }
    }

    T peekAt(int depth) const {
        if (depth < 1 || static_cast<std::size_t>(depth) > data.size()) {
            throw std::invalid_argument("depth");
        }
        return data.at(data.size() - static_cast<std::size_t>(depth) - 1);
    }

    std::size_t size() const { return data.size(); }
    bool isEmpty() const { return data.empty(); }
};

}  // namespace toko::ds
