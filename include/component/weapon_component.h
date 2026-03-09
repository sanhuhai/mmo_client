#pragma once

#include "ecs/component.h"
#include <string>
#include <cstdint>

namespace mmo {

enum class WeaponType {
    None = 0,
    Sword = 1,
    Axe = 2,
    Spear = 3,
    Bow = 4,
    Staff = 5,
    Dagger = 6,
    Hammer = 7
};

enum class DamageType {
    Physical = 0,
    Magic = 1,
    Fire = 2,
    Ice = 3,
    Lightning = 4,
    Holy = 5,
    Dark = 6
};

struct WeaponStats {
    int32_t baseDamage = 10;
    int32_t bonusAttack = 0;
    int32_t bonusMagicAttack = 0;
    float attackSpeed = 1.0f;
    float criticalChance = 0.05f;
    float criticalMultiplier = 1.5f;
    float range = 1.0f;
    DamageType damageType = DamageType::Physical;
};

class WeaponComponent : public Component<WeaponComponent> {
public:
    uint64_t weaponId = 0;
    std::string name;
    WeaponType type = WeaponType::None;
    int32_t level = 1;
    int32_t rarity = 0;
    
    WeaponStats stats;
    
    bool isEquipped = false;
    int32_t durability = 100;
    int32_t maxDurability = 100;
    
    WeaponComponent() = default;
    
    int32_t CalculateDamage(int32_t baseAttack) const {
        int32_t totalDamage = baseAttack + stats.baseDamage + stats.bonusAttack;
        return totalDamage;
    }
    
    int32_t CalculateMagicDamage(int32_t baseMagicAttack) const {
        int32_t totalDamage = baseMagicAttack + stats.bonusMagicAttack;
        if (stats.damageType != DamageType::Physical) {
            totalDamage += stats.baseDamage;
        }
        return totalDamage;
    }
    
    bool IsBroken() const {
        return durability <= 0;
    }
    
    void Use() {
        if (durability > 0) {
            durability--;
        }
    }
    
    void Repair(int32_t amount) {
        durability = std::min(maxDurability, durability + amount);
    }
};

} // namespace mmo
