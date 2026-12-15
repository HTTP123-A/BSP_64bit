// xweapons6e2a20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e2a20e {
#pragma pack(push, 1)
struct ProjectileShot;
struct UnitTickElement;
struct BombProjectile;
struct MMultipleBombPlatform;
struct GunFireMessage;
struct BitCursor;

struct ProjectileShot {
    s32 field_0;
};
static_assert(sizeof(ProjectileShot) == 0x4);
struct UnitTickElement {
    s32 field_0;
};
static_assert(sizeof(UnitTickElement) == 0x4);
struct BombProjectile {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    ProjectileShot field_310;
    u8 unknown_314[0xD0];
    UnitTickElement field_3E4;
};
static_assert(sizeof(BombProjectile) == 0x3E8);
struct MMultipleBombPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MMultipleBombPlatform) == 0x4);
struct GunFireMessage {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(GunFireMessage) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
