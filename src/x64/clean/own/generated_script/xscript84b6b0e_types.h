// xscript84b6b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript84b6b0e {
#pragma pack(push, 1)
struct Object_1;
struct SpatialIndex;
struct SoldierGlobals;
struct LuaStateOwner;
struct LuaObject;
struct SupportSite;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct SoldierGlobals {
    u8 unknown_0[0x4];
    float fireEfxClipDistance;
    float clipDistance;
    float maxParatrooperGradient;
    float parachuteOpenAltitudeMin;
    float parachuteOpenAltitudeMax;
    float loaded;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SoldierGlobals) == 0x20);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SupportSite {
    u8 unknown_0[0x340];
    u8 field_340;
    u8 unknown_341[0x3];
};
static_assert(sizeof(SupportSite) == 0x344);
#pragma pack(pop)
}
