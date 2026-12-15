// xmenu690cd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu690cd0e {
#pragma pack(push, 1)
struct Object_3;
struct AwardTracker;
struct Object_4;
struct Length_error_std;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct HudPauseScreen;
struct EntityPose;
struct Object_15;
struct Object_16;
struct InputSettings;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct AwardRegistry;
struct Object_26;
struct AwardTable;
struct Object_28;
struct SupportManagerItem;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct AwardTracker {
    u8 unknown_0[0x30];
    u32 field_30;
    u8 unknown_34[0x2C];
    String activeHint;
    u8 unknown_68[0x2C];
    Object_3 field_94;
};
static_assert(sizeof(AwardTracker) == 0xA0);
struct Object_4 {
    Ref<Object_3> field_0;
    Ref<Object_8> field_4;
    u8 unknown_8[0x4];
    Ref<Object_8> field_C;
    u8 unknown_10[0x4];
    Ref<Object_11> field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_6 {
    u8 unknown_0[0x19CC];
    Ref<Object_15> field_19CC;
};
static_assert(sizeof(Object_6) == 0x19D0);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x8];
    String field_8;
    u8 unknown_10[0x106];
    u8 field_116;
    u8 unknown_117[0x1];
};
static_assert(sizeof(Object_10) == 0x118);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_12>> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct HudPauseScreen {
    u8 unknown_0[0x7C];
    u32 scrollButton;
};
static_assert(sizeof(HudPauseScreen) == 0x80);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x698];
    s32 field_7A0;
    u8 unknown_7A4[0x20];
    s32 field_7C4;
};
static_assert(sizeof(EntityPose) == 0x7C8);
struct Object_15 {
    u8 unknown_0[0x16C];
    Ref<Object_16> field_16C;
};
static_assert(sizeof(Object_15) == 0x170);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct InputSettings {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x44];
    u8 field_50;
    u8 unknown_51[0x3];
};
static_assert(sizeof(InputSettings) == 0x54);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    Ref<Object_21> field_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_21> field_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    u8 unknown_4[0x50];
    s32 field_54;
};
static_assert(sizeof(Object_24) == 0x58);
struct AwardRegistry {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_21 field_10;
};
static_assert(sizeof(AwardRegistry) == 0x1C);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    Ref<Object_26> field_8;
    String field_C;
    u8 unknown_14[0x55];
    u8 field_69;
    u8 unknown_6A[0x2];
};
static_assert(sizeof(Object_26) == 0x6C);
struct AwardTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTable) == 0x4);
struct Object_28 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct SupportManagerItem {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(SupportManagerItem) == 0x58);
#pragma pack(pop)
}
