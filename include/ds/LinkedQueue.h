#pragma once
// =====================================================================
//  ArrayQueue<T>  -  circular-buffer queue
//  Owner : P2         Used by: User::notifications (inbox), Graph BFS frontier
//  Covers: Queues (array implementation, circular indexing)
// =====================================================================
#include <stdexcept>

template <typename T>
class ArrayQueue {
private:
    T*  arr;
    int frontIdx;   // index of the front element
    int rearIdx;    // index where the NEXT element will go
    int count;
    int cap;

    // Allocate double capacity (start at 4). Elements are copied IN QUEUE ORDER
    // (front ... rear, wrapping with % cap) to positions 0..count-1, so the
    // wrap-around disappears in the new buffer.
    // Complexity: O(n)
    void grow() {
        int newCap = (cap == 0) ? 4 : cap * 2;
        T* bigger = new T[newCap];
        for (int i = 0; i < count; i++) bigger[i] = arr[(frontIdx + i) % cap];
        delete[] arr;
        arr      = bigger;
        cap      = newCap;
        frontIdx = 0;
        rearIdx  = count;
    }

public:
    ArrayQueue() : arr(nullptr), frontIdx(0), rearIdx(0), count(0), cap(0) {}
    ~ArrayQueue() { delete[] arr; }
    ArrayQueue(const ArrayQueue&) = delete;
    ArrayQueue& operator=(const ArrayQueue&) = delete;

    // Grow if full; write at rearIdx; advance rearIdx circularly.
    // The % cap is what makes the array "circular": after the last slot we
    // reuse slot 0 (freed by earlier dequeues) instead of shifting elements.
    // Complexity: O(1) amortised
    void enqueue(const T& value) {
        if (count == cap) grow();
        arr[rearIdx] = value;
        rearIdx = (rearIdx + 1) % cap;
        count++;
    }

    // Return arr[frontIdx]; frontIdx = (frontIdx + 1) % cap. Throws if empty.
    // Complexity: O(1)
    T dequeue() {
        if (count == 0) throw std::underflow_error("dequeue on empty ArrayQueue");
        T value = arr[frontIdx];
        frontIdx = (frontIdx + 1) % cap;
        count--;
        return value;
    }

    // Return the front element without removing it. Throws if empty.
    // Complexity: O(1)
    T front() const {
        if (count == 0) throw std::underflow_error("front on empty ArrayQueue");
        return arr[frontIdx];
    }

    // Visit elements front -> rear without removing them (to display the inbox).
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
        for (int i = 0; i < count; i++) fn(arr[(frontIdx + i) % cap]);
    }

    void clear() { frontIdx = rearIdx = count = 0; }
    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
