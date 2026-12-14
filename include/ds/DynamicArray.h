#pragma once
// =====================================================================
//  DynamicArray<T>  -  growable array (our own replacement for std::vector)
//  Owner : P2                      Used by: everyone
//  Covers: Arrays, dynamic memory, amortised time complexity
// =====================================================================
#include <stdexcept>
#include <utility>

template <typename T>
class DynamicArray {
private:
    T*  data;
    int count;   // number of elements currently stored
    int cap;     // number of allocated slots

    // TODO(P2): Allocate a new T[newCap], copy the first `count` elements,
    //           delete[] the old buffer, then update `data` and `cap`.
    // Complexity: O(n)
    void grow(int newCap) {
    }

public:
    DynamicArray() : data(nullptr), count(0), cap(0) {}
    ~DynamicArray() { delete[] data; }

    // TODO(P2): Deep copy (Rule of Three): allocate your own buffer and copy elements.
    DynamicArray(const DynamicArray& other) : data(nullptr), count(0), cap(0) {
    }

    // TODO(P2): Deep-copy assignment. Guard against self-assignment (this == &other).
    DynamicArray& operator=(const DynamicArray& other) {
        return *this;
    }

    // TODO(P2): Append at the end. If full, grow to double capacity (start at 4).
    // Complexity: O(1) amortised, O(n) worst case (when it grows)
    void pushBack(const T& value) {
    }

    // TODO(P2): Remove the last element. Throw std::out_of_range if empty.
    // Complexity: O(1)
    void popBack() {
    }

    // TODO(P2): Insert at `index`, shifting later elements one step right.
    // Complexity: O(n)
    void insertAt(int index, const T& value) {
    }

    // TODO(P2): Remove the element at `index`, shifting later elements left.
    // Complexity: O(n)
    void removeAt(int index) {
    }

    // TODO(P2): Add a bounds check: throw std::out_of_range if index < 0 || index >= count.
    // Complexity: O(1)
    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }

    // TODO(P2): Linear search. Return the index of the first match, or -1.
    // Complexity: O(n)
    int indexOf(const T& value) const {
        return -1;
    }

    // TODO(P2): Swap the elements at i and j (used by sorting algorithms and the heap).
    // Complexity: O(1)
    void swapAt(int i, int j) {
    }

    // TODO(P2): Set count to 0. (Keeping the buffer is fine.)
    // Complexity: O(1)
    void clear() {
    }

    int  size()  const { return count; }
    int  capacity() const { return cap; }
    bool empty() const { return count == 0; }
};
