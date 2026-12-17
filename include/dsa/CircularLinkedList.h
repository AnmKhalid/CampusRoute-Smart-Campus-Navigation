#pragma once
#include <cstddef>
#include <vector>

namespace campusroute::dsa {

template <typename T>
class CircularLinkedList {
    struct Node { T value; Node* next; explicit Node(const T& v) : value(v), next(nullptr) {} };
    Node* tail_{nullptr}; Node* current_{nullptr}; std::size_t size_{0};
public:
    CircularLinkedList() = default;
    ~CircularLinkedList() { clear(); }
    CircularLinkedList(const CircularLinkedList&) = delete;
    CircularLinkedList& operator=(const CircularLinkedList&) = delete;
    void append(const T& value) {
        Node* n = new Node(value);
        if (!tail_) { tail_ = n; n->next = n; current_ = n; }
        else { n->next = tail_->next; tail_->next = n; tail_ = n; }
        ++size_;
    }
    bool next(T& value) {
        if (!current_) return false;
        value = current_->value; current_ = current_->next; return true;
    }
    std::vector<T> values() const {
        std::vector<T> out;
        if (!tail_) return out;
        Node* n = tail_->next;
        do { out.push_back(n->value); n = n->next; } while (n != tail_->next);
        return out;
    }
    std::size_t size() const noexcept { return size_; }
    void clear() noexcept {
        if (!tail_) return;
        Node* start = tail_->next; tail_->next = nullptr;
        while (start) { Node* n = start->next; delete start; start = n; }
        tail_ = current_ = nullptr; size_ = 0;
    }
};

} // namespace campusroute::dsa
