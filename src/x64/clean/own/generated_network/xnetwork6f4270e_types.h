// xnetwork6f4270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6f4270e {
#pragma pack(push, 1)
struct WordArray;
struct SessionMessage;
struct Object_3;
struct BitCursor;
struct DepthCharge;
struct Object_6;
struct WeaponDirector;

struct WordArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(WordArray) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    WordArray direction;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Object_3 {
    s32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct DepthCharge {
    u8 unknown_0[0x120];
    float field_120;
    float field_124;
};
static_assert(sizeof(DepthCharge) == 0x128);
struct Object_6 {
    u8 unknown_0[0x468];
    float field_468;
    u8 unknown_46C[0x4];
    float field_470;
};
static_assert(sizeof(Object_6) == 0x474);
struct WeaponDirector {
    u8 unknown_0[0x1C];
    u8 cruiseThrust;
    u8 unknown_1D[0x3];
    s32 ownerUnit;
    s32 field_24;
};
static_assert(sizeof(WeaponDirector) == 0x28);
#pragma pack(pop)
}
