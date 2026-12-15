// xscript89faf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript89faf0e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct AirOpsBlock;
struct EntityPose;
struct ObjectHandle;
struct Vector3;
struct Matrix;
struct SessionMessage;
struct Object_11;
struct Object_12;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct AirOpsBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsBlock) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x2C4];
    s32 field_3CC;
    Ref<EntityPose> field_3D0;
    u8 unknown_3D4[0x358];
    AirOpsBlock field_72C;
    u8 unknown_730[0xA58];
    AirOpsBlock field_1188;
};
static_assert(sizeof(EntityPose) == 0x118C);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
};
static_assert(sizeof(Vector3) == 0x18);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
    LuaObject field_40;
};
static_assert(sizeof(Matrix) == 0x44);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_11 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_11) == 0x1FE8);
struct Object_12 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_12) == 0x30);
#pragma pack(pop)
}
