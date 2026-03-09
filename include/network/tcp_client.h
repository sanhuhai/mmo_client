#pragma once

#include <string>
#include <memory>
#include <asio.hpp>
#include "game.pb.h"
#include "proto/message_codec.h"

namespace mmo {

class ProtoConnection;

class TcpClient {
public:
    TcpClient();
    ~TcpClient();
    
    bool Initialize();
    void Shutdown();
    
    bool Connect(const std::string& host, uint16_t port);
    void Disconnect();
    
    bool IsConnected() const;
    
    void Update();
    
    std::shared_ptr<ProtoConnection> GetConnection() const;
    
    // Message handler callback
    using MessageHandler = std::function<void(int32_t, const std::string&)>;
    void SetMessageHandler(MessageHandler handler);
    
    // Send message
    template <typename T>
    bool SendMessage(int32_t type, const T& message);
    
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

// Template method implementation
template <typename T>
bool TcpClient::SendMessage(int32_t type, const T& message) {
    auto connection = GetConnection();
    if (!connection) {
        return false;
    }
    return connection->SendProtoMessage(type, message);
}

} // namespace mmo