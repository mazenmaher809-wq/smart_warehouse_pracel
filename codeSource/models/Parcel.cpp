#include "Parcel.h"
#include <ctime>

// Default constructor: initializes default field values.
// Time Complexity: O(1)
Parcel::Parcel()
    : id(-1), priority(0), destination(""), status(Status::ORDERED), deliveryEta(0) {}

// Parameterized constructor: initializes parcel as a new ORDERED parcel and records the first event.
// Time Complexity: O(m), where m is the length of dest.
Parcel::Parcel(int id, int priority, const std::string& dest)
    : id(id), priority(priority), destination(dest), status(Status::ORDERED), deliveryEta(0) {
    history.push_back({Status::ORDERED, static_cast<long long>(std::time(nullptr))});
}

// Changes status and appends a timestamped event to the tracking history.
// Time Complexity: O(1) amortized
void Parcel::setStatus(Status s) {
    status = s;
    history.push_back({s, static_cast<long long>(std::time(nullptr))});
}

// Formats the estimated delivery time in local time.
// Time Complexity: O(1)
std::string Parcel::etaToString() const {
    if (deliveryEta <= 0) {
        return "";
    }
    std::time_t t = static_cast<std::time_t>(deliveryEta);
    std::tm tmv{};
#ifdef _WIN32
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tmv);
    return buf;
}

// Converts the Status enum to its string representation.
// Time Complexity: O(1)
std::string Parcel::statusToString() const {
    switch (status) {
        case Status::ORDERED:
            return "ORDERED";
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