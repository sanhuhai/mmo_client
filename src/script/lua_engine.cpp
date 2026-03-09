#include "script/lua_engine.h"
#include "script/lua_register.h"
#include "core/logger.h"

#include <iostream>

namespace mmo {

LuaEngine::LuaEngine() {
}

LuaEngine::~LuaEngine() {
    Shutdown();
}

LuaEngine& LuaEngine::Instance() {
    static LuaEngine instance;
    return instance;
}

bool LuaEngine::Initialize() {
    // Create Lua state
    L_ = luaL_newstate();
    if (!L_) {
        LOG_ERROR("Failed to create Lua state");
        return false;
    }

    // Open standard libraries
    luaL_openlibs(L_);

    // Register C++ interfaces to Lua
    LuaRegister::RegisterAll(L_);

    LOG_INFO("Lua engine initialized successfully");
    return true;
}

void LuaEngine::Shutdown() {
    if (L_) {
        lua_close(L_);
        L_ = nullptr;
    }
}

lua_State* LuaEngine::GetLuaState() {
    return L_;
}

void LuaEngine::Update() {
    // Execute Lua update function
    lua_getglobal(L_, "Update");
    if (lua_isfunction(L_, -1)) {
        if (lua_pcall(L_, 0, 0, 0) != LUA_OK) {
            LOG_ERROR("Lua Update error: %s", lua_tostring(L_, -1));
            lua_pop(L_, 1);
        }
    } else {
        lua_pop(L_, 1);
    }
}

bool LuaEngine::DoFile(const std::string& filename) {
    if (luaL_dofile(L_, filename.c_str()) != LUA_OK) {
        LOG_ERROR("Lua dofile error: %s", lua_tostring(L_, -1));
        lua_pop(L_, 1);
        return false;
    }
    return true;
}

bool LuaEngine::DoString(const std::string& code) {
    if (luaL_dostring(L_, code.c_str()) != LUA_OK) {
        LOG_ERROR("Lua dostring error: %s", lua_tostring(L_, -1));
        lua_pop(L_, 1);
        return false;
    }
    return true;
}

} // namespace mmo
