#include "core/application.h"
#include "core/logger.h"
#include "core/message_router.h"
#include "network/tcp_client.h"

namespace mmo {

class Application::Impl {
public:
    Impl() {
        tcp_client_ = std::make_shared<TcpClient>();
        message_router_ = std::make_unique<MessageRouter>();
    }
    
    bool Initialize() {
        // 初始化日志
        Logger::Instance().Initialize();
        
        // 初始化网络客户端
        if (!tcp_client_->Initialize()) {
            LOG_ERROR("Failed to initialize TCP client");
            return false;
        }
        
        // 设置消息处理器
        tcp_client_->SetMessageHandler([this](int32_t type, const std::string& payload) {
            message_router_->HandleMessage(static_cast<MessageRouter::MessageType>(type), payload);
        });
        
        LOG_INFO("Application initialized successfully");
        return true;
    }
    
    void Run() {
        LOG_INFO("Application started");
        LOG_INFO("Application stopped");
    }
    
    void Shutdown() {
        // 关闭网络客户端
        tcp_client_->Shutdown();
        
        LOG_INFO("Application shutdown");
    }
    
    std::string GetConfig(const std::string& key, const std::string& default_value) const {
        return default_value;
    }
    
    std::shared_ptr<TcpClient> GetTcpClient() const {
        return tcp_client_;
    }
    
    MessageRouter* GetMessageRouter() const {
        return message_router_.get();
    }
    
private:
    std::shared_ptr<TcpClient> tcp_client_;
    std::unique_ptr<MessageRouter> message_router_;
};

} // namespace mmo