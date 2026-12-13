#pragma once

#include <string>
#include "../services/WarehouseManager.h"

/**
 * Interactive console interface for controlling the Smart Warehouse simulator.
 */
class ConsoleUI {
private:
    WarehouseManager& manager;

    /**
     * Prints the main menu options to standard output.
     * Time Complexity: O(1)
     */
    void printMenu() const;

    /**
     * Prompts the user and reads a validated integer from std::cin,
     * clearing invalid input and buffering errors.
     * Time Complexity: O(1) per attempt.
     */
    int readInt(const std::string& prompt) const;

    /**
     * Prompts the user and reads a non-empty text line from std::cin.
     * Time Complexity: O(m), where m is the length of the entered line.
     */
    std::string readNonEmptyLine(const std::string& prompt) const;

public:
    /**
     * Constructs a ConsoleUI bound to the given WarehouseManager instance.
     * Time Complexity: O(1)
     */
    explicit ConsoleUI(WarehouseManager& mgr);

    /**
     * Runs the main interactive menu loop until the user chooses Exit (0).
     * Time Complexity: O(1) per menu iteration plus the cost of the invoked operation.
     */
    void run();
};