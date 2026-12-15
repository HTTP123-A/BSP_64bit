// xships519240e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships519240e {
#pragma pack(push, 1)
struct TargetObserver;
struct ShipCamera;

struct TargetObserver {
    s32 vtable;
};
static_assert(sizeof(TargetObserver) == 0x4);
struct ShipCamera {
    s32 base;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x228];
    float field_39C;
    u8 unknown_3A0[0x10];
    TargetObserver field_3B0;
    s32 field_3B4;
    s32 field_3B8;
    s32 field_3BC;
    u8 field_3C0;
    u8 unknown_3C1[0x3];
    s32 field_3C4;
    u8 unknown_3C8[0xC];
    float field_3D4;
    u8 field_3D8;
    u8 unknown_3D9[0x3];
    float field_3DC;
    u8 unknown_3E0[0x8];
    s32 field_3E8;
    float field_3EC;
    float field_3F0;
};
static_assert(sizeof(ShipCamera) == 0x3F4);
#pragma pack(pop)
}
