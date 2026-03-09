#pragma once

#include <lua.hpp>

namespace mmo {

class LuaRegister {
public:
    static void RegisterAll(lua_State* L);
    
private:
    static void RegisterApplication(lua_State* L);
    static void RegisterNetwork(lua_State* L);
    static void RegisterPlayer(lua_State* L);
    static void RegisterChat(lua_State* L);
    static void RegisterECS(lua_State* L);
};

} // namespace mmo