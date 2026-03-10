#include "script/lua_register.h"
#include "core/application.h"
#include "core/message_router.h"
#include "core/logger.h"
#include "network/tcp_client.h"
#include "network/proto_connection.h"
#include "chat.pb.h"
#include "player.pb.h"
#include "ecs/world.h"
#include "ecs/entity.h"
#include "component/transform_component.h"
#include "component/player_component.h"
#include "component/weapon_component.h"
#include "component/attack_component.h"
#include "component/mail_component.h"
#include "component/chat_component.h"
#include "system/weapon_system.h"
#include "system/mail_system.h"
#include "system/chat_system.h"

#include <LuaBridge/LuaBridge.h>

namespace mmo {

void LuaRegister::RegisterAll(lua_State* L) {
    using namespace luabridge;

    RegisterApplication(L);
    RegisterNetwork(L);
    RegisterPlayer(L);
    RegisterChat(L);
    RegisterECS(L);
}

void LuaRegister::RegisterApplication(lua_State* L) {
    using namespace luabridge;

    getGlobalNamespace(L)
        .beginNamespace("Application")
        .addFunction("GetConfig", [](const std::string& key, const std::string& default_value) -> std::string {
            return Application::Instance().GetConfig(key, default_value);
        })
        .endNamespace();
}

void LuaRegister::RegisterNetwork(lua_State* L) {
    using namespace luabridge;

    getGlobalNamespace(L)
        .beginNamespace("Network")
        .addFunction("Connect", [](const std::string& host, uint16_t port) {
            return Application::Instance().GetTcpClient()->Connect(host, port);
        })
        .addFunction("Disconnect", []() {
            Application::Instance().GetTcpClient()->Disconnect();
        })
        .addFunction("IsConnected", []() {
            return Application::Instance().GetTcpClient()->IsConnected();
        })
        .addFunction("SendMessage", [](int32_t type, const std::string& payload) {
            auto conn = Application::Instance().GetTcpClient()->GetConnection();
            if (conn) {
                return conn->SendRawMessage(static_cast<mmo::MessageType>(type), payload);
            }
            return false;
        })
        .addFunction("RegisterHandler", [](int32_t type, luabridge::LuaRef handler) {
            Application::Instance().GetMessageRouter()->RegisterHandler(
                static_cast<MessageRouter::MessageType>(type),
                [handler](const std::string& payload) {
                    if (handler.isFunction()) {
                        handler(payload);
                    }
                }
            );
        })
        .endNamespace();
        
    // Register message types
    getGlobalNamespace(L)
        .beginNamespace("MsgType")
        .addProperty("HEARTBEAT", []() { return static_cast<int32_t>(mmo::MSG_HEARTBEAT); })
        .addProperty("ERROR", []() { return static_cast<int32_t>(mmo::MSG_ERROR); })
        .addProperty("LOGIN_REQUEST", []() { return static_cast<int32_t>(mmo::MSG_LOGIN_REQUEST); })
        .addProperty("LOGIN_RESPONSE", []() { return static_cast<int32_t>(mmo::MSG_LOGIN_RESPONSE); })
        .addProperty("LOGOUT_REQUEST", []() { return static_cast<int32_t>(mmo::MSG_LOGOUT_REQUEST); })
        .addProperty("LOGOUT_RESPONSE", []() { return static_cast<int32_t>(mmo::MSG_LOGOUT_RESPONSE); })
        .addProperty("PLAYER_MOVE_REQUEST", []() { return static_cast<int32_t>(mmo::MSG_PLAYER_MOVE_REQUEST); })
        .addProperty("PLAYER_MOVE_RESPONSE", []() { return static_cast<int32_t>(mmo::MSG_PLAYER_MOVE_RESPONSE); })
        .addProperty("PLAYER_MOVE_NOTIFY", []() { return static_cast<int32_t>(mmo::MSG_PLAYER_MOVE_NOTIFY); })
        .addProperty("PLAYER_ENTER_SCENE", []() { return static_cast<int32_t>(mmo::MSG_PLAYER_ENTER_SCENE); })
        .addProperty("PLAYER_LEAVE_SCENE", []() { return static_cast<int32_t>(mmo::MSG_PLAYER_LEAVE_SCENE); })
        .addProperty("SEND_CHAT_REQUEST", []() { return static_cast<int32_t>(mmo::MSG_SEND_CHAT_REQUEST); })
        .addProperty("SEND_CHAT_RESPONSE", []() { return static_cast<int32_t>(mmo::MSG_SEND_CHAT_RESPONSE); })
        .addProperty("RECEIVE_CHAT", []() { return static_cast<int32_t>(mmo::MSG_RECEIVE_CHAT); })
        .endNamespace();
}

void LuaRegister::RegisterPlayer(lua_State* L) {
    using namespace luabridge;

    getGlobalNamespace(L)
        .beginNamespace("Player")
        .addFunction("SendMove", [](float x, float y, float z) -> bool {
            auto conn = Application::Instance().GetTcpClient()->GetConnection();
            if (conn) {
                mmo::PlayerMoveRequest req;
                auto pos = req.mutable_target_position();
                pos->set_x(x);
                pos->set_y(y);
                pos->set_z(z);
                return conn->SendProtoMessage(mmo::MSG_PLAYER_MOVE_REQUEST, req);
            }
            return false;
        })
        .endNamespace();
}

void LuaRegister::RegisterChat(lua_State* L) {
    using namespace luabridge;

    getGlobalNamespace(L)
        .beginNamespace("Chat")
        .addFunction("SendMessage", [](const std::string& content) -> bool {
            auto conn = Application::Instance().GetTcpClient()->GetConnection();
            if (conn) {
                mmo::SendChatRequest req;
                req.set_channel(mmo::CHANNEL_WORLD);
                req.set_content(content);
                return conn->SendProtoMessage(mmo::MSG_SEND_CHAT_REQUEST, req);
            }
            return false;
        })
        .endNamespace();
}

void LuaRegister::RegisterECS(lua_State* L) {
    using namespace luabridge;

    // Register Vector3 (protobuf generated)
    getGlobalNamespace(L)
        .beginClass<::mmo::Vector3>("Vector3")
        .addConstructor<void(*)()>()
        .addFunction("x", static_cast<float(::mmo::Vector3::*)() const>(&::mmo::Vector3::x))
        .addFunction("y", static_cast<float(::mmo::Vector3::*)() const>(&::mmo::Vector3::y))
        .addFunction("z", static_cast<float(::mmo::Vector3::*)() const>(&::mmo::Vector3::z))
        .addFunction("set_x", &::mmo::Vector3::set_x)
        .addFunction("set_y", &::mmo::Vector3::set_y)
        .addFunction("set_z", &::mmo::Vector3::set_z)
        .endClass();

    // Register Entity
    getGlobalNamespace(L)
        .beginClass<Entity>("Entity")
        .addFunction("GetId", &Entity::GetId)
        .addFunction("IsValid", &Entity::IsValid)
        .endClass();

    // Register TransformComponent
    getGlobalNamespace(L)
        .beginClass<TransformComponent>("TransformComponent")
        .addFunction("GetPosition", [](TransformComponent* comp) -> ::mmo::Vector3* {
            return &comp->position;
        })
        .addFunction("GetRotation", [](TransformComponent* comp) -> ::mmo::Vector3* {
            return &comp->rotation;
        })
        .addFunction("GetScale", [](TransformComponent* comp) -> ::mmo::Vector3* {
            return &comp->scale;
        })
        .endClass();

    // Register PlayerComponent
    getGlobalNamespace(L)
        .beginClass<PlayerComponent>("PlayerComponent")
        .addFunction("GetPlayerId", [](PlayerComponent* comp) { return comp->playerId; })
        .addFunction("SetPlayerId", [](PlayerComponent* comp, uint64_t v) { comp->playerId = v; })
        .addFunction("GetName", [](PlayerComponent* comp) { return comp->name; })
        .addFunction("SetName", [](PlayerComponent* comp, const std::string& v) { comp->name = v; })
        .addFunction("GetLevel", [](PlayerComponent* comp) { return comp->level; })
        .addFunction("SetLevel", [](PlayerComponent* comp, int32_t v) { comp->level = v; })
        .addFunction("GetHp", [](PlayerComponent* comp) { return comp->hp; })
        .addFunction("SetHp", [](PlayerComponent* comp, int32_t v) { comp->hp = v; })
        .addFunction("GetMaxHp", [](PlayerComponent* comp) { return comp->maxHp; })
        .addFunction("SetMaxHp", [](PlayerComponent* comp, int32_t v) { comp->maxHp = v; })
        .addFunction("GetMp", [](PlayerComponent* comp) { return comp->mp; })
        .addFunction("SetMp", [](PlayerComponent* comp, int32_t v) { comp->mp = v; })
        .addFunction("GetMaxMp", [](PlayerComponent* comp) { return comp->maxMp; })
        .addFunction("SetMaxMp", [](PlayerComponent* comp, int32_t v) { comp->maxMp = v; })
        .addFunction("GetAttack", [](PlayerComponent* comp) { return comp->attack; })
        .addFunction("SetAttack", [](PlayerComponent* comp, int32_t v) { comp->attack = v; })
        .addFunction("GetDefense", [](PlayerComponent* comp) { return comp->defense; })
        .addFunction("SetDefense", [](PlayerComponent* comp, int32_t v) { comp->defense = v; })
        .addFunction("GetMoveSpeed", [](PlayerComponent* comp) { return comp->moveSpeed; })
        .addFunction("SetMoveSpeed", [](PlayerComponent* comp, float v) { comp->moveSpeed = v; })
        .addFunction("IsDead", &PlayerComponent::IsDead)
        .addFunction("IsAlive", &PlayerComponent::IsAlive)
        .addFunction("TakeDamage", &PlayerComponent::TakeDamage)
        .addFunction("Heal", &PlayerComponent::Heal)
        .endClass();

    // Register WeaponStats
    getGlobalNamespace(L)
        .beginClass<WeaponStats>("WeaponStats")
        .addFunction("GetBaseDamage", [](WeaponStats* s) { return s->baseDamage; })
        .addFunction("SetBaseDamage", [](WeaponStats* s, int32_t v) { s->baseDamage = v; })
        .addFunction("GetAttackSpeed", [](WeaponStats* s) { return s->attackSpeed; })
        .addFunction("SetAttackSpeed", [](WeaponStats* s, float v) { s->attackSpeed = v; })
        .addFunction("GetCriticalChance", [](WeaponStats* s) { return s->criticalChance; })
        .addFunction("SetCriticalChance", [](WeaponStats* s, float v) { s->criticalChance = v; })
        .addFunction("GetRange", [](WeaponStats* s) { return s->range; })
        .addFunction("SetRange", [](WeaponStats* s, float v) { s->range = v; })
        .endClass();

    // Register WeaponComponent
    getGlobalNamespace(L)
        .beginClass<WeaponComponent>("WeaponComponent")
        .addFunction("GetName", [](WeaponComponent* comp) { return comp->name; })
        .addFunction("SetName", [](WeaponComponent* comp, const std::string& v) { comp->name = v; })
        .addFunction("GetType", [](WeaponComponent* comp) { return comp->type; })
        .addFunction("SetType", [](WeaponComponent* comp, int32_t v) { comp->type = static_cast<WeaponType>(v); })
        .addFunction("GetLevel", [](WeaponComponent* comp) { return comp->level; })
        .addFunction("SetLevel", [](WeaponComponent* comp, int32_t v) { comp->level = v; })
        .addFunction("GetStats", [](WeaponComponent* comp) -> WeaponStats* { return &comp->stats; })
        .addFunction("IsEquipped", [](WeaponComponent* comp) { return comp->isEquipped; })
        .addFunction("SetEquipped", [](WeaponComponent* comp, bool v) { comp->isEquipped = v; })
        .addFunction("IsBroken", &WeaponComponent::IsBroken)
        .endClass();

    // Register AttackComponent
    getGlobalNamespace(L)
        .beginClass<AttackComponent>("AttackComponent")
        .addProperty("totalAttacks", &AttackComponent::totalAttacks)
        .addProperty("totalHits", &AttackComponent::totalHits)
        .addProperty("totalCriticals", &AttackComponent::totalCriticals)
        .addProperty("totalDamageDealt", &AttackComponent::totalDamageDealt)
        .addFunction("CanAttack", &AttackComponent::CanAttack)
        .addFunction("GetCriticalRate", &AttackComponent::GetCriticalRate)
        .endClass();

    // Register MailAttachment
    getGlobalNamespace(L)
        .beginClass<MailAttachment>("MailAttachment")
        .addFunction("GetItemId", [](MailAttachment* a) { return a->itemId; })
        .addFunction("SetItemId", [](MailAttachment* a, uint64_t v) { a->itemId = v; })
        .addFunction("GetItemName", [](MailAttachment* a) { return a->itemName; })
        .addFunction("SetItemName", [](MailAttachment* a, const std::string& v) { a->itemName = v; })
        .addFunction("GetQuantity", [](MailAttachment* a) { return a->quantity; })
        .addFunction("SetQuantity", [](MailAttachment* a, int32_t v) { a->quantity = v; })
        .endClass();

    // Register Mail
    getGlobalNamespace(L)
        .beginClass<Mail>("Mail")
        .addFunction("GetMailId", [](Mail* m) { return m->mailId; })
        .addFunction("GetSender", [](Mail* m) { return m->sender; })
        .addFunction("GetSubject", [](Mail* m) { return m->subject; })
        .addFunction("GetContent", [](Mail* m) { return m->content; })
        .addFunction("GetStatus", [](Mail* m) { return static_cast<int32_t>(m->status); })
        .addFunction("GetType", [](Mail* m) { return static_cast<int32_t>(m->type); })
        .addFunction("IsExpired", &Mail::IsExpired)
        .addFunction("HasAttachments", &Mail::HasAttachments)
        .addFunction("CanClaim", &Mail::CanClaim)
        .endClass();

    // Register MailComponent
    getGlobalNamespace(L)
        .beginClass<MailComponent>("MailComponent")
        .addFunction("GetUnreadCount", [](MailComponent* comp) { return comp->unreadCount; })
        .addFunction("GetTotalCount", [](MailComponent* comp) { return comp->totalCount; })
        .addFunction("IsFull", &MailComponent::IsFull)
        .endClass();

    // Register MailSystem
    getGlobalNamespace(L)
        .beginClass<MailSystem>("MailSystem")
        .addFunction("SendSystemMail", &MailSystem::SendSystemMail)
        .addFunction("MarkMailAsRead", &MailSystem::MarkMailAsRead)
        .addFunction("ClaimMailAttachments", &MailSystem::ClaimMailAttachments)
        .addFunction("DeleteMail", &MailSystem::DeleteMail)
        .endClass();

    // Register ChatMsg
    getGlobalNamespace(L)
        .beginClass<ChatMsg>("ChatMsg")
        .addFunction("GetMessageId", [](ChatMsg* m) { return m->messageId; })
        .addFunction("GetChannel", [](ChatMsg* m) { return static_cast<int32_t>(m->channel); })
        .addFunction("GetSender", [](ChatMsg* m) { return m->sender; })
        .addFunction("GetContent", [](ChatMsg* m) { return m->content; })
        .addFunction("GetTimestamp", [](ChatMsg* m) { return m->timestamp; })
        .addFunction("IsRead", [](ChatMsg* m) { return m->isRead; })
        .endClass();

    // Register ChatComponent
    getGlobalNamespace(L)
        .beginClass<ChatComponent>("ChatComponent")
        .addFunction("GetUnreadCount", [](ChatComponent* comp) { return comp->unreadCount; })
        .addFunction("GetTotalCount", [](ChatComponent* comp) { return comp->totalCount; })
        .endClass();

    // Register ChatSystem
    getGlobalNamespace(L)
        .beginClass<ChatSystem>("ChatSystem")
        .addFunction("SendMessage", &ChatSystem::SendMessage)
        .addFunction("SendWhisper", &ChatSystem::SendWhisper)
        .addFunction("SendSystemMessage", &ChatSystem::SendSystemMessage)
        .addFunction("MarkMessageAsRead", &ChatSystem::MarkMessageAsRead)
        .addFunction("MarkAllMessagesAsRead", &ChatSystem::MarkAllMessagesAsRead)
        .addFunction("ClearMessagesByChannel", &ChatSystem::ClearMessagesByChannel)
        .addFunction("ClearAllMessages", &ChatSystem::ClearAllMessages)
        .addFunction("GetUnreadCount", &ChatSystem::GetUnreadCount)
        .endClass();

    // Register WeaponSystem
    getGlobalNamespace(L)
        .beginClass<WeaponSystem>("WeaponSystem")
        .addFunction("AttackTarget", &WeaponSystem::AttackTarget)
        .addFunction("AttackTargetById", &WeaponSystem::AttackTargetById)
        .endClass();

    // Register World
    getGlobalNamespace(L)
        .beginClass<World>("World")
        .addConstructor<void(*)()>()
        .addFunction("CreateEntity", &World::CreateEntity)
        .addFunction("DestroyEntity", &World::DestroyEntity)
        .addFunction("IsEntityValid", &World::IsEntityValid)
        .addFunction("Update", &World::Update)
        .addFunction("Initialize", &World::Initialize)
        .addFunction("Shutdown", &World::Shutdown)
        .addFunction("AddTransformComponent", [](World* world, Entity entity, float x, float y, float z) -> TransformComponent* {
            ::mmo::Vector3 pos;
            pos.set_x(x);
            pos.set_y(y);
            pos.set_z(z);
            return world->AddComponent<TransformComponent>(entity, pos);
        })
        .addFunction("AddPlayerComponent", [](World* world, Entity entity) -> PlayerComponent* {
            return world->AddComponent<PlayerComponent>(entity);
        })
        .addFunction("AddWeaponComponent", [](World* world, Entity entity) -> WeaponComponent* {
            return world->AddComponent<WeaponComponent>(entity);
        })
        .addFunction("AddAttackComponent", [](World* world, Entity entity) -> AttackComponent* {
            return world->AddComponent<AttackComponent>(entity);
        })
        .addFunction("AddWeaponSystem", [](World* world) -> WeaponSystem* {
            return world->AddSystem<WeaponSystem>();
        })
        .addFunction("GetTransformComponent", [](World* world, Entity entity) -> TransformComponent* {
            return world->GetComponent<TransformComponent>(entity);
        })
        .addFunction("GetPlayerComponent", [](World* world, Entity entity) -> PlayerComponent* {
            return world->GetComponent<PlayerComponent>(entity);
        })
        .addFunction("GetWeaponComponent", [](World* world, Entity entity) -> WeaponComponent* {
            return world->GetComponent<WeaponComponent>(entity);
        })
        .addFunction("GetAttackComponent", [](World* world, Entity entity) -> AttackComponent* {
            return world->GetComponent<AttackComponent>(entity);
        })
        .addFunction("AddMailComponent", [](World* world, Entity entity) -> MailComponent* {
            return world->AddComponent<MailComponent>(entity);
        })
        .addFunction("GetMailComponent", [](World* world, Entity entity) -> MailComponent* {
            return world->GetComponent<MailComponent>(entity);
        })
        .addFunction("AddMailSystem", [](World* world) -> MailSystem* {
            return world->AddSystem<MailSystem>();
        })
        .addFunction("GetMailSystem", [](World* world) -> MailSystem* {
            return world->GetSystem<MailSystem>();
        })
        .addFunction("AddChatComponent", [](World* world, Entity entity) -> ChatComponent* {
            return world->AddComponent<ChatComponent>(entity);
        })
        .addFunction("GetChatComponent", [](World* world, Entity entity) -> ChatComponent* {
            return world->GetComponent<ChatComponent>(entity);
        })
        .addFunction("AddChatSystem", [](World* world) -> ChatSystem* {
            return world->AddSystem<ChatSystem>();
        })
        .addFunction("GetChatSystem", [](World* world) -> ChatSystem* {
            return world->GetSystem<ChatSystem>();
        })
        .addFunction("GetWeaponSystem", [](World* world) -> WeaponSystem* {
            return world->GetSystem<WeaponSystem>();
        })
        .endClass();
}

} // namespace mmo