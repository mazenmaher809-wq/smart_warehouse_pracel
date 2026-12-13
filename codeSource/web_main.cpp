#include "services/WarehouseManager.h"
#include "web/WebServer.h"

/**
 * Entry point for the Web Dashboard edition of the Smart Warehouse simulator.
 * Time Complexity: O(1) initialization; serves HTTP requests until terminated.
 */
int main() {
    WarehouseManager manager;
  WebServer server(manager, 8090);
    server.start();
    return 0;
}