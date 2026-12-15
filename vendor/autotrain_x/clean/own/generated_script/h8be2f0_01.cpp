// by hand: fix_network, 15.12.2026; the judge: proven
#include "h8be2f0_calls.h"

namespace game::h8be2f0 {
namespace {
// the mod's plane aim for the controller: while its unit is in one of the states 4 .. 7 the bar shows "planeaim". A frame may ask 17 times at most, then
// the answer is the plain one
bool planeIsAiming() {
    if (g_frame != g_askedFrame) {
        g_askedFrame = g_frame;
        g_asked = 0;
    }
    else {
        if (g_asked >= 16) return false;
        ++g_asked;
    }
    return g_aimingUnit && u32(g_aimingUnit->field_900 - 4) <= 3;
}

// 8BE2F0
s32 LuaBinding_GetPlayerActWeapon(void* state) {
    { const OwnedString unused{"luaMW_GetPlayerActWeapon failed:"}; }        // what is left of a check that the release does not make
    if (!(g_F8858C & 1)) {
        g_F8858C |= 1;
        OwnedString group;
        exe::NativeString_Assign(&group, kText_luakod);
        g_F88588 = 0;
    }
    LuaStateOwner lua{};
    exe::LuaStateOwner_ConstructBorrowed(&lua, state);
    LuaObject frame{};
    exe::LuaObject_OpenCallFrame(&lua, &frame);
    const u32 weapon = table_E0CFC4[g_E198C4->field_50->field_44];
    exe::LuaObject_PushCString(&frame, planeIsAiming() ? kText_planeaim : weapon);
    const s32 count = exe::LuaObject_ResultCount(&frame);
    exe::LuaObject_Destruct(&frame);
    exe::LuaStateOwner_Close(&lua);
    return count;
}

x32::Rep rows[] = {
    {0x8BE2F0, "auto_script", "LuaBinding_GetPlayerActWeapon", GAME_MEMBER(LuaBinding_GetPlayerActWeapon)},
};
const bool installed = install(rows);
}  // namespace
}
