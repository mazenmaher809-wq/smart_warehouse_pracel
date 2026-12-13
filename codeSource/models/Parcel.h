#pragma once

#include <string>

/**
 * Represents the lifecycle stages of a parcel in the warehouse.
 */
enum class Status {
    ARRIVED,
    SORTED,
    READY,
    OUT_FOR_DELIVERY,
    DELIVERED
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
};