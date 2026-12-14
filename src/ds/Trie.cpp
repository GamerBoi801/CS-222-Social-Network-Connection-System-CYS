// Trie implementation  -  Owner: P3
#include "ds/Trie.h"

// Done: every child starts as nullptr.
Trie::TrieNode::TrieNode() : isEnd(false) {
    for (int i = 0; i < ALPHABET; i++) children[i] = nullptr;
}

Trie::Trie() : root(new TrieNode()), wordCount(0) {}

Trie::~Trie() { destroyRec(root); }

// TODO(P3): Map 'a'-'z' -> 0-25, '0'-'9' -> 26-35, '_' -> 36, '.' -> 37, anything else -> -1.
// Complexity: O(1)
int Trie::charToIndex(char c) {
    return -1;
}

// TODO(P3): Inverse of charToIndex.
char Trie::indexToChar(int i) {
    return '?';
}

// TODO(P3): Walk/create nodes for each char; mark the last node isEnd.
//           Return false if the word has an invalid char or already exists.
// Complexity: O(L)
bool Trie::insert(const std::string& word) {
    return false;
}

// TODO(P3): Walk the nodes; return true only if all chars exist AND the last node isEnd.
// Complexity: O(L)
bool Trie::contains(const std::string& word) const {
    return false;
}

// TODO(P3): Recursive delete. At depth == word.size(): unmark isEnd (set removed = true).
//           On the way back up, delete a child node if it has no children and isn't an end.
//           Return true if THIS node can now be deleted by its parent.
// Complexity: O(L)
bool Trie::removeRec(TrieNode* node, const std::string& word, int depth, bool& removed) {
    return false;
}

// TODO(P3): bool removed = false; removeRec(root, word, 0, removed); update wordCount.
bool Trie::remove(const std::string& word) {
    return false;
}

// TODO(P3): Recursive DFS from `node`. If node->isEnd, push `current` into out.
//           For each child i: current.push_back(indexToChar(i)); recurse; current.pop_back().
//           Stop once out.size() == limit. Children are visited in order, so results come out alphabetical.
// Complexity: O(total characters in the subtree), capped by limit
void Trie::collectRec(TrieNode* node, std::string& current, DynamicArray<std::string>& out, int limit) const {
}

// TODO(P3): Walk down to the node for `prefix` (lowercase it first). If not found, return.
//           Then collectRec from that node with current = prefix.
// Complexity: O(L + output)
void Trie::autocomplete(const std::string& prefix, DynamicArray<std::string>& out, int limit) const {
}

// TODO(P3): Post-order: destroy every child, then delete node. (null-safe)
void Trie::destroyRec(TrieNode* node) {
}
