// Data structure tests. Every structure is instantiated here, so template code is compiled
// (templates aren't type-checked until used). Add more tests as you implement!
#include "TestUtil.h"
#include <string>
#include "ds/DynamicArray.h"
#include "ds/SinglyLinkedList.h"
#include "ds/DoublyLinkedList.h"
#include "ds/CircularLinkedList.h"
#include "ds/ArrayStack.h"
#include "ds/LinkedStack.h"
#include "ds/ArrayQueue.h"
#include "ds/LinkedQueue.h"
#include "ds/HashMap.h"
#include "ds/AVLTree.h"
#include "ds/Trie.h"
#include "ds/MaxHeap.h"
#include "algo/Sorting.h"
#include "algo/Searching.h"

TEST(dynamicArray) {   // P2
    DynamicArray<int> a;
    for (int i = 0; i < 100; i++) a.pushBack(i);
    CHECK(a.size() == 100);
    CHECK(a.size() > 0 && a[99] == 99);
    a.insertAt(0, -1);
    CHECK(a.size() > 0 && a[0] == -1);
    a.removeAt(0);
    CHECK(a.indexOf(50) == 50);
    DynamicArray<int> b = a;                  // deep copy
    CHECK(b.size() == a.size());
}

TEST(linkedLists) {    // P2
    SinglyLinkedList<int> s;
    s.pushBack(1); s.pushBack(2); s.pushFront(0);
    CHECK(s.size() == 3 && s.contains(2));
    CHECK(s.remove(1) && !s.contains(1));
    int sum = 0; s.forEach([&](const int& x) { sum += x; });
    CHECK(sum == 2);

    DoublyLinkedList<int> d;
    d.pushBack(1); d.pushBack(2); d.pushFront(0);
    CHECK(d.front() == 0 && d.back() == 2);
    CHECK(d.popBack() && d.back() == 1);

    CircularLinkedList<int> c;
    c.insert(1); c.insert(2); c.insert(3);
    CHECK(c.next() == 1 && c.next() == 2 && c.next() == 3 && c.next() == 1);   // wraps
}

TEST(stacksAndQueues) {   // P2
    ArrayStack<int> as; LinkedStack<int> ls;
    for (int i = 0; i < 10; i++) { as.push(i); ls.push(i); }
    CHECK(as.pop() == 9 && ls.pop() == 9);        // LIFO
    CHECK(as.peek() == 8 && ls.peek() == 8);

    ArrayQueue<int> aq; LinkedQueue<int> lq;
    for (int i = 0; i < 10; i++) { aq.enqueue(i); lq.enqueue(i); }
    CHECK(aq.dequeue() == 0 && lq.dequeue() == 0); // FIFO
    for (int i = 10; i < 20; i++) aq.enqueue(i);  // forces wrap-around + grow
    CHECK(aq.size() == 19 && aq.front() == 1);
    CHECK(lq.removeIf([](const int& x) { return x == 5; }) && lq.size() == 8);
}

TEST(hashMap) {   // P2
    HashMap<std::string, int> m;
    for (int i = 0; i < 1000; i++) m.put("user" + std::to_string(i), i);   // forces rehash
    int v = -1;
    CHECK(m.size() == 1000);
    CHECK(m.get("user500", v) && v == 500);
    CHECK(m.remove("user500") && !m.contains("user500"));
    m.put("user1", 42);
    CHECK(m.get("user1", v) && v == 42 && m.size() == 999);
}

TEST(avlTree) {   // P3
    AVLTree<std::string, int> t;
    const char* names[] = {"m", "c", "x", "a", "e", "z", "b", "d"};
    for (int i = 0; i < 8; i++) t.insert(names[i], i);
    CHECK(t.size() == 8 && t.contains("e"));
    std::string order;
    t.inorder([&](const std::string& k, const int&) { order += k; });
    CHECK(order == "abcdemxz");
    AVLTree<int, int> big;
    for (int i = 0; i < 1024; i++) big.insert(i, i);      // sorted input = worst case for a plain BST
    CHECK(big.treeHeight() > 0 && big.treeHeight() <= 15); // AVL stays ~1.44 log2 n
    CHECK(t.remove("c") && !t.contains("c"));
}

TEST(trie) {   // P3
    Trie tr;
    CHECK(tr.insert("ali") && tr.insert("alina") && tr.insert("ahmed") && tr.insert("sara"));
    CHECK(!tr.insert("ali"));           // duplicate
    DynamicArray<std::string> out;
    tr.autocomplete("al", out, 10);
    CHECK(out.size() == 2);
    CHECK(tr.remove("ali") && !tr.contains("ali") && tr.contains("alina"));
}

TEST(maxHeap) {   // P1
    MaxHeap<int> h;
    int vals[] = {5, 1, 9, 3, 7};
    for (int v : vals) h.push(v);
    CHECK(h.pop() == 9 && h.pop() == 7 && h.size() == 3);
}

TEST(sortingAndSearching) {   // P3
    auto lessInt = [](int a, int b) { return a < b; };
    for (int algo = 0; algo < 4; algo++) {
        DynamicArray<int> a;
        int vals[] = {5, 2, 9, 1, 5, 6, 0, 3};
        for (int v : vals) a.pushBack(v);
        if (algo == 0) Sorting::bubbleSort(a, lessInt);
        if (algo == 1) Sorting::insertionSort(a, lessInt);
        if (algo == 2) Sorting::mergeSort(a, lessInt);
        if (algo == 3) Sorting::quickSort(a, lessInt);
        bool sorted = a.size() == 8;
        for (int i = 1; sorted && i < a.size(); i++) sorted = a[i - 1] <= a[i];
        CHECK(sorted);
        if (sorted) {
            CHECK(Searching::binarySearch(a, 6, lessInt) == 6);
            CHECK(Searching::binarySearchRec(a, 6, 0, a.size() - 1, lessInt) == 6);
            CHECK(Searching::linearSearch(a, [](const int& x) { return x == 9; }) == 7);
        }
    }
}

int main() {
    RUN(dynamicArray);
    RUN(linkedLists);
    RUN(stacksAndQueues);
    RUN(hashMap);
    RUN(avlTree);
    RUN(trie);
    RUN(maxHeap);
    RUN(sortingAndSearching);
    return testSummary();
}
