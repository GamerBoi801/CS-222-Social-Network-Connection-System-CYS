#pragma once
// =====================================================================
//  HashMap<K, V>  -  hash table with separate chaining
//  Owner : P2         Used by: AppState::usernameIndex (username -> id),
//                     Graph::mutualFriends / suggestFriends (counting)
//  Covers: Hash Maps, Classes with nodes
// =====================================================================
#include <string>

// TODO(P2): FNV-1a 64-bit hash.
//   hash = 14695981039346656037ULL;
//   for each byte c: hash ^= (unsigned char)c; hash *= 1099511628211ULL;
// Complexity: O(L), where L = string length
inline unsigned long long hashKey(const std::string& key) {
    return 0;
}

// TODO(P2): Integer hash. Even `return (unsigned long long)key;` works,
//           but a mixing step (e.g. key * 2654435761ULL) spreads keys better.
inline unsigned long long hashKey(int key) {
    return 0;
}

template <typename K, typename V>
class HashMap {
public:
    struct Entry {
        K      key;
        V      value;
        Entry* next;   // next entry in the same bucket (the chain)
        Entry(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

private:
    Entry** buckets;      // array of chain heads
    int     bucketCount;
    int     count;

    // TODO(P2): return (int)(hashKey(key) % bucketCount).
    // Complexity: O(1) (O(L) for strings)
    int indexFor(const K& key) const {
        return 0;
    }

    // TODO(P2): Allocate newBucketCount buckets, re-insert EVERY entry using the
    //           new bucket count, free the old bucket array (move the entries, don't copy them).
    // Complexity: O(n)
    void rehash(int newBucketCount) {
    }

public:
    // TODO(P2): Allocate `initialBuckets` buckets, all nullptr.
    explicit HashMap(int initialBuckets = 16) : buckets(nullptr), bucketCount(initialBuckets), count(0) {
    }

    // TODO(P2): Free every entry in every chain, then the bucket array.
    ~HashMap() {
    }

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    // TODO(P2): If the key exists, update its value. Otherwise push a new Entry at the
    //           chain head. If count / bucketCount > 0.75 afterwards, rehash(bucketCount * 2).
    // Complexity: O(1) average, O(n) worst
    void put(const K& key, const V& value) {
    }

    // TODO(P2): Find key. If found, copy its value into `out` and return true.
    // Complexity: O(1) average
    bool get(const K& key, V& out) const {
        return false;
    }

    // TODO(P2): Return true if key exists.
    // Complexity: O(1) average
    bool contains(const K& key) const {
        return false;
    }

    // TODO(P2): Unlink and delete the entry with this key. Return true if removed.
    // Complexity: O(1) average
    bool remove(const K& key) {
        return false;
    }

    // TODO(P2): Call fn(key, value) for every entry (order doesn't matter).
    // Complexity: O(n + buckets)
    template <typename Fn>
    void forEach(Fn fn) const {
    }

    // TODO(P2): Delete all entries but keep the bucket array.
    void clear() {
    }

    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
