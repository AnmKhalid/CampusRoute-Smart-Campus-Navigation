#pragma once
#include <vector>
#include <utility>
#include <functional>

namespace campusroute::dsa {

// Compare(a,b) returns true when a should have lower priority than b.
template <typename T, typename Compare>
class BinaryHeap {
    std::vector<T> data_;
    Compare lowerPriority_;
    void siftUp(std::size_t i) {
        while (i > 0) {
            const std::size_t p = (i - 1) / 2;
            if (!lowerPriority_(data_[p], data_[i])) break;
            std::swap(data_[p], data_[i]); i = p;
        }
    }
    void siftDown(std::size_t i) {
        while (true) {
            std::size_t best = i, left = 2*i + 1, right = 2*i + 2;
            if (left < data_.size() && lowerPriority_(data_[best], data_[left])) best = left;
            if (right < data_.size() && lowerPriority_(data_[best], data_[right])) best = right;
            if (best == i) break;
            std::swap(data_[i], data_[best]); i = best;
        }
    }
public:
    void push(const T& value) { data_.push_back(value); siftUp(data_.size()-1); }
    bool pop(T& value) {
        if (data_.empty()) return false;
        value = data_.front();
        if (data_.size() == 1) { data_.pop_back(); return true; }
        data_.front() = data_.back(); data_.pop_back(); siftDown(0); return true;
    }
    const T* top() const { return data_.empty() ? nullptr : &data_.front(); }
    bool empty() const noexcept { return data_.empty(); }
    std::size_t size() const noexcept { return data_.size(); }
    const std::vector<T>& raw() const noexcept { return data_; }
};

using MinHeapIntDouble = BinaryHeap<std::pair<double,int>, std::greater<std::pair<double,int>>>;

} // namespace campusroute::dsa
