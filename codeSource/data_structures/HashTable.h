#pragma once

#include <vector>
#include "../models/Parcel.h"

/**
 * Manual hash table mapping parcel IDs to Parcel objects using separate chaining
 * and dynamic resizing when the load factor exceeds 0.75.
 */
class HashTable {
private:
    struct Node {
        Parcel data;
        Node* next;

        /**
         * Constructs a chain node containing a copy of the given parcel.
         * Time Complexity: O(1)
         */
        explicit Node(const Parcel& p);
    };

    Node** buckets;
    int capacity;
    int count;

    /**
     * Computes a bucket index in [0, capacity - 1] for a given parcel ID.
     * Time Complexity: O(1)
     */
    int hash(int id) const;

    /**
     * Checks whether a given integer n is prime.
     * Time Complexity: O(sqrt(n))
     */
    static bool isPrime(int n);

    /**
     * Returns the smallest prime number greater than or equal to n.
     * Time Complexity: O(sqrt(n)) on average for prime gaps.
     */
    static int nextPrime(int n);

    /**
     * Allocates a larger bucket array and rehashes all existing nodes into it.
     * Time Complexity: O(n + capacity), where n is the number of stored parcels.
     */
    void resize(int newCapacity);

    /**
     * Frees all nodes across all buckets and resets count to 0.
     * Time Complexity: O(n + capacity)
     */
    void clear();

public:
    /**
     * Constructs a HashTable with at least initialCapacity buckets.
     * Time Complexity: O(capacity)
     */
    explicit HashTable(int initialCapacity = 17);

    /**
     * Destructor. Frees all nodes and the bucket array.
     * Time Complexity: O(n + capacity)
     */
    ~HashTable();

    /**
     * Copy constructor. Deep-copies all buckets and nodes from other.
     * Time Complexity: O(n + capacity)
     */
    HashTable(const HashTable& other);

    /**
     * Copy assignment operator. Deep-copies all buckets and nodes from other.
     * Time Complexity: O(n + m + capacity)
     */
    HashTable& operator=(const HashTable& other);

    /**
     * Inserts a parcel into the table. Returns false if a parcel with the same ID
     * already exists; otherwise inserts and returns true. Resizes if load factor > 0.75.
     * Time Complexity: O(1) average (amortized), O(n) worst case.
     */
    bool insert(const Parcel& p);

    /**
     * Searches for a parcel by ID and returns a pointer to it, or nullptr if not found.
     * Time Complexity: O(1) average, O(n) worst case.
     */
    Parcel* find(int id);

    /**
     * Removes the parcel with the given ID. Returns true if removed, false if not found.
     * Time Complexity: O(1) average, O(n) worst case.
     */
    bool remove(int id);

    /**
     * Returns the total number of parcels currently stored in the table.
     * Time Complexity: O(1)
     */
    int size() const;

    /**
     * Returns all stored parcels across all buckets as a vector.
     * Time Complexity: O(n + capacity)
     */
    std::vector<Parcel> toVector() const;
};