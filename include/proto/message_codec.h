#pragma once

#include <vector>
#include <string>
#include "game.pb.h"

namespace mmo {

class MessageCodec {
public:
    static const size_t HEADER_SIZE = 4;
    
    std::vector<char> EncodeMessage(MessageType type, const std::string& payload);
    uint32_t DecodeHeader(const std::vector<char>& buffer);
    bool DecodeMessage(const std::vector<char>& buffer, MessageType& type, std::string& payload);
    
private:
    void EncodeLength(uint32_t length, char* buffer);
    uint32_t DecodeLength(const char* buffer);
};

} // namespace mmo