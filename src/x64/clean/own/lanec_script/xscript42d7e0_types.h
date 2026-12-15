// xscript42d7e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript42d7e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct EntityPose;
struct Object_7;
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
struct Object_19;
struct Object_20;
struct Object_18;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_24;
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
struct Gun;
struct Object_39;
struct Object_40;
struct Object_41;
struct SoundSample;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;

struct Object_1 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x1];
    Ref<Object_2> field_8;
    s32 field_C;
    Ref<Object_27> field_10;
    Ref<Object_5> field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    Ref<Object_5> field_24;
    Ref<Object_4> field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x2];
    u8 field_36;
    u8 unknown_37[0x31];
    Ref<Object_3> field_68;
    u8 unknown_6C[0x4];
    Ref<Object_26> field_70;
};
static_assert(sizeof(Object_1) == 0x74);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0xC];
    u32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    s32 field_0;
    Ref<Ref<Object_11>> field_4;
    Ref<Object_2> field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_7 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 field_0;
};
static_assert(sizeof(Object_8) == 0x1);
struct Object_9 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    Ref<Object_12> field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x39];
    u8 field_49;
    u8 field_4A;
    u8 field_4B;
};
static_assert(sizeof(Object_12) == 0x4C);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
    u8 unknown_C[0x10];
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_19 {
    s32 field_0;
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
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    Object_19 field_10;
    u8 unknown_1C[0x4];
    Object_20 field_20;
};
static_assert(sizeof(Object_18) == 0x2C);
struct Object_21 {
    Ref<Object_21> field_0;
    u8 unknown_4[0x1];
    u8 field_5;
    u8 unknown_6[0xA];
    Ref<Object_22> field_10;
    u8 unknown_14[0x34];
    Ref<Object_21> field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
};
static_assert(sizeof(Object_21) == 0x54);
struct Object_23 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
    Ref<Object_25> field_8;
    u8 unknown_C[0x8];
    Ref<Object_23> field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_22 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x8];
    u8 field_14;
    u8 field_15;
    u8 unknown_16[0x2];
    s32 field_18;
    s32 field_1C;
    Ref<s32> field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    Ref<Object_21> field_30;
    u8 unknown_34[0xC];
    s32 field_40;
    s32 field_44;
    u32 field_48;
    u32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x8];
    Ref<Object_21> field_60;
    u8 unknown_64[0x4];
    s32 field_68;
    u8 unknown_6C[0x4];
    Ref<Object_21> field_70;
    u8 unknown_74[0x4];
    Object_23 field_78;
};
static_assert(sizeof(Object_22) == 0x90);
struct Object_24 {
    Ref<Object_21> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    Ref<Object_21> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x3C];
    s32 field_44;
};
static_assert(sizeof(Object_26) == 0x48);
struct Object_27 {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Object_27) == 0x5C);
struct Object_28 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    u8 unknown_0[0x10];
    Ref<Object_32> field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    Ref<Object_33> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x98];
    Ref<Object_28> items_98[1];
    u8 unknown_9C[0x20];
    s32 items_BC[1];
};
static_assert(sizeof(Object_32) == 0xC0);
struct Object_33 {
    u8 unknown_0[0x8];
    Ref<Object_28> field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Gun {
    u8 unknown_0[0xC];
    Ref<Object_39> runtimeBindings;
    s32 icon;
};
static_assert(sizeof(Gun) == 0x14);
struct Object_39 {
    s32 field_0;
    s32 field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_39) == 0x10);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct SoundSample {
    u8 unknown_0[0x8];
    u32 mounts;
};
static_assert(sizeof(SoundSample) == 0xC);
struct Object_43 {
    u8 unknown_0[0x10];
    Ref<Object_45> field_10;
};
static_assert(sizeof(Object_43) == 0x14);
struct Object_44 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x12];
    Ref<Object_44> field_18;
};
static_assert(sizeof(Object_44) == 0x1C);
struct Object_45 {
    u8 unknown_0[0x28];
    Ref<Object_44> field_28;
};
static_assert(sizeof(Object_45) == 0x2C);
struct Object_46 {
    u8 unknown_0[0x10];
    Ref<Object_48> field_10;
};
static_assert(sizeof(Object_46) == 0x14);
struct Object_47 {
    Ref<Object_47> field_0;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_48 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x7];
    Ref<Object_47> field_1C;
};
static_assert(sizeof(Object_48) == 0x20);
struct Object_49 {
    u8 unknown_0[0x10];
    Ref<Object_22> field_10;
};
static_assert(sizeof(Object_49) == 0x14);
struct Object_50 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_50) == 0x8);
#pragma pack(pop)
}
