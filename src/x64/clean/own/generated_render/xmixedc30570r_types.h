// xmixedc30570r_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmixedc30570r {
#pragma pack(push, 1)
struct PointerArray;
struct CausticsTextureSource;
struct LuaObject;
struct LuaStateOwner;
struct Object_6;

struct PointerArray {
    s32 block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct CausticsTextureSource {
    u8 unknown_0[0x8];
    s32 shoreWaveTextureSource1;
    float shoreWaveTextureSource2;
    PointerArray field_10;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(CausticsTextureSource) == 0x20);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
