// xscene66cf20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene66cf20e {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct CG;
struct ObserverLockOwner;
struct Object_12;
struct ObserverEdgeArray;
struct CharacterString;
struct Logic_error_std;
struct ObserverDispatch;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct ObserverEndpoint;
struct Object_25;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_2 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_4> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_4> field_4;
    Ref<u16> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u16 field_C;
    u8 unknown_E[0xF];
    u8 field_1D;
    u8 unknown_1E[0x3];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_4> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_4> field_4;
    Ref<u16> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<s32> field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct ObserverLockOwner {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ObserverLockOwner) == 0x8);
struct Object_12 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct ObserverEdgeArray {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(ObserverEdgeArray) == 0xC);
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
struct ObserverDispatch {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(ObserverDispatch) == 0xC);
struct Object_17 {
    s32 field_0;
    Ref<Object_19> field_4;
    s32 field_8;
    Ref<Object_19> field_C;
    u32 field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_21>> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0x8];
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct ObserverEndpoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverEndpoint) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
