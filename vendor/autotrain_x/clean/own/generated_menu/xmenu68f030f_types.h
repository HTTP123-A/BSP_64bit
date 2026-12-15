// xmenu68f030f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu68f030f {
#pragma pack(push, 1)
struct Object_2;
struct AwardTracker;
struct LuaObject;
struct Object_6;
struct Object_5;
struct Object_7;
struct HintDefinition;
struct Object_9;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct AwardTracker {
    u8 unknown_0[0x30];
    Object_2 field_30;
};
static_assert(sizeof(AwardTracker) == 0x38);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    u8 owned;
    u8 unknown_15[0x3];
};
static_assert(sizeof(LuaObject) == 0x18);
struct Object_6 {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct HintDefinition {
    u8 unknown_0[0x18];
    u32 luaCommand;
};
static_assert(sizeof(HintDefinition) == 0x1C);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
#pragma pack(pop)
}
