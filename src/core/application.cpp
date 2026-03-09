#include "core/application.h"
#include "core/logger.h"
#include "core/message_router.h"
#include "network/tcp_client.h"
#include "script/lua_engine.h"

#include <thread>
#include <chrono>

namespace mmo {

class Application::Impl {
public:
    Impl() {
        tcp_client_ = std::make_shared<TcpClient>();
        message_router_ = std::make_unique<MessageRouter>();
    }
    
    bool Initialize() {
        // Initialize logger
        Logger::Instance().Initialize();
        
        // Initialize network client
        if (!tcp_client_->Initialize()) {
            LOG_ERROR("Failed to initialize TCP client");
            return false;
        }
        
        // Set message handler
        tcp_client_->SetMessageHandler([this](int32_t type, const std::string& payload) {
            message_router_->HandleMessage(static_cast<MessageRouter::MessageType>(type), payload);
        });
        
        LOG_INFO("Application initialized successfully");
        return true;
    }
    
    void Run() {
        LOG_INFO("Application started");
        
        // Main loop
        while (true) {
            // Update network
            tcp_client_->Update();
            
            // Update Lua
            mmo::LuaEngine::Instance().Update();
            
            // Sleep for a short time
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        
        LOG_INFO("Application stopped");
    }
    
    void Shutdown() {
        // Shutdown network client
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

Application& Application::Instance() {
    static Application instance;
    return instance;
}

bool Application::Initialize() {
    impl_ = std::make_unique<Impl>();
    return impl_->Initialize();
}

void Application::Run() {
    if (impl_) {
        impl_->Run();
    }
}

void Application::Shutdown() {
    if (impl_) {
        impl_->Shutdown();
    }
}

std::string Application::GetConfig(const std::string& key, const std::string& default_value) const {
    if (impl_) {
        return impl_->GetConfig(key, default_value);
    }
    return default_value;
}

std::shared_ptr<TcpClient> Application::GetTcpClient() const {
    if (impl_) {
        return impl_->GetTcpClient();
    }
    return nullptr;
}

MessageRouter* Application::GetMessageRouter() const {
    if (impl_) {
        return impl_->GetMessageRouter();
    }
    return nullptr;
}

} // namespace mmo