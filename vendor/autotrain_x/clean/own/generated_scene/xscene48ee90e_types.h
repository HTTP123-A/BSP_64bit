// xscene48ee90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene48ee90e {
#pragma pack(push, 1)
struct PodPointerArray;
struct TrafficPathSet;
struct Object_3;
struct Object_4;
struct ScenePropertyBag;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct TrafficStringPair;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Bad_alloc_std;
struct Object_17;
struct Object_18;
struct Object_19;
struct Length_error_std;
struct ListChildNode;
struct Object_22;
struct Object_23;

struct PodPointerArray {
    Ref<Object_3> data;
};
static_assert(sizeof(PodPointerArray) == 0x4);
struct TrafficPathSet {
    s32 field_0;
    u8 unknown_4[0x4];
    PodPointerArray field_8;
    s32 field_C;
};
static_assert(sizeof(TrafficPathSet) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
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
struct Object_9 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct TrafficStringPair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficStringPair) == 0x4);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x4];
    Ref<Object_10> field_8;
    TrafficStringPair field_C;
    u8 unknown_10[0xD];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct ListChildNode {
    s32 field_0;
    s32 field_4;
    Ref<ListChildNode> listChildNode_8;
    Length_error_std field_C;
    float field_18;
    float field_1C;
};
static_assert(sizeof(ListChildNode) == 0x20);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_23>> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
#pragma pack(pop)
}
