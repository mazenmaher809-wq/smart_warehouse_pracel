#include "ConsoleUI.h"
#include <cctype>
#include <iostream>
#include <limits>

// Binds the UI to a WarehouseManager reference.
// Time Complexity: O(1)
ConsoleUI::ConsoleUI(WarehouseManager& mgr)
    : manager(mgr) {}

// Displays the interactive menu options.
// Time Complexity: O(1)
void ConsoleUI::printMenu() const {
    std::cout << "\n=== Smart Warehouse & Delivery Routing Engine ===\n"
              << "1. Add parcel\n"
              << "2. Search parcel\n"
              << "3. Dispatch next\n"
              << "4. Mark delivered\n"
              << "5. Show active\n"
              << "6. Show active (reverse)\n"
              << "7. Pending count\n"
              << "8. Advance parcel stage (ORDERED > ARRIVED > SORTED > READY)\n"
              << "0. Exit\n";
}

// Reads a valid integer from std::cin, clearing errors and leftover characters.
// Time Complexity: O(1) per attempt
int ConsoleUI::readInt(const std::string& prompt) const {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            while (std::cin.peek() == ' ' || std::cin.peek() == '\t') {
                std::cin.get();
            }
            if (std::cin.peek() == '\n' || std::cin.peek() == EOF) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
        }

        if (std::cin.eof()) {
            return 0;
        }

        std::cout << "Invalid input. Please enter a valid integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Reads a non-empty string line from std::cin.
// Time Complexity: O(m), where m is the length of the input line
std::string ConsoleUI::readNonEmptyLine(const std::string& prompt) const {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return "";
        }

        bool hasContent = false;
        for (char ch : line) {
            if (!std::isspace(static_cast<unsigned char>(ch))) {
                hasContent = true;
                break;
            }
        }

        if (hasContent) {
            return line;
        }
        std::cout << "Destination cannot be empty. Please try again.\n";
    }
}

// Executes the interactive menu loop until the user selects 0 (Exit).
// Time Complexity: Depends on user actions per iteration
void ConsoleUI::run() {
    while (true) {
        printMenu();
        int choice = readInt("Select an option (0-8): ");

        if (std::cin.eof()) {
            break;
        }

        switch (choice) {
            case 1: {
                int id = readInt("Enter parcel ID: ");
                int priority = readInt("Enter priority (lower number = higher priority): ");
                std::string dest = readNonEmptyLine("Enter destination: ");
                if (manager.addParcel(id, priority, dest)) {
                    std::cout << "Parcel " << id << " registered as a new order (ORDERED).\n";
                } else {
                    std::cout << "Error: Parcel ID " << id << " already exists.\n";
                }
                break;
            }
            case 2: {
                int id = readInt("Enter parcel ID to search: ");
                Parcel* p = manager.findParcel(id);
                if (p != nullptr) {
                    std::cout << "Parcel Found -> ID: " << p->id
                              << " | Priority: " << p->priority
                              << " | Destination: " << p->destination
                              << " | Status: " << p->statusToString();
                    if (p->deliveryEta > 0) {
                        std::cout << " | Estimated delivery: " << p->etaToString();
                    }
                    std::cout << "\n";
                } else {
                    std::cout << "Parcel " << id << " not found.\n";
                }
                break;
            }
            case 3: {
                if (manager.pendingCount() == 0) {
                    std::cout << "No READY parcels to dispatch.\n";
                    break;
                }
                int eta = readInt("Estimated delivery in how many minutes? ");
                if (manager.dispatchNext(eta)) {
                    std::cout << "Highest-priority parcel dispatched (OUT_FOR_DELIVERY).\n";
                } else {
                    std::cout << "No READY parcels to dispatch.\n";
                }
                break;
            }
            case 4: {
                int id = readInt("Enter parcel ID to mark delivered: ");
                if (manager.markDelivered(id)) {
                    std::cout << "Parcel " << id << " marked as DELIVERED.\n";
                } else {
                    std::cout << "Unable to mark parcel " << id
                              << " delivered (not found or not OUT_FOR_DELIVERY).\n";
                }
                break;
            }
            case 5: {
                std::cout << "Active shipments: ";
                manager.showActive();
                break;
            }
            case 6: {
                std::cout << "Active shipments (reverse): ";
                manager.showActiveReverse();
                break;
            }
            case 7: {
                std::cout << "Pending parcels in queue: " << manager.pendingCount() << "\n";
                break;
            }
            case 8: {
                int id = readInt("Enter parcel ID to advance: ");
                if (manager.advanceStatus(id)) {
                    Parcel* p = manager.findParcel(id);
                    std::cout << "Parcel " << id << " is now " << p->statusToString() << ".\n";
                } else {
                    std::cout << "Unable to advance parcel " << id
                              << " (not found or already READY).\n";
                }
                break;
            }
            case 0: {
                return;
            }
            default: {
                std::cout << "Invalid menu option. Please enter a number between 0 and 8.\n";
                break;
            }
        }
    }
}