// xscript884ef0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript884ef0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct MissionLuaHost;
struct Object_5;
struct Object_6;
struct LuaMachine;
struct Object_8;

struct Object_1 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct MissionLuaHost {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine;
};
static_assert(sizeof(MissionLuaHost) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
