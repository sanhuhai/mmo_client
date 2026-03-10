#pragma once

#include "ecs/component.h"
#include <string>
#include <vector>
#include <cstdint>
#include <ctime>

namespace mmo {

enum class MailStatus {
    Unread = 0,
    Read = 1,
    Claimed = 2,
    Deleted = 3
};

enum class MailType {
    System = 0,
    Player = 1,
    Guild = 2,
    Event = 3,
    Auction = 4
};

struct MailAttachment {
    uint64_t itemId = 0;
    std::string itemName;
    int32_t quantity = 1;
    int32_t quality = 0;
    bool isBound = false;
};

struct Mail {
    uint64_t mailId = 0;
    std::string sender;
    std::string subject;
    std::string content;
    MailType type = MailType::System;
    MailStatus status = MailStatus::Unread;
    std::time_t sendTime = 0;
    std::time_t expireTime = 0;
    int32_t gold = 0;
    int32_t silver = 0;
    int32_t copper = 0;
    std::vector<MailAttachment> attachments;
    bool hasAttachments = false;
    
    Mail() {
        sendTime = std::time(nullptr);
        expireTime = sendTime + (7 * 24 * 60 * 60); // 7 days
    }
    
    bool IsExpired() const {
        return std::time(nullptr) > expireTime;
    }
    
    bool HasAttachments() const {
        return !attachments.empty() || gold > 0 || silver > 0 || copper > 0;
    }
    
    bool CanClaim() const {
        return status == MailStatus::Unread && HasAttachments();
    }
};

class MailComponent : public Component<MailComponent> {
public:
    std::vector<Mail> mails;
    int32_t unreadCount = 0;
    int32_t totalCount = 0;
    int32_t maxMailCount = 50;
    
    MailComponent() = default;
    
    // Add a new mail
    bool AddMail(const Mail& mail) {
        if (totalCount >= maxMailCount) {
            return false;
        }
        
        mails.push_back(mail);
        totalCount++;
        if (mail.status == MailStatus::Unread) {
            unreadCount++;
        }
        
        return true;
    }
    
    // Get mail by ID
    Mail* GetMail(uint64_t mailId) {
        for (auto& mail : mails) {
            if (mail.mailId == mailId) {
                return &mail;
            }
        }
        return nullptr;
    }
    
    // Get all mails
    std::vector<Mail>& GetMails() {
        return mails;
    }
    
    // Get unread mails
    std::vector<Mail> GetUnreadMails() const {
        std::vector<Mail> result;
        for (const auto& mail : mails) {
            if (mail.status == MailStatus::Unread) {
                result.push_back(mail);
            }
        }
        return result;
    }
    
    // Mark mail as read
    bool MarkAsRead(uint64_t mailId) {
        Mail* mail = GetMail(mailId);
        if (mail && mail->status == MailStatus::Unread) {
            mail->status = MailStatus::Read;
            unreadCount--;
            return true;
        }
        return false;
    }
    
    // Claim attachments from mail
    bool ClaimAttachments(uint64_t mailId) {
        Mail* mail = GetMail(mailId);
        if (mail && mail->CanClaim()) {
            mail->status = MailStatus::Claimed;
            return true;
        }
        return false;
    }
    
    // Delete mail
    bool DeleteMail(uint64_t mailId) {
        auto it = std::find_if(mails.begin(), mails.end(), [mailId](const Mail& mail) {
            return mail.mailId == mailId;
        });
        
        if (it != mails.end()) {
            if (it->status == MailStatus::Unread) {
                unreadCount--;
            }
            mails.erase(it);
            totalCount--;
            return true;
        }
        return false;
    }
    
    // Clean expired mails
    int32_t CleanExpiredMails() {
        int32_t count = 0;
        auto it = mails.begin();
        while (it != mails.end()) {
            if (it->IsExpired()) {
                if (it->status == MailStatus::Unread) {
                    unreadCount--;
                }
                it = mails.erase(it);
                totalCount--;
                count++;
            } else {
                ++it;
            }
        }
        return count;
    }
    
    // Check if mail box is full
    bool IsFull() const {
        return totalCount >= maxMailCount;
    }
};

} // namespace mmo
