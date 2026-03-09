#include <iostream>
#include <string>
#include <memory>

namespace mmo {

class TcpClient;
class MessageRouter;

class Application {
public:
    static Application& Instance();
    
    bool Initialize();
    void Run();
    void Shutdown();
    std::string GetConfig(const std::string& key, const std::string& default_value = "") const;
    std::shared_ptr<TcpClient> GetTcpClient() const;
    MessageRouter* GetMessageRouter() const;
    
private:
    Application() = default;
    ~Application() = default;
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    
    class Impl;
    std::unique_ptr<Impl> impl_;
};

class Application::Impl {
public:
    Impl() {}
    
    bool Initialize() {
        return true;
    }
    
    void Run() {}
    
    void Shutdown() {}
    
    std::string GetConfig(const std::string& key, const std::string& default_value) const {
        return default_value;
    }
    
    std::shared_ptr<TcpClient> GetTcpClient() const {
        return nullptr;
    }
    
    MessageRouter* GetMessageRouter() const {
        return nullptr;
    }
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

int main() {
    auto& app = mmo::Application::Instance();
    app.Initialize();
    app.Run();
    app.Shutdown();
    return 0;
}