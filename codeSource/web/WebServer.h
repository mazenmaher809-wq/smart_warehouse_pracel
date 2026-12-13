#pragma once

#include <cstdint>
#include "../services/WarehouseManager.h"

/**
 * Lightweight localhost HTTP server exposing WarehouseManager operations
 * and serving the browser dashboard UI.
 */
class WebServer {
private:
    WarehouseManager& manager;
    int port;

    /**
     * Handles a single client socket connection, parses the HTTP request,
     * routes API or static HTML requests, and sends the response.
     * Time Complexity: Depends on the invoked WarehouseManager operation.
     */
    void handleClient(std::uintptr_t clientSocketHandle);

public:
    /**
     * Constructs a WebServer bound to a WarehouseManager instance and port.
     * Time Complexity: O(1)
     */
    WebServer(WarehouseManager& mgr, int port = 8080);

    /**
     * Initializes Winsock and runs the blocking HTTP server loop on 127.0.0.1.
     * Time Complexity: O(1) setup; runs until stopped.
     */
    void start();
};