-- Test ECS and Weapon System
print("Testing ECS and Weapon System...")

-- Create a world
local world = World()

-- Initialize world
world:Initialize()

-- Create player 1
local player1 = world:CreateEntity()
print("Created player 1 entity:", player1:GetId())

-- Add components to player 1
local transform1 = world:AddTransformComponent(player1, 0, 0, 0)
local playerComp1 = world:AddPlayerComponent(player1)
playerComp1:SetPlayerId(1001)
playerComp1:SetName("Player1")
playerComp1:SetLevel(10)
playerComp1:SetHp(100)
playerComp1:SetMaxHp(100)
playerComp1:SetAttack(20)
playerComp1:SetDefense(10)

local weapon1 = world:AddWeaponComponent(player1)
weapon1:SetName("Iron Sword")
weapon1:SetType(1) -- Sword
weapon1:SetLevel(5)
local stats1 = weapon1:GetStats()
stats1:SetBaseDamage(15)
stats1:SetAttackSpeed(1.2)
stats1:SetCriticalChance(0.1)
stats1:SetRange(2.0)
weapon1:SetEquipped(true)

local attack1 = world:AddAttackComponent(player1)

print("Player 1 created: " .. playerComp1:GetName() .. " (ID: " .. playerComp1:GetPlayerId() .. ")")
print("  HP: " .. playerComp1:GetHp() .. "/" .. playerComp1:GetMaxHp())
print("  Weapon: " .. weapon1:GetName() .. " (Damage: " .. stats1:GetBaseDamage() .. ")")

-- Create player 2
local player2 = world:CreateEntity()
print("Created player 2 entity:", player2:GetId())

local transform2 = world:AddTransformComponent(player2, 1, 0, 0)
local playerComp2 = world:AddPlayerComponent(player2)
playerComp2:SetPlayerId(1002)
playerComp2:SetName("Player2")
playerComp2:SetLevel(8)
playerComp2:SetHp(80)
playerComp2:SetMaxHp(80)
playerComp2:SetAttack(15)
playerComp2:SetDefense(8)

local weapon2 = world:AddWeaponComponent(player2)
weapon2:SetName("Wooden Bow")
weapon2:SetType(4) -- Bow
weapon2:SetLevel(3)
local stats2 = weapon2:GetStats()
stats2:SetBaseDamage(10)
stats2:SetAttackSpeed(1.5)
stats2:SetCriticalChance(0.15)
stats2:SetRange(10.0)
weapon2:SetEquipped(true)

local attack2 = world:AddAttackComponent(player2)

print("Player 2 created: " .. playerComp2:GetName() .. " (ID: " .. playerComp2:GetPlayerId() .. ")")
print("  HP: " .. playerComp2:GetHp() .. "/" .. playerComp2:GetMaxHp())
print("  Weapon: " .. weapon2:GetName() .. " (Damage: " .. stats2:GetBaseDamage() .. ")")

-- Add weapon system
local weaponSystem = world:AddWeaponSystem()
print("Weapon system added")

-- Test attack
print("\n--- Testing Attack ---")
print("Player 1 attacking Player 2...")

-- Attack
weaponSystem:AttackTarget(player1, player2)

-- Update world for a few frames
for i = 1, 10 do
    world:Update(0.1)
end

print("\nAfter attack:")
print("  Player 1 HP: " .. playerComp1:GetHp() .. "/" .. playerComp1:GetMaxHp())
print("  Player 2 HP: " .. playerComp2:GetHp() .. "/" .. playerComp2:GetMaxHp())
print("  Player 1 total damage dealt: " .. attack1.totalDamageDealt)
print("  Player 1 critical hits: " .. attack1.totalCriticals)

-- Test multiple attacks
print("\n--- Testing Multiple Attacks ---")
for i = 1, 5 do
    weaponSystem:AttackTarget(player1, player2)
    for j = 1, 20 do
        world:Update(0.05)
    end
end

print("\nAfter 5 more attacks:")
print("  Player 2 HP: " .. playerComp2:GetHp() .. "/" .. playerComp2:GetMaxHp())
print("  Player 1 total attacks: " .. attack1.totalAttacks)
print("  Player 1 total hits: " .. attack1.totalHits)
print("  Player 1 total damage dealt: " .. attack1.totalDamageDealt)
print("  Player 1 critical hits: " .. attack1.totalCriticals)
print("  Player 1 critical rate: " .. (attack1:GetCriticalRate() * 100) .. "%")

-- Cleanup
world:Shutdown()
print("\nECS test completed!")
