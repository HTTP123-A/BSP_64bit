// xscript8a4300e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8a4300e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct Object_3;
struct LuaStateOwner;
struct EntityPose;
struct ObjectHandle;
struct Object_8;
struct World;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    LuaObject field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x33];
    u32 field_FC;
};
static_assert(sizeof(EntityPose) == 0x100);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct Object_8 {
    u8 unknown_0[0x10];
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
};
static_assert(sizeof(Object_8) == 0x40);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
