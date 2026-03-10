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
// #include "component/task_component.h"
#include "system/weapon_system.h"
#include "system/mail_system.h"
#include "system/chat_system.h"
// #include "system/task_system.h"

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
        .beginClass<mmo::Entity>("Entity")
        .addFunction("GetId", &mmo::Entity::GetId)
        .addFunction("IsValid", &mmo::Entity::IsValid)
        .endClass();

    // Register TransformComponent
    getGlobalNamespace(L)
        .beginClass<mmo::TransformComponent>("TransformComponent")
        .addFunction("GetPosition", [](mmo::TransformComponent* comp) -> ::mmo::Vector3* {
            return &comp->position;
        })
        .addFunction("GetRotation", [](mmo::TransformComponent* comp) -> ::mmo::Vector3* {
            return &comp->rotation;
        })
        .addFunction("GetScale", [](mmo::TransformComponent* comp) -> ::mmo::Vector3* {
            return &comp->scale;
        })
        .endClass();

    // Register PlayerComponent
    getGlobalNamespace(L)
        .beginClass<mmo::PlayerComponent>("PlayerComponent")
        .addFunction("GetPlayerId", [](mmo::PlayerComponent* comp) { return comp->playerId; })
        .addFunction("SetPlayerId", [](mmo::PlayerComponent* comp, uint64_t v) { comp->playerId = v; })
        .addFunction("GetName", [](mmo::PlayerComponent* comp) { return comp->name; })
        .addFunction("SetName", [](mmo::PlayerComponent* comp, const std::string& v) { comp->name = v; })
        .addFunction("GetLevel", [](mmo::PlayerComponent* comp) { return comp->level; })
        .addFunction("SetLevel", [](mmo::PlayerComponent* comp, int32_t v) { comp->level = v; })
        .addFunction("GetHp", [](mmo::PlayerComponent* comp) { return comp->hp; })
        .addFunction("SetHp", [](mmo::PlayerComponent* comp, int32_t v) { comp->hp = v; })
        .addFunction("GetMaxHp", [](mmo::PlayerComponent* comp) { return comp->maxHp; })
        .addFunction("SetMaxHp", [](mmo::PlayerComponent* comp, int32_t v) { comp->maxHp = v; })
        .addFunction("GetMp", [](mmo::PlayerComponent* comp) { return comp->mp; })
        .addFunction("SetMp", [](mmo::PlayerComponent* comp, int32_t v) { comp->mp = v; })
        .addFunction("GetMaxMp", [](mmo::PlayerComponent* comp) { return comp->maxMp; })
        .addFunction("SetMaxMp", [](mmo::PlayerComponent* comp, int32_t v) { comp->maxMp = v; })
        .addFunction("GetAttack", [](mmo::PlayerComponent* comp) { return comp->attack; })
        .addFunction("SetAttack", [](mmo::PlayerComponent* comp, int32_t v) { comp->attack = v; })
        .addFunction("GetDefense", [](mmo::PlayerComponent* comp) { return comp->defense; })
        .addFunction("SetDefense", [](mmo::PlayerComponent* comp, int32_t v) { comp->defense = v; })
        .addFunction("GetMoveSpeed", [](mmo::PlayerComponent* comp) { return comp->moveSpeed; })
        .addFunction("SetMoveSpeed", [](mmo::PlayerComponent* comp, float v) { comp->moveSpeed = v; })
        .addFunction("IsDead", &mmo::PlayerComponent::IsDead)
        .addFunction("IsAlive", &mmo::PlayerComponent::IsAlive)
        .addFunction("TakeDamage", &mmo::PlayerComponent::TakeDamage)
        .addFunction("Heal", &mmo::PlayerComponent::Heal)
        .endClass();

    // Register WeaponStats
    getGlobalNamespace(L)
        .beginClass<mmo::WeaponStats>("WeaponStats")
        .addFunction("GetBaseDamage", [](mmo::WeaponStats* s) { return s->baseDamage; })
        .addFunction("SetBaseDamage", [](mmo::WeaponStats* s, int32_t v) { s->baseDamage = v; })
        .addFunction("GetAttackSpeed", [](mmo::WeaponStats* s) { return s->attackSpeed; })
        .addFunction("SetAttackSpeed", [](mmo::WeaponStats* s, float v) { s->attackSpeed = v; })
        .addFunction("GetCriticalChance", [](mmo::WeaponStats* s) { return s->criticalChance; })
        .addFunction("SetCriticalChance", [](mmo::WeaponStats* s, float v) { s->criticalChance = v; })
        .addFunction("GetRange", [](mmo::WeaponStats* s) { return s->range; })
        .addFunction("SetRange", [](mmo::WeaponStats* s, float v) { s->range = v; })
        .endClass();

    // Register WeaponComponent
    getGlobalNamespace(L)
        .beginClass<mmo::WeaponComponent>("WeaponComponent")
        .addFunction("GetName", [](mmo::WeaponComponent* comp) { return comp->name; })
        .addFunction("SetName", [](mmo::WeaponComponent* comp, const std::string& v) { comp->name = v; })
        .addFunction("GetType", [](mmo::WeaponComponent* comp) { return comp->type; })
        .addFunction("SetType", [](mmo::WeaponComponent* comp, int32_t v) { comp->type = static_cast<mmo::WeaponType>(v); })
        .addFunction("GetLevel", [](mmo::WeaponComponent* comp) { return comp->level; })
        .addFunction("SetLevel", [](mmo::WeaponComponent* comp, int32_t v) { comp->level = v; })
        .addFunction("GetStats", [](mmo::WeaponComponent* comp) -> mmo::WeaponStats* { return &comp->stats; })
        .addFunction("IsEquipped", [](mmo::WeaponComponent* comp) { return comp->isEquipped; })
        .addFunction("SetEquipped", [](mmo::WeaponComponent* comp, bool v) { comp->isEquipped = v; })
        .addFunction("IsBroken", &mmo::WeaponComponent::IsBroken)
        .endClass();

    // Register AttackComponent
    getGlobalNamespace(L)
        .beginClass<mmo::AttackComponent>("AttackComponent")
        .addProperty("totalAttacks", &mmo::AttackComponent::totalAttacks)
        .addProperty("totalHits", &mmo::AttackComponent::totalHits)
        .addProperty("totalCriticals", &mmo::AttackComponent::totalCriticals)
        .addProperty("totalDamageDealt", &mmo::AttackComponent::totalDamageDealt)
        .addFunction("CanAttack", &mmo::AttackComponent::CanAttack)
        .addFunction("GetCriticalRate", &mmo::AttackComponent::GetCriticalRate)
        .endClass();

    // Register MailAttachment
    getGlobalNamespace(L)
        .beginClass<mmo::MailAttachment>("MailAttachment")
        .addFunction("GetItemId", [](mmo::MailAttachment* a) { return a->itemId; })
        .addFunction("SetItemId", [](mmo::MailAttachment* a, uint64_t v) { a->itemId = v; })
        .addFunction("GetItemName", [](mmo::MailAttachment* a) { return a->itemName; })
        .addFunction("SetItemName", [](mmo::MailAttachment* a, const std::string& v) { a->itemName = v; })
        .addFunction("GetQuantity", [](mmo::MailAttachment* a) { return a->quantity; })
        .addFunction("SetQuantity", [](mmo::MailAttachment* a, int32_t v) { a->quantity = v; })
        .endClass();

    // Register Mail
    getGlobalNamespace(L)
        .beginClass<mmo::Mail>("Mail")
        .addFunction("GetMailId", [](mmo::Mail* m) { return m->mailId; })
        .addFunction("GetSender", [](mmo::Mail* m) { return m->sender; })
        .addFunction("GetSubject", [](mmo::Mail* m) { return m->subject; })
        .addFunction("GetContent", [](mmo::Mail* m) { return m->content; })
        .addFunction("GetStatus", [](mmo::Mail* m) { return static_cast<int32_t>(m->status); })
        .addFunction("GetType", [](mmo::Mail* m) { return static_cast<int32_t>(m->type); })
        .addFunction("IsExpired", &mmo::Mail::IsExpired)
        .addFunction("HasAttachments", &mmo::Mail::HasAttachments)
        .addFunction("CanClaim", &mmo::Mail::CanClaim)
        .endClass();

    // Register MailComponent
    getGlobalNamespace(L)
        .beginClass<mmo::MailComponent>("MailComponent")
        .addFunction("GetUnreadCount", [](mmo::MailComponent* comp) { return comp->unreadCount; })
        .addFunction("GetTotalCount", [](mmo::MailComponent* comp) { return comp->totalCount; })
        .addFunction("IsFull", &mmo::MailComponent::IsFull)
        .endClass();

    // Register MailSystem
    getGlobalNamespace(L)
        .beginClass<mmo::MailSystem>("MailSystem")
        .addFunction("SendSystemMail", &mmo::MailSystem::SendSystemMail)
        .addFunction("MarkMailAsRead", &mmo::MailSystem::MarkMailAsRead)
        .addFunction("ClaimMailAttachments", &mmo::MailSystem::ClaimMailAttachments)
        .addFunction("DeleteMail", &mmo::MailSystem::DeleteMail)
        .endClass();

    // Register ChatMsg
    getGlobalNamespace(L)
        .beginClass<mmo::ChatMsg>("ChatMsg")
        .addFunction("GetMessageId", [](mmo::ChatMsg* m) { return m->messageId; })
        .addFunction("GetChannel", [](mmo::ChatMsg* m) { return static_cast<int32_t>(m->channel); })
        .addFunction("GetSender", [](mmo::ChatMsg* m) { return m->sender; })
        .addFunction("GetContent", [](mmo::ChatMsg* m) { return m->content; })
        .addFunction("GetTimestamp", [](mmo::ChatMsg* m) { return m->timestamp; })
        .addFunction("IsRead", [](mmo::ChatMsg* m) { return m->isRead; })
        .endClass();

    // Register ChatComponent
    getGlobalNamespace(L)
        .beginClass<mmo::ChatComponent>("ChatComponent")
        .addFunction("GetUnreadCount", [](mmo::ChatComponent* comp) { return comp->unreadCount; })
        .addFunction("GetTotalCount", [](mmo::ChatComponent* comp) { return comp->totalCount; })
        .endClass();

    // Register ChatSystem
    getGlobalNamespace(L)
        .beginClass<mmo::ChatSystem>("ChatSystem")
        .addFunction("SendMessage", &mmo::ChatSystem::SendMessage)
        .addFunction("SendWhisper", &mmo::ChatSystem::SendWhisper)
        .addFunction("SendSystemMessage", &mmo::ChatSystem::SendSystemMessage)
        .addFunction("MarkMessageAsRead", &mmo::ChatSystem::MarkMessageAsRead)
        .addFunction("MarkAllMessagesAsRead", &mmo::ChatSystem::MarkAllMessagesAsRead)
        .addFunction("ClearMessagesByChannel", &mmo::ChatSystem::ClearMessagesByChannel)
        .addFunction("ClearAllMessages", &mmo::ChatSystem::ClearAllMessages)
        .addFunction("GetUnreadCount", &mmo::ChatSystem::GetUnreadCount)
        .endClass();

    // // Register TaskReward
    // getGlobalNamespace(L)
    //     .beginClass<::mmo::TaskReward>("TaskReward")
    //     .addFunction("GetGold", [](::mmo::TaskReward* r) { return r->gold; })
    //     .addFunction("GetExp", [](::mmo::TaskReward* r) { return r->exp; })
    //     .endClass();
    // 
    // // Register TaskInfo
    // getGlobalNamespace(L)
    //     .beginClass<::mmo::TaskInfo>("TaskInfo")
    //     .addFunction("GetTaskId", [](::mmo::TaskInfo* t) { return t->taskId; })
    //     .addFunction("GetName", [](::mmo::TaskInfo* t) { return t->name; })
    //     .addFunction("GetDescription", [](::mmo::TaskInfo* t) { return t->description; })
    //     .addFunction("GetType", [](::mmo::TaskInfo* t) { return static_cast<int32_t>(t->type); })
    //     .addFunction("GetLevelReq", [](::mmo::TaskInfo* t) { return t->levelReq; })
    //     .addFunction("GetTarget", [](::mmo::TaskInfo* t) { return t->target; })
    //     .addFunction("GetTargetType", [](::mmo::TaskInfo* t) { return t->targetType; })
    //     .endClass();
    // 
    // // Register TaskProgress
    // getGlobalNamespace(L)
    //     .beginClass<::mmo::TaskProgress>("TaskProgress")
    //     .addFunction("GetTaskId", [](::mmo::TaskProgress* t) { return t->taskId; })
    //     .addFunction("GetStatus", [](::mmo::TaskProgress* t) { return static_cast<int32_t>(t->status); })
    //     .addFunction("GetProgress", [](::mmo::TaskProgress* t) { return t->progress; })
    //     .addFunction("GetTarget", [](::mmo::TaskProgress* t) { return t->target; })
    //     .addFunction("IsCompleted", &::mmo::TaskProgress::IsCompleted)
    //     .addFunction("CanClaim", &::mmo::TaskProgress::CanClaim)
    //     .endClass();
    // 
    // // Register TaskComponent
    // getGlobalNamespace(L)
    //     .beginClass<mmo::TaskComponent>("TaskComponent")
    //     .addFunction("GetActiveTasks", [](mmo::TaskComponent* comp) { return comp->activeTasks; })
    //     .addFunction("GetMaxActiveTasks", [](mmo::TaskComponent* comp) { return comp->maxActiveTasks; })
    //     .endClass();
    // 
    // // Register TaskSystem
    // getGlobalNamespace(L)
    //     .beginClass<mmo::TaskSystem>("TaskSystem")
    //     .addFunction("AcceptTask", &mmo::TaskSystem::AcceptTask)
    //     .addFunction("UpdateTaskProgress", &mmo::TaskSystem::UpdateTaskProgress)
    //     .addFunction("ClaimTaskReward", &mmo::TaskSystem::ClaimTaskReward)
    //     .addFunction("RefreshTasks", &mmo::TaskSystem::RefreshTasks)
    //     .endClass();

    // Register WeaponSystem
    getGlobalNamespace(L)
        .beginClass<mmo::WeaponSystem>("WeaponSystem")
        .addFunction("AttackTarget", &mmo::WeaponSystem::AttackTarget)
        .addFunction("AttackTargetById", &mmo::WeaponSystem::AttackTargetById)
        .endClass();

    // Register World
    getGlobalNamespace(L)
        .beginClass<mmo::World>("World")
        .addConstructor<void(*)()>()
        .addFunction("CreateEntity", &mmo::World::CreateEntity)
        .addFunction("DestroyEntity", &mmo::World::DestroyEntity)
        .addFunction("IsEntityValid", &mmo::World::IsEntityValid)
        .addFunction("Update", &mmo::World::Update)
        .addFunction("Initialize", &mmo::World::Initialize)
        .addFunction("Shutdown", &mmo::World::Shutdown)
        .addFunction("AddTransformComponent", [](mmo::World* world, mmo::Entity entity, float x, float y, float z) -> mmo::TransformComponent* {
            ::mmo::Vector3 pos;
            pos.set_x(x);
            pos.set_y(y);
            pos.set_z(z);
            return world->AddComponent<mmo::TransformComponent>(entity, pos);
        })
        .addFunction("AddPlayerComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::PlayerComponent* {
            return world->AddComponent<mmo::PlayerComponent>(entity);
        })
        .addFunction("AddWeaponComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::WeaponComponent* {
            return world->AddComponent<mmo::WeaponComponent>(entity);
        })
        .addFunction("AddAttackComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::AttackComponent* {
            return world->AddComponent<mmo::AttackComponent>(entity);
        })
        .addFunction("AddWeaponSystem", [](mmo::World* world) -> mmo::WeaponSystem* {
            return world->AddSystem<mmo::WeaponSystem>();
        })
        .addFunction("GetTransformComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::TransformComponent* {
            return world->GetComponent<mmo::TransformComponent>(entity);
        })
        .addFunction("GetPlayerComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::PlayerComponent* {
            return world->GetComponent<mmo::PlayerComponent>(entity);
        })
        .addFunction("GetWeaponComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::WeaponComponent* {
            return world->GetComponent<mmo::WeaponComponent>(entity);
        })
        .addFunction("GetAttackComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::AttackComponent* {
            return world->GetComponent<mmo::AttackComponent>(entity);
        })
        .addFunction("AddMailComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::MailComponent* {
            return world->AddComponent<mmo::MailComponent>(entity);
        })
        .addFunction("GetMailComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::MailComponent* {
            return world->GetComponent<mmo::MailComponent>(entity);
        })
        .addFunction("AddMailSystem", [](mmo::World* world) -> mmo::MailSystem* {
            return world->AddSystem<mmo::MailSystem>();
        })
        .addFunction("GetMailSystem", [](mmo::World* world) -> mmo::MailSystem* {
            return world->GetSystem<mmo::MailSystem>();
        })
        .addFunction("AddChatComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::ChatComponent* {
            return world->AddComponent<mmo::ChatComponent>(entity);
        })
        .addFunction("GetChatComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::ChatComponent* {
            return world->GetComponent<mmo::ChatComponent>(entity);
        })
        .addFunction("AddChatSystem", [](mmo::World* world) -> mmo::ChatSystem* {
            return world->AddSystem<mmo::ChatSystem>();
        })
        .addFunction("GetChatSystem", [](mmo::World* world) -> mmo::ChatSystem* {
            return world->GetSystem<mmo::ChatSystem>();
        })
        // .addFunction("AddTaskComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::TaskComponent* {
        //     return world->AddComponent<mmo::TaskComponent>(entity);
        // })
        // .addFunction("GetTaskComponent", [](mmo::World* world, mmo::Entity entity) -> mmo::TaskComponent* {
        //     return world->GetComponent<mmo::TaskComponent>(entity);
        // })
        // .addFunction("AddTaskSystem", [](mmo::World* world) -> mmo::TaskSystem* {
        //     return world->AddSystem<mmo::TaskSystem>();
        // })
        // .addFunction("GetTaskSystem", [](mmo::World* world) -> mmo::TaskSystem* {
        //     return world->GetSystem<mmo::TaskSystem>();
        // })
        
        .addFunction("GetWeaponSystem", [](mmo::World* world) -> mmo::WeaponSystem* {
            return world->GetSystem<mmo::WeaponSystem>();
        })
        .endClass();
}

} // namespace mmo