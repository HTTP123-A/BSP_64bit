// xscript894c00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript894c00e {
#pragma pack(push, 1)
struct LuaBinding;
struct Object_3;
struct LuaObject;
struct LuaStateOwner;
struct AirOps;
struct Object_7;
struct World;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct Object_3 {
    float field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct LuaObject {
    float words;
    float kind;
    float index;
};
static_assert(sizeof(LuaObject) == 0xC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct Object_7 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
};
static_assert(sizeof(Object_7) == 0x19D0);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
