#include <iostream>
#include "services/WarehouseManager.h"
#include "ui/ConsoleUI.h"

/**
 * Program entry point. Initializes the warehouse manager and console UI,
 * runs the simulator loop, and prints a farewell message on exit.
 * Time Complexity: O(1) initialization plus interactive session duration.
 */
int main() {
    WarehouseManager manager;
    ConsoleUI ui(manager);
    ui.run();
    std::cout << "Goodbye!\n";
    return 0;
}