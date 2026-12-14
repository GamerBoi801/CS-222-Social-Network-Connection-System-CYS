#pragma once
// =====================================================================
//  Trie  -  prefix tree over usernames, for autocomplete search
//  Owner : P3         Used by: Search::autocomplete
//  Covers: Trees, Recursion, Classes with nodes
//  Alphabet: a-z (0-25), 0-9 (26-35), '_' (36), '.' (37). Usernames are lowercase.
// =====================================================================
#include <string>
#include "ds/DynamicArray.h"

class Trie {
public:
    static const int ALPHABET = 38;

private:
    struct TrieNode {
        TrieNode* children[ALPHABET];
        bool      isEnd;
        TrieNode();
    };

    TrieNode* root;
    int       wordCount;

    static int  charToIndex(char c);   // -1 if not allowed
    static char indexToChar(int i);

    bool removeRec(TrieNode* node, const std::string& word, int depth, bool& removed);
    void collectRec(TrieNode* node, std::string& current, DynamicArray<std::string>& out, int limit) const;
    void destroyRec(TrieNode* node);

public:
    Trie();
    ~Trie();
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    bool insert(const std::string& word);
    bool remove(const std::string& word);
    bool contains(const std::string& word) const;
    void autocomplete(const std::string& prefix, DynamicArray<std::string>& out, int limit) const;

    int size() const { return wordCount; }
};
