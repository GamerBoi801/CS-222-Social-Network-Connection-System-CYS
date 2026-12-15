#pragma once
// =====================================================================
//  HashMap<K, V>  -  hash table with separate chaining
//  Owner : P2         Used by: AppState::usernameIndex (username -> id),
//                     Graph::mutualFriends / suggestFriends (counting)
//  Covers: Hash Maps, Classes with nodes
// =====================================================================
#include <string>

// FNV-1a 64-bit hash: XOR each byte in, then multiply by the FNV prime.
// The multiply spreads every input bit across the whole 64-bit value, so
// similar strings ("user1", "user2") land in very different buckets.
// Complexity: O(L), where L = string length
inline unsigned long long hashKey(const std::string& key) {
    unsigned long long hash = 14695981039346656037ULL;
    for (char c : key) {
        hash ^= (unsigned char)c;
        hash *= 1099511628211ULL;
    }
    return hash;
}

// Integer hash: Knuth's multiplicative method. Consecutive ids (0, 1, 2, ...)
// get scattered instead of all falling into neighbouring buckets.
// Complexity: O(1)
inline unsigned long long hashKey(int key) {
    return (unsigned long long)(unsigned int)key * 2654435761ULL;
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

    // Complexity: O(1) (O(L) for strings)
    int indexFor(const K& key) const {
        return (int)(hashKey(key) % (unsigned long long)bucketCount);
    }

    // Allocate a bigger bucket array and MOVE every existing entry into it
    // (relinking nodes, no copies). Indices change because they depend on bucketCount.
    // Complexity: O(n)
    void rehash(int newBucketCount) {
        Entry** old      = buckets;
        int     oldCount = bucketCount;

        buckets     = new Entry*[newBucketCount];
        bucketCount = newBucketCount;
        for (int i = 0; i < bucketCount; i++) buckets[i] = nullptr;

        for (int i = 0; i < oldCount; i++) {
            Entry* e = old[i];
            while (e != nullptr) {
                Entry* next = e->next;
                int idx = indexFor(e->key);
                e->next = buckets[idx];
                buckets[idx] = e;
                e = next;
            }
        }
        delete[] old;
    }

public:
    // Allocate `initialBuckets` empty chains.
    explicit HashMap(int initialBuckets = 16) : buckets(nullptr), bucketCount(initialBuckets), count(0) {
        if (bucketCount < 1) bucketCount = 16;
        buckets = new Entry*[bucketCount];
        for (int i = 0; i < bucketCount; i++) buckets[i] = nullptr;
    }

    // Free every entry in every chain, then the bucket array.
    ~HashMap() {
        clear();
        delete[] buckets;
    }

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    // Update if present; otherwise push a new Entry at the chain head.
    // Load factor > 0.75 -> double the buckets so chains stay short.
    // Complexity: O(1) average, O(n) worst
    void put(const K& key, const V& value) {
        int idx = indexFor(key);
        for (Entry* e = buckets[idx]; e != nullptr; e = e->next) {
            if (e->key == key) { e->value = value; return; }
        }
        Entry* fresh = new Entry(key, value);
        fresh->next  = buckets[idx];
        buckets[idx] = fresh;
        count++;
        if (count * 4 > bucketCount * 3) rehash(bucketCount * 2);   // count / buckets > 0.75 without floats
    }

    // If found, copy the value into `out` and return true.
    // Complexity: O(1) average
    bool get(const K& key, V& out) const {
        for (Entry* e = buckets[indexFor(key)]; e != nullptr; e = e->next) {
            if (e->key == key) { out = e->value; return true; }
        }
        return false;
    }

    // Complexity: O(1) average
    bool contains(const K& key) const {
        for (Entry* e = buckets[indexFor(key)]; e != nullptr; e = e->next)
            if (e->key == key) return true;
        return false;
    }

    // Unlink and delete the entry with this key. Returns true if removed.
    // Complexity: O(1) average
    bool remove(const K& key) {
        int idx = indexFor(key);
        Entry* prev = nullptr;
        for (Entry* e = buckets[idx]; e != nullptr; prev = e, e = e->next) {
            if (e->key == key) {
                if (prev == nullptr) buckets[idx] = e->next;
                else                 prev->next   = e->next;
                delete e;
                count--;
                return true;
            }
        }
        return false;
    }

    // Call fn(key, value) for every entry (order doesn't matter).
    // Complexity: O(n + buckets)
    template <typename Fn>
    void forEach(Fn fn) const {
        for (int i = 0; i < bucketCount; i++)
            for (Entry* e = buckets[i]; e != nullptr; e = e->next) fn(e->key, e->value);
    }

    // Delete all entries but keep the bucket array.
    // Complexity: O(n + buckets)
    void clear() {
        for (int i = 0; i < bucketCount; i++) {
            Entry* e = buckets[i];
            while (e != nullptr) {
                Entry* next = e->next;
                delete e;
                e = next;
            }
            buckets[i] = nullptr;
        }
        count = 0;
    }

    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};
