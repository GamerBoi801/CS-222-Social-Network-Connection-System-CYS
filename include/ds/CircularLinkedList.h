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

    // Insert after tail and make the new node the tail.
    // Empty list: the single node points to itself.
    // Complexity: O(1)
    void insert(const T& value) {
        Node* n = new Node(value);
        if (tail == nullptr) {
            n->next = n;
        } else {
            n->next    = tail->next;   // new node points at the head
            tail->next = n;
        }
        tail = n;
        if (cursor == nullptr) cursor = n;
        count++;
    }

    // Remove the first node with data == value. Handles: single node,
    // removing the tail, and the cursor pointing at the removed node.
    // Complexity: O(n)
    bool remove(const T& value) {
        if (tail == nullptr) return false;
        Node* prev = tail;
        Node* cur  = tail->next;       // start at head
        for (int i = 0; i < count; i++) {
            if (cur->data == value) {
                if (count == 1) {
                    tail = cursor = nullptr;
                } else {
                    prev->next = cur->next;
                    if (cur == tail)   tail   = prev;
                    if (cur == cursor) cursor = cur->next;   // carousel moves on to the next user
                }
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur  = cur->next;
        }
        return false;
    }

    // There is no nullptr at the end of a ring, so we count steps instead
    // of looping "until null" (which would never stop).
    // Complexity: O(n)
    bool contains(const T& value) const {
        if (tail == nullptr) return false;
        Node* cur = tail->next;
        for (int i = 0; i < count; i++, cur = cur->next)
            if (cur->data == value) return true;
        return false;
    }

    // Return the cursor's data, then move the cursor one step forward. T{} if empty.
    // Complexity: O(1)
    T next() {
        if (cursor == nullptr) return T{};
        T value = cursor->data;
        cursor  = cursor->next;
        return value;
    }

    // Delete all nodes. Break the ring first, then it's an ordinary list ending in nullptr.
    // Complexity: O(n)
    void clear() {
        if (tail != nullptr) {
            Node* cur  = tail->next;
            tail->next = nullptr;      // break the ring
            while (cur != nullptr) {
                Node* next = cur->next;
                delete cur;
                cur = next;
            }
        }
        tail = cursor = nullptr;
        count = 0;
    }

    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
