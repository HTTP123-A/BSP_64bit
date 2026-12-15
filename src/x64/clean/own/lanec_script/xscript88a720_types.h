// xscript88a720_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript88a720 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct EntityPose;
struct ObjectHandle;
struct Object_11;
struct Object_12;
struct Object_13;
struct LuaObjectVector;
struct Object_14;
struct Object_16;
struct NavPoint;
struct Object_18;
struct Bad_alloc_std;
struct Exception_std;
struct ObjectiveSessionMessage;
struct BitCursor;
struct Object_23;
struct ObjectiveEntry;
struct Object_25;
struct SessionMessage58;
struct Object_27;
struct Object_28;
struct Object_29;
struct SessionMessage60;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    s32 field_18;
    float field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_1) == 0x24);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x14];
    u32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x10];
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_13) == 0x28);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u32 field_8;
    s32 field_C;
    LuaObjectVector field_10;
    Ref<LuaObject> luaObject_14;
    Ref<LuaObject> luaObject_18;
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
    LuaObject field_2C;
};
static_assert(sizeof(Object_14) == 0x44);
struct Object_16 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct NavPoint {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(NavPoint) == 0x5C);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct ObjectiveSessionMessage {
    s32 vtable;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(ObjectiveSessionMessage) == 0x14);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct ObjectiveEntry {
    Ref<Object_25> unit;
    u32 place;
};
static_assert(sizeof(ObjectiveEntry) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct SessionMessage58 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    u8 unknown_1C[0x4];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(SessionMessage58) == 0x24);
struct Object_27 {
    u8 unknown_0[0x21A4];
    s32 field_21A4;
};
static_assert(sizeof(Object_27) == 0x21A8);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct SessionMessage60 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    u8 unknown_1C[0x4];
    u32 field_20;
};
static_assert(sizeof(SessionMessage60) == 0x24);
#pragma pack(pop)
}
