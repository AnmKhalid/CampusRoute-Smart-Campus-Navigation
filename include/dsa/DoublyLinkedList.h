#pragma once
#include <cstddef>
#include <vector>

namespace campusroute::dsa {

template <typename T>
class DoublyLinkedList {
    struct Node { T value; Node* prev; Node* next; explicit Node(const T& v) : value(v), prev(nullptr), next(nullptr) {} };
    Node* head_{nullptr}; Node* tail_{nullptr}; std::size_t size_{0};
public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList() { clear(); }
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;
    void push_back(const T& value) {
        Node* n = new Node(value);
        if (!tail_) head_ = tail_ = n;
        else { n->prev = tail_; tail_->next = n; tail_ = n; }
        ++size_;
    }
    bool pop_back(T& value) {
        if (!tail_) return false;
        Node* old = tail_; value = old->value; tail_ = old->prev;
        if (tail_) tail_->next = nullptr; else head_ = nullptr;
        delete old; --size_; return true;
    }
    std::vector<T> values() const {
        std::vector<T> out; out.reserve(size_);
        for (Node* n = head_; n; n = n->next) out.push_back(n->value);
        return out;
    }
    std::size_t size() const noexcept { return size_; }
    void clear() noexcept {
        while (head_) { Node* n = head_->next; delete head_; head_ = n; }
        tail_ = nullptr; size_ = 0;
    }
};

} // namespace campusroute::dsa
