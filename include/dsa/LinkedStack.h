#pragma once
#include <cstddef>

namespace campusroute::dsa {

template <typename T>
class LinkedStack {
    struct Node { T value; Node* next; explicit Node(const T& v, Node* n) : value(v), next(n) {} };
    Node* top_{nullptr};
    std::size_t size_{0};
public:
    LinkedStack() = default;
    ~LinkedStack() { clear(); }
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;
    void push(const T& value) { top_ = new Node(value, top_); ++size_; }
    bool pop(T& value) {
        if (!top_) return false;
        Node* old = top_; value = old->value; top_ = old->next;
        delete old; --size_; return true;
    }
    bool peek(T& value) const { if (!top_) return false; value = top_->value; return true; }
    bool empty() const noexcept { return top_ == nullptr; }
    std::size_t size() const noexcept { return size_; }
    void clear() noexcept { while (top_) { Node* n = top_->next; delete top_; top_ = n; } size_ = 0; }
};

} // namespace campusroute::dsa
