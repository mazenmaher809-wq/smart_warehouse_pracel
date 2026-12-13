#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <winsock2.h>
#include <ws2tcpip.h>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "WebServer.h"

#pragma comment(lib, "ws2_32.lib")

namespace {

// Escapes special characters for safe JSON string serialization.
// Time Complexity: O(m), where m is string length.
std::string escapeJson(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b";  break;
            case '\f': out += "\\f";  break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (c >= 0x20) {
                    out += static_cast<char>(c);
                }
                break;
        }
    }
    return out;
}

// Serializes a Parcel object to JSON.
// Time Complexity: O(m), where m is destination string length.
std::string parcelToJson(const Parcel& p) {
    std::ostringstream oss;
    oss << "{"
        << "\"id\":" << p.id << ","
        << "\"priority\":" << p.priority << ","
        << "\"destination\":\"" << escapeJson(p.destination) << "\","
        << "\"status\":\"" << escapeJson(p.statusToString()) << "\","
        << "\"eta\":" << p.deliveryEta << ","
        << "\"history\":[";
    for (size_t i = 0; i < p.history.size(); ++i) {
        if (i > 0) oss << ",";
        Parcel tmp;
        tmp.status = p.history[i].status;
        oss << "{\"status\":\"" << tmp.statusToString() << "\","
            << "\"time\":" << p.history[i].timestamp << "}";
    }
    oss << "]}";
    return oss.str();
}

// Decodes URL-encoded form/query text.
// Time Complexity: O(m), where m is input length.
std::string urlDecode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '+') {
            out += ' ';
        } else if (s[i] == '%' && i + 2 < s.size() &&
                   std::isxdigit(static_cast<unsigned char>(s[i + 1])) &&
                   std::isxdigit(static_cast<unsigned char>(s[i + 2]))) {
            char hex[3] = { s[i + 1], s[i + 2], '\0' };
            char decoded = static_cast<char>(std::strtol(hex, nullptr, 16));
            out += decoded;
            i += 2;
        } else {
            out += s[i];
        }
    }
    return out;
}

// Extracts a decoded parameter value by key from a query/form string.
// Time Complexity: O(m), where m is encoded string length.
std::string getParam(const std::string& encoded, const std::string& key) {
    size_t pos = 0;
    while (pos < encoded.size()) {
        size_t amp = encoded.find('&', pos);
        if (amp == std::string::npos) {
            amp = encoded.size();
        }
        std::string pair = encoded.substr(pos, amp - pos);
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            std::string k = urlDecode(pair.substr(0, eq));
            if (k == key) {
                return urlDecode(pair.substr(eq + 1));
            }
        }
        pos = amp + 1;
    }
    return "";
}

// Safely parses a base-10 integer string.
// Time Complexity: O(m)
bool tryParseInt(const std::string& s, int& out) {
    if (s.empty()) {
        return false;
    }
    char* endPtr = nullptr;
    long val = std::strtol(s.c_str(), &endPtr, 10);
    if (endPtr == s.c_str() || *endPtr != '\0') {
        return false;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return false;
    }
    out = static_cast<int>(val);
    return true;
}

// Trims leading and trailing whitespace.
// Time Complexity: O(m)
std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

// Reads a file completely into a string.
// Time Complexity: O(file size)
bool readFile(const std::string& path, std::string& out) {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs.is_open()) {
        return false;
    }
    std::ostringstream oss;
    oss << ifs.rdbuf();
    out = oss.str();
    return true;
}

// Sends all bytes over a TCP socket.
// Time Complexity: O(n) in payload bytes.
bool sendAll(SOCKET sock, const std::string& data) {
    int total = 0;
    int len = static_cast<int>(data.size());
    while (total < len) {
        int sent = send(sock, data.data() + total, len - total, 0);
        if (sent == SOCKET_ERROR || sent <= 0) {
            return false;
        }
        total += sent;
    }
    return true;
}

// Builds a complete HTTP/1.1 response string.
// Time Complexity: O(body size)
std::string buildHttpResponse(int statusCode, const std::string& statusText,
                              const std::string& contentType, const std::string& body) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n"
        << "Content-Type: " << contentType << "\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n"
        << body;
    return oss.str();
}

} // namespace

