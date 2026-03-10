-- Test Task System
print("Testing Task System...")

-- Create a world
local world = World()

-- Initialize world
world:Initialize()

-- Create player
local player = world:CreateEntity()
print("Created player entity:", player:GetId())

-- Add components to player
local transform = world:AddTransformComponent(player, 0, 0, 0)
local playerComp = world:AddPlayerComponent(player)
playerComp:SetPlayerId(1001)
playerComp:SetName("TestPlayer")
playerComp:SetLevel(10)

local taskComp = world:AddTaskComponent(player)
print("Player created: " .. playerComp:GetName() .. " (ID: " .. playerComp:GetPlayerId() .. ", Level: " .. playerComp:GetLevel() .. ")")
print("Task component initialized: Active: " .. taskComp:GetActiveTasks() .. ", Max: " .. taskComp:GetMaxActiveTasks())

-- Add task system
local taskSystem = world:AddTaskSystem()
print("Task system added")

-- Task type constants
local TASK_TYPE_DAILY = 0
local TASK_TYPE_WEEKLY = 1
local TASK_TYPE_MONTHLY = 2
local TASK_TYPE_SEASONAL = 3
local TASK_TYPE_MAIN = 4
local TASK_TYPE_SIDE = 5

-- Task status constants
local TASK_STATUS_UNACCEPTED = 0
local TASK_STATUS_ACCEPTED = 1
local TASK_STATUS_IN_PROGRESS = 2
local TASK_STATUS_COMPLETED = 3
local TASK_STATUS_CLAIMED = 4

-- Test 1: Accept a task
print("\n--- Test 1: Accept Task ---")
-- For testing, we'll use a dummy task ID
local taskId = 1001
local success = taskSystem:AcceptTask(player, taskId)
print("Accept task " .. taskId .. ": " .. (success and "Success" or "Failed"))

-- Test 2: Update task progress
print("\n--- Test 2: Update Task Progress ---")
success = taskSystem:UpdateTaskProgress(player, "kill_monster", 5)
print("Update task progress: " .. (success and "Success" or "Failed"))

-- Test 3: Update task progress to completion
print("\n--- Test 3: Complete Task ---")
success = taskSystem:UpdateTaskProgress(player, "kill_monster", 5)
print("Complete task: " .. (success and "Success" or "Failed"))

-- Test 4: Claim task reward
print("\n--- Test 4: Claim Task Reward ---")
success = taskSystem:ClaimTaskReward(player, taskId)
print("Claim task reward: " .. (success and "Success" or "Failed"))

-- Test 5: Refresh tasks
print("\n--- Test 5: Refresh Tasks ---")
taskSystem:RefreshTasks(player)
print("Tasks refreshed")

-- Test 6: Check task component status
print("\n--- Test 6: Check Task Component Status ---")
print("Active tasks: " .. taskComp:GetActiveTasks())
print("Max active tasks: " .. taskComp:GetMaxActiveTasks())

-- Cleanup
world:Shutdown()
print("\nTask system test completed!")
