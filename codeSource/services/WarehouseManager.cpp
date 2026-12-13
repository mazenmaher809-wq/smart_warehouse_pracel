#include "WarehouseManager.h"
#include <ctime>

// Registers a new ORDERED parcel in the hash table. It enters the heap only once READY.
// Time Complexity: O(1) average
bool WarehouseManager::addParcel(int id, int priority, const std::string& dest) {
    Parcel p(id, priority, dest);
    return table.insert(p);
}

// Advances a parcel through ORDERED -> ARRIVED -> SORTED -> READY.
// Becoming READY schedules it in the priority min-heap.
// Time Complexity: O(1) average, O(log n) for the heap push
bool WarehouseManager::advanceStatus(int id) {
    Parcel* stored = table.find(id);
    if (stored == nullptr) {
        return false;
    }

    switch (stored->status) {
        case Status::ORDERED:  stored->setStatus(Status::ARRIVED); return true;
        case Status::ARRIVED:  stored->setStatus(Status::SORTED);  return true;
        case Status::SORTED:
            stored->setStatus(Status::READY);
            queue.push(*stored);
            return true;
        default:
            return false;
    }
}

// Searches for a parcel by its ID.
// Time Complexity: O(1) average, O(n) worst case
Parcel* WarehouseManager::findParcel(int id) {
    return table.find(id);
}

// Dispatches the highest-priority (lowest priority number) parcel.
// Time Complexity: O(log n)
bool WarehouseManager::dispatchNext(int etaMinutes) {
    if (etaMinutes <= 0) {
        etaMinutes = 120;
    }
    if (queue.empty()) {
        return false;
    }

    Parcel next = queue.pop();
    Parcel* stored = table.find(next.id);
    if (stored == nullptr) {
        return false;
    }

    stored->setStatus(Status::OUT_FOR_DELIVERY);
    stored->deliveryEta = static_cast<long long>(std::time(nullptr)) + static_cast<long long>(etaMinutes) * 60;
    active.pushBack(stored->id);
    return true;
}

// Marks an in-transit parcel as DELIVERED and removes it from the active list.
// Time Complexity: O(k) average, where k is the number of active shipments
bool WarehouseManager::markDelivered(int id) {
    Parcel* stored = table.find(id);
    if (stored == nullptr || stored->status != Status::OUT_FOR_DELIVERY) {
        return false;
    }

    stored->setStatus(Status::DELIVERED);
    active.remove(id);
    return true;
}

// Displays active shipments from first dispatched to most recently dispatched.
// Time Complexity: O(k), where k is the number of active shipments
void WarehouseManager::showActive() const {
    active.display();
}

// Displays active shipments from most recently dispatched to first dispatched.
// Time Complexity: O(k), where k is the number of active shipments
void WarehouseManager::showActiveReverse() const {
    active.displayReverse();
}

// Returns the number of parcels awaiting dispatch.
// Time Complexity: O(1)
int WarehouseManager::pendingCount() const {
    return queue.size();
}

// Returns all parcels currently stored in the hash table.
// Time Complexity: O(n + capacity)
std::vector<Parcel> WarehouseManager::getAllParcels() const {
    return table.toVector();
}

// Returns pending parcels ordered by priority (lowest number first).
// Time Complexity: O(n log n)
std::vector<Parcel> WarehouseManager::getPendingParcels() const {
    return queue.toSortedVector();
}

// Returns active shipment IDs from first dispatched to latest.
// Time Complexity: O(k)
std::vector<int> WarehouseManager::getActiveIds() const {
    return active.toVector();
}