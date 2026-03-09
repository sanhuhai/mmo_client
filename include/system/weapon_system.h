#pragma once

#include "ecs/system.h"
#include "ecs/world.h"
#include "component/transform_component.h"
#include "component/player_component.h"
#include "component/weapon_component.h"
#include "component/attack_component.h"
#include "core/logger.h"
#include <random>

namespace mmo {

class WeaponSystem : public System<TransformComponent, PlayerComponent, WeaponComponent, AttackComponent> {
public:
    WeaponSystem() : randomEngine_(randomDevice_()) {}
    
    void Initialize() override {
        LOG_INFO("WeaponSystem initialized");
    }
    
    void Update(float deltaTime) override {
        if (!world_) return;
        
        auto entities = world_->GetEntitiesWithComponents<TransformComponent, PlayerComponent, WeaponComponent, AttackComponent>();
        
        for (auto& entity : entities) {
            auto* transform = world_->GetComponent<TransformComponent>(entity);
            auto* player = world_->GetComponent<PlayerComponent>(entity);
            auto* weapon = world_->GetComponent<WeaponComponent>(entity);
            auto* attack = world_->GetComponent<AttackComponent>(entity);
            
            if (!transform || !player || !weapon || !attack) continue;
            
            UpdateAttackState(entity, transform, player, weapon, attack, deltaTime);
        }
    }
    
    void Shutdown() override {
        LOG_INFO("WeaponSystem shutdown");
    }
    
    // Attack a target entity
    bool AttackTarget(Entity attacker, Entity target) {
        if (!world_) return false;
        
        auto* attackerPlayer = world_->GetComponent<PlayerComponent>(attacker);
        auto* attackerWeapon = world_->GetComponent<WeaponComponent>(attacker);
        auto* attackerAttack = world_->GetComponent<AttackComponent>(attacker);
        auto* attackerTransform = world_->GetComponent<TransformComponent>(attacker);
        
        auto* targetPlayer = world_->GetComponent<PlayerComponent>(target);
        auto* targetTransform = world_->GetComponent<TransformComponent>(target);
        
        if (!attackerPlayer || !attackerWeapon || !attackerAttack || !attackerTransform) return false;
        if (!targetPlayer || !targetTransform) return false;
        
        if (!attackerAttack->CanAttack()) return false;
        if (attackerPlayer->IsDead()) return false;
        if (targetPlayer->IsDead()) return false;
        
        float distance = Vector3Length(Vector3Subtract(attackerTransform->position, targetTransform->position));
        if (distance > attackerWeapon->stats.range) {
            LOG_DEBUG("Target is out of range");
            return false;
        }
        
        float attackDuration = 1.0f / (attackerPlayer->attackSpeed * attackerWeapon->stats.attackSpeed);
        float cooldown = attackDuration * 0.5f;
        
        attackerAttack->StartAttack(attackDuration, cooldown);
        attackerAttack->targetEntity = target;
        attackerAttack->targetPlayerId = targetPlayer->playerId;
        attackerPlayer->state = PlayerState::Attacking;
        
        return true;
    }
    
    // Attack by player ID
    bool AttackTargetById(Entity attacker, uint64_t targetPlayerId) {
        if (!world_) return false;
        
        auto entities = world_->GetEntitiesWithComponents<PlayerComponent>();
        for (auto& entity : entities) {
            auto* player = world_->GetComponent<PlayerComponent>(entity);
            if (player && player->playerId == targetPlayerId) {
                return AttackTarget(attacker, entity);
            }
        }
        return false;
    }
    
    // Calculate and apply damage
    int32_t CalculateDamage(Entity attacker, Entity target, bool& isCritical) {
        if (!world_) return 0;
        
        auto* attackerPlayer = world_->GetComponent<PlayerComponent>(attacker);
        auto* attackerWeapon = world_->GetComponent<WeaponComponent>(attacker);
        auto* targetPlayer = world_->GetComponent<PlayerComponent>(target);
        
        if (!attackerPlayer || !attackerWeapon || !targetPlayer) return 0;
        
        int32_t baseDamage = 0;
        if (attackerWeapon->stats.damageType == DamageType::Physical) {
            baseDamage = attackerWeapon->CalculateDamage(attackerPlayer->attack);
        } else {
            baseDamage = attackerWeapon->CalculateMagicDamage(attackerPlayer->magicAttack);
        }
        
        int32_t defense = 0;
        if (attackerWeapon->stats.damageType == DamageType::Physical) {
            defense = targetPlayer->defense;
        } else {
            defense = targetPlayer->magicDefense;
        }
        
        int32_t damage = std::max(1, baseDamage - defense / 2);
        
        isCritical = false;
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        if (dist(randomEngine_) < attackerWeapon->stats.criticalChance) {
            damage = static_cast<int32_t>(damage * attackerWeapon->stats.criticalMultiplier);
            isCritical = true;
        }
        
        return damage;
    }
    
    // Apply damage to target
    void ApplyDamage(Entity target, int32_t damage, bool isCritical) {
        if (!world_) return;
        
        auto* targetPlayer = world_->GetComponent<PlayerComponent>(target);
        auto* targetAttack = world_->GetComponent<AttackComponent>(target);
        
        if (!targetPlayer) return;
        
        targetPlayer->TakeDamage(damage);
        
        if (targetAttack) {
            targetAttack->lastDamageTaken = damage;
        }
        
        LOG_INFO("Entity {} took {} damage{} (HP: {}/{})", 
                 targetPlayer->playerId, damage, 
                 isCritical ? " (CRITICAL!)" : "",
                 targetPlayer->hp, targetPlayer->maxHp);
    }
    
private:
    void UpdateAttackState(Entity entity, TransformComponent* transform, 
                          PlayerComponent* player, WeaponComponent* weapon, 
                          AttackComponent* attack, float deltaTime) {
        switch (attack->state) {
            case AttackState::Preparing:
                attack->attackTimer += deltaTime;
                if (attack->attackTimer >= attack->attackDuration) {
                    ExecuteAttack(entity, transform, player, weapon, attack);
                    attack->StartCooldown();
                }
                break;
                
            case AttackState::Cooldown:
                attack->cooldownTimer -= deltaTime;
                if (attack->cooldownTimer <= 0.0f) {
                    attack->Reset();
                    if (player->state == PlayerState::Attacking) {
                        player->state = PlayerState::Idle;
                    }
                }
                break;
                
            default:
                break;
        }
    }
    
    void ExecuteAttack(Entity entity, TransformComponent* transform,
                      PlayerComponent* player, WeaponComponent* weapon,
                      AttackComponent* attack) {
        if (!attack->targetEntity.IsValid()) {
            return;
        }
        
        auto* targetPlayer = world_->GetComponent<PlayerComponent>(attack->targetEntity);
        if (!targetPlayer || targetPlayer->IsDead()) {
            return;
        }
        
        bool isCritical = false;
        int32_t damage = CalculateDamage(entity, attack->targetEntity, isCritical);
        
        ApplyDamage(attack->targetEntity, damage, isCritical);
        
        attack->lastDamageDealt = damage;
        attack->isCriticalHit = isCritical;
        attack->totalAttacks++;
        attack->totalHits++;
        attack->totalDamageDealt += damage;
        if (isCritical) {
            attack->totalCriticals++;
        }
        
        weapon->Use();
        
        LOG_INFO("Player {} attacked player {} for {} damage{}", 
                 player->playerId, targetPlayer->playerId, damage,
                 isCritical ? " (CRITICAL!)" : "");
    }
    
    std::random_device randomDevice_;
    std::mt19937 randomEngine_;
};

} // namespace mmo
