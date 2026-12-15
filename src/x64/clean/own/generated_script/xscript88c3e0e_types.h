// xscript88c3e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript88c3e0e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct Object_6;
struct HudSupportManagerScreen;
struct WatchList;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0xBC];
    Ref<HudSupportManagerScreen> hudSupportManagerScreen_BC;
};
static_assert(sizeof(Object_5) == 0xC0);
struct Object_6 {
    u8 unknown_0[0x21CC];
    Ref<WatchList> watchList_21CC;
};
static_assert(sizeof(Object_6) == 0x21D0);
struct HudSupportManagerScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSupportManagerScreen) == 0x4);
struct WatchList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WatchList) == 0x4);
#pragma pack(pop)
}
