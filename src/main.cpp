#include "core/application.h"
#include "core/logger.h"
#include "script/lua_engine.h"

int main() {
    // Initialize application
    if (!mmo::Application::Instance().Initialize()) {
        return 1;
    }
    
    // Initialize Lua engine
    mmo::LuaEngine::Instance().Initialize();
    
    // Load test script
    mmo::LuaEngine::Instance().DoFile("lua/test_task.lua");
    
    // Run application
    mmo::Application::Instance().Run();
    
    // Shutdown application
    mmo::Application::Instance().Shutdown();
    
    return 0;
}
