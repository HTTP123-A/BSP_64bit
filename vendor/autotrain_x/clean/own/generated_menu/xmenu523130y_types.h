// xmenu523130y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu523130y {
#pragma pack(push, 1)
struct Object_1;
struct Unit;
struct Object_3;
struct Object_4;
struct EntityPose;
struct Object_6;
struct Object_8;
struct HudUnitPickScreen;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Unit {
    u32 table;
    u8 unknown_4[0x3CC];
    Ref<Unit> planes;
};
static_assert(sizeof(Unit) == 0x3D4);
struct Object_3 {
    u8 unknown_0[0x18CC];
    Ref<Object_13> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xCC];
    Ref<Object_4> field_19BC;
    u8 unknown_19C0[0x4];
    u8 field_19C4;
    u8 unknown_19C5[0x3];
};
static_assert(sizeof(Object_3) == 0x19C8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    u32 field_FC;
    u8 unknown_100[0xF8];
    u8 items_1F8[1];
    u8 unknown_1F9[0x3];
};
static_assert(sizeof(EntityPose) == 0x1FC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct HudUnitPickScreen {
    u8 unknown_0[0xC0];
    Ref<Unit> field_C0;
    Object_8 field_C4;
    u8 unknown_D0[0x4];
    s32 field_D4;
    u8 field_D8;
    u8 unknown_D9[0x3];
};
static_assert(sizeof(HudUnitPickScreen) == 0xDC);
struct Object_9 {
    u16 field_0;
    u16 field_2;
    Ref<Object_11> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_11) == 0x178);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
#pragma pack(pop)
}
