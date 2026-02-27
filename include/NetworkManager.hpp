#pragma once

#include <websocketpp/config/asio_no_tls_client.hpp>
#include <websocketpp/client.hpp>
#include <string>
#include <functional>
#include <thread>
#include <mutex>

// Forward declarations for game messages
struct GameStateMessage {
    float playerX, playerY;
    float enemyX, enemyY;
    int playerHealth, enemyHealth;
    bool playerAttacking, enemyAttacking;
};

// WebSocket client for PvP mode (placeholder for future implementation)
class NetworkManager {
public:
    using Client = websocketpp::client<websocketpp::config::asio_client>;
    using ConnectionPtr = websocketpp::connection_hdl;
    
    NetworkManager();
    ~NetworkManager();
    
    // Connection
    bool connect(const std::string& uri);
    void disconnect();
    bool isConnected() const;
    
    // Messaging
    void sendInput(const std::string& input);
    void sendPosition(float x, float y);
    void sendAttack();
    
    // Callbacks
    void setOnStateUpdate(std::function<void(const GameStateMessage&)> callback);
    void setOnConnected(std::function<void()> callback);
    void setOnDisconnected(std::function<void()> callback);
    
    // Update - call this in game loop
    void update();

private:
    void run();
    void onOpen(ConnectionPtr hdl);
    void onClose(ConnectionPtr hdl);
    void onMessage(ConnectionPtr hdl, Client::message_ptr msg);
    void onFail(ConnectionPtr hdl);
    
    Client client;
    ConnectionPtr connection;
    std::thread clientThread;
    std::mutex connectionMutex;
    
    bool connected = false;
    
    // Callbacks
    std::function<void(const GameStateMessage&)> onStateUpdate;
    std::function<void()> onConnected;
    std::function<void()> onDisconnected;
};
