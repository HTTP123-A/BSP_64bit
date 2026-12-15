// xscript8b45c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8b45c0e {
#pragma pack(push, 1)
struct LuaScoring;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct MissionScoring;

struct LuaScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaScoring) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x18EC];
    Ref<char> sizedStoragePool_18EC;
    u8 unknown_18F0[0x6F4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_5) == 0x21A4);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
#pragma pack(pop)
}
