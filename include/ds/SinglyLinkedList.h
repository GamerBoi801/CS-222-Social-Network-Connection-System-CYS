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

    // New node becomes the head. If the list was empty it is also the tail.
    // Complexity: O(1)
    void pushFront(const T& value) {
        Node* n = new Node(value);
        n->next = head;
        head = n;
        if (tail == nullptr) tail = n;
        count++;
    }

    // New node goes after the tail. If the list was empty it is also the head.
    // Complexity: O(1) thanks to the tail pointer
    void pushBack(const T& value) {
        Node* n = new Node(value);
        if (tail == nullptr) {
            head = tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        count++;
    }

    // Remove the head node. Returns false if the list is empty.
    // Complexity: O(1)
    bool popFront() {
        if (head == nullptr) return false;
        Node* old = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;   // list became empty
        delete old;
        count--;
        return true;
    }

    // Remove the FIRST node whose data == value. We walk with a `prev` pointer because
    // in a singly linked list we can only unlink a node from its predecessor.
    // Complexity: O(n)
    bool remove(const T& value) {
        Node* prev = nullptr;
        Node* cur  = head;
        while (cur != nullptr && !(cur->data == value)) {
            prev = cur;
            cur  = cur->next;
        }
        if (cur == nullptr) return false;              // not found
        if (prev == nullptr) head = cur->next;         // removing the head
        else                 prev->next = cur->next;
        if (cur == tail) tail = prev;                  // removing the tail
        delete cur;
        count--;
        return true;
    }

    // Complexity: O(n)
    bool contains(const T& value) const {
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    // Call fn(data) for every node from head to tail.
    // Usage: list.forEach([&](const int& x) { ... });
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
        for (Node* cur = head; cur != nullptr; cur = cur->next) fn(cur->data);
    }

    // Delete every node and reset head, tail and count.
    // Complexity: O(n)
    void clear() {
        while (head != nullptr) {
            Node* next = head->next;   // save next BEFORE deleting
            delete head;
            head = next;
        }
        tail  = nullptr;
        count = 0;
    }

    Node* getHead() const { return head; }
    int   size()  const { return count; }
    bool  empty() const { return count == 0; }
};
