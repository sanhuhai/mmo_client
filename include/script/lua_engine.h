#pragma once

#include <string>
#include <memory>
#include <lua.hpp>

namespace mmo {

class LuaEngine {
public:
    static LuaEngine& Instance();
    
    bool Initialize();
    void Shutdown();
    
    lua_State* GetLuaState();
    
    void Update();
    
    bool DoFile(const std::string& filename);
    bool DoString(const std::string& code);
    
private:
    LuaEngine();
    ~LuaEngine();
    
    lua_State* L_ = nullptr;
};

} // namespace mmo