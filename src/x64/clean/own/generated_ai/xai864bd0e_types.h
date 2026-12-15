// xai864bd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai864bd0e {
#pragma pack(push, 1)
struct Object_2;
struct UnitGunneryAi;
struct TickSubnode;
struct Object_4;
struct Object_5;
struct GunneryTargetRecord;
struct Object_7;
struct Object_8;
struct GunBot;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<GunneryTargetRecord> gunneryTargetRecord_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct UnitGunneryAi {
    u8 unknown_0[0x50];
    s32 field_50;
    u8 unknown_54[0x14];
    Ref<Object_4> field_68;
    float field_6C;
    s32 field_70;
    u8 unknown_74[0x3];
    u8 field_77;
    u8 field_78;
    u8 unknown_79[0x7];
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    Object_2 field_B0;
};
static_assert(sizeof(UnitGunneryAi) == 0xB8);
struct TickSubnode {
    u8 unknown_0[0x28];
    Ref<Object_16> field_28;
};
static_assert(sizeof(TickSubnode) == 0x2C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    u8 unknown_14[0xC];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    u8 unknown_0[0x88];
    float field_88;
};
static_assert(sizeof(Object_5) == 0x8C);
struct GunneryTargetRecord {
    u8 unknown_0[0x10];
    Ref<GunneryTargetRecord> gunneryTargetRecord_10;
};
static_assert(sizeof(GunneryTargetRecord) == 0x14);
struct Object_7 {
    Ref<GunneryTargetRecord> gunneryTargetRecord_0;
    Ref<GunneryTargetRecord> gunneryTargetRecord_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<GunneryTargetRecord> gunneryTargetRecord_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct GunBot {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x18];
    Ref<Object_16> field_50;
};
static_assert(sizeof(GunBot) == 0x54);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
