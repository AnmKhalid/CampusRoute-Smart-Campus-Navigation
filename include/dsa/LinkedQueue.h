#pragma once
#include <cstddef>
#include <stdexcept>

namespace campusroute::dsa {

template <typename T>
class LinkedQueue {
    struct Node { T value; Node* next; explicit Node(const T& v) : value(v), next(nullptr) {} };
    Node* front_{nullptr};
    Node* rear_{nullptr};
    std::size_t size_{0};
public:
    LinkedQueue() = default;
    ~LinkedQueue() { clear(); }
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    void enqueue(const T& value) {
        Node* n = new Node(value);
        if (rear_) rear_->next = n; else front_ = n;
        rear_ = n;
        ++size_;
    }
    bool dequeue(T& value) {
        if (!front_) return false;
        Node* old = front_;
        value = old->value;
        front_ = front_->next;
        if (!front_) rear_ = nullptr;
        delete old;
        --size_;
        return true;
    }
    bool empty() const noexcept { return front_ == nullptr; }
    std::size_t size() const noexcept { return size_; }
    void clear() noexcept {
        while (front_) { Node* n = front_->next; delete front_; front_ = n; }
        rear_ = nullptr; size_ = 0;
    }
};

} // namespace campusroute::dsa
