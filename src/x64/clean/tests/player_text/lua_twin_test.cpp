// lua_twin_test.cpp - luaLocText (tools/loc/loctext_patch.py) run by the shipped Lua (own/lua64.cpp) gives the bytes of text::playerText. Built and run
// by lua_twin.py, which hands over the function as the patch writes it.   lua_twin_test.exe <file with the function>
#include "lua_host.cpp"
#include "src/shared/player_text.h"
#include <fstream>
#include <sstream>

int main(int argc, char** argv) {
    std::stringstream function;
    function << std::ifstream(argc > 1 ? argv[1] : "", std::ios::binary).rdbuf();
    const lua_host::State s = lua_host::open();
    lua64::lua_State* const L = x32::gp<lua64::lua_State>(s);
    lua64::lua_pushcclosure(L, 0xA66BB0, 0);                                 // tostring and string.gsub of the shipped library, by the addresses of natives.inc
    lua64::lua_setfield(L, LUA_GLOBALSINDEX, "tostring");
    lua64::lua_createtable(L, 0, 0);
    lua64::lua_pushcclosure(L, 0xA63210, 0);
    lua64::lua_setfield(L, -2, "gsub");
    lua64::lua_setfield(L, LUA_GLOBALSINDEX, "string");
    int bad = 0, n = 0;
    const auto same = [&](const char* call, const std::string& want) {
        const std::string chunk = function.str() + "\nreturn " + call;
        ++n;
        if (lua64::luaL_loadbuffer(L, chunk.c_str(), (unsigned)chunk.size(), "@twin") != 0 || lua64::lua_pcall(L, 0, 1, 0) != 0) {
            ++bad; { const char* why = lua64::lua_tolstring(L, -1, nullptr); printf("FAIL %s: does not run: %s\n", call, why ? why : "?"); } lua64::lua_settop(L, 0); return;
        }
        const char* got = lua64::lua_tolstring(L, -1, nullptr);
        if (!got || want != got) { ++bad; printf("FAIL %s: other bytes than playerText\n", call); }
        lua64::lua_settop(L, 0);
    };
    using text::playerText;
    same("luaLocText(\"FC %1/%2 - NO CHANNEL\", 3, 4)", playerText("FC %1/%2 - NO CHANNEL", {"3", "4"}));
    same("luaLocText(\"%1 x%2: %3 %4 km - CLICK TO RELEASE\", \"HARPOON\", 2, \"ingame.shipnames_yamato|.7\", 45.5)",
         playerText("%1 x%2: %3 %4 km - CLICK TO RELEASE", {"HARPOON", "2", "ingame.shipnames_yamato|.7", "45.5"}));
    same("luaLocText(\"Carriers remaining: %1\", 0)", playerText("Carriers remaining: %1", {"0"}));
    same("luaLocText(\"%1 MISS\", \"\")", playerText("%1 MISS", {""}));
    same("luaLocText(\"100% ready\")", playerText("100% ready", {}));
    printf("lua_twin: %s (%d texts, %d wrong)\n", bad ? "FAIL" : "ok", n, bad);
    return bad != 0;
}
