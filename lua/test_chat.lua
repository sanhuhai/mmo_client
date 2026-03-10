-- Test Chat System
print("Testing Chat System...")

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

local chatComp = world:AddChatComponent(player)
print("Player created: " .. playerComp:GetName() .. " (ID: " .. playerComp:GetPlayerId() .. ")")
print("Chat component initialized: Total: " .. chatComp:GetTotalCount() .. ", Unread: " .. chatComp:GetUnreadCount())

-- Add chat system
local chatSystem = world:AddChatSystem()
print("Chat system added")

-- Chat channel constants
local CHANNEL_LOCAL = 0
local CHANNEL_WORLD = 1
local CHANNEL_PARTY = 2
local CHANNEL_GUILD = 3
local CHANNEL_WHISPER = 4
local CHANNEL_SYSTEM = 5

-- Test 1: Send local chat message
print("\n--- Test 1: Send Local Chat Message ---")
local success = chatSystem:SendMessage(player, CHANNEL_LOCAL, "Hello, this is a local message!")
print("Send local message: " .. (success and "Success" or "Failed"))

-- Test 2: Send world chat message
print("\n--- Test 2: Send World Chat Message ---")
success = chatSystem:SendMessage(player, CHANNEL_WORLD, "Hello world! This is a world message.")
print("Send world message: " .. (success and "Success" or "Failed"))

-- Test 3: Send whisper message
print("\n--- Test 3: Send Whisper Message ---")
success = chatSystem:SendWhisper(player, "OtherPlayer", "Hey, this is a secret message!")
print("Send whisper message: " .. (success and "Success" or "Failed"))

-- Test 4: Send system message
print("\n--- Test 4: Send System Message ---")
success = chatSystem:SendSystemMessage(player, "Welcome to the game! This is a system message.")
print("Send system message: " .. (success and "Success" or "Failed"))

-- Test 5: Check message count
print("\n--- Test 5: Check Message Count ---")
print("Total messages: " .. chatComp:GetTotalCount())
print("Unread messages: " .. chatComp:GetUnreadCount())

-- Test 6: Get unread count
print("\n--- Test 6: Get Unread Count ---")
local unreadCount = chatSystem:GetUnreadCount(player)
print("Unread messages (from system): " .. unreadCount)

-- Test 7: Mark all messages as read
print("\n--- Test 7: Mark All Messages as Read ---")
chatSystem:MarkAllMessagesAsRead(player)
print("Unread messages after marking all as read: " .. chatComp:GetUnreadCount())

-- Test 8: Clear messages by channel
print("\n--- Test 8: Clear Messages by Channel ---")
local cleared = chatSystem:ClearMessagesByChannel(player, CHANNEL_LOCAL)
print("Cleared " .. cleared .. " local messages")
print("Total messages after clearing local: " .. chatComp:GetTotalCount())

-- Test 9: Clear all messages
print("\n--- Test 9: Clear All Messages ---")
chatSystem:ClearAllMessages(player)
print("Total messages after clearing all: " .. chatComp:GetTotalCount())
print("Unread messages after clearing all: " .. chatComp:GetUnreadCount())

-- Cleanup
world:Shutdown()
print("\nChat system test completed!")
