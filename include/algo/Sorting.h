#pragma once
// =====================================================================
//  Sorting algorithms on DynamicArray<T>
//  Owner : P3         Used by: Feed ordering, Admin listings, sorting benchmark
//  Covers: Sorting Algorithms, Recursion (merge/quick), Time Complexity Analysis
//
//  Every function takes a comparator: cmp(a, b) == true  =>  a should come BEFORE b.
//  Example:  Sorting::mergeSort(ids, [&](int a, int b){ return likes[a] > likes[b]; });
// =====================================================================
#include "ds/DynamicArray.h"

namespace Sorting {

// TODO(P3): Classic bubble sort with an early-exit flag (stop if a pass makes no swaps).
// Complexity: O(n^2) worst/avg, O(n) best (already sorted). Stable.
template <typename T, typename Compare>
void bubbleSort(DynamicArray<T>& arr, Compare cmp) {
}

// TODO(P3): Insertion sort. Great for nearly-sorted data (e.g. a feed with one new post).
// Complexity: O(n^2) worst, O(n) best. Stable.
template <typename T, typename Compare>
void insertionSort(DynamicArray<T>& arr, Compare cmp) {
}

// TODO(P3): Merge arr[lo..mid] and arr[mid+1..hi] using a temporary DynamicArray.
//           Use !cmp(right, left) when choosing, so equal items keep their order (stable).
// Complexity: O(n)
template <typename T, typename Compare>
void merge(DynamicArray<T>& arr, int lo, int mid, int hi, Compare& cmp) {
}

// TODO(P3): Recursive: if lo < hi -> sort left half, sort right half, merge.
// Complexity: O(n log n) always. Stable. O(n) extra space.
template <typename T, typename Compare>
void mergeSortRec(DynamicArray<T>& arr, int lo, int hi, Compare& cmp) {
}

template <typename T, typename Compare>
void mergeSort(DynamicArray<T>& arr, Compare cmp) {
    if (arr.size() > 1) mergeSortRec(arr, 0, arr.size() - 1, cmp);
}

// TODO(P3): Lomuto partition with pivot = arr[hi]. Return the pivot's final index.
// Complexity: O(n)
template <typename T, typename Compare>
int partition(DynamicArray<T>& arr, int lo, int hi, Compare& cmp) {
    return lo;
}

// TODO(P3): Recursive quicksort: p = partition(...); sort lo..p-1 and p+1..hi.
// Complexity: O(n log n) average, O(n^2) worst (already-sorted input + last pivot). Not stable.
template <typename T, typename Compare>
void quickSortRec(DynamicArray<T>& arr, int lo, int hi, Compare& cmp) {
}

template <typename T, typename Compare>
void quickSort(DynamicArray<T>& arr, Compare cmp) {
    if (arr.size() > 1) quickSortRec(arr, 0, arr.size() - 1, cmp);
}

} // namespace Sorting
