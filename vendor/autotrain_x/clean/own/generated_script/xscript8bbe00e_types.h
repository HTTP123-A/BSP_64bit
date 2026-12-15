// xscript8bbe00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8bbe00e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct SessionMessage;
struct Object_5;
struct LuaStateOwner;
struct Matrix;
struct EntityPose;
struct Object_9;
struct Session;
struct MissionScoring;
struct Object_12;
struct MissionScoreRecord;
struct Object_14;
struct Object_16;
struct Object_15;
struct Object_17;
struct Object_18;
struct Object_19;
struct Transform;
struct Object_21;
struct Object_22;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    Ref<EntityPose> direction;
};
static_assert(sizeof(SessionMessage) == 0x20);
struct Object_5 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
    u8 unknown_D0[0x3C];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_9 {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_9) == 0x8);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct MissionScoring {
    u8 unknown_0[0x18CC];
    Ref<Object_12> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    s32 field_21A0;
};
static_assert(sizeof(MissionScoring) == 0x21A4);
struct Object_12 {
    u8 unknown_0[0xB];
    u8 field_B;
    u8 unknown_C[0x44];
    s32 field_50;
};
static_assert(sizeof(Object_12) == 0x54);
struct MissionScoreRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoreRecord) == 0x4);
struct Object_14 {
    Ref<s32> field_0;
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_16 {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_15 {
    u8 unknown_0[0xB4];
    u8 items_B4[1];
    u8 unknown_B5[0x3];
};
static_assert(sizeof(Object_15) == 0xB8);
struct Object_17 {
    Ref<Object_17> field_0;
    u8 unknown_4[0xC];
    Object_16 field_10;
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x1E];
    s32 field_28;
};
static_assert(sizeof(Object_19) == 0x2C);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_22) == 0x2C);
#pragma pack(pop)
}
