#pragma once
// =====================================================================
//  CircularLinkedList<T>
//  Owner : P2         Used by: AppState::featuredUsers ("Featured user" carousel
//                     on the home screen: each visit shows the next user, then wraps around)
//  Covers: Linked Lists (circular), Classes with nodes
// =====================================================================

template <typename T>
class CircularLinkedList {
public:
    struct Node {
        T     data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };

private:
    Node* tail;     // tail->next is the head; keeping tail gives O(1) insert at both ends
    Node* cursor;   // current position of the carousel
    int   count;

public:
    CircularLinkedList() : tail(nullptr), cursor(nullptr), count(0) {}
    ~CircularLinkedList() { clear(); }
    CircularLinkedList(const CircularLinkedList&) = delete;
    CircularLinkedList& operator=(const CircularLinkedList&) = delete;

    // TODO(P2): Insert after tail and make the new node the tail.
    //           Empty list: the node points to itself. If cursor is null, set it.
    // Complexity: O(1)
    void insert(const T& value) {
    }

    // TODO(P2): Remove the first node with data == value. Handle: single node,
    //           removing tail, and the cursor pointing at the removed node.
    // Complexity: O(n)
    bool remove(const T& value) {
        return false;
    }

    // TODO(P2): Return true if value is in the ring (stop after one full loop!).
    // Complexity: O(n)
    bool contains(const T& value) const {
        return false;
    }

    // TODO(P2): Return the cursor's data, then move the cursor one step forward.
    //           Return T{} if empty.
    // Complexity: O(1)
    T next() {
        return T{};
    }

    // TODO(P2): Delete all nodes. Careful: the list is a ring. Break it first.
    // Complexity: O(n)
    void clear() {
    }

    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
