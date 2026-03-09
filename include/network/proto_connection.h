#pragma once

#include <memory>
#include <asio.hpp>
#include "proto/message_codec.h"

namespace mmo {

class ProtoConnection : public std::enable_shared_from_this<ProtoConnection> {
public:
    explicit ProtoConnection(asio::io_context& io_context);
    ~ProtoConnection();

    asio::ip::tcp::socket& GetSocket();

    void Start();
    void Close();

    bool IsConnected() const;

    // Send message
    template <typename T>
    bool SendProtoMessage(MessageType type, const T& message);
    
    // Send raw message (already serialized)
    bool SendRawMessage(MessageType type, const std::string& payload);

    // Message handler callback
    using MessageHandler = std::function<void(MessageType, const std::string&)>;
    void SetMessageHandler(MessageHandler handler);

private:
    void DoReadHeader();
    void DoReadBody();
    void DoWrite();

    asio::io_context& io_context_;
    asio::ip::tcp::socket socket_;

    // Message codec
    MessageCodec codec_;

    // Read buffer
    std::vector<char> read_buffer_;

    // Write queue
    std::vector<std::vector<char>> write_queue_;
    bool writing_ = false;

    // Connection status
    bool connected_ = false;

    // Message handler callback
    MessageHandler message_handler_;
};

// Template method implementation
template <typename T>
bool ProtoConnection::SendProtoMessage(MessageType type, const T& message) {
    if (!connected_) {
        return false;
    }

    std::string payload;
    if (!message.SerializeToString(&payload)) {
        return false;
    }

    auto buffer = codec_.EncodeMessage(type, payload);

    asio::post(io_context_, [this, buffer]() {
        bool write_in_progress = !write_queue_.empty();
        write_queue_.push_back(buffer);
        if (!write_in_progress) {
            DoWrite();
        }
    });

    return true;
}

} // namespace mmo
