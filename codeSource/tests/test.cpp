#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include "../models/Parcel.h"
#include "../data_structures/HashTable.h"
#include "../data_structures/MinHeap.h"
#include "../data_structures/DoublyLinkedList.h"
#include "../services/WarehouseManager.h"

// Helper to capture std::cout output of DoublyLinkedList display methods.
// Time Complexity: O(n)
static std::string captureDisplay(const DoublyLinkedList& list, bool reverse) {
    std::ostringstream oss;
    std::streambuf* oldBuf = std::cout.rdbuf(oss.rdbuf());
    if (reverse) {
        list.displayReverse();
    } else {
        list.display();
    }
    std::cout.rdbuf(oldBuf);
    return oss.str();
}

// Tests HashTable insert, find, duplicate rejection, remove, resize, and copy safety.
// Time Complexity: O(N) for N=200 items inserted/verified
static void testHashTable() {
    HashTable ht;
    assert(ht.size() == 0);

    Parcel p1(101, 2, "New York");
    Parcel p2(102, 1, "Boston");
    assert(ht.insert(p1) == true);
    assert(ht.insert(p2) == true);
    assert(ht.size() == 2);

    // Duplicate ID must return false
    Parcel dup(101, 5, "Chicago");
    assert(ht.insert(dup) == false);
    assert(ht.size() == 2);

    // Find existing and non-existing
    Parcel* found = ht.find(101);
    assert(found != nullptr);
    assert(found->destination == "New York");
    assert(ht.find(999) == nullptr);

    // Remove existing and non-existing
    assert(ht.remove(101) == true);
    assert(ht.find(101) == nullptr);
    assert(ht.size() == 1);
    assert(ht.remove(101) == false);

    // Resize stress test with many items
    for (int i = 1000; i < 1200; ++i) {
        assert(ht.insert(Parcel(i, i % 10, "City")) == true);
    }
    assert(ht.size() == 201);
    for (int i = 1000; i < 1200; ++i) {
        Parcel* p = ht.find(i);
        assert(p != nullptr);
        assert(p->id == i);
    }

    // Copy constructor and copy assignment safety
    HashTable copyHt(ht);
    assert(copyHt.size() == 201);
    assert(copyHt.remove(1000) == true);
    assert(copyHt.find(1000) == nullptr);
    assert(ht.find(1000) != nullptr);

    HashTable assignedHt;
    assignedHt = ht;
    assert(assignedHt.size() == 201);
    assert(assignedHt.find(1199) != nullptr);
}

// Tests MinHeap priority ordering (lowest number = highest priority) and empty pop safety.
// Time Complexity: O(n log n)
static void testMinHeap() {
    MinHeap heap;
    assert(heap.empty() == true);
    assert(heap.size() == 0);

    // Empty pop should safely return default Parcel without crashing
    Parcel emptyPop = heap.pop();
    assert(emptyPop.id == -1);
    assert(heap.empty() == true);

    heap.push(Parcel(1, 5, "Low"));
    heap.push(Parcel(2, 1, "Urgent"));
    heap.push(Parcel(3, 3, "Medium"));
    heap.push(Parcel(4, 2, "High"));
    assert(heap.size() == 4);
    assert(heap.empty() == false);

    assert(heap.pop().id == 2); // priority 1
    assert(heap.pop().id == 4); // priority 2
    assert(heap.pop().id == 3); // priority 3
    assert(heap.pop().id == 1); // priority 5
    assert(heap.empty() == true);
    assert(heap.size() == 0);
}

