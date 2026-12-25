// lua_unprotected_test.cpp - B20.9 (23.12): a Lua error outside every pcall must name itself before the game stops.
// The engine runs data scripts with lua_call (LuaStateOwner_LoadAndCallChunk), no pcall: B20.9's deviceclasses.lua indexed nil and the game
// stopped with "Lua error outside of a protected call" and nothing else. Here the shipped Lua (own/lua64.cpp through lua_host.cpp) runs the same
// kind of chunk unprotected; tools/checks/lua_unprotected.py reads the output: the STOP line must carry the message, the log the script line.
#include "lua_host.cpp"
namespace script_lua_slot_patches { int endDyingTrackers(unsigned, unsigned, unsigned, unsigned) { return 0; } }   // script/lua_slot_patches.cpp: this program has no frames of the game with tracked objects

int main() {
    const lua_host::State s = lua_host::open();
    lua64::lua_State* const L = x32::gp<lua64::lua_State>(s);
    const char* chunk =
        "ArcadeTable = { [352] = { Bullet = { [2] = { FireEfx = 501 } } } }\n"
        "local function sfxLines()\n"
        "    ArcadeTable[352][\"Bullet\"][1][\"FireEfx\"] = 790\n"
        "end\n"
        "sfxLines()\n";
    if (lua64::luaL_loadbuffer(L, chunk, (unsigned)strlen(chunk), "@deviceclasses.lua") != 0) { printf("FAIL the chunk does not load\n"); return 1; }
    printf("calling the chunk without pcall\n");
    fflush(stdout);
    lua64::lua_call(L, 0, 0);
    printf("FAIL the error did not stop the program\n");
    return 1;
}
