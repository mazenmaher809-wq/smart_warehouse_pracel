#pragma once

#include <string>
#include <vector>

/**
 * Represents the lifecycle stages of a parcel in the warehouse.
 */
enum class Status {
    ORDERED,
    ARRIVED,
    SORTED,
    READY,
    OUT_FOR_DELIVERY,
    DELIVERED
};

/**
 * One entry in a parcel's tracking history (like a DHL tracking event).
 * timestamp is seconds since the Unix epoch.
 */
struct StatusEvent {
    Status status;
    long long timestamp;
};

/**
 * Represents a warehouse parcel with an identifier, scheduling priority,
 * destination address, and current delivery status.
 */
struct Parcel {
    int id;
    int priority;
    std::string destination;
    Status status;
    long long deliveryEta;              // Estimated delivery time (epoch seconds), 0 = not set yet
    std::vector<StatusEvent> history;   // Every status change with its timestamp, oldest first

    /**
     * Default constructor. Initializes an empty parcel with id -1 and ARRIVED status.
     * Time Complexity: O(1)
     */
    Parcel();

    /**
     * Parameterized constructor. Initializes a parcel with the given id, priority,
     * destination, and ARRIVED status.
     * Time Complexity: O(m), where m is the length of dest.
     */
    Parcel(int id, int priority, const std::string& dest);

    /**
     * Converts the parcel's current Status enum value to a human-readable string.
     * Time Complexity: O(1)
     */
    std::string statusToString() const;

    /**
     * Moves the parcel to a new status and records the change (with current time) in history.
     * Time Complexity: O(1) amortized
     */
    void setStatus(Status s);

    /**
     * Returns the estimated delivery time as "YYYY-MM-DD HH:MM", or "" if not set.
     * Time Complexity: O(1)
     */
    std::string etaToString() const;
};