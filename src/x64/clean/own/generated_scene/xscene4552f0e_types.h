// xscene4552f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4552f0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_5;
struct Object_6;
struct EntityTrack;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct SceneToken;
struct CString;
struct CommandTarget;
struct Object_18;
struct SceneNameHash;
struct Object_20;
struct Object_21;
struct ScenePropertyValue;

struct Object_1 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct EntityTrack {
    u8 unknown_0[0xF4];
    Object_5 field_F4;
    u8 unknown_FC[0x4];
    Ref<Object_5> field_100;
    Ref<Object_8> field_104;
    Object_6 field_108;
    u8 unknown_110[0x4];
    Ref<Object_6> field_114;
    Ref<Object_12> field_118;
};
static_assert(sizeof(EntityTrack) == 0x11C);
struct Object_7 {
    Ref<Object_5> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    float field_0;
    String field_4;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
};
static_assert(sizeof(Object_9) == 0x38);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Object_9 field_8;
};
static_assert(sizeof(Object_8) == 0x40);
struct Object_11 {
    Ref<Object_6> field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    float field_0;
    String field_4;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
};
static_assert(sizeof(Object_14) == 0x38);
struct SceneToken {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneToken) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x1];
    u16 unitId;
    Ref<Object_18> unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Object_18 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_18) == 0x178);
struct SceneNameHash {
    Ref<Object_20> next0c;
    Ref<Object_21> field_4;
    u32 field_8;
};
static_assert(sizeof(SceneNameHash) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_21> items_8[1];
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0xC];
    Ref<Object_21> field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct ScenePropertyValue {
    u16 kind;
    u16 field_2;
    s32 intValue;
    float floatValue;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(ScenePropertyValue) == 0x18);
#pragma pack(pop)
}
