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

    // New node becomes top; it points to the old top.
    // Complexity: O(1)
    void push(const T& value) {
        Node* n = new Node(value);
        n->next = top;
        top = n;
        count++;
    }

    // Remove the top node and return its data. Throws std::underflow_error if empty.
    // Complexity: O(1)
    T pop() {
        if (top == nullptr) throw std::underflow_error("pop on empty LinkedStack");
        Node* old = top;
        T value = old->data;
        top = old->next;
        delete old;
        count--;
        return value;
    }

    // Return top's data without removing it. Throws if empty.
    // Complexity: O(1)
    T peek() const {
        if (top == nullptr) throw std::underflow_error("peek on empty LinkedStack");
        return top->data;
    }

    // Delete all nodes.
    // Complexity: O(n)
    void clear() {
        while (top != nullptr) {
            Node* next = top->next;
            delete top;
            top = next;
        }
        count = 0;
    }

    int  size()  const { return count; }
    bool empty() const { return top == nullptr; }
};
