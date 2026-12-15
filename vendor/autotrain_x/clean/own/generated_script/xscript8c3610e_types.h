// xscript8c3610e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8c3610e {
#pragma pack(push, 1)
struct LuaBinding;
struct Object_2;
struct LuaObject;
struct LuaStateOwner;
struct Object_6;
struct TrafficManager;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_6 {
    u8 unknown_0[0x21D0];
    Ref<TrafficManager> trafficManager_21D0;
};
static_assert(sizeof(Object_6) == 0x21D4);
struct TrafficManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficManager) == 0x4);
#pragma pack(pop)
}
