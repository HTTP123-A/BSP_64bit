// xscript8ae760e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8ae760e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct AirOpsBlock;
struct AirOps;
struct ObjectHandle;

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
    u8 unknown_0[0xE0];
    u8 field_E0;
    u8 field_E1;
    u8 unknown_E2[0x2];
    s32 field_E4;
};
static_assert(sizeof(AirOpsBlock) == 0xE8);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
#pragma pack(pop)
}
