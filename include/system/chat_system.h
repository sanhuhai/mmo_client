#pragma once

#include "ecs/system.h"
#include "ecs/world.h"
#include "component/chat_component.h"
#include "component/player_component.h"
#include "core/logger.h"
#include <random>

namespace mmo {

class ChatSystem : public System<ChatComponent, PlayerComponent> {
public:
    ChatSystem() : randomEngine_(randomDevice_()) {}
    
    void Initialize() override {
        LOG_INFO("ChatSystem initialized");
    }
    
    void Update(float deltaTime) override {
        // No need for regular updates
    }
    
    void Shutdown() override {
        LOG_INFO("ChatSystem shutdown");
    }
    
    // Send chat message
    bool SendMessage(Entity playerEntity, int32_t channel, const std::string& content) {
        if (!world_) return false;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        auto* playerComp = world_->GetComponent<PlayerComponent>(playerEntity);
        
        if (!chatComp || !playerComp) return false;
        
        // Create chat message
        ChatMsg message(static_cast<ChatChan>(channel), playerComp->name, content);
        message.messageId = GenerateMessageId();
        
        // Add to local messages
        chatComp->AddMessage(message);
        
        // Send to server (if not local chat)
        if (channel != 0) { // 0 is Local channel
            // Here you would send the message to the server
            // For now, just log it
            LOG_INFO("Player {} sent message to channel {}: {}", 
                     playerComp->name, channel, content);
        }
        
        return true;
    }
    
    // Send whisper message
    bool SendWhisper(Entity playerEntity, const std::string& targetName, const std::string& content) {
        if (!world_) return false;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        auto* playerComp = world_->GetComponent<PlayerComponent>(playerEntity);
        
        if (!chatComp || !playerComp) return false;
        
        // Create whisper message
        ChatMsg message(ChatChan::Whisper, playerComp->name, content);
        message.messageId = GenerateMessageId();
        
        // Add to local messages
        chatComp->AddMessage(message);
        
        // Send to server
        LOG_INFO("Player {} whispered to {}: {}", 
                 playerComp->name, targetName, content);
        
        return true;
    }
    
    // Send system message
    bool SendSystemMessage(Entity playerEntity, const std::string& content) {
        if (!world_) return false;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return false;
        
        // Create system message
        ChatMsg message(ChatChan::System, "System", content);
        message.messageId = GenerateMessageId();
        
        // Add to local messages
        chatComp->AddMessage(message);
        
        return true;
    }
    
    // Get messages by channel
    std::vector<ChatMsg> GetMessagesByChannel(Entity playerEntity, int32_t channel) {
        if (!world_) return {};
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return {};
        
        return chatComp->GetMessagesByChannel(static_cast<ChatChan>(channel));
    }
    
    // Get all messages
    std::vector<ChatMsg> GetAllMessages(Entity playerEntity) {
        if (!world_) return {};
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return {};
        
        return chatComp->GetMessages();
    }
    
    // Get unread messages
    std::vector<ChatMsg> GetUnreadMessages(Entity playerEntity) {
        if (!world_) return {};
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return {};
        
        return chatComp->GetUnreadMessages();
    }
    
    // Mark message as read
    bool MarkMessageAsRead(Entity playerEntity, uint64_t messageId) {
        if (!world_) return false;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return false;
        
        return chatComp->MarkAsRead(messageId);
    }
    
    // Mark all messages as read
    void MarkAllMessagesAsRead(Entity playerEntity) {
        if (!world_) return;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return;
        
        chatComp->MarkAllAsRead();
    }
    
    // Clear messages by channel
    int32_t ClearMessagesByChannel(Entity playerEntity, int32_t channel) {
        if (!world_) return 0;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return 0;
        
        return chatComp->ClearMessagesByChannel(static_cast<ChatChan>(channel));
    }
    
    // Clear all messages
    void ClearAllMessages(Entity playerEntity) {
        if (!world_) return;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return;
        
        chatComp->ClearAllMessages();
    }
    
    // Get unread count
    int32_t GetUnreadCount(Entity playerEntity) {
        if (!world_) return 0;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return 0;
        
        return chatComp->unreadCount;
    }
    
    // Get unread count by channel
    int32_t GetUnreadCountByChannel(Entity playerEntity, int32_t channel) {
        if (!world_) return 0;
        
        auto* chatComp = world_->GetComponent<ChatComponent>(playerEntity);
        if (!chatComp) return 0;
        
        return chatComp->GetUnreadCountByChannel(static_cast<ChatChan>(channel));
    }
    
private:
    // Generate unique message ID
    uint64_t GenerateMessageId() {
        std::uniform_int_distribution<uint64_t> dist(1000000, 9999999);
        return dist(randomEngine_);
    }
    
    // Handle chat message from server
    void HandleChatMessage(const std::string& message) {
        // Parse message and distribute to relevant players
        LOG_INFO("Received chat message from server: {}", message);
    }
    
    std::random_device randomDevice_;
    std::mt19937 randomEngine_;
};

} // namespace mmo
