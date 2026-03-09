#pragma once

namespace mmo {

// 消息类型定义
typedef int32_t MessageType;

// 消息类型常量
enum MessageTypeEnum {
    MSG_LOGIN_REQUEST = 1,
    MSG_LOGIN_RESPONSE = 2,
    MSG_PLAYER_MOVE_REQUEST = 3,
    MSG_PLAYER_MOVE_RESPONSE = 4,
    MSG_SEND_CHAT_REQUEST = 5,
    MSG_SEND_CHAT_RESPONSE = 6,
    MSG_CHAT_MESSAGE = 7
};

} // namespace mmo