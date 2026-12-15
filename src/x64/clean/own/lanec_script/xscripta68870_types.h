// xscripta68870_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta68870 {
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
struct Object_11;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_28;
struct Object_27;
struct Object_26;
struct Object_25;
struct Object_24;
struct Object_23;
struct Object_22;
struct Object_21;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_38;
struct StreamedDialogManager;
struct Object_39;
struct SoundStream;
struct StreamedDialogReference;

struct Object_1 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x22];
    u8 field_36;
    u8 unknown_37[0x1];
    s32 field_38;
    u8 unknown_3C[0x4];
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(Object_1) == 0x54);
struct Object_2 {
    u8 unknown_0[0x6];
    u8 field_6;
    u8 unknown_7[0x9];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u16 field_34;
    u8 field_36;
    u8 field_37;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x14];
    s32 field_68;
    u8 unknown_6C[0x4];
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(Object_2) == 0x78);
struct Object_3 {
    u8 unknown_0[0x10];
    Ref<Object_4> field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(Object_4) == 0x34);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
    u8 unknown_C[0x8];
    Ref<Ref<Object_6>> field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<s32> field_14;
    u8 unknown_18[0x10];
    Ref<s32> field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u16 field_34;
    u8 unknown_36[0x1];
    u8 field_37;
    u8 unknown_38[0x38];
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(Object_7) == 0x78);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x14];
    s32 field_20;
    u8 unknown_24[0x50];
    s32 field_74;
};
static_assert(sizeof(Object_8) == 0x78);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_11 {
    u8 field_0;
};
static_assert(sizeof(Object_11) == 0x1);
struct Object_10 {
    Ref<Object_11> field_0;
    s32 field_4;
    s32 field_8;
    Object_11 field_C;
    u8 unknown_D[0x1FF];
    u32 field_20C;
};
static_assert(sizeof(Object_10) == 0x210);
struct Object_12 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<void> field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    Ref<void> field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x200];
    s32 field_208;
};
static_assert(sizeof(Object_15) == 0x20C);
struct Object_16 {
    u8 field_0;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_18> field_0;
    Ref<Object_18> items_4[1];
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 field_0;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_28 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_28) == 0x2);
struct Object_27 {
    u8 field_0;
    Object_28 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_26 {
    u8 field_0;
    u8 items_1[3];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_25 {
    u8 field_0;
    u8 field_1;
    Object_26 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_24 {
    u8 field_0;
    u8 items_1[6];
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_23 {
    u8 field_0;
    u8 items_1[7];
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_22 {
    s32 field_0;
    Object_23 field_4;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Object_22 field_14;
};
static_assert(sizeof(Object_21) == 0x20);
struct Object_29 {
    u8 unknown_0[0x8];
    Ref<Object_33> field_8;
    s32 field_C;
    Ref<Ref<Object_29>> field_10;
    s32 field_14;
    Ref<Object_35> field_18;
    Ref<Ref<Object_20>> field_1C;
    Ref<Object_20> field_20;
    s32 field_24;
    s32 field_28;
    Ref<Object_21> field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    Ref<Object_21> field_3C;
    Ref<Object_21> field_40;
    u8 unknown_44[0x4];
    u8 field_48;
    u8 field_49;
    u8 field_4A;
    u8 field_4B;
};
static_assert(sizeof(Object_29) == 0x4C);
struct Object_30 {
    u8 field_0;
};
static_assert(sizeof(Object_30) == 0x1);
struct Object_31 {
    s32 field_0;
    u8 unknown_4[0x3];
    Object_30 field_7;
    u8 unknown_8[0x8];
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x8];
    u8 items_8[1];
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x3];
    u8 field_3;
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_38 {
    Ref<Object_39> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct StreamedDialogManager {
    u8 unknown_0[0x8];
    Object_38 field_8;
};
static_assert(sizeof(StreamedDialogManager) == 0x10);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<SoundStream> soundStream_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
struct StreamedDialogReference {
    s32 field_0;
};
static_assert(sizeof(StreamedDialogReference) == 0x4);
#pragma pack(pop)
}
