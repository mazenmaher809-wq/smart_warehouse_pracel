#include "HashTable.h"

// Constructs a linked node storing a parcel.
// Time Complexity: O(1)
HashTable::Node::Node(const Parcel& p)
    : data(p), next(nullptr) {}

// Checks whether n is prime using trial division.
// Time Complexity: O(sqrt(n))
bool HashTable::isPrime(int n) {
    if (n <= 1) {
        return false;
    }
    if (n <= 3) {
        return true;
    }
    if (n % 2 == 0 || n % 3 == 0) {
        return false;
    }
    for (int i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

// Finds the smallest prime >= n.
// Time Complexity: O(sqrt(n)) on average
int HashTable::nextPrime(int n) {
    if (n <= 2) {
        return 2;
    }
    int candidate = (n % 2 == 0) ? n + 1 : n;
    while (!isPrime(candidate)) {
        candidate += 2;
    }
    return candidate;
}

// Mixes integer bits and maps to a valid bucket index.
// Time Complexity: O(1)
int HashTable::hash(int id) const {
    unsigned int h = static_cast<unsigned int>(id);
    h ^= h >> 16;
    h *= 0x45d9f3bu;
    h ^= h >> 16;
    return static_cast<int>(h % static_cast<unsigned int>(capacity));
}

// Initializes the hash table with a prime bucket count >= 17.
// Time Complexity: O(capacity)
HashTable::HashTable(int initialCapacity)
    : buckets(nullptr),
      capacity(nextPrime(initialCapacity < 17 ? 17 : initialCapacity)),
      count(0) {
    buckets = new Node*[capacity];
    for (int i = 0; i < capacity; ++i) {
        buckets[i] = nullptr;
    }
}

// Destructor: releases all chain nodes and the bucket array.
// Time Complexity: O(n + capacity)
HashTable::~HashTable() {
    clear();
    delete[] buckets;
    buckets = nullptr;
}

// Copy constructor: creates an independent deep copy of another HashTable.
// Time Complexity: O(n + capacity)
HashTable::HashTable(const HashTable& other)
    : buckets(new Node*[other.capacity]),
      capacity(other.capacity),
      count(other.count) {
    for (int i = 0; i < capacity; ++i) {
        buckets[i] = nullptr;
        Node* src = other.buckets[i];
        Node* tail = nullptr;
        while (src != nullptr) {
            Node* copyNode = new Node(src->data);
            if (buckets[i] == nullptr) {
                buckets[i] = copyNode;
            } else {
                tail->next = copyNode;
            }
            tail = copyNode;
            src = src->next;
        }
    }
}

// Copy assignment operator: clears current data and deep-copies from other.
// Time Complexity: O(n + m + capacity)
HashTable& HashTable::operator=(const HashTable& other) {
    if (this == &other) {
        return *this;
    }

    clear();
    delete[] buckets;

    capacity = other.capacity;
    count = other.count;
    buckets = new Node*[capacity];

    for (int i = 0; i < capacity; ++i) {
        buckets[i] = nullptr;
        Node* src = other.buckets[i];
        Node* tail = nullptr;
        while (src != nullptr) {
            Node* copyNode = new Node(src->data);
            if (buckets[i] == nullptr) {
                buckets[i] = copyNode;
            } else {
                tail->next = copyNode;
            }
            tail = copyNode;
            src = src->next;
        }
    }

    return *this;
}

// Deletes all chain nodes in every bucket without deleting the bucket array itself.
// Time Complexity: O(n + capacity)
void HashTable::clear() {
    for (int i = 0; i < capacity; ++i) {
        Node* curr = buckets[i];
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        buckets[i] = nullptr;
    }
    count = 0;
}

// Rehashes all existing nodes into a new bucket array of size nextPrime(newCapacity).
// Time Complexity: O(n + capacity)
void HashTable::resize(int newCapacity) {
    int oldCapacity = capacity;
    Node** oldBuckets = buckets;

    capacity = nextPrime(newCapacity);
    buckets = new Node*[capacity];
    for (int i = 0; i < capacity; ++i) {
        buckets[i] = nullptr;
    }

    for (int i = 0; i < oldCapacity; ++i) {
        Node* curr = oldBuckets[i];
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            int newIndex = hash(curr->data.id);
            curr->next = buckets[newIndex];
            buckets[newIndex] = curr;
            curr = nextNode;
        }
    }

    delete[] oldBuckets;
}

// Inserts a parcel if its ID is not already present; resizes when load factor > 0.75.
// Time Complexity: O(1) average amortized, O(n) worst case
bool HashTable::insert(const Parcel& p) {
    if (find(p.id) != nullptr) {
        return false;
    }

    if (static_cast<double>(count + 1) / static_cast<double>(capacity) > 0.75) {
        resize(capacity * 2);
    }

    int index = hash(p.id);
    Node* newNode = new Node(p);
    newNode->next = buckets[index];
    buckets[index] = newNode;
    ++count;
    return true;
}

// Finds a parcel by ID and returns a pointer to the stored Parcel, or nullptr if absent.
// Time Complexity: O(1) average, O(n) worst case
Parcel* HashTable::find(int id) {
    int index = hash(id);
    Node* curr = buckets[index];
    while (curr != nullptr) {
        if (curr->data.id == id) {
            return &(curr->data);
        }
        curr = curr->next;
    }
    return nullptr;
}

// Removes the parcel matching id from its bucket chain if present.
// Time Complexity: O(1) average, O(n) worst case
bool HashTable::remove(int id) {
    int index = hash(id);
    Node* curr = buckets[index];
    Node* prev = nullptr;

    while (curr != nullptr) {
        if (curr->data.id == id) {
            if (prev == nullptr) {
                buckets[index] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            --count;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// Returns the number of parcels stored in the hash table.
// Time Complexity: O(1)
int HashTable::size() const {
    return count;
}

// Collects all parcels across every bucket chain into a vector.
// Time Complexity: O(n + capacity)
std::vector<Parcel> HashTable::toVector() const {
    std::vector<Parcel> result;
    result.reserve(count);
    for (int i = 0; i < capacity; ++i) {
        Node* curr = buckets[i];
        while (curr != nullptr) {
            result.push_back(curr->data);
            curr = curr->next;
        }
    }
    return result;
}