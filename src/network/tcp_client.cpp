#include "network/tcp_client.h"
#include "network/proto_connection.h"
#include "core/logger.h"

#include <memory>
#include <thread>

namespace mmo {

class TcpClient::Impl {
public:
    Impl() : io_context_(), work_(asio::make_work_guard(io_context_)) {
    }
    
    bool Initialize() {
        io_thread_ = std::thread([this]() {
            io_context_.run();
        });
        return true;
    }
    
    void Shutdown() {
        work_.reset();
        if (io_thread_.joinable()) {
            io_thread_.join();
        }
        if (connection_) {
            connection_->Close();
            connection_.reset();
        }
    }
    
    bool Connect(const std::string& host, uint16_t port) {
        try {
            asio::ip::tcp::resolver resolver(io_context_);
            auto endpoints = resolver.resolve(host, std::to_string(port));
            connection_ = std::make_shared<ProtoConnection>(io_context_);
            if (message_handler_) {
                connection_->SetMessageHandler(message_handler_);
            }
            asio::async_connect(connection_->GetSocket(), endpoints, 
                [this](const asio::error_code& error, const asio::ip::tcp::endpoint& endpoint) {
                    if (!error) {
                        LOG_INFO("Connected to server: %s:%d", 
                            endpoint.address().to_string().c_str(), endpoint.port());
                        connection_->Start();
                    } else {
                        LOG_ERROR("Failed to connect: %s", error.message().c_str());
                        connection_.reset();
                    }
                });
            return true;
        } catch (const std::exception& e) {
            LOG_ERROR("Connect exception: %s", e.what());
            return false;
        }
    }
    
    void Disconnect() {
        if (connection_) {
            connection_->Close();
            connection_.reset();
        }
    }
    
    bool IsConnected() const {
        return connection_ && connection_->IsConnected();
    }
    
    void Update() {
        io_context_.poll();
    }
    
    std::shared_ptr<ProtoConnection> GetConnection() const {
        return connection_;
    }
    
    void SetMessageHandler(TcpClient::MessageHandler handler) {
        message_handler_ = std::move(handler);
        if (connection_) {
            connection_->SetMessageHandler(handler);
        }
    }

private:
    asio::io_context io_context_;
    asio::executor_work_guard<asio::io_context::executor_type> work_;
    std::thread io_thread_;
    std::shared_ptr<ProtoConnection> connection_;
    TcpClient::MessageHandler message_handler_;
};

TcpClient::TcpClient() {
    impl_ = std::make_unique<Impl>();
}

TcpClient::~TcpClient() {
}

bool TcpClient::Initialize() {
    return impl_->Initialize();
}

void TcpClient::Shutdown() {
    impl_->Shutdown();
}

bool TcpClient::Connect(const std::string& host, uint16_t port) {
    return impl_->Connect(host, port);
}

void TcpClient::Disconnect() {
    impl_->Disconnect();
}

bool TcpClient::IsConnected() const {
    return impl_->IsConnected();
}

void TcpClient::Update() {
    impl_->Update();
}

std::shared_ptr<ProtoConnection> TcpClient::GetConnection() const {
    return impl_->GetConnection();
}

void TcpClient::SetMessageHandler(MessageHandler handler) {
    impl_->SetMessageHandler(std::move(handler));
}

} // namespace mmo