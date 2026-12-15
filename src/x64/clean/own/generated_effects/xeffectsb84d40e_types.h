// xeffectsb84d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb84d40e {
#pragma pack(push, 1)
struct SystemFogOwner;
struct FogOwner;

struct SystemFogOwner {
    s32 nativeVtable00;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x40];
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
};
static_assert(sizeof(SystemFogOwner) == 0x94);
struct FogOwner {
    u8 unknown_0[0x80];
    float field_80;
    u8 unknown_84[0x4];
    float field_88;
    float field_8C;
    float field_90;
};
static_assert(sizeof(FogOwner) == 0x94);
#pragma pack(pop)
}
