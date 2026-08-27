#include <windows.h>
extern "C" {
    #include "lua.h"
    #include "lualib.h"
    #include "lauxlib.h"
}

// -------------------------------------------------------------
// HNA TU-COPIE EL-SCRIPT LUA MTE3EK B-EL-KAMEL:
// -------------------------------------------------------------
const char* lua_code = R"(

-- Copie el-code Lua mte3ek hna
print("Hello from ASI!")

)";
// -------------------------------------------------------------

void RunLuaScript() {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);

    if (luaL_dostring(L, lua_code) != LUA_OK) {
        lua_pop(L, 1);
    }

    lua_close(L);
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hinstDLL);
        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)RunLuaScript, NULL, 0, NULL);
    }
    return TRUE;
}