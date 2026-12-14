#pragma once
// =====================================================================
//  LinkedStack<T>  -  stack on a singly linked list
//  Owner : P2         Used by: User::undoStack (undo last action)
//  Covers: Stacks (linked-list implementation), Classes with nodes
// =====================================================================
#include <stdexcept>

template <typename T>
class LinkedStack {
private:
    struct Node {
        T     data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };
    Node* top;
    int   count;

public:
    LinkedStack() : top(nullptr), count(0) {}
    ~LinkedStack() { clear(); }
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;

    // TODO(P2): New node becomes top; it points to the old top.
    // Complexity: O(1)
    void push(const T& value) {
    }

    // TODO(P2): Remove top node, return its data. Throw std::underflow_error if empty.
    // Complexity: O(1)
    T pop() {
        return T{};
    }

    // TODO(P2): Return top's data without removing it. Throw if empty.
    // Complexity: O(1)
    T peek() const {
        return T{};
    }

    // TODO(P2): Pop everything (delete all nodes).
    // Complexity: O(n)
    void clear() {
    }

    int  size()  const { return count; }
    bool empty() const { return top == nullptr; }
};
