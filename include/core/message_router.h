#pragma once

#include <unordered_map>
#include <functional>
#include <string>

namespace mmo {

class MessageRouter {
public:
    typedef int32_t MessageType;
    
    using MessageHandler = std::function<void(const std::string&)>;
    
    void RegisterHandler(MessageType type, MessageHandler handler);
    
    void HandleMessage(MessageType type, const std::string& payload);
    
private:
    std::unordered_map<MessageType, MessageHandler> handlers_;
};

} // namespace mmo