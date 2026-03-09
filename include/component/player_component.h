#pragma once

#include "ecs/component.h"
#include <string>
#include <cstdint>

namespace mmo {

enum class PlayerState {
    Idle = 0,
    Moving = 1,
    Attacking = 2,
    Dead = 3,
    Casting = 4
};

class PlayerComponent : public Component<PlayerComponent> {
public:
    uint64_t playerId = 0;
    std::string name;
    int32_t level = 1;
    int64_t exp = 0;
    
    // Attributes
    int32_t hp = 100;
    int32_t maxHp = 100;
    int32_t mp = 50;
    int32_t maxMp = 50;
    
    int32_t strength = 10;
    int32_t agility = 10;
    int32_t intelligence = 10;
    int32_t vitality = 10;
    
    int32_t attack = 10;
    int32_t defense = 5;
    int32_t magicAttack = 10;
    int32_t magicDefense = 5;
    
    float moveSpeed = 5.0f;
    float attackSpeed = 1.0f;
    
    PlayerState state = PlayerState::Idle;
    int32_t profession = 0;
    int32_t gender = 0;
    
    PlayerComponent() = default;
    
    bool IsDead() const { return hp <= 0; }
    bool IsAlive() const { return hp > 0; }
    
    void TakeDamage(int32_t damage) {
        hp = std::max(0, hp - damage);
        if (hp <= 0) {
            state = PlayerState::Dead;
        }
    }
    
    void Heal(int32_t amount) {
        hp = std::min(maxHp, hp + amount);
    }
    
    void UseMana(int32_t amount) {
        mp = std::max(0, mp - amount);
    }
    
    void RestoreMana(int32_t amount) {
        mp = std::min(maxMp, mp + amount);
    }
};

} // namespace mmo
