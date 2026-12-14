#pragma once
// =====================================================================
//  MaxHeap<T, Compare>  -  binary max-heap (priority queue) on DynamicArray
//  Owner : P1         Used by: Graph::suggestFriends (top-k by mutual count),
//                     Posts::trending (top-k by likes)
//  Covers: Trees (complete binary tree stored in an array), Arrays
// =====================================================================
#include "ds/DynamicArray.h"

// cmp(a, b) == true  means  "a has LOWER priority than b"
template <typename T>
struct DefaultLess {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T, typename Compare = DefaultLess<T>>
class MaxHeap {
private:
    DynamicArray<T> heap;
    Compare cmp;

    static int parent(int i) { return (i - 1) / 2; }
    static int left(int i)   { return 2 * i + 1; }
    static int right(int i)  { return 2 * i + 2; }

    // TODO(P1): While i > 0 and cmp(heap[parent], heap[i]): swap them, move i up.
    // Complexity: O(log n)
    void siftUp(int i) {
    }

    // TODO(P1): Swap i with its larger child while a child is larger.
    // Complexity: O(log n)
    void siftDown(int i) {
    }

public:
    explicit MaxHeap(Compare c = Compare()) : cmp(c) {}

    // TODO(P1): pushBack, then siftUp(last index).
    // Complexity: O(log n)
    void push(const T& value) {
    }

    // TODO(P1): Save heap[0], move the last element to index 0, popBack, siftDown(0).
    //           Throw std::underflow_error if empty.
    // Complexity: O(log n)
    T pop() {
        return T{};
    }

    // TODO(P1): Return heap[0] (throw if empty).
    // Complexity: O(1)
    T top() const {
        return T{};
    }

    int  size()  const { return heap.size(); }
    bool empty() const { return heap.empty(); }
};
