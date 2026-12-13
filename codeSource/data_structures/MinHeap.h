#pragma once

#include <vector>
#include "../models/Parcel.h"

/**
 * Manual binary Min-Heap for scheduling parcels by priority.
 * A lower priority number indicates higher scheduling priority.
 */
class MinHeap {
private:
    std::vector<Parcel> heap;

    /**
     * Restores the min-heap invariant by moving the element at index upward.
     * Time Complexity: O(log n), where n is the number of elements in the heap.
     */
    void siftUp(int index);

    /**
     * Restores the min-heap invariant by moving the element at index downward.
     * Time Complexity: O(log n), where n is the number of elements in the heap.
     */
    void siftDown(int index);

public:
    /**
     * Constructs an empty MinHeap.
     * Time Complexity: O(1)
     */
    MinHeap();

    /**
     * Inserts a parcel into the heap and restores the min-heap order.
     * Time Complexity: O(log n) amortized, where n is the number of elements.
     */
    void push(const Parcel& p);

    /**
     * Removes and returns the parcel with the highest priority (lowest priority number).
     * If the heap is empty, safely returns a default-constructed Parcel.
     * Time Complexity: O(log n), where n is the number of elements.
     */
    Parcel pop();

    /**
     * Checks whether the heap contains no parcels.
     * Time Complexity: O(1)
     */
    bool empty() const;

    /**
     * Returns the number of parcels currently in the heap.
     * Time Complexity: O(1)
     */
    int size() const;

    /**
     * Returns a priority-ordered copy of all parcels in the heap without modifying it.
     * Time Complexity: O(n log n), where n is the number of elements.
     */
    std::vector<Parcel> toSortedVector() const;
};