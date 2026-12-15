// xships489af0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships489af0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct LandingTroop;
struct Object_4;
struct Soldier;
struct Object_6;
struct PathObject;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Manager21D0;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct CharacterString;
struct Logic_error_std;
struct Object_23;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_3 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct LandingTroop {
    u8 unknown_0[0xB8];
    Object_3 field_B8;
    u8 unknown_C8[0x10];
    Ref<s32> field_D8;
    s32 field_DC;
};
static_assert(sizeof(LandingTroop) == 0xE0);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct Soldier {
    u32 table;
};
static_assert(sizeof(Soldier) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct PathObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PathObject) == 0x4);
struct Object_8 {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8];
    s32 field_3C;
};
static_assert(sizeof(Object_8) == 0x40);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    Ref<Object_10> field_8;
    Ref<Soldier> soldier_C;
    u8 unknown_10[0x28];
    float field_38;
    u8 unknown_3C[0x8];
    float field_44;
};
static_assert(sizeof(Object_9) == 0x48);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    u8 unknown_8[0x30];
    u8 field_38;
    u8 unknown_39[0x3];
    Object_6 field_3C;
};
static_assert(sizeof(Object_10) == 0x44);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Manager21D0 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    u8 unknown_8[0x20];
    Object_12 field_28;
};
static_assert(sizeof(Manager21D0) == 0x30);
struct Object_13 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_13> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x10];
    Ref<Object_18> field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_18 {
    u8 unknown_0[0xD8];
    Ref<Object_19> field_D8;
    s32 field_DC;
};
static_assert(sizeof(Object_18) == 0xE0);
struct Object_19 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
