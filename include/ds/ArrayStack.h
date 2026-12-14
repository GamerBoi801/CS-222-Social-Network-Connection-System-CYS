#pragma once
// =====================================================================
//  ArrayStack<T>  -  stack on a raw, growable array
//  Owner : P2         Used by: User::profileHistory ("Back" navigation),
//                     Graph::shortestPath (path reconstruction)
//  Covers: Stacks (array implementation)
// =====================================================================
#include <stdexcept>

template <typename T>
class ArrayStack {
private:
    T*  arr;
    int topIndex;   // index of top element, -1 when empty
    int cap;

    // TODO(P2): Double the capacity (start at 4) and copy elements over.
    // Complexity: O(n)
    void grow() {
    }

public:
    ArrayStack() : arr(nullptr), topIndex(-1), cap(0) {}
    ~ArrayStack() { delete[] arr; }
    ArrayStack(const ArrayStack&) = delete;
    ArrayStack& operator=(const ArrayStack&) = delete;

    // TODO(P2): Grow if full, then arr[++topIndex] = value.
    // Complexity: O(1) amortised
    void push(const T& value) {
    }

    // TODO(P2): Return arr[topIndex--]. Throw std::underflow_error if empty.
    // Complexity: O(1)
    T pop() {
        return T{};
    }

    // TODO(P2): Return the top without removing it. Throw if empty.
    // Complexity: O(1)
    T peek() const {
        return T{};
    }

    void clear() { topIndex = -1; }
    int  size()  const { return topIndex + 1; }
    bool empty() const { return topIndex == -1; }
};
