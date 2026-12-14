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

    // TODO(P2): Allocate double capacity (start at 4). Copy elements IN QUEUE ORDER
    //           (front ... rear, wrapping with % cap) to positions 0..count-1,
    //           then reset frontIdx = 0, rearIdx = count.
    // Complexity: O(n)
    void grow() {
    }

public:
    ArrayQueue() : arr(nullptr), frontIdx(0), rearIdx(0), count(0), cap(0) {}
    ~ArrayQueue() { delete[] arr; }
    ArrayQueue(const ArrayQueue&) = delete;
    ArrayQueue& operator=(const ArrayQueue&) = delete;

    // TODO(P2): Grow if full; arr[rearIdx] = value; rearIdx = (rearIdx + 1) % cap.
    // Complexity: O(1) amortised
    void enqueue(const T& value) {
    }

    // TODO(P2): Return arr[frontIdx]; frontIdx = (frontIdx + 1) % cap. Throw if empty.
    // Complexity: O(1)
    T dequeue() {
        return T{};
    }

    // TODO(P2): Return the front element without removing it. Throw if empty.
    // Complexity: O(1)
    T front() const {
        return T{};
    }

    // TODO(P2): Visit elements front -> rear without removing them (to display the inbox).
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
    }

    void clear() { frontIdx = rearIdx = count = 0; }
    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
