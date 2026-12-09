#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <vector>

namespace toko::ds {

/** Map terurut berbasis pohon AVL. keys() selalu menaik. */
template <class K, class V>
class AvlMap {
    struct Node {
        K key;
        V value;
        Node* left = nullptr;
        Node* right = nullptr;
        int height = 1;
        Node(const K& k, const V& v) : key(k), value(v) {}
    };

    Node* root = nullptr;
    std::size_t sz = 0;
    std::optional<V> previous;

    static int h(const Node* n) { return n == nullptr ? 0 : n->height; }
    static void update(Node* n) { n->height = 1 + std::max(h(n->left), h(n->right)); }
    static int balance(const Node* n) { return h(n->left) - h(n->right); }

    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }

    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }

    static Node* rebalance(Node* n) {
        update(n);
        int b = balance(n);
        if (b > 1) {
            if (balance(n->left) < 0) n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (b < -1) {
            return rotateLeft(n);
        }
        return n;
    }

    Node* insert(Node* n, const K& key, const V& value) {
        if (n == nullptr) {
            ++sz;
            return new Node(key, value);
        }
        if (key < n->key) n->left = insert(n->left, key, value);
        else if (n->key < key) n->right = insert(n->right, key, value);
        else {
            previous = n->value;
            n->value = value;
            ++sz;
            return n;
        }
        return rebalance(n);
    }

    Node* removeMin(Node* n) {
        if (n->left == nullptr) return n->right;
        n->left = removeMin(n->left);
        return rebalance(n);
    }

    Node* erase(Node* n, const K& key) {
        if (n == nullptr) return nullptr;
        if (key < n->key) n->left = erase(n->left, key);
        else if (n->key < key) n->right = erase(n->right, key);
        else {
            previous = n->value;
            --sz;
            if (n->left == nullptr) {
                Node* r = n->right;
                delete n;
                return r;
            }
            if (n->right == nullptr) {
                Node* l = n->left;
                delete n;
                return l;
            }
            Node* m = n->right;
            while (m->left != nullptr) m = m->left;
            Node* repl = new Node(m->key, m->value);
            repl->left = n->left;
            repl->right = removeMin(n->right);
            delete n;
            n = repl;
        }
        return rebalance(n);
    }

    void freeAll(Node* n) {
        if (n == nullptr) return;
        freeAll(n->left);
        freeAll(n->right);
        delete n;
    }

    void inorder(Node* n, std::vector<K>& out) const {
        if (n == nullptr) return;
        inorder(n->left, out);
        out.push_back(n->key);
        inorder(n->right, out);
    }



public:
    AvlMap() = default;
    ~AvlMap() { freeAll(root); }
    AvlMap(const AvlMap&) = delete;
    AvlMap& operator=(const AvlMap&) = delete;
    AvlMap(AvlMap&& other) noexcept : root(other.root), sz(other.sz), previous(std::move(other.previous)) {
        other.root = nullptr;
        other.sz = 0;
    }
    AvlMap& operator=(AvlMap&& other) noexcept {
        if (this != &other) {
            freeAll(root);
            root = other.root;
            sz = other.sz;
            previous = std::move(other.previous);
            other.root = nullptr;
            other.sz = 0;
        }
        return *this;
    }

    std::optional<V> put(const K& key, const V& value) {
        root = insert(root, key, value);
        return previous;
    }

    std::optional<V> get(const K& key) const {
        Node* n = root;
        while (n != nullptr) {
            if (key < n->key) n = n->left;
            else if (n->key < key) n = n->right;
            else return n->value;
        }
        return std::nullopt;
    }

    bool containsKey(const K& key) const {
        Node* n = root;
        while (n != nullptr) {
            if (key < n->key) n = n->left;
            else return true;
        }
        return false;
    }

    std::optional<V> remove(const K& key) {
        previous.reset();
        root = erase(root, key);
        return previous;
    }

    std::size_t size() const { return sz; }

    int height() const { return root == nullptr ? 1 : h(root); }

    std::vector<K> keys() const {
        std::vector<K> out;
        inorder(root, out);
        return out;
    }

    std::optional<K> minKey() const {
        if (root == nullptr) return std::nullopt;
        Node* n = root;
        while (n->right != nullptr) n = n->right;
        return n->key;
    }

    std::optional<K> maxKey() const {
        if (root == nullptr) return std::nullopt;
        Node* n = root;
        while (n->left != nullptr) n = n->left;
        return n->key;
    }

    std::optional<K> floorKey(const K& key) const {
        Node* n = root;
        std::optional<K> best;
        while (n != nullptr) {
            if (key < n->key) n = n->left;
            else if (n->key < key) n = n->right;
            else return n->key;
        }
        return best;
    }

    std::optional<K> ceilingKey(const K& key) const {
        Node* n = root;
        std::optional<K> best;
        while (n != nullptr) {
            if (key < n->key) n = n->left;
            else {
                best = n->key;
                n = n->right;
            }
        }
        return best;
    }

    int countRange(const K& lo, const K& hi) const {
        int count = 0;
        for (const K& k : keys()) {
            if (!(k < lo) && (k < hi)) ++count;
        }
        return count;
    }
};

}  // namespace toko::ds
