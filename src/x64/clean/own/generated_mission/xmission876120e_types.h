// xmission876120e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission876120e {
#pragma pack(push, 1)
struct TickSubList;
struct TickSubnode;
struct Object_3;
struct Object_4;
struct Object_5;
struct MissionLua;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct PowerupModifier;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_18;
struct Object_17;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_23;

struct TickSubList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubList) == 0x4);
struct TickSubnode {
    u8 unknown_0[0x1C];
    TickSubList field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
};
static_assert(sizeof(TickSubnode) == 0x28);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct MissionLua {
    s32 vptr;
    s32 tag;
    u8 numVal;
    u8 unknown_9[0x3];
    s32 cleanup;
    s32 profile;
};
static_assert(sizeof(MissionLua) == 0x14);
struct Object_7 {
    u8 unknown_0[0x18];
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_8> field_0;
    Ref<Object_10> field_4;
    Ref<Object_8> field_8;
    Ref<Object_10> field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct PowerupModifier {
    u8 unknown_0[0x4];
    s32 category;
    s32 party;
    u16 unitId;
    u16 centreId;
    s32 slot;
    float multiplier;
    float endTime;
};
static_assert(sizeof(PowerupModifier) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x4];
    float field_20;
    u16 field_24;
    u16 field_26;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    float field_34;
};
static_assert(sizeof(Object_14) == 0x38);
struct Object_15 {
    u8 unknown_0[0x8];
    Ref<Object_15> field_8;
    u8 unknown_C[0xED];
    u8 field_F9;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_15) == 0xFC);
struct Object_16 {
    Ref<Object_17> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 items_0[1];
};
static_assert(sizeof(Object_17) == 0x1);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
#pragma pack(pop)
}
