#pragma once
// =====================================================================
//  LinkedQueue<T>  -  queue on a singly linked list
//  Owner : P2         Used by: User::incomingRequests (friend requests, FIFO)
//  Covers: Queues (linked-list implementation), Classes with nodes
// =====================================================================
#include <stdexcept>

template <typename T>
class LinkedQueue {
private:
    struct Node {
        T     data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };
    Node* head;   // dequeue from here
    Node* tail;   // enqueue here
    int   count;

public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedQueue() { clear(); }
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    // TODO(P2): Append a node at tail.
    // Complexity: O(1)
    void enqueue(const T& value) {
    }

    // TODO(P2): Remove head and return its data. Throw std::underflow_error if empty.
    //           Remember to set tail = nullptr when the queue becomes empty.
    // Complexity: O(1)
    T dequeue() {
        return T{};
    }

    // TODO(P2): Return head's data without removing it. Throw if empty.
    // Complexity: O(1)
    T peek() const {
        return T{};
    }

    // TODO(P2): Visit head -> tail (used to list pending friend requests).
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
    }

    // TODO(P2): Remove the FIRST element for which pred(data) is true.
    //           Used to cancel a sent friend request (undo). Return true if removed.
    // Complexity: O(n)
    template <typename Pred>
    bool removeIf(Pred pred) {
        return false;
    }

    // TODO(P2): Delete all nodes.
    // Complexity: O(n)
    void clear() {
    }

    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
