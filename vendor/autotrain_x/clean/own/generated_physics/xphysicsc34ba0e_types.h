// xphysicsc34ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc34ba0e {
#pragma pack(push, 1)
struct Object_3;
struct Object_2;
struct DYN;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_25;
struct Object_24;
struct DynMath;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_3> field_8;
    Ref<Object_3> field_C;
    s32 field_10;
    u8 unknown_14[0x3E68];
    s32 field_3E7C;
};
static_assert(sizeof(Object_3) == 0x3E80);
struct Object_2 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_3> field_C;
    u8 unknown_10[0x10];
    Object_3 field_20;
};
static_assert(sizeof(Object_2) == 0x3EA0);
struct DYN {
    s32 field_0;
    u8 items_4[1];
    u8 unknown_5[0x3];
    s32 field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0xC];
    s32 field_24;
    u32 field_28;
};
static_assert(sizeof(DYN) == 0x2C);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0xEA68];
    Ref<Object_6> field_EA68;
    u8 unknown_EA6C[0x20];
    s32 field_EA8C;
    u8 unknown_EA90[0x4];
    s32 field_EA94;
};
static_assert(sizeof(Object_5) == 0xEA98);
struct Object_6 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    float field_0;
    u8 unknown_4[0x2C];
    u32 field_30;
};
static_assert(sizeof(Object_9) == 0x34);
struct Object_8 {
    u8 unknown_0[0x30];
    Object_9 field_30;
    u8 unknown_64[0x64];
    s32 field_C8;
};
static_assert(sizeof(Object_8) == 0xCC);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    Ref<DYN> dyn_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x20];
    Ref<Object_3> items_20[1];
    u8 unknown_24[0x8];
    Ref<Object_3> items_2C[1];
};
static_assert(sizeof(Object_12) == 0x30);
struct Object_13 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    u8 unknown_0[0x4];
    float items_4[7];
    Ref<Object_16> items_20[1];
    u8 unknown_24[0x8];
    Ref<Object_16> items_2C[1];
};
static_assert(sizeof(Object_15) == 0x30);
struct Object_16 {
    float field_0;
    u8 unknown_4[0x4];
    Ref<Object_16> field_8;
    Ref<Object_16> field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x3C];
    Ref<s32> field_3C;
    u32 field_40;
    u32 field_44;
};
static_assert(sizeof(Object_17) == 0x48);
struct Object_18 {
    u8 unknown_0[0x3C];
    Ref<Object_20> field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_18) == 0x44);
struct Object_19 {
    u8 unknown_0[0x3C];
    Ref<Object_22> field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_19) == 0x44);
struct Object_20 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_25 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_24 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1A4];
    Object_25 field_1C0;
    u8 unknown_1C8[0x188];
    s32 field_350;
    s32 field_354;
};
static_assert(sizeof(Object_24) == 0x358);
struct DynMath {
    float field_0;
};
static_assert(sizeof(DynMath) == 0x4);
#pragma pack(pop)
}
