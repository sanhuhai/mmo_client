#pragma once

#include "ecs/component.h"
#include <string>
#include <vector>
#include <cstdint>
#include <ctime>

namespace mmo {

enum class ChatChan {
    Local = 0,      // 本地聊天
    World = 1,      // 世界聊天
    Party = 2,      // 队伍聊天
    Guild = 3,      // 公会聊天
    Whisper = 4,    // 私聊
    System = 5,     // 系统消息
    Trade = 6,      // 交易频道
    Battle = 7      // 战斗频道
};

struct ChatMsg {
    uint64_t messageId = 0;
    ChatChan channel = ChatChan::Local;
    std::string sender;
    std::string content;
    std::time_t timestamp = 0;
    bool isRead = false;
    
    ChatMsg() {
        timestamp = std::time(nullptr);
    }
    
    ChatMsg(ChatChan ch, const std::string& s, const std::string& c) 
        : channel(ch), sender(s), content(c) {
        timestamp = std::time(nullptr);
    }
};

class ChatComponent : public Component<ChatComponent> {
public:
    std::vector<ChatMsg> messages;
    int32_t unreadCount = 0;
    int32_t totalCount = 0;
    int32_t maxMessageCount = 100;
    
    ChatComponent() = default;
    
    // Add a new message
    bool AddMessage(const ChatMsg& message) {
        if (totalCount >= maxMessageCount) {
            // Remove oldest message if full
            messages.erase(messages.begin());
            totalCount--;
        }
        
        messages.push_back(message);
        totalCount++;
        if (!message.isRead) {
            unreadCount++;
        }
        
        return true;
    }
    
    // Get messages by channel
    std::vector<ChatMsg> GetMessagesByChannel(ChatChan channel) const {
        std::vector<ChatMsg> result;
        for (const auto& message : messages) {
            if (message.channel == channel) {
                result.push_back(message);
            }
        }
        return result;
    }
    
    // Get all messages
    std::vector<ChatMsg>& GetMessages() {
        return messages;
    }
    
    // Get unread messages
    std::vector<ChatMsg> GetUnreadMessages() const {
        std::vector<ChatMsg> result;
        for (const auto& message : messages) {
            if (!message.isRead) {
                result.push_back(message);
            }
        }
        return result;
    }
    
    // Mark message as read
    bool MarkAsRead(uint64_t messageId) {
        for (auto& message : messages) {
            if (message.messageId == messageId && !message.isRead) {
                message.isRead = true;
                unreadCount--;
                return true;
            }
        }
        return false;
    }
    
    // Mark all messages as read
    void MarkAllAsRead() {
        for (auto& message : messages) {
            if (!message.isRead) {
                message.isRead = true;
            }
        }
        unreadCount = 0;
    }
    
    // Clear messages by channel
    int32_t ClearMessagesByChannel(ChatChan channel) {
        int32_t count = 0;
        auto it = messages.begin();
        while (it != messages.end()) {
            if (it->channel == channel) {
                if (!it->isRead) {
                    unreadCount--;
                }
                it = messages.erase(it);
                totalCount--;
                count++;
            } else {
                ++it;
            }
        }
        return count;
    }
    
    // Clear all messages
    void ClearAllMessages() {
        messages.clear();
        totalCount = 0;
        unreadCount = 0;
    }
    
    // Get unread count by channel
    int32_t GetUnreadCountByChannel(ChatChan channel) const {
        int32_t count = 0;
        for (const auto& message : messages) {
            if (message.channel == channel && !message.isRead) {
                count++;
            }
        }
        return count;
    }
};

} // namespace mmo
