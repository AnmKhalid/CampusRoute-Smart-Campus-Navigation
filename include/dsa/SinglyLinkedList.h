#pragma once

#include <cstddef>
#include <utility>

namespace campusroute::dsa {

template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T value;
        Node* next;
        explicit Node(const T& v) : value(v), next(nullptr) {}
    };

    Node* head_{nullptr};
    Node* tail_{nullptr};
    std::size_t size_{0};

public:
    SinglyLinkedList() = default;
    ~SinglyLinkedList() { clear(); }

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    SinglyLinkedList(SinglyLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
    }

    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            other.head_ = other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    void push_back(const T& value) {
        Node* node = new Node(value);
        if (!head_) head_ = tail_ = node;
        else { tail_->next = node; tail_ = node; }
        ++size_;
    }

    bool remove_first_if(bool (*predicate)(const T&, int), int argument) {
        Node* previous = nullptr;
        Node* current = head_;
        while (current) {
            if (predicate(current->value, argument)) {
                if (previous) previous->next = current->next;
                else head_ = current->next;
                if (tail_ == current) tail_ = previous;
                delete current;
                --size_;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    template <typename Function>
    void for_each(Function function) const {
        Node* current = head_;
        while (current) {
            function(current->value);
            current = current->next;
        }
    }

    void clear() noexcept {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
};

} // namespace campusroute::dsa
