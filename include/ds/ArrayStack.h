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

    // Double the capacity (start at 4) and copy the elements over.
    // Complexity: O(n)
    void grow() {
        int newCap = (cap == 0) ? 4 : cap * 2;
        T* bigger = new T[newCap];
        for (int i = 0; i <= topIndex; i++) bigger[i] = arr[i];
        delete[] arr;
        arr = bigger;
        cap = newCap;
    }

public:
    ArrayStack() : arr(nullptr), topIndex(-1), cap(0) {}
    ~ArrayStack() { delete[] arr; }
    ArrayStack(const ArrayStack&) = delete;
    ArrayStack& operator=(const ArrayStack&) = delete;

    // Grow if full, then arr[++topIndex] = value.
    // Complexity: O(1) amortised
    void push(const T& value) {
        if (topIndex + 1 == cap) grow();
        arr[++topIndex] = value;
    }

    // Return arr[topIndex--]. Throws std::underflow_error if empty.
    // Complexity: O(1)
    T pop() {
        if (empty()) throw std::underflow_error("pop on empty ArrayStack");
        return arr[topIndex--];
    }

    // Return the top without removing it. Throws if empty.
    // Complexity: O(1)
    T peek() const {
        if (empty()) throw std::underflow_error("peek on empty ArrayStack");
        return arr[topIndex];
    }

    void clear() { topIndex = -1; }
    int  size()  const { return topIndex + 1; }
    bool empty() const { return topIndex == -1; }
};
