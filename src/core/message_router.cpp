#include "core/message_router.h"
#include "core/logger.h"

namespace mmo {

void MessageRouter::RegisterHandler(MessageType type, MessageHandler handler) {
    handlers_[type] = std::move(handler);
}

void MessageRouter::HandleMessage(MessageType type, const std::string& payload) {
    auto it = handlers_.find(type);
    if (it != handlers_.end()) {
        try {
            it->second(payload);
        } catch (const std::exception& e) {
            LOG_ERROR("Message handler exception: %s", e.what());
        }
    } else {
        LOG_WARN("No handler for message type: %d", type);
    }
}

} // namespace mmo