-- Test network system
print("Testing network system...")

-- Connect to server
print("Connecting to server...")
local success = Network.Connect("127.0.0.1", 8080)
print("Connect result:", success)

-- Register message handlers
print("Registering message handlers...")

-- Handle player move response
Network.RegisterHandler(MsgType.PLAYER_MOVE_RESPONSE, function(payload)
    print("Received player move response")
end)

-- Handle player move notify
Network.RegisterHandler(MsgType.PLAYER_MOVE_NOTIFY, function(payload)
    print("Received player move notify")
end)

-- Handle chat response
Network.RegisterHandler(MsgType.SEND_CHAT_RESPONSE, function(payload)
    print("Received chat response")
end)

-- Handle receive chat
Network.RegisterHandler(MsgType.RECEIVE_CHAT, function(payload)
    print("Received chat message")
end)

-- Wait for connection
print("Waiting for connection...")
local retry_count = 0
while not Network.IsConnected() and retry_count < 50 do
    retry_count = retry_count + 1
end

if Network.IsConnected() then
    print("Connected to server!")
    
    -- Send player move request
    print("Sending player move request...")
    Player.SendMove(100.0, 200.0, 300.0)
    
    -- Send chat message
    print("Sending chat message...")
    Chat.SendMessage("Hello, World!")
    
    print("Network test completed")
else
    print("Failed to connect to server")
end
