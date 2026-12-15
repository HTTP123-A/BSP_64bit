// xphysicsc48fd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc48fd0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct DYN;
struct Object_2;
struct Object_5;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_9;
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
struct Dyn;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;

struct Object_1 {
    double field_0;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_1) == 0x1C);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct DYN {
    s32 field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    u8 unknown_1C[0x90];
    Ref<Object_17> field_AC;
    u8 unknown_B0[0x20];
    s32 field_D0;
    u8 unknown_D4[0x168];
    Ref<Ref<Object_19>> field_23C;
    u32 field_240;
};
static_assert(sizeof(DYN) == 0x244);
struct Object_2 {
    float items_0[67];
    Object_3 field_10C;
    u8 unknown_11C[0x48];
    DYN field_164;
};
static_assert(sizeof(Object_2) == 0x3A8);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    Ref<float> field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
};
static_assert(sizeof(Object_5) == 0x88);
struct Object_7 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_6 {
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
    u32 field_30;
    u8 unknown_34[0x4];
    Object_7 field_38;
};
static_assert(sizeof(Object_6) == 0x48);
struct Object_8 {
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
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_9 {
    float items_0[1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x14];
    u32 field_24;
};
static_assert(sizeof(Object_11) == 0x28);
struct Object_12 {
    float field_0;
    u8 unknown_4[0x10];
    Object_11 field_14;
};
static_assert(sizeof(Object_12) == 0x3C);
struct Object_13 {
    s32 field_0;
    Object_12 field_4;
};
static_assert(sizeof(Object_13) == 0x40);
struct Object_14 {
    u8 unknown_0[0xAC];
    Ref<Object_17> field_AC;
    u8 unknown_B0[0x20];
    s32 field_D0;
};
static_assert(sizeof(Object_14) == 0xD4);
struct Object_15 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    Ref<float> items_20[1];
    u8 unknown_24[0x8];
    Ref<float> items_2C[1];
    u8 unknown_30[0xC];
    Ref<Object_16> field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_15) == 0x44);
struct Object_16 {
    Ref<Object_17> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_18> field_8;
    Ref<Object_17> field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0xC];
    Ref<Object_17> field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
    float items_4[7];
    Ref<Object_20> items_20[1];
    u8 unknown_24[0x8];
    Ref<Object_21> items_2C[1];
    u8 unknown_30[0x8];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_19) == 0x3C);
struct Object_20 {
    float field_0;
    u32 field_4;
    Ref<Object_20> field_8;
    Ref<Object_20> field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    float field_0;
    u32 field_4;
    Ref<Object_21> field_8;
    Ref<Object_21> field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    Ref<DYN> dyn_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x1B];
    u8 field_38;
    u8 unknown_39[0x3];
    Ref<s32> field_3C;
    u32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_22) == 0x48);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Dyn {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xEA60];
    Ref<Object_25> field_EA68;
    Ref<Object_26> field_EA6C;
    s32 field_EA70;
    u8 unknown_EA74[0x2C];
    s32 field_EAA0;
};
static_assert(sizeof(Dyn) == 0xEAA4);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x18];
    u8 items_18[1];
    u8 unknown_19[0xB];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_26) == 0x28);
struct Object_27 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    s32 items_0[1];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    Ref<Object_33> field_0;
    Ref<Object_35> field_4;
    u8 unknown_8[0x4];
    u32 field_C;
    u8 unknown_10[0x2C];
    u32 field_3C;
    u8 unknown_40[0x40];
    double field_80;
    double field_88;
    double field_90;
    u8 unknown_98[0x128];
    double field_1C0;
    double field_1C8;
    double field_1D0;
    double field_1D8;
    double field_1E0;
    double field_1E8;
    Ref<Object_38> field_1F0;
};
static_assert(sizeof(Object_30) == 0x1F4);
struct Object_31 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    double field_10;
    float field_18;
    float field_1C;
    float field_20;
    u8 unknown_24[0x4];
    double field_28;
    double field_30;
    double field_38;
    double field_40;
    double field_48;
    double field_50;
    double field_58;
};
static_assert(sizeof(Object_32) == 0x60);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_33) == 0x24);
struct Object_34 {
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
};
static_assert(sizeof(Object_34) == 0x30);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
    u8 unknown_8[0x4];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_35) == 0x24);
struct Object_36 {
    u8 unknown_0[0x14];
    float field_14;
};
static_assert(sizeof(Object_36) == 0x18);
struct Object_37 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_37) == 0x30);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_39) == 0x18);
#pragma pack(pop)
}
