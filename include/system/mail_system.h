#pragma once

#include "ecs/system.h"
#include "ecs/world.h"
#include "component/mail_component.h"
#include "component/player_component.h"
#include "core/logger.h"
#include <random>

namespace mmo {

class MailSystem : public System<MailComponent, PlayerComponent> {
public:
    MailSystem() : randomEngine_(randomDevice_()) {}
    
    void Initialize() override {
        LOG_INFO("MailSystem initialized");
    }
    
    void Update(float deltaTime) override {
        if (!world_) return;
        
        auto entities = world_->GetEntitiesWithComponents<MailComponent, PlayerComponent>();
        
        for (auto& entity : entities) {
            auto* mailComp = world_->GetComponent<MailComponent>(entity);
            auto* playerComp = world_->GetComponent<PlayerComponent>(entity);
            
            if (!mailComp || !playerComp) continue;
            
            // Clean expired mails
            int32_t expired = mailComp->CleanExpiredMails();
            if (expired > 0) {
                LOG_INFO("Cleaned {} expired mails for player {}", expired, playerComp->playerId);
            }
        }
    }
    
    void Shutdown() override {
        LOG_INFO("MailSystem shutdown");
    }
    
    // Send mail to player
    bool SendMail(Entity playerEntity, const Mail& mail) {
        if (!world_) return false;
        
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        auto* playerComp = world_->GetComponent<PlayerComponent>(playerEntity);
        
        if (!mailComp || !playerComp) return false;
        
        if (mailComp->IsFull()) {
            LOG_WARN("Mail box is full for player {}", playerComp->playerId);
            return false;
        }
        
        // Generate unique mail ID if not provided
        Mail newMail = mail;
        if (newMail.mailId == 0) {
            newMail.mailId = GenerateMailId();
        }
        
        bool success = mailComp->AddMail(newMail);
        if (success) {
            LOG_INFO("Sent mail to player {}: {}", playerComp->playerId, newMail.subject);
        }
        
        return success;
    }
    
    // Send system mail to player
    bool SendSystemMail(Entity playerEntity, const std::string& subject, const std::string& content) {
        Mail mail;
        mail.sender = "System";
        mail.subject = subject;
        mail.content = content;
        mail.type = MailType::System;
        
        return SendMail(playerEntity, mail);
    }
    
    // Send mail with attachments
    bool SendMailWithAttachment(Entity playerEntity, const std::string& sender, 
                               const std::string& subject, const std::string& content, 
                               const std::vector<MailAttachment>& attachments) {
        Mail mail;
        mail.sender = sender;
        mail.subject = subject;
        mail.content = content;
        mail.attachments = attachments;
        mail.hasAttachments = true;
        
        return SendMail(playerEntity, mail);
    }
    
    // Send mail with gold
    bool SendMailWithGold(Entity playerEntity, const std::string& sender, 
                         const std::string& subject, const std::string& content, 
                         int32_t gold, int32_t silver = 0, int32_t copper = 0) {
        Mail mail;
        mail.sender = sender;
        mail.subject = subject;
        mail.content = content;
        mail.gold = gold;
        mail.silver = silver;
        mail.copper = copper;
        mail.hasAttachments = true;
        
        return SendMail(playerEntity, mail);
    }
    
    // Get mail count for player
    std::pair<int32_t, int32_t> GetMailCount(Entity playerEntity) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return {0, 0};
        }
        return {mailComp->totalCount, mailComp->unreadCount};
    }
    
    // Get all mails for player
    std::vector<Mail> GetAllMails(Entity playerEntity) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return {};
        }
        return mailComp->GetMails();
    }
    
    // Get unread mails for player
    std::vector<Mail> GetUnreadMails(Entity playerEntity) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return {};
        }
        return mailComp->GetUnreadMails();
    }
    
    // Mark mail as read
    bool MarkMailAsRead(Entity playerEntity, uint64_t mailId) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return false;
        }
        return mailComp->MarkAsRead(mailId);
    }
    
    // Claim attachments
    bool ClaimMailAttachments(Entity playerEntity, uint64_t mailId) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return false;
        }
        
        Mail* mail = mailComp->GetMail(mailId);
        if (!mail) {
            return false;
        }
        
        if (mail->CanClaim()) {
            // Here you would normally add items to player inventory
            // and add currency to player's wallet
            LOG_INFO("Claimed attachments from mail {} for player", mailId);
            return mailComp->ClaimAttachments(mailId);
        }
        
        return false;
    }
    
    // Delete mail
    bool DeleteMail(Entity playerEntity, uint64_t mailId) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return false;
        }
        return mailComp->DeleteMail(mailId);
    }
    
    // Clean all expired mails for player
    int32_t CleanExpiredMails(Entity playerEntity) {
        auto* mailComp = world_->GetComponent<MailComponent>(playerEntity);
        if (!mailComp) {
            return 0;
        }
        return mailComp->CleanExpiredMails();
    }
    
private:
    // Generate unique mail ID
    uint64_t GenerateMailId() {
        std::uniform_int_distribution<uint64_t> dist(1000000, 9999999);
        return dist(randomEngine_);
    }
    
    std::random_device randomDevice_;
    std::mt19937 randomEngine_;
};

} // namespace mmo
