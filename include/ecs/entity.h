#pragma once

#include <cstdint>
#include <bitset>

namespace mmo {

using EntityId = uint64_t;
constexpr EntityId INVALID_ENTITY_ID = 0;

using ComponentMask = std::bitset<32>;

class Entity {
public:
    Entity() : id_(INVALID_ENTITY_ID) {}
    explicit Entity(EntityId id) : id_(id) {}
    
    EntityId GetId() const { return id_; }
    bool IsValid() const { return id_ != INVALID_ENTITY_ID; }
    
    bool operator==(const Entity& other) const { return id_ == other.id_; }
    bool operator!=(const Entity& other) const { return id_ != other.id_; }
    bool operator<(const Entity& other) const { return id_ < other.id_; }
    
private:
    EntityId id_;
};

} // namespace mmo
