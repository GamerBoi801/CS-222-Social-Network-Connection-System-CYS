#pragma once
// =====================================================================
//  SinglyLinkedList<T>
//  Owner : P2         Used by: Graph (adjacency lists), Post (likedBy)
//  Covers: Linked Lists (single), Classes with nodes
// =====================================================================

template <typename T>
class SinglyLinkedList {
public:
    struct Node {
        T     data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int   count;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~SinglyLinkedList() { clear(); }

    // Copying is disabled on purpose: a shallow copy would make two lists share
    // nodes and both would delete them (double free). Pass by reference or pointer.
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // TODO(P2): Insert a new node before head. Update tail if the list was empty.
    // Complexity: O(1)
    void pushFront(const T& value) {
    }

    // TODO(P2): Insert a new node after tail. Update head if the list was empty.
    // Complexity: O(1) thanks to the tail pointer
    void pushBack(const T& value) {
    }

    // TODO(P2): Remove the head node. Return false if the list is empty.
    // Complexity: O(1)
    bool popFront() {
        return false;
    }

    // TODO(P2): Remove the FIRST node whose data == value. Fix head/tail. Return true if removed.
    // Complexity: O(n)
    bool remove(const T& value) {
        return false;
    }

    // TODO(P2): Return true if any node's data == value.
    // Complexity: O(n)
    bool contains(const T& value) const {
        return false;
    }

    // TODO(P2): Call fn(data) for every node from head to tail.
    // Usage: list.forEach([&](const int& x) { ... });
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
    }

    // TODO(P2): Delete every node and reset head, tail and count.
    // Complexity: O(n)
    void clear() {
    }

    Node* getHead() const { return head; }
    int   size()  const { return count; }
    bool  empty() const { return count == 0; }
};
