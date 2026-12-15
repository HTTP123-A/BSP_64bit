// xscene7b1800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7b1800e {
#pragma pack(push, 1)
struct BSP;
struct Object_2;
struct Object_3;
struct Object_5;
struct Point3PtrArray;
struct Object_7;
struct Object_6;
struct PathSourceRef;
struct Object_9;
struct Object_10;
struct EntityCommand;
struct Object_12;
struct Object_13;
struct Point3Vector;
struct Object_15;
struct Object_18;
struct Object_17;
struct Object_16;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct EntityPathSource;
struct Object_24;
struct CharacterString;
struct Logic_error_std;

struct BSP {
    u8 unknown_0[0x4];
    Ref<Object_3> order;
    s32 field_8;
    s32 particles;
    u8 capacity;
    u8 unknown_11[0x3];
};
static_assert(sizeof(BSP) == 0x14);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Point3PtrArray {
    s32 field_0;
    Object_5 field_4;
    s32 field_10;
};
static_assert(sizeof(Point3PtrArray) == 0x14);
struct Object_7 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_6 {
    u8 items_0[1];
};
static_assert(sizeof(Object_6) == 0x1);
struct PathSourceRef {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(PathSourceRef) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct EntityCommand {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(EntityCommand) == 0x14);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Point3Vector {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    Ref<Object_18> field_8;
};
static_assert(sizeof(Point3Vector) == 0xC);
struct Object_15 {
    u8 unknown_0[0x711C];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(Object_15) == 0x7134);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_17 {
    u8 unknown_0[0xC];
    Object_18 field_C;
    u8 unknown_10[0x8];
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_16 {
    u8 items_0[1];
};
static_assert(sizeof(Object_16) == 0x1);
struct Object_19 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct EntityPathSource {
    Ref<Object_24> field_0;
};
static_assert(sizeof(EntityPathSource) == 0x4);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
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
#pragma pack(pop)
}
