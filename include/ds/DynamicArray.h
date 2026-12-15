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

    // Allocates a bigger buffer, copies the live elements over and frees the old one.
    // Doubling (instead of +1) is what makes pushBack O(1) amortised: n pushes cost
    // at most n + n/2 + n/4 + ... < 2n copies in total.
    // Complexity: O(n)
    void grow(int newCap) {
        if (newCap < 4) newCap = 4;
        T* bigger = new T[newCap];
        for (int i = 0; i < count; i++) bigger[i] = std::move(data[i]);
        delete[] data;
        data = bigger;
        cap  = newCap;
    }

    void checkIndex(int index) const {
        if (index < 0 || index >= count) throw std::out_of_range("DynamicArray index out of range");
    }

public:
    DynamicArray() : data(nullptr), count(0), cap(0) {}
    ~DynamicArray() { delete[] data; }

    // Deep copy (Rule of Three): this object gets its OWN buffer, so destroying
    // one copy never frees memory the other is still using.
    // Complexity: O(n)
    DynamicArray(const DynamicArray& other) : data(nullptr), count(0), cap(0) {
        if (other.count > 0) {
            data = new T[other.cap];
            cap  = other.cap;
            for (int i = 0; i < other.count; i++) data[i] = other.data[i];
            count = other.count;
        }
    }

    // Deep-copy assignment. Self-assignment (a = a) would otherwise delete our own
    // buffer before copying from it.
    // Complexity: O(n)
    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        T* fresh = nullptr;
        if (other.cap > 0) {
            fresh = new T[other.cap];
            for (int i = 0; i < other.count; i++) fresh[i] = other.data[i];
        }
        delete[] data;
        data  = fresh;
        cap   = other.cap;
        count = other.count;
        return *this;
    }

    // Append at the end; double the capacity when full (start at 4).
    // Complexity: O(1) amortised, O(n) worst case (when it grows)
    void pushBack(const T& value) {
        if (count == cap) grow(cap == 0 ? 4 : cap * 2);
        data[count++] = value;
    }

    // Remove the last element. Throws std::out_of_range if empty.
    // Complexity: O(1)
    void popBack() {
        if (count == 0) throw std::out_of_range("popBack on empty DynamicArray");
        count--;
    }

    // Insert at `index` (0..size), shifting later elements one step right.
    // Complexity: O(n)
    void insertAt(int index, const T& value) {
        if (index < 0 || index > count) throw std::out_of_range("insertAt index out of range");
        if (count == cap) grow(cap == 0 ? 4 : cap * 2);
        for (int i = count; i > index; i--) data[i] = std::move(data[i - 1]);   // shift right, from the end
        data[index] = value;
        count++;
    }

    // Remove the element at `index`, shifting later elements left to close the gap.
    // Complexity: O(n)
    void removeAt(int index) {
        checkIndex(index);
        for (int i = index; i < count - 1; i++) data[i] = std::move(data[i + 1]);
        count--;
    }

    // Bounds-checked element access.
    // Complexity: O(1)
    T& operator[](int index) { checkIndex(index); return data[index]; }
    const T& operator[](int index) const { checkIndex(index); return data[index]; }

    // Linear search. Returns the index of the first match, or -1.
    // Complexity: O(n)
    int indexOf(const T& value) const {
        for (int i = 0; i < count; i++)
            if (data[i] == value) return i;
        return -1;
    }

    // Swap the elements at i and j (used by sorting algorithms and the heap).
    // Complexity: O(1)
    void swapAt(int i, int j) {
        checkIndex(i);
        checkIndex(j);
        if (i != j) std::swap(data[i], data[j]);
    }

    // Logically empty the array; the buffer is kept for reuse.
    // Complexity: O(1)
    void clear() {
        count = 0;
    }

    int  size()  const { return count; }
    int  capacity() const { return cap; }
    bool empty() const { return count == 0; }
};
