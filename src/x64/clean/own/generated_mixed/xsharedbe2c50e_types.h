// xsharedbe2c50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbe2c50e {
#pragma pack(push, 1)
struct Object_2;
struct FrameJobPool;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct FrameJobOwner;
struct DebugFeatureOwner;
struct DebugFeatureLock;
struct TypeInfo;
struct Object_12;
struct Object_13;
struct Object_14;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct FrameJobPool {
    u32 table;
    Ref<Object_3> field_4;
    s32 field_8;
    Ref<Object_4> field_C;
    Ref<Object_5> field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    Object_2 field_24;
};
static_assert(sizeof(FrameJobPool) == 0x30);
struct Object_3 {
    s32 items_0[1];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 items_0[1];
};
static_assert(sizeof(Object_4) == 0x1);
struct Object_5 {
    u8 items_0[1];
};
static_assert(sizeof(Object_5) == 0x1);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct FrameJobOwner {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
    Ref<Ref<Object_13>> field_C;
    Ref<Ref<Object_14>> field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(FrameJobOwner) == 0x24);
struct DebugFeatureOwner {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
};
static_assert(sizeof(DebugFeatureOwner) == 0x34);
struct DebugFeatureLock {
    s32 field_0;
};
static_assert(sizeof(DebugFeatureLock) == 0x4);
struct TypeInfo {
    s32 id;
    s32 rootId;
};
static_assert(sizeof(TypeInfo) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
