// xscene4c44d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4c44d0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct ShipClass;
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
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct FingerprintPayload;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Out_of_range_std;
struct Object_41;
struct Object_42;
struct CharacterString;
struct Logic_error_std;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct ShipClass {
    u8 unknown_0[0x4F8];
    float field_4F8;
    float field_4FC;
    float topSpeed;
    u8 unknown_504[0x1C];
    float field_520;
    float turnAngle;
};
static_assert(sizeof(ShipClass) == 0x528);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 field_7;
    u8 unknown_8[0x8];
    Ref<Object_17> field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u32 field_24;
};
static_assert(sizeof(Object_16) == 0x28);
struct Object_17 {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x18];
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_17) == 0x44);
struct Object_18 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    Ref<Object_20> field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    u8 unknown_0[0x8];
    Ref<Object_22> field_8;
    u8 unknown_C[0x10];
    s32 field_1C;
};
static_assert(sizeof(Object_19) == 0x20);
struct Object_20 {
    u8 unknown_0[0x14];
    Ref<s32> field_14;
    u8 unknown_18[0x18];
    s32 field_30;
};
static_assert(sizeof(Object_20) == 0x34);
struct Object_21 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    u8 unknown_8[0xC];
    s32 field_14;
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    u8 unknown_0[0x14];
    Ref<Object_29> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_24) == 0x1C);
struct Object_25 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_28> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    Ref<Object_30> field_10;
};
static_assert(sizeof(Object_28) == 0x14);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    u8 unknown_0[0xC];
    Ref<s32> field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_31) == 0x8);
struct FingerprintPayload {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(FingerprintPayload) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    Ref<Object_33> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    Ref<Object_33> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x8];
    Ref<Object_39> field_8;
    u8 unknown_C[0x8D];
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_39) == 0x9C);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_46> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_41 {
    s32 field_0;
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    Ref<Object_42> field_8;
    u32 field_C;
    u8 unknown_10[0x88];
    u8 field_98;
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_42) == 0x9C);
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
struct Object_45 {
    s32 field_0;
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    Ref<Object_42> field_8;
};
static_assert(sizeof(Object_46) == 0xC);
struct Object_47 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_47) == 0xC);
struct Object_48 {
    Ref<Object_47> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    Ref<Object_50> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
#pragma pack(pop)
}
