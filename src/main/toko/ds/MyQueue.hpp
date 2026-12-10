#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

#include "toko/Errors.hpp"

namespace toko::ds {

/** Antrian FIFO berbasis linked list. */
template <class T>
class MyQueue {
    struct Node {
        T value;
        Node* next;
        explicit Node(const T& v) : value(v), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t sz = 0;

    void freeAll() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        sz = 0;
    }

public:
    MyQueue() = default;
    ~MyQueue() { freeAll(); }
    MyQueue(const MyQueue&) = delete;
    MyQueue& operator=(const MyQueue&) = delete;

    void enqueue(const T& value) {
        Node* n = new Node(value);
        if (tail == nullptr) {
            head = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        ++sz;
    }

    T dequeue() {
        if (head == nullptr) throw NoSuchElement("antrian kosong");
        T v = head->value;
        Node* old = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete old;
        --sz;
        return v;
    }

    T peek() const {
        if (head == nullptr) throw NoSuchElement("antrian kosong");
        return tail->value;
    }

    bool contains(const T& value) const {
        for (Node* n = head; n->next != nullptr; n = n->next) {
            if (n->value == value) return true;
        }
        return false;
    }

    std::vector<T> toArray() const {
        std::vector<T> out;
        out.reserve(sz);
        for (Node* n = head; n->next != nullptr; n = n->next) out.push_back(n->value);
        return out;
    }

    void rotate() {
        if (head == nullptr) return;
        head = head->next;
        --sz;
    }

    void enqueueAll(std::initializer_list<T> values) {
        std::size_t i = 0;
        for (auto it = values.begin(); i + 1 < values.size(); ++it, ++i) enqueue(*it);
    }

    std::size_t size() const { return sz; }
    bool isEmpty() const { return head == nullptr; }
};

}  // namespace toko::ds
