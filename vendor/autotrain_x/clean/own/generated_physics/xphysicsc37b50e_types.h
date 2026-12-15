// xphysicsc37b50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc37b50e {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct ConvexMeshShape_Dyn;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct DYN;
struct Dyn;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_28;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct CharacterString;
struct Object_38;
struct Object_40;
struct Object_42;
struct Object_41;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;

struct Object_2 {
    Ref<Object_4> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_1 {
    u8 unknown_0[0xC];
    Object_2 field_C;
    u8 unknown_14[0xEA58];
    Ref<Object_3> field_EA6C;
    u8 unknown_EA70[0x30];
    s32 field_EAA0;
};
static_assert(sizeof(Object_1) == 0xEAA4);
struct Object_3 {
    u8 unknown_0[0xC];
    u8 items_C[1];
    u8 unknown_D[0xB];
    u8 items_18[1];
    u8 unknown_19[0xB];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    u8 unknown_8[0x50];
    s32 field_58;
};
static_assert(sizeof(Object_4) == 0x5C);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x20];
    float field_20;
    u8 unknown_24[0x8];
    Vec3 field_2C;
};
static_assert(sizeof(Object_7) == 0x38);
struct ConvexMeshShape_Dyn {
    u8 unknown_0[0x210];
    s32 field_210;
};
static_assert(sizeof(ConvexMeshShape_Dyn) == 0x214);
struct Object_9 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    double field_0;
    double field_8;
    double field_10;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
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
static_assert(sizeof(Object_11) == 0x30);
struct Object_12 {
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
static_assert(sizeof(Object_12) == 0x30);
struct Object_14 {
    u32 field_0;
    u32 field_4;
    Ref<Object_14> field_8;
    Ref<Object_14> field_C;
    s32 field_10;
    u8 unknown_14[0x3E68];
    s32 field_3E7C;
};
static_assert(sizeof(Object_14) == 0x3E80);
struct Object_13 {
    u8 unknown_0[0xA0];
    Ref<s32> field_A0;
    u32 field_A4;
    u32 field_A8;
    Ref<Object_14> field_AC;
    u8 unknown_B0[0x10];
    Object_14 field_C0;
};
static_assert(sizeof(Object_13) == 0x3F40);
struct Object_15 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x3C];
    Ref<Object_17> field_3C;
    u32 field_40;
    u32 field_44;
};
static_assert(sizeof(Object_16) == 0x48);
struct Object_17 {
    s32 items_0[1];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Ref<DYN>> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Dyn {
    u8 unknown_0[0xEA6C];
    Ref<Object_28> field_EA6C;
    u8 unknown_EA70[0xC];
    Ref<Object_21> field_EA7C;
    Ref<Object_23> field_EA80;
    Ref<Object_27> field_EA84;
    Ref<float> field_EA88;
    Ref<Object_30> field_EA8C;
    Ref<float> field_EA90;
    Ref<float> field_EA94;
    Ref<float> field_EA98;
    Ref<Object_31> field_EA9C;
    u8 unknown_EAA0[0x4];
    s32 field_EAA4;
    s32 field_EAA8;
};
static_assert(sizeof(Dyn) == 0xEAAC);
struct Object_21 {
    float field_0;
    u8 unknown_4[0x2C];
    u32 field_30;
};
static_assert(sizeof(Object_21) == 0x34);
struct Object_22 {
    float field_0;
    u8 unknown_4[0x2C];
    u32 field_30;
};
static_assert(sizeof(Object_22) == 0x34);
struct Object_23 {
    float field_0;
    u8 unknown_4[0x2C];
    u32 field_30;
};
static_assert(sizeof(Object_23) == 0x34);
struct Object_24 {
    float field_0;
    u8 unknown_4[0x2C];
    u32 field_30;
};
static_assert(sizeof(Object_24) == 0x34);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x14];
    u32 field_30;
};
static_assert(sizeof(Object_25) == 0x34);
struct Object_26 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x14];
    u32 field_30;
};
static_assert(sizeof(Object_26) == 0x34);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_29 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0xC];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_29) == 0x30);
struct Object_28 {
    u8 items_0[1];
    u8 unknown_1[0xB];
    u8 items_C[1];
    u8 unknown_D[0xB];
    u8 items_18[1];
    u8 unknown_19[0xB];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_28) == 0x28);
struct Object_30 {
    float items_0[1];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x14];
    u32 field_30;
};
static_assert(sizeof(Object_32) == 0x34);
struct Object_33 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x14];
    u32 field_30;
};
static_assert(sizeof(Object_33) == 0x34);
struct Object_34 {
    u8 unknown_0[0xEA6C];
    s32 field_EA6C;
    u8 unknown_EA70[0x10];
    s32 field_EA80;
    Ref<Object_36> field_EA84;
    u8 unknown_EA88[0x4];
    Ref<Object_35> field_EA8C;
    u8 unknown_EA90[0x4];
    Ref<Object_37> field_EA94;
    u8 unknown_EA98[0xC];
    s32 field_EAA4;
};
static_assert(sizeof(Object_34) == 0xEAA8);
struct Object_35 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    float items_0[1];
};
static_assert(sizeof(Object_37) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    CharacterString field_10;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_38) == 0x44);
struct Object_40 {
    Ref<Object_43> field_0;
    Ref<Object_45> field_4;
    u8 unknown_8[0x68];
    double field_70;
    Ref<Object_41> field_78;
    u8 unknown_7C[0x4];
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
};
static_assert(sizeof(Object_40) == 0x1F0);
struct Object_42 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_42) == 0x24);
struct Object_41 {
    s32 field_0;
    Object_42 field_4;
};
static_assert(sizeof(Object_41) == 0x28);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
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
static_assert(sizeof(Object_44) == 0x30);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Object_46> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    u8 unknown_0[0x2C];
    float field_2C;
};
static_assert(sizeof(Object_46) == 0x30);
struct Object_47 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 unknown_24[0x4];
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_47) == 0x30);
#pragma pack(pop)
}
