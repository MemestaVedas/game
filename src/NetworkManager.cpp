#include "NetworkManager.hpp"
#include <iostream>

// NOTE: This is a skeleton implementation for future PvP mode
// Currently not used in PvE mode

NetworkManager::NetworkManager() {
    // Initialize WebSocket++ client
    client.init_asio();
    client.set_open_handler(std::bind(&NetworkManager::onOpen, this, std::placeholders::_1));
    client.set_close_handler(std::bind(&NetworkManager::onClose, this, std::placeholders::_1));
    client.set_message_handler(std::bind(&NetworkManager::onMessage, this, std::placeholders::_1, std::placeholders::_2));
    client.set_fail_handler(std::bind(&NetworkManager::onFail, this, std::placeholders::_1));
}

NetworkManager::~NetworkManager() {
    disconnect();
}

bool NetworkManager::connect(const std::string& uri) {
    websocketpp::lib::error_code ec;
    
    Client::connection_ptr con = client.get_connection(uri, ec);
    if (ec) {
        std::cerr << "Connection error: " << ec.message() << std::endl;
        return false;
    }
    
    connection = con->get_handle();
    client.connect(con);
    
    // Start the client in a separate thread
    clientThread = std::thread(&NetworkManager::run, this);
    
    return true;
}

void NetworkManager::disconnect() {
    if (connected) {
        websocketpp::lib::error_code ec;
        client.close(connection, websocketpp::close::status::normal, "Disconnecting", ec);
    }
    
    client.stop();
    
    if (clientThread.joinable()) {
        clientThread.join();
    }
    
    connected = false;
}

bool NetworkManager::isConnected() const {
    return connected;
}

void NetworkManager::sendInput(const std::string& input) {
    if (!connected) return;
    
    websocketpp::lib::error_code ec;
    client.send(connection, input, websocketpp::frame::opcode::text, ec);
}

void NetworkManager::sendPosition(float x, float y) {
    if (!connected) return;
    
    std::string msg = "{\"type\":\"pos\",\"x\":" + std::to_string(x) + ",\"y\":" + std::to_string(y) + "}";
    websocketpp::lib::error_code ec;
    client.send(connection, msg, websocketpp::frame::opcode::text, ec);
}

void NetworkManager::sendAttack() {
    if (!connected) return;
    
    std::string msg = "{\"type\":\"attack\"}";
    websocketpp::lib::error_code ec;
    client.send(connection, msg, websocketpp::frame::opcode::text, ec);
}

void NetworkManager::setOnStateUpdate(std::function<void(const GameStateMessage&)> callback) {
    onStateUpdate = callback;
}

void NetworkManager::setOnConnected(std::function<void()> callback) {
    onConnected = callback;
}

void NetworkManager::setOnDisconnected(std::function<void()> callback) {
    onDisconnected = callback;
}

void NetworkManager::update() {
    // Process any queued messages here if needed
    // Currently handled in callbacks
}

void NetworkManager::run() {
    client.run();
}

void NetworkManager::onOpen(ConnectionPtr hdl) {
    std::lock_guard<std::mutex> lock(connectionMutex);
    connected = true;
    std::cout << "Connected to server!" << std::endl;
    
    if (onConnected) {
        onConnected();
    }
}

void NetworkManager::onClose(ConnectionPtr hdl) {
    std::lock_guard<std::mutex> lock(connectionMutex);
    connected = false;
    std::cout << "Disconnected from server!" << std::endl;
    
    if (onDisconnected) {
        onDisconnected();
    }
}

void NetworkManager::onMessage(ConnectionPtr hdl, Client::message_ptr msg) {
    // Parse game state message from server
    // This is where you'd deserialize JSON and call onStateUpdate
    std::cout << "Received: " << msg->get_payload() << std::endl;
}

void NetworkManager::onFail(ConnectionPtr hdl) {
    std::lock_guard<std::mutex> lock(connectionMutex);
    connected = false;
    std::cerr << "Connection failed!" << std::endl;
}
