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

    // Unlinks `n` from its neighbours (both directions) and deletes it.
    // Complexity: O(1)
    void unlink(Node* n) {
        if (n->prev) n->prev->next = n->next; else head = n->next;
        if (n->next) n->next->prev = n->prev; else tail = n->prev;
        delete n;
        count--;
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~DoublyLinkedList() { clear(); }
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Insert before head (link prev/next both ways).
    // Complexity: O(1)
    void pushFront(const T& value) {
        Node* n = new Node(value);
        n->next = head;
        if (head) head->prev = n; else tail = n;
        head = n;
        count++;
    }

    // Insert after tail.
    // Complexity: O(1)
    void pushBack(const T& value) {
        Node* n = new Node(value);
        n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n;
        count++;
    }

    // Remove head. Returns false if empty.
    // Complexity: O(1)
    bool popFront() {
        if (!head) return false;
        unlink(head);
        return true;
    }

    // Remove tail. Returns false if empty.
    // Complexity: O(1) (this is why we keep prev pointers)
    bool popBack() {
        if (!tail) return false;
        unlink(tail);
        return true;
    }

    // Remove the first node with data == value, relinking its neighbours.
    // Complexity: O(n)
    bool remove(const T& value) {
        for (Node* cur = head; cur; cur = cur->next) {
            if (cur->data == value) { unlink(cur); return true; }
        }
        return false;
    }

    // Complexity: O(n)
    bool contains(const T& value) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    // Head's data (T{} if empty).  Complexity: O(1)
    T front() const { return head ? head->data : T{}; }

    // Tail's data (T{} if empty).  Complexity: O(1)
    T back() const { return tail ? tail->data : T{}; }

    // Visit head -> tail, calling fn(data).
    // Complexity: O(n)
    template <typename Fn>
    void forEach(Fn fn) const {
        for (Node* cur = head; cur; cur = cur->next) fn(cur->data);
    }

    // Visit tail -> head, calling fn(data).  (e.g. "oldest posts first")
    // Complexity: O(n)
    template <typename Fn>
    void forEachReverse(Fn fn) const {
        for (Node* cur = tail; cur; cur = cur->prev) fn(cur->data);
    }

    // Delete all nodes.
    // Complexity: O(n)
    void clear() {
        while (head) {
            Node* next = head->next;
            delete head;
            head = next;
        }
        tail  = nullptr;
        count = 0;
    }

    Node* getHead() const { return head; }
    Node* getTail() const { return tail; }
    int   size()  const { return count; }
    bool  empty() const { return count == 0; }
};
