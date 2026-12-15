// xplanes74e230e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes74e230e {
#pragma pack(push, 1)
struct Plane;
struct PlaneUnitInstance;
struct BSP;
struct LargeReconPlaneUnitInstance;
struct ReconPlaneUnitInstance;
struct PlaneInstance;

struct Plane {
    u8 unknown_0[0x900];
    s32 field_900;
};
static_assert(sizeof(Plane) == 0x904);
struct PlaneUnitInstance {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u8 unknown_24[0x10];
    s32 field_34;
    u8 unknown_38[0x9C];
    s32 field_D4;
    u8 unknown_D8[0xA8];
    s32 field_180;
    u8 unknown_184[0x70];
    s32 field_1F4;
    u8 unknown_1F8[0x128];
    s32 field_320;
    u8 unknown_324[0x78];
    s32 field_39C;
    u8 unknown_3A0[0x39C];
    s32 field_73C;
    u8 unknown_740[0x37C];
    s32 field_ABC;
    u8 unknown_AC0[0x1AC];
    float field_C6C;
};
static_assert(sizeof(PlaneUnitInstance) == 0xC70);
struct BSP {
    u8 unknown_0[0xE00];
    u32 field_E00;
    u8 unknown_E04[0x3C];
    u32 field_E40;
};
static_assert(sizeof(BSP) == 0xE44);
struct LargeReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LargeReconPlaneUnitInstance) == 0x4);
struct ReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconPlaneUnitInstance) == 0x4);
struct PlaneInstance {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(PlaneInstance) == 0xC8);
#pragma pack(pop)
}
