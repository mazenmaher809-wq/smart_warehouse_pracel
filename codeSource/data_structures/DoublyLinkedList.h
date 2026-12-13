#pragma once

#include <vector>

/**
 * Manual doubly linked list storing integer parcel IDs for active shipments.
 */
class DoublyLinkedList {
private:
    struct Node {
        int parcelId;
        Node* prev;
        Node* next;

        /**
         * Constructs a list node holding the given parcel ID.
         * Time Complexity: O(1)
         */
        explicit Node(int id);
    };

    Node* head;
    Node* tail;

    /**
     * Releases all nodes in the list and resets head and tail to nullptr.
     * Time Complexity: O(n), where n is the number of nodes in the list.
     */
    void clear();

public:
    /**
     * Constructs an empty DoublyLinkedList.
     * Time Complexity: O(1)
     */
    DoublyLinkedList();

    /**
     * Destructor. Frees all dynamically allocated nodes.
     * Time Complexity: O(n), where n is the number of nodes in the list.
     */
    ~DoublyLinkedList();

    /**
     * Copy constructor. Deep-copies all nodes from another list.
     * Time Complexity: O(n), where n is the number of nodes in other.
     */
    DoublyLinkedList(const DoublyLinkedList& other);

    /**
     * Copy assignment operator. Replaces contents with a deep copy of other.
     * Time Complexity: O(n + m), where n is current size and m is other's size.
     */
    DoublyLinkedList& operator=(const DoublyLinkedList& other);

    /**
     * Appends a parcel ID to the end (tail) of the list.
     * Time Complexity: O(1)
     */
    void pushBack(int parcelId);

    /**
     * Removes the first occurrence of parcelId from the list.
     * Returns true if found and removed, false otherwise.
     * Time Complexity: O(n), where n is the number of nodes in the list.
     */
    bool remove(int parcelId);

    /**
     * Prints active shipment IDs from head to tail (e.g. "3 <-> 5 <-> END"),
     * or "No active shipments." if empty.
     * Time Complexity: O(n), where n is the number of nodes in the list.
     */
    void display() const;

    /**
     * Prints active shipment IDs from tail to head (e.g. "5 <-> 3 <-> END"),
     * or "No active shipments." if empty.
     * Time Complexity: O(n), where n is the number of nodes in the list.
     */
    void displayReverse() const;

    /**
     * Checks whether the list contains no elements.
     * Time Complexity: O(1)
     */
    bool empty() const;

    /**
     * Returns all active parcel IDs from head to tail as a vector.
     * Time Complexity: O(n), where n is the number of nodes in the list.
     */
    std::vector<int> toVector() const;
};