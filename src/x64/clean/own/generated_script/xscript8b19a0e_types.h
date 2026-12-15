// xscript8b19a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8b19a0e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct Session;
struct Object_6;
struct HudCounters;
struct MissionCountdown;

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
    u8 unknown_0[0xC8];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_5) == 0xCC);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_6 {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x200];
    Ref<MissionCountdown> missionCountdown_21E8;
};
static_assert(sizeof(Object_6) == 0x21EC);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct MissionCountdown {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionCountdown) == 0x4);
#pragma pack(pop)
}
