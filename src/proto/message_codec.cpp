#include "proto/message_codec.h"

namespace mmo {

// Private helper functions
void MessageCodec::EncodeLength(uint32_t length, char* buffer) {
    buffer[0] = static_cast<char>((length >> 24) & 0xFF);
    buffer[1] = static_cast<char>((length >> 16) & 0xFF);
    buffer[2] = static_cast<char>((length >> 8) & 0xFF);
    buffer[3] = static_cast<char>(length & 0xFF);
}

uint32_t MessageCodec::DecodeLength(const char* buffer) {
    return (static_cast<uint32_t>(static_cast<unsigned char>(buffer[0])) << 24) |
           (static_cast<uint32_t>(static_cast<unsigned char>(buffer[1])) << 16) |
           (static_cast<uint32_t>(static_cast<unsigned char>(buffer[2])) << 8) |
           static_cast<uint32_t>(static_cast<unsigned char>(buffer[3]));
}

std::vector<char> MessageCodec::EncodeMessage(MessageType type, const std::string& payload) {
    // Create game message
    GameMessage game_msg;
    game_msg.set_type(type);
    game_msg.set_sequence(0); // Client does not use sequence number for now
    game_msg.set_timestamp(time(nullptr));
    game_msg.set_payload(payload);

    // Serialize game message
    std::string game_msg_str;
    game_msg.SerializeToString(&game_msg_str);

    // Calculate total length
    uint32_t total_size = static_cast<uint32_t>(game_msg_str.size());

    // Build final buffer
    std::vector<char> buffer(HEADER_SIZE + total_size);

    // Write length
    this->EncodeLength(total_size, buffer.data());

    // Write message body
    memcpy(buffer.data() + HEADER_SIZE, game_msg_str.data(), total_size);

    return buffer;
}

uint32_t MessageCodec::DecodeHeader(const std::vector<char>& buffer) {
    if (buffer.size() < HEADER_SIZE) {
        return 0;
    }
    return this->DecodeLength(buffer.data());
}

bool MessageCodec::DecodeMessage(const std::vector<char>& buffer, MessageType& type, std::string& payload) {
    if (buffer.size() < HEADER_SIZE) {
        return false;
    }

    uint32_t body_size = this->DecodeLength(buffer.data());
    if (buffer.size() != HEADER_SIZE + body_size) {
        return false;
    }

    // Parse game message
    GameMessage game_msg;
    if (!game_msg.ParseFromArray(buffer.data() + HEADER_SIZE, body_size)) {
        return false;
    }

    type = game_msg.type();
    payload = game_msg.payload();

    return true;
}

} // namespace mmo
