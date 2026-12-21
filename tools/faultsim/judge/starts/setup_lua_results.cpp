#include "exe_call.h"
// 21.12: 887220 MissionLua_CollectStackResults turns the values on the Lua stack into variants; a light userdata goes through LuaStack_ToUserdata (6B80A0).
// In the game a light userdata of a script is a unit or an effect, held as a handle of our table (own/script/lua_handles.h, objectAt; MOD_CHANGES 'scripts hold
// handles'); the judge's values of kind 2 are made-up addresses that no handle names, so the exe hands the address on and ours 0 (15 of 535 cases). The judge
// cannot make an object our handle table knows, so a light userdata here is the null object, which both sides hand on as 0. The handle path itself is judged by
// lua_handles_twin.cpp and the flights.
namespace ori {
namespace luaResults {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static u32 m(u32 a) { touch(a, 4); return *(u32*)(uintptr_t)a; }
static void nullUserdata(x32::Cpu& c, u32 self) {
    if (!g_lua.L) return;
    const u32 stack = object(16); set(stack + 4, g_lua.L); set(self + 4, stack); c.ecx = self;   // the script's stack {?, the judge's running state}: as LuaStack_GetTop / _Type / _ToUserdata read it
    const u32 b = m(g_lua.L + 0xC), n = random(13); set(g_lua.L + 8, b + 16 * n);
    // what the callers pass (6B8AB4, 8874EA, 88752A, 8879B6): the number of results on the stack (top - old top, 0..n) or -1 - k for the last k of them, and 4 (or the
    // caller's own word); a made-up count of 378 on an empty stack read 378 slots below the stack block (seed 3 case 6: exe 1,2,2,2,2 against ours 0)
    arg(1) = n && random(2) ? 0xFFFFFFFFu - random(n) : random(n + 1); arg(2) = random(2) ? 4u : random(8);
    // the results go into the script's vector of variants at +8 {data, count, room} (LuaVariantVector_PushBack 6EDF00) of 14h-byte variants {table D0E6F4, kind, value, length, text}: one the game
    // could have, empty or with a few empty variants and some room behind (made-up words there let the exe and ours grow the vector differently)
    const u32 room = random(5), count = room ? random(room + 1) : 0, first = room ? exe_new(0x14 * room) : 0;
    for (u32 i = 0; i < count; ++i) { const u32 v = first + 0x14 * i; set(v, 0xD0E6F4u); set(v + 4, 0xFFFFFFFFu); set(v + 8, 0u); set(v + 12, 0u); set(v + 16, 0u); }
    set(self + 8, first); set(self + 12, count); set(self + 16, room); keep(self + 8, 12);
    for (u32 i = 0; i < 12; ++i) { const u32 at = b + 16 * i; if (m(at + 8) == 2) { set(at, 0u); keep(at, 4); } }
}
static Many r1({0x00887220}, nullUserdata);
}
}
