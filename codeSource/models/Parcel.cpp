#include "Parcel.h"

// Default constructor: initializes default field values.
// Time Complexity: O(1)
Parcel::Parcel()
    : id(-1), priority(0), destination(""), status(Status::ARRIVED) {}

// Parameterized constructor: initializes parcel with caller-supplied details and ARRIVED status.
// Time Complexity: O(m), where m is the length of dest.
Parcel::Parcel(int id, int priority, const std::string& dest)
    : id(id), priority(priority), destination(dest), status(Status::ARRIVED) {}

// Converts the Status enum to its string representation.
// Time Complexity: O(1)
std::string Parcel::statusToString() const {
    switch (status) {
        case Status::ARRIVED:
            return "ARRIVED";
        case Status::SORTED:
            return "SORTED";
        case Status::READY:
            return "READY";
        case Status::OUT_FOR_DELIVERY:
            return "OUT_FOR_DELIVERY";
        case Status::DELIVERED:
            return "DELIVERED";
        default:
            return "UNKNOWN";
    }
}