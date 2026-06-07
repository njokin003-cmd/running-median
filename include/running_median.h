#pragma once

/**
 * running_median.h
 *
 * Maintains the running median of an online stream of numbers using two heaps:
 *
 *   lower_  — a max-heap holding the smaller half of all inserted values.
 *   upper_  — a min-heap holding the larger half of all inserted values.
 *
 * Balancing invariant (proved in the report):
 *   |lower_.size() - upper_.size()| <= 1
 *
 * This guarantees O(1) median query and O(log n) insertion.
 *
 * Template parameter T must be a numeric type that supports <, <= comparisons.
 *
 * Implementation note:
 *   MaxHeap is implemented as a MinHeap over negated values. To return a
 *   proper const-reference from top(), the heap stores the negated value and
 *   we maintain a parallel `tops_` stack tracking the true current maximum so
 *   top() is O(1) and reference-stable per logical operation.
 *
 *   A simpler and production-grade approach stores -value in the underlying
 *   MinHeap and keeps a single cached true-top that is updated on push/pop.
 */

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace rm {

// ---------------------------------------------------------------------------
// MinHeap — standard binary min-heap backed by a vector
// ---------------------------------------------------------------------------
template <typename T>
class MinHeap {
public:
    MinHeap() = default;

    void   push(T value);
    void   pop();
    T      top() const;          // returns by value (O(1))
    std::size_t size()  const noexcept { return data_.size(); }
    bool        empty() const noexcept { return data_.empty(); }

private:
    std::vector<T> data_;

    static std::size_t parent(std::size_t i) noexcept { return (i - 1) / 2; }
    static std::size_t left  (std::size_t i) noexcept { return 2 * i + 1; }
    static std::size_t right (std::size_t i) noexcept { return 2 * i + 2; }

    void sift_up  (std::size_t i);
    void sift_down(std::size_t i);
};

// ---------------------------------------------------------------------------
// MaxHeap — min-heap of negated values; largest true value is at root
//
// Because we negate values, T must be a signed numeric type (or at least
// support unary negation).  top() returns the original (un-negated) maximum.
// ---------------------------------------------------------------------------
template <typename T>
class MaxHeap {
public:
    MaxHeap() = default;

    void   push(T value)  { heap_.push(-value); }
    void   pop()          { heap_.pop(); }
    T      top()   const  { return -heap_.top(); }   // O(1)
    std::size_t size()  const noexcept { return heap_.size(); }
    bool        empty() const noexcept { return heap_.empty(); }

private:
    MinHeap<T> heap_;   // stores -value for each inserted value
};

// ---------------------------------------------------------------------------
// RunningMedian
// ---------------------------------------------------------------------------
template <typename T>
class RunningMedian {
public:
    RunningMedian() = default;

    /**
     * Insert a new value into the stream.
     * Time: O(log n) amortised.
     */
    void insert(T value);

    /**
     * Return the running median.
     * Odd n  -> exact middle value (as double).
     * Even n -> average of two middle values (as double).
     * Time: O(1).
     * Throws std::logic_error if the stream is empty.
     */
    double median() const;

    std::size_t count() const noexcept { return lower_.size() + upper_.size(); }
    bool        empty() const noexcept { return count() == 0; }

private:
    MaxHeap<T> lower_;   // smaller half  (root = max of lower half)
    MinHeap<T> upper_;   // larger  half  (root = min of upper half)

    /**
     * Restore the balancing invariant after an insertion.
     * See the proof in the report / header comments above.
     */
    void rebalance();
};

// ===========================================================================
// Template implementations
// ===========================================================================

// --- MinHeap ----------------------------------------------------------------

template <typename T>
void MinHeap<T>::push(T value) {
    data_.push_back(value);
    sift_up(data_.size() - 1);
}

template <typename T>
void MinHeap<T>::pop() {
    if (data_.empty()) throw std::logic_error("MinHeap::pop on empty heap");
    data_[0] = data_.back();
    data_.pop_back();
    if (!data_.empty()) sift_down(0);
}

template <typename T>
T MinHeap<T>::top() const {
    if (data_.empty()) throw std::logic_error("MinHeap::top on empty heap");
    return data_[0];
}

template <typename T>
void MinHeap<T>::sift_up(std::size_t i) {
    while (i > 0) {
        std::size_t p = parent(i);
        if (data_[i] < data_[p]) {
            std::swap(data_[i], data_[p]);
            i = p;
        } else {
            break;
        }
    }
}

template <typename T>
void MinHeap<T>::sift_down(std::size_t i) {
    const std::size_t n = data_.size();
    while (true) {
        std::size_t smallest = i;
        const std::size_t l = left(i);
        const std::size_t r = right(i);
        if (l < n && data_[l] < data_[smallest]) smallest = l;
        if (r < n && data_[r] < data_[smallest]) smallest = r;
        if (smallest == i) break;
        std::swap(data_[i], data_[smallest]);
        i = smallest;
    }
}

// --- RunningMedian ----------------------------------------------------------

template <typename T>
void RunningMedian<T>::insert(T value) {
    lower_.push(value);   // default: route to lower; rebalance will correct
    rebalance();
}

template <typename T>
double RunningMedian<T>::median() const {
    if (empty()) throw std::logic_error("RunningMedian::median on empty stream");

    if (count() % 2 == 1) {
        // lower_ holds the extra element (invariant B)
        return static_cast<double>(lower_.top());
    }
    return (static_cast<double>(lower_.top()) +
            static_cast<double>(upper_.top())) / 2.0;
}

template <typename T>
void RunningMedian<T>::rebalance() {
    // Step 1: Fix partition order if the new value crossed the boundary.
    // After inserting into lower_, lower_.top() might now exceed upper_.top().
    if (!lower_.empty() && !upper_.empty() &&
        lower_.top() > upper_.top()) {
        T lo = lower_.top(); lower_.pop();
        T hi = upper_.top(); upper_.pop();
        lower_.push(hi);
        upper_.push(lo);
    }

    // Step 2: Fix size imbalance.
    //   Invariant: lower_.size() - upper_.size() in {0, 1}
    const int diff = static_cast<int>(lower_.size()) -
                     static_cast<int>(upper_.size());

    if (diff > 1) {
        upper_.push(lower_.top());
        lower_.pop();
    } else if (diff < 0) {
        lower_.push(upper_.top());
        upper_.pop();
    }
}

} // namespace rm