// Constructs a WebServer bound to manager and TCP port.
// Time Complexity: O(1)
WebServer::WebServer(WarehouseManager& mgr, int port)
    : manager(mgr), port(port) {}

// Parses and handles one HTTP request from a connected client socket.
// Time Complexity: Depends on the invoked WarehouseManager operation.
void WebServer::handleClient(std::uintptr_t clientSocketHandle) {
    SOCKET clientSocket = static_cast<SOCKET>(clientSocketHandle);

    std::string rawRequest;
    char buffer[4096];
    size_t headerEnd = std::string::npos;

    while (headerEnd == std::string::npos) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) {
            closesocket(clientSocket);
            return;
        }
        rawRequest.append(buffer, bytes);
        headerEnd = rawRequest.find("\r\n\r\n");
        if (rawRequest.size() > 65536) {
            closesocket(clientSocket);
            return;
        }
    }

    int contentLength = 0;
    std::istringstream headerStream(rawRequest.substr(0, headerEnd));
    std::string requestLine;
    std::getline(headerStream, requestLine);
    if (!requestLine.empty() && requestLine.back() == '\r') {
        requestLine.pop_back();
    }

    std::string headerLine;
    while (std::getline(headerStream, headerLine)) {
        if (!headerLine.empty() && headerLine.back() == '\r') {
            headerLine.pop_back();
        }
        size_t colon = headerLine.find(':');
        if (colon != std::string::npos) {
            std::string name = headerLine.substr(0, colon);
            for (char& ch : name) {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            if (name == "content-length") {
                tryParseInt(trim(headerLine.substr(colon + 1)), contentLength);
            }
        }
    }

    size_t bodyStart = headerEnd + 4;
    while (contentLength > 0 &&
           rawRequest.size() - bodyStart < static_cast<size_t>(contentLength)) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) {
            break;
        }
        rawRequest.append(buffer, bytes);
        if (rawRequest.size() > 131072) {
            break;
        }
    }

    std::string body = (contentLength > 0 && rawRequest.size() >= bodyStart)
                           ? rawRequest.substr(bodyStart, static_cast<size_t>(contentLength))
                           : "";

    std::istringstream reqLineStream(requestLine);
    std::string method;
    std::string target;
    reqLineStream >> method >> target;

    std::string path = target;
    std::string query;
    size_t qPos = target.find('?');
    if (qPos != std::string::npos) {
        path = target.substr(0, qPos);
        query = target.substr(qPos + 1);
    }

    std::string response;

    if (method == "GET" && path == "/") {
        std::string html;
        if (readFile("web/index.html", html) || readFile("../web/index.html", html)) {
            response = buildHttpResponse(200, "OK", "text/html; charset=utf-8", html);
        } else {
            response = buildHttpResponse(
                404, "Not Found", "text/plain; charset=utf-8",
                "Could not open web/index.html. Run web_app.exe from the project root directory.");
        }
    } else if (method == "GET" && path == "/api/state") {
        std::vector<Parcel> all = manager.getAllParcels();
        std::vector<Parcel> pending = manager.getPendingParcels();
        std::vector<int> active = manager.getActiveIds();

        std::ostringstream json;
        json << "{"
             << "\"pendingCount\":" << manager.pendingCount() << ","
             << "\"parcels\":[";
        for (size_t i = 0; i < all.size(); ++i) {
            if (i > 0) json << ",";
            json << parcelToJson(all[i]);
        }
        json << "],\"pending\":[";
        for (size_t i = 0; i < pending.size(); ++i) {
            if (i > 0) json << ",";
            json << parcelToJson(pending[i]);
        }
        json << "],\"activeIds\":[";
        for (size_t i = 0; i < active.size(); ++i) {
            if (i > 0) json << ",";
            json << active[i];
        }
        json << "]}";

        response = buildHttpResponse(200, "OK", "application/json; charset=utf-8", json.str());
    } else if (method == "GET" && path == "/api/search") {
        int id = 0;
        if (!tryParseInt(trim(getParam(query, "id")), id)) {
            response = buildHttpResponse(400, "Bad Request", "application/json",
                                         "{\"found\":false,\"error\":\"Invalid parcel ID.\"}");
        } else {
            Parcel* p = manager.findParcel(id);
            if (p != nullptr) {
                response = buildHttpResponse(200, "OK", "application/json; charset=utf-8",
                                             "{\"found\":true,\"parcel\":" + parcelToJson(*p) + "}");
            } else {
                response = buildHttpResponse(200, "OK", "application/json", "{\"found\":false}");
            }
        }
    } else if (method == "POST" && path == "/api/add") {
        int id = 0;
        int priority = 0;
        std::string dest = trim(getParam(body, "destination"));
        if (!tryParseInt(trim(getParam(body, "id")), id) ||
            !tryParseInt(trim(getParam(body, "priority")), priority) ||
            dest.empty()) {
            response = buildHttpResponse(
                400, "Bad Request", "application/json",
                "{\"ok\":false,\"error\":\"Valid integer ID, priority, and non-empty destination are required.\"}");
        } else if (!manager.addParcel(id, priority, dest)) {
            response = buildHttpResponse(
                409, "Conflict", "application/json",
                "{\"ok\":false,\"error\":\"Parcel ID already exists.\"}");
        } else {
            response = buildHttpResponse(200, "OK", "application/json", "{\"ok\":true}");
        }
    } else if (method == "POST" && path == "/api/advance") {
        int id = 0;
        if (!tryParseInt(trim(getParam(body, "id")), id)) {
            response = buildHttpResponse(400, "Bad Request", "application/json",
                                         "{\"ok\":false,\"error\":\"Invalid parcel ID.\"}");
        } else if (!manager.advanceStatus(id)) {
            response = buildHttpResponse(
                400, "Bad Request", "application/json",
                "{\"ok\":false,\"error\":\"Parcel not found or already READY (use Dispatch to send it out).\"}");
        } else {
            response = buildHttpResponse(200, "OK", "application/json", "{\"ok\":true}");
        }
    } else if (method == "POST" && path == "/api/dispatch") {
        int etaMinutes = 120;
        int parsedEta = 0;
        if (tryParseInt(trim(getParam(body, "etaMinutes")), parsedEta) && parsedEta > 0) {
            etaMinutes = parsedEta;
        }
        if (manager.dispatchNext(etaMinutes)) {
            response = buildHttpResponse(200, "OK", "application/json", "{\"ok\":true}");
        } else {
            response = buildHttpResponse(
                400, "Bad Request", "application/json",
                "{\"ok\":false,\"error\":\"No READY parcels to dispatch.\"}");
        }
    } else if (method == "POST" && path == "/api/deliver") {
        int id = 0;
        if (!tryParseInt(trim(getParam(body, "id")), id)) {
            response = buildHttpResponse(400, "Bad Request", "application/json",
                                         "{\"ok\":false,\"error\":\"Invalid parcel ID.\"}");
        } else if (!manager.markDelivered(id)) {
            response = buildHttpResponse(
                400, "Bad Request", "application/json",
                "{\"ok\":false,\"error\":\"Parcel not found or not OUT_FOR_DELIVERY.\"}");
        } else {
            response = buildHttpResponse(200, "OK", "application/json", "{\"ok\":true}");
        }
    } else {
        response = buildHttpResponse(404, "Not Found", "application/json",
                                     "{\"error\":\"Endpoint not found.\"}");
    }

    sendAll(clientSocket, response);
    closesocket(clientSocket);
}

// Starts the local HTTP server on 127.0.0.1:port.
// Time Complexity: O(1) setup; runs until process exits.
void WebServer::start() {
    WSADATA wsaData{};
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
        return;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Failed to create socket.\n";
        WSACleanup();
        return;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(static_cast<u_short>(port));

    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed on port " << port << ".\n";
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed.\n";
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    std::cout << "==================================================\n"
              << " Smart Warehouse Web Dashboard is running!\n"
              << " Open in your browser: http://127.0.0.1:" << port << "\n"
              << " Press Ctrl+C in this terminal to stop.\n"
              << "==================================================\n";

    while (true) {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) {
            continue;
        }
        handleClient(static_cast<std::uintptr_t>(clientSocket));
    }

    closesocket(serverSocket);
    WSACleanup();
}