#include "MinHeap.h"
#include <utility>

// Constructs an empty MinHeap.
// Time Complexity: O(1)
MinHeap::MinHeap() = default;

// Moves the element at index up the tree until min-heap property holds.
// Time Complexity: O(log n)
void MinHeap::siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].priority < heap[parent].priority) {
            std::swap(heap[index], heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

// Moves the element at index down the tree until min-heap property holds.
// Time Complexity: O(log n)
void MinHeap::siftDown(int index) {
    int n = static_cast<int>(heap.size());
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < n && heap[left].priority < heap[smallest].priority) {
            smallest = left;
        }
        if (right < n && heap[right].priority < heap[smallest].priority) {
            smallest = right;
        }

        if (smallest != index) {
            std::swap(heap[index], heap[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

// Inserts a new parcel at the end and sifts it up into position.
// Time Complexity: O(log n) amortized
void MinHeap::push(const Parcel& p) {
    heap.push_back(p);
    siftUp(static_cast<int>(heap.size()) - 1);
}

// Removes and returns the minimum-priority parcel, or a default Parcel if empty.
// Time Complexity: O(log n)
Parcel MinHeap::pop() {
    if (empty()) {
        return Parcel();
    }

    Parcel top = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if (!empty()) {
        siftDown(0);
    }
    return top;
}

// Returns true if the heap is empty.
// Time Complexity: O(1)
bool MinHeap::empty() const {
    return heap.empty();
}

// Returns the number of parcels stored in the heap.
// Time Complexity: O(1)
int MinHeap::size() const {
    return static_cast<int>(heap.size());
}

// Returns all parcels sorted by priority (lowest number first) using a copy of the heap.
// Time Complexity: O(n log n)
std::vector<Parcel> MinHeap::toSortedVector() const {
    MinHeap copy(*this);
    std::vector<Parcel> result;
    result.reserve(copy.size());
    while (!copy.empty()) {
        result.push_back(copy.pop());
    }
    return result;
}