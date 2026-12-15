// xcamera_and_input69e860e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input69e860e {
#pragma pack(push, 1)
struct InputCodeVector;
struct Object_2;
struct CharacterString;
struct Logic_error_std;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct LuaStateOwner;
struct InputSettings;
struct Object_17;
struct Object_19;
struct Object_20;
struct Object_22;
struct Object_21;
struct Object_23;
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
struct SizedStoragePool;
struct InputConfiguration;
struct Object_36;
struct Object_38;
struct Object_37;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_43;
struct Object_42;
struct Object_44;
struct Object_46;
struct Object_45;
struct Object_47;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_48;
struct Object_52;

struct InputCodeVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(InputCodeVector) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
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
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    s32 field_0;
    Ref<Object_48> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct InputSettings {
    s32 scripts;
    s32 field_4;
    Object_8 field_8;
    Object_9 field_14;
    Object_10 field_24;
    Object_11 lifetime;
    Object_12 field_40;
    u8 field_50;
    u8 unknown_51[0x3];
    Object_13 field_54;
    Object_14 field_60;
    Object_15 field_6C;
    LuaStateOwner field_78;
};
static_assert(sizeof(InputSettings) == 0x7C);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_21 {
    u8 unknown_0[0x5C];
    Object_22 field_5C;
};
static_assert(sizeof(Object_21) == 0x68);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_48> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_26) == 0x14);
struct Object_27 {
    String items_0[1];
    String field_8;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_48> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_33) == 0x14);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct InputConfiguration {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(InputConfiguration) == 0xC);
struct Object_36 {
    Ref<Object_38> field_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_37 {
    u8 unknown_0[0xC];
    Object_38 field_C;
};
static_assert(sizeof(Object_37) == 0x14);
struct Object_39 {
    Ref<Object_39> field_0;
    u8 unknown_4[0x14];
    Ref<Object_40> field_18;
};
static_assert(sizeof(Object_39) == 0x1C);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<Object_44> field_4;
    Ref<Object_44> field_8;
};
static_assert(sizeof(Object_43) == 0xC);
struct Object_42 {
    u8 unknown_0[0x5C];
    Object_43 field_5C;
};
static_assert(sizeof(Object_42) == 0x68);
struct Object_44 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_44) == 0x14);
struct Object_46 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_45 {
    u8 unknown_0[0x8];
    Object_46 field_8;
};
static_assert(sizeof(Object_45) == 0x10);
struct Object_47 {
    Ref<Object_8> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_49 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct Object_50 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_50) == 0x8);
struct Object_51 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_48 {
    Ref<Object_48> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0x10];
    Object_49 field_20;
    u8 unknown_28[0x10];
    Object_50 field_38;
    u8 unknown_40[0x40];
    Object_51 field_80;
};
static_assert(sizeof(Object_48) == 0x88);
struct Object_52 {
    Ref<Object_8> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_52) == 0x8);
#pragma pack(pop)
}
