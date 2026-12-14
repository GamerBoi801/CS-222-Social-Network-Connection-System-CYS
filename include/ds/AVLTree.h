#pragma once
// =====================================================================
//  AVLTree<K, V>  -  self-balancing binary search tree
//  Owner : P3         Used by: AppState::sortedUsers (username -> id), giving the
//                     admin an alphabetical user list via in-order traversal
//  Covers: Trees, Recursion, Classes with nodes
// =====================================================================

template <typename K, typename V>
class AVLTree {
private:
    struct Node {
        K     key;
        V     value;
        int   height;   // leaf = 1, empty = 0
        Node* left;
        Node* right;
        Node(const K& k, const V& v) : key(k), value(v), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int   count;

    // ---- helpers (all recursive ones are good viva material) ----

    // TODO(P3): Return n ? n->height : 0.
    int height(Node* n) const { return 0; }

    // TODO(P3): height(left) - height(right).
    int balanceFactor(Node* n) const { return 0; }

    // TODO(P3): n->height = 1 + max(height(left), height(right)).
    void updateHeight(Node* n) {
    }

    // TODO(P3): Right rotation around y. Return the new subtree root (y->left).
    //         y            x
    //        / \          / \     (diagram)
    //       x   C  ==>   A   y
    //      / \              / \   (diagram)
    //     A   B            B   C
    // Complexity: O(1)
    Node* rotateRight(Node* y) {
        return y;
    }

    // TODO(P3): Mirror of rotateRight. Return the new subtree root.
    // Complexity: O(1)
    Node* rotateLeft(Node* x) {
        return x;
    }

    // TODO(P3): updateHeight(n), then fix the 4 cases using balanceFactor:
    //           LL -> rotateRight, RR -> rotateLeft,
    //           LR -> rotateLeft(n->left) then rotateRight(n),
    //           RL -> rotateRight(n->right) then rotateLeft(n).
    // Complexity: O(1)
    Node* rebalance(Node* n) {
        return n;
    }

    // TODO(P3): Recursive BST insert. Update the value if the key already exists
    //           (don't increment count). Return rebalance(node).
    // Complexity: O(log n)
    Node* insertRec(Node* node, const K& key, const V& value) {
        return node;
    }

    // TODO(P3): Recursive BST delete (0 / 1 / 2 children; for 2 children use the
    //           in-order successor = minNode(right)). Return rebalance(node).
    // Complexity: O(log n)
    Node* removeRec(Node* node, const K& key, bool& removed) {
        return node;
    }

    // TODO(P3): Leftmost node of the subtree.
    Node* minNode(Node* node) const {
        return node;
    }

    // TODO(P3): left -> visit -> right, calling fn(key, value).
    // Complexity: O(n)
    template <typename Fn>
    void inorderRec(Node* node, Fn& fn) const {
    }

    // TODO(P3): Post-order delete of every node.
    void destroyRec(Node* node) {
    }

public:
    AVLTree() : root(nullptr), count(0) {}
    ~AVLTree() { destroyRec(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // TODO(P3): root = insertRec(root, key, value).
    void insert(const K& key, const V& value) {
    }

    // TODO(P3): root = removeRec(root, key, removed); return removed.
    bool remove(const K& key) {
        return false;
    }

    // TODO(P3): Iterative or recursive BST search. Copy value to `out` if found.
    // Complexity: O(log n)
    bool find(const K& key, V& out) const {
        return false;
    }

    bool contains(const K& key) const { V tmp; return find(key, tmp); }

    // Visit all entries in sorted key order.
    template <typename Fn>
    void inorder(Fn fn) const { inorderRec(root, fn); }

    int  treeHeight() const { return height(root); }
    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