// Tests DoublyLinkedList pushBack, remove (head/middle/tail/missing), and display formatting.
// Time Complexity: O(n)
static void testDoublyLinkedList() {
    DoublyLinkedList list;
    assert(list.empty() == true);
    assert(captureDisplay(list, false) == "No active shipments.\n");
    assert(captureDisplay(list, true) == "No active shipments.\n");

    list.pushBack(3);
    list.pushBack(5);
    list.pushBack(7);
    assert(list.empty() == false);
    assert(captureDisplay(list, false) == "3 <-> 5 <-> 7 <-> END\n");
    assert(captureDisplay(list, true) == "7 <-> 5 <-> 3 <-> END\n");

    // Remove middle
    assert(list.remove(5) == true);
    assert(captureDisplay(list, false) == "3 <-> 7 <-> END\n");

    // Remove head
    assert(list.remove(3) == true);
    assert(captureDisplay(list, false) == "7 <-> END\n");

    // Remove non-existent
    assert(list.remove(99) == false);

    // Remove tail (last remaining node)
    assert(list.remove(7) == true);
    assert(list.empty() == true);
    assert(captureDisplay(list, false) == "No active shipments.\n");
}

// Tests WarehouseManager end-to-end workflow: add, duplicate, dispatch by priority, and deliver.
// Time Complexity: O(n log n)
static void testWarehouseManager() {
    WarehouseManager wm;
    assert(wm.pendingCount() == 0);
    assert(wm.dispatchNext() == false);

    assert(wm.addParcel(10, 4, "Seattle") == true);
    assert(wm.addParcel(20, 1, "Austin") == true);
    assert(wm.addParcel(30, 2, "Denver") == true);
    assert(wm.addParcel(20, 3, "Duplicate") == false);

    // New parcels start as normal orders: not queued, cannot be dispatched yet
    assert(wm.pendingCount() == 0);
    assert(wm.findParcel(20)->status == Status::ORDERED);
    assert(wm.dispatchNext() == false);

    // Advance through ORDERED -> ARRIVED -> SORTED -> READY
    assert(wm.advanceStatus(999) == false);
    for (int id : {10, 20, 30}) {
        assert(wm.advanceStatus(id) == true);
        assert(wm.findParcel(id)->status == Status::ARRIVED);
        assert(wm.advanceStatus(id) == true);
        assert(wm.findParcel(id)->status == Status::SORTED);
        assert(wm.pendingCount() < 3);
        assert(wm.advanceStatus(id) == true);
        assert(wm.findParcel(id)->status == Status::READY);
        assert(wm.advanceStatus(id) == false); // READY cannot advance further
    }
    assert(wm.pendingCount() == 3);

    // Cannot mark delivered before dispatch
    assert(wm.markDelivered(20) == false);

    // Dispatch highest priority (ID 20, priority 1)
    assert(wm.dispatchNext() == true);
    assert(wm.pendingCount() == 2);
    Parcel* p20 = wm.findParcel(20);
    assert(p20 != nullptr && p20->status == Status::OUT_FOR_DELIVERY);
    assert(p20->deliveryEta > 0);   // delivery time is set on dispatch

    // Dispatch next highest priority (ID 30, priority 2)
    assert(wm.dispatchNext() == true);
    assert(wm.pendingCount() == 1);
    Parcel* p30 = wm.findParcel(30);
    assert(p30 != nullptr && p30->status == Status::OUT_FOR_DELIVERY);

    // Mark ID 20 as delivered
    assert(wm.markDelivered(20) == true);
    assert(p20->status == Status::DELIVERED);
    // Cannot mark delivered twice
    assert(wm.markDelivered(20) == false);

    // Dispatch remaining parcel (ID 10) and deliver both remaining active parcels
    assert(wm.dispatchNext() == true);
    assert(wm.pendingCount() == 0);
    assert(wm.markDelivered(30) == true);
    assert(wm.markDelivered(10) == true);
    assert(wm.findParcel(10)->status == Status::DELIVERED);

    // Tracking history: ORDERED, ARRIVED, SORTED, READY, OUT_FOR_DELIVERY, DELIVERED
    const Parcel* h = wm.findParcel(20);
    assert(h->history.size() == 6);
    assert(h->history.front().status == Status::ORDERED);
    assert(h->history.back().status == Status::DELIVERED);
}

// Entry point for the automated test suite.
// Time Complexity: O(N) overall across all unit tests.
int main() {
    testHashTable();
    testMinHeap();
    testDoublyLinkedList();
    testWarehouseManager();

    std::cout << "All tests passed\n";
    return 0;
}