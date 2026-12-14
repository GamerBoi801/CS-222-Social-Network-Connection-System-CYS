#pragma once
// =====================================================================
//  DoublyLinkedList<T>
//  Owner : P2         Used by: User::postIds (timeline, scroll both ways), Feed
//  Covers: Linked Lists (double), Classes with nodes
// =====================================================================

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T     data;
        Node* prev;
        Node* next;
        explicit Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int   count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~DoublyLinkedList() { clear(); }
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // TODO(P2): Insert before head (link prev/next both ways).
    // Complexity: O(1)
    void pushFront(const T& value) {
    }

    // TODO(P2): Insert after tail.
    // Complexity: O(1)
    void pushBack(const T& value) {
    }

    // TODO(P2): Remove head. Return false if empty.
    // Complexity: O(1)
    bool popFront() {
        return false;
    }

    // TODO(P2): Remove tail. Return false if empty.
    // Complexity: O(1) (this is why we keep prev pointers)
    bool popBack() {
        return false;
    }

    // TODO(P2): Remove the first node with data == value, relinking its neighbours.
    // Complexity: O(n)
    bool remove(const T& value) {
        return false;
    }

    // TODO(P2): Return true if value exists.
    // Complexity: O(n)
    bool contains(const T& value) const {
        return false;
    }

    // TODO(P2): Return head's data (T{} if empty).
    T front() const { return T{}; }

    // TODO(P2): Return tail's data (T{} if empty).
    T back() const { return T{}; }

    // TODO(P2): Visit head -> tail, calling fn(data).
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
    }

    // TODO(P2): Visit tail -> head, calling fn(data).  (e.g. "oldest posts first")
    // Complexity: O(n)
    template <typename Fn>
    void forEachReverse(Fn fn) const {
    }

    // TODO(P2): Delete all nodes.
    // Complexity: O(n)
    void clear() {
    }

    Node* getHead() const { return head; }
    Node* getTail() const { return tail; }
    int   size()  const { return count; }
    bool  empty() const { return count == 0; }
};
