// xships4e5980e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4e5980e {
#pragma pack(push, 1)
struct NavPoint;
struct Object_3;
struct LandingPoint;
struct SceneMotherShip;

struct NavPoint {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
};
static_assert(sizeof(NavPoint) == 0x174);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct LandingPoint {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    s32 field_1E8;
    s32 field_1EC;
    s32 field_1F0;
    u8 field_1F4;
    u8 unknown_1F5[0x3];
    s32 field_1F8;
    Object_3 field_1FC;
    s32 field_208;
    u8 unknown_20C[0xC];
    float field_218;
    u8 unknown_21C[0x4];
    s32 field_220;
};
static_assert(sizeof(LandingPoint) == 0x224);
struct SceneMotherShip {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneMotherShip) == 0x4);
#pragma pack(pop)
}
