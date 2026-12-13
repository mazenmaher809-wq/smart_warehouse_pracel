#include "DoublyLinkedList.h"
#include <iostream>

// Constructs a list node with null links.
// Time Complexity: O(1)
DoublyLinkedList::Node::Node(int id)
    : parcelId(id), prev(nullptr), next(nullptr) {}

// Constructs an empty doubly linked list.
// Time Complexity: O(1)
DoublyLinkedList::DoublyLinkedList()
    : head(nullptr), tail(nullptr) {}

// Destructor: deletes every node in the list to prevent memory leaks.
// Time Complexity: O(n)
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

// Copy constructor: performs a deep copy of all nodes from other.
// Time Complexity: O(n)
DoublyLinkedList::DoublyLinkedList(const DoublyLinkedList& other)
    : head(nullptr), tail(nullptr) {
    Node* curr = other.head;
    while (curr != nullptr) {
        pushBack(curr->parcelId);
        curr = curr->next;
    }
}

// Copy assignment operator: clears existing nodes and deep-copies other.
// Time Complexity: O(n + m)
DoublyLinkedList& DoublyLinkedList::operator=(const DoublyLinkedList& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    Node* curr = other.head;
    while (curr != nullptr) {
        pushBack(curr->parcelId);
        curr = curr->next;
    }
    return *this;
}

// Frees all nodes and resets head and tail pointers.
// Time Complexity: O(n)
void DoublyLinkedList::clear() {
    Node* curr = head;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

// Appends a new parcel ID at the tail of the list.
// Time Complexity: O(1)
void DoublyLinkedList::pushBack(int parcelId) {
    Node* newNode = new Node(parcelId);
    if (tail == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
}

// Searches for parcelId from head and removes the matching node if found.
// Time Complexity: O(n)
bool DoublyLinkedList::remove(int parcelId) {
    Node* curr = head;
    while (curr != nullptr) {
        if (curr->parcelId == parcelId) {
            if (curr->prev != nullptr) {
                curr->prev->next = curr->next;
            } else {
                head = curr->next;
            }

            if (curr->next != nullptr) {
                curr->next->prev = curr->prev;
            } else {
                tail = curr->prev;
            }

            delete curr;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

// Displays active parcel IDs from head to tail.
// Time Complexity: O(n)
void DoublyLinkedList::display() const {
    if (empty()) {
        std::cout << "No active shipments.\n";
        return;
    }

    Node* curr = head;
    while (curr != nullptr) {
        std::cout << curr->parcelId << " <-> ";
        curr = curr->next;
    }
    std::cout << "END\n";
}

// Displays active parcel IDs from tail to head.
// Time Complexity: O(n)
void DoublyLinkedList::displayReverse() const {
    if (empty()) {
        std::cout << "No active shipments.\n";
        return;
    }

    Node* curr = tail;
    while (curr != nullptr) {
        std::cout << curr->parcelId << " <-> ";
        curr = curr->prev;
    }
    std::cout << "END\n";
}

// Returns true if the list has no nodes.
// Time Complexity: O(1)
bool DoublyLinkedList::empty() const {
    return head == nullptr;
}

// Copies active parcel IDs from head to tail into a vector.
// Time Complexity: O(n)
std::vector<int> DoublyLinkedList::toVector() const {
    std::vector<int> result;
    Node* curr = head;
    while (curr != nullptr) {
        result.push_back(curr->parcelId);
        curr = curr->next;
    }
    return result;
}