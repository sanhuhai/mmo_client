#pragma once

#include "ecs/component.h"
#include "ecs/entity.h"
#include <cstdint>

namespace mmo {

enum class AttackState {
    None = 0,
    Preparing = 1,
    Attacking = 2,
    Cooldown = 3
};

class AttackComponent : public Component<AttackComponent> {
public:
    AttackState state = AttackState::None;
    
    Entity targetEntity;
    uint64_t targetPlayerId = 0;
    
    float attackTimer = 0.0f;
    float cooldownTimer = 0.0f;
    float attackDuration = 0.5f;
    float cooldownDuration = 1.0f;
    
    int32_t lastDamageDealt = 0;
    int32_t lastDamageTaken = 0;
    
    bool isCriticalHit = false;
    bool isBlocking = false;
    
    uint32_t totalAttacks = 0;
    uint32_t totalHits = 0;
    uint32_t totalCriticals = 0;
    uint32_t totalDamageDealt = 0;
    uint32_t totalDamageTaken = 0;
    
    AttackComponent() = default;
    
    bool CanAttack() const {
        return state == AttackState::None || state == AttackState::Cooldown && cooldownTimer <= 0.0f;
    }
    
    void StartAttack(float duration, float cooldown) {
        state = AttackState::Preparing;
        attackTimer = 0.0f;
        attackDuration = duration;
        cooldownDuration = cooldown;
    }
    
    void StartCooldown() {
        state = AttackState::Cooldown;
        cooldownTimer = cooldownDuration;
    }
    
    void Reset() {
        state = AttackState::None;
        attackTimer = 0.0f;
        cooldownTimer = 0.0f;
    }
    
    float GetHitRate() const {
        if (totalAttacks == 0) return 0.0f;
        return static_cast<float>(totalHits) / static_cast<float>(totalAttacks);
    }
    
    float GetCriticalRate() const {
        if (totalHits == 0) return 0.0f;
        return static_cast<float>(totalCriticals) / static_cast<float>(totalHits);
    }
};

} // namespace mmo
