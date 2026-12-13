#pragma once

#include <string>
#include <vector>
#include "../data_structures/HashTable.h"
#include "../data_structures/MinHeap.h"
#include "../data_structures/DoublyLinkedList.h"
#include "../models/Parcel.h"

/**
 * Coordinates warehouse parcel storage, priority scheduling, and active shipment tracking.
 */
class WarehouseManager {
private:
    HashTable table;
    MinHeap queue;
    DoublyLinkedList active;

public:
    /**
     * Registers a new parcel, marks it sorted/ready for dispatch, and schedules it.
     * Returns false if a parcel with the same ID already exists.
     * Time Complexity: O(log n) average amortized (HashTable insert O(1) avg + MinHeap push O(log n)).
     */
    bool addParcel(int id, int priority, const std::string& dest);

    /**
     * Looks up a parcel by ID in the hash table. Returns nullptr if not found.
     * Time Complexity: O(1) average, O(n) worst case.
     */
    Parcel* findParcel(int id);

    /**
     * Pops the highest-priority pending parcel from the heap, updates its status to
     * OUT_FOR_DELIVERY, and appends its ID to the active shipments list.
     * Returns false if there are no pending parcels.
     * Time Complexity: O(log n), where n is the number of pending parcels.
     */
    bool dispatchNext();

    /**
     * Marks an OUT_FOR_DELIVERY parcel as DELIVERED and removes it from active shipments.
     * Returns false if the parcel does not exist or is not OUT_FOR_DELIVERY.
     * Time Complexity: O(k) where k is the number of active shipments (O(1) avg lookup + O(k) list removal).
     */
    bool markDelivered(int id);

    /**
     * Displays all active shipment IDs in forward order (first -> last).
     * Time Complexity: O(k), where k is the number of active shipments.
     */
    void showActive() const;

    /**
     * Displays all active shipment IDs in reverse order (last -> first).
     * Time Complexity: O(k), where k is the number of active shipments.
     */
    void showActiveReverse() const;

    /**
     * Returns the number of parcels currently waiting in the dispatch queue.
     * Time Complexity: O(1)
     */
    int pendingCount() const;

    /**
     * Returns all registered parcels from the hash table.
     * Time Complexity: O(n + capacity)
     */
    std::vector<Parcel> getAllParcels() const;

    /**
     * Returns pending parcels ordered by scheduling priority.
     * Time Complexity: O(n log n)
     */
    std::vector<Parcel> getPendingParcels() const;

    /**
     * Returns active shipment IDs in dispatch order.
     * Time Complexity: O(k)
     */
    std::vector<int> getActiveIds() const;
};