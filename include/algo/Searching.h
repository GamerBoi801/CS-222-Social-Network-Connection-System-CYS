#pragma once
// =====================================================================
//  Searching algorithms on DynamicArray<T>
//  Owner : P3         Used by: Admin (search a sorted user array), benchmark
//  Covers: Arrays (searching), Recursion, Time Complexity Analysis
// =====================================================================
#include "ds/DynamicArray.h"

namespace Searching {

// TODO(P3): Return the first index where pred(arr[i]) is true, else -1.
// Complexity: O(n)
template <typename T, typename Pred>
int linearSearch(const DynamicArray<T>& arr, Pred pred) {
    return -1;
}

// TODO(P3): Iterative binary search on a SORTED array.
//           cmp(a, b) == true means a < b. Return the index of target, or -1.
// Complexity: O(log n)
template <typename T, typename Compare>
int binarySearch(const DynamicArray<T>& arr, const T& target, Compare cmp) {
    return -1;
}

// TODO(P3): Recursive version of the same (good viva material: compare both).
// Complexity: O(log n) time, O(log n) call stack
template <typename T, typename Compare>
int binarySearchRec(const DynamicArray<T>& arr, const T& target, int lo, int hi, Compare cmp) {
    return -1;
}

} // namespace Searching
