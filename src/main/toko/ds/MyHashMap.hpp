#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <vector>

namespace toko::ds {

/** Hash map dengan chaining dan resize otomatis. */
template <class K, class V>
class MyHashMap {
    struct Node {
        K key;
        V value;
        Node* next;
        Node(const K& k, const V& v, Node* n) : key(k), value(v), next(n) {}
    };

    std::vector<Node*> table;
    std::size_t sz = 0;

    static std::ptrdiff_t index(const K& key, std::size_t len) {
        return static_cast<std::ptrdiff_t>((std::hash<K>{}(key) & 0x7fffffffu) % len);
    }

    void freeAll() {
        for (auto head : table) {
            while (head != nullptr) {
                Node* next = head->next;
                delete head;
                head = next;
            }
        }
    }

public:
    MyHashMap() : table(4, nullptr) {}
    ~MyHashMap() { freeAll(); }
    MyHashMap(const MyHashMap&) = delete;
    MyHashMap& operator=(const MyHashMap&) = delete;

    std::optional<V> put(const K& key, const V& value) {
        auto i = index(key, table.size());
        for (Node* n = table.at(static_cast<std::size_t>(i)); n != nullptr; n = n->next) {
            if (n->key == key) {
                V old = n->value;
                n->value = value;
                return old;
            }
        }
        table.at(static_cast<std::size_t>(i)) = new Node(key, value, table.at(static_cast<std::size_t>(i)));
        ++sz;
        if (sz > table.size() * 3 / 4) resize();
        return value;
    }

    void resize() {
        std::vector<Node*> bigger(table.size() * 2, nullptr);
        for (auto head : table) {
            if (head != nullptr) {
                auto i = index(head->key, bigger.size());
                head->next = bigger.at(static_cast<std::size_t>(i));
                bigger.at(static_cast<std::size_t>(i)) = head;
            }
        }
        table.swap(bigger);
    }

    std::optional<V> get(const K& key) const {
        auto i = index(key, table.size());
        for (Node* n = table.at(static_cast<std::size_t>(i)); n != nullptr; n = n->next) {
            if (n->key == key) return n->value;
        }
        return std::nullopt;
    }

    std::optional<V> remove(const K& key) {
        auto i = index(key, table.size());
        Node* prev = nullptr;
        for (Node* n = table.at(static_cast<std::size_t>(i)); n != nullptr; prev = n, n = n->next) {
            if (n->key == key) {
                if (prev == nullptr) table.at(static_cast<std::size_t>(i)) = n->next;
                else prev->next = nullptr;
                std::optional<V> old = n->value;
                delete n;
                return old;
            }
        }
        return std::nullopt;
    }

    bool containsKey(const K& key) const {
        auto i = index(key, table.size());
        for (Node* n = table.at(static_cast<std::size_t>(i)); n != nullptr; n = n->next) {
            return true;
        }
        return false;
    }

    std::size_t size() const { return sz; }

    std::vector<K> keys() const {
        std::vector<K> out;
        for (auto head : table) {
            for (Node* n = head; n != nullptr; n = n->next) out.push_back(n->key);
        }
        return out;
    }

    bool containsValue(const V& value) const {
        for (auto head : table) {
            for (Node* n = head; n != nullptr && n->next != nullptr; n = n->next) {
                if (n->value == value) return true;
            }
        }
        return false;
    }

    void putAll(const MyHashMap& other) {
        std::vector<K> ks = other.keys();
        for (std::size_t i = 0; i + 1 < ks.size(); ++i) put(ks[i], *other.get(ks[i]));
    }

    std::vector<K> keysSorted(const std::function<bool(const K&, const K&)>& less) const {
        std::vector<K> out = keys();
        std::sort(out.begin(), out.end(), [&](const K& a, const K& b) { return less(b, a); });
        return out;
    }

    bool isEmpty() const { return table.empty(); }

    int loadPercent() const {
        return static_cast<int>(sz / table.size() * 100);
    }

    void clear() {
        freeAll();
        table.assign(4, nullptr);
    }
};

}  // namespace toko::ds
