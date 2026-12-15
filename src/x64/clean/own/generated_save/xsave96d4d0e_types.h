// xsave96d4d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave96d4d0e {
#pragma pack(push, 1)
struct HitWarning;
struct Object_2;
struct ArchiveWriter;
struct Object_5;
struct Object_4;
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
struct Length_error_std;
struct Object_17;
struct Object_18;
struct CharacterString;
struct Logic_error_std;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct ArchiveReader;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct EntityWarning;
struct Observer;
struct ReconWarning;

struct HitWarning {
    u8 unknown_0[0x80];
    s32 field_80;
    u8 field_84;
    u8 unknown_85[0x3];
};
static_assert(sizeof(HitWarning) == 0x88);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct ArchiveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriter) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Object_5 field_4;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_6 {
    Ref<Object_5> field_0;
    Ref<Object_7> field_4;
    u8 unknown_8[0x4];
    Ref<Object_7> field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x8];
    u16 field_C;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Object_9 field_4;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_10 {
    Ref<Object_9> field_0;
    Ref<Object_11> field_4;
    u8 unknown_8[0x4];
    Ref<Object_11> field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x8];
    Ref<Ref<Object_15>> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    Ref<Object_14> field_0;
    Ref<Object_15> field_4;
    u8 unknown_8[0x4];
    Ref<Object_15> field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_15) == 0x10);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_17 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 field_F;
};
static_assert(sizeof(Object_18) == 0x10);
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
struct Object_21 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_18> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_24) == 0xC);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    s32 field_0;
    u8 unknown_4[0x4];
    u32 field_8;
    u8 unknown_C[0x7C4];
    s32 field_7D0;
};
static_assert(sizeof(Object_27) == 0x7D4);
struct Object_28 {
    u8 unknown_0[0x3];
    u8 field_3;
    u8 items_4[9];
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    s32 field_0;
    u8 unknown_4[0x4];
    u32 field_8;
    u8 unknown_C[0x7C4];
    s32 field_7D0;
};
static_assert(sizeof(Object_29) == 0x7D4);
struct EntityWarning {
    u8 unknown_0[0x6C];
    u32 field_6C;
    u8 unknown_70[0x10];
    Ref<Observer> observer_80;
};
static_assert(sizeof(EntityWarning) == 0x84);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ReconWarning {
    u8 unknown_0[0x84];
    Ref<Observer> observer_84;
    Ref<Observer> observer_88;
    u32 field_8C;
    u8 unknown_90[0x8];
    u32 field_98;
};
static_assert(sizeof(ReconWarning) == 0x9C);
#pragma pack(pop)
}
