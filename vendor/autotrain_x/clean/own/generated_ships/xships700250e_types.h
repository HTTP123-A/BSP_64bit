// xships700250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships700250e {
#pragma pack(push, 1)
struct Recon;
struct Object_3;
struct Object_4;
struct ShipGroup;

struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_3) == 0x38);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x30];
    float field_34;
    u8 unknown_38[0x30];
    float field_68;
    u8 unknown_6C[0x64];
    u32 field_D0;
};
static_assert(sizeof(Object_4) == 0xD4);
struct ShipGroup {
    u8 unknown_0[0x28];
    u8 items_28[4];
    u8 unknown_2C[0x30];
    u8 items_5C[4];
    u8 unknown_60[0x498];
    s32 field_4F8;
    u8 unknown_4FC[0x4];
    s32 field_500;
};
static_assert(sizeof(ShipGroup) == 0x504);
#pragma pack(pop)
}
