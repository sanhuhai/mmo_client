#pragma once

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
   // 获取配置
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

} // namespace mmo