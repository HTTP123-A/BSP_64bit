// xships887120e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships887120e {
#pragma pack(push, 1)
struct LuaVariantVector;
struct MissionLua;
struct Object_3;
struct Object_5;
struct Object_7;
struct MissionScoring;
struct Object_8;
struct Object_9;
struct LuaMachine;

struct LuaVariantVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct MissionLua {
    u8 unknown_0[0x4];
    Ref<LuaMachine> tag;
    LuaVariantVector numVal;
};
static_assert(sizeof(MissionLua) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    u8 unknown_8[0x27C];
};
static_assert(sizeof(Object_7) == 0x284);
struct MissionScoring {
    u8 unknown_0[0x34];
    Object_7 items_34[1];
};
static_assert(sizeof(MissionScoring) == 0x2B8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
