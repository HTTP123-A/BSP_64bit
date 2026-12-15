// xships84eb80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships84eb80e {
#pragma pack(push, 1)
struct Stationary;
struct Object_2;
struct StationaryProp;
struct HitRecord;

struct Stationary {
    u8 unknown_0[0x18];
    u32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x133];
    float field_150;
    u8 unknown_154[0x28];
    float field_17C;
    u8 unknown_180[0x20];
    float field_1A0;
    u8 field_1A4;
    u8 unknown_1A5[0x3];
};
static_assert(sizeof(Stationary) == 0x1A8);
struct Object_2 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x146];
    u8 field_1A4;
    u8 unknown_1A5[0x3];
};
static_assert(sizeof(Object_2) == 0x1A8);
struct StationaryProp {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x122];
    s32 field_180;
    u8 unknown_184[0x1C];
    float field_1A0;
};
static_assert(sizeof(StationaryProp) == 0x1A4);
struct HitRecord {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(HitRecord) == 0x38);
#pragma pack(pop)
}
