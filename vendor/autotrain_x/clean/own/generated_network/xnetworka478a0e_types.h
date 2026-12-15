// xnetworka478a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka478a0e {
#pragma pack(push, 1)
struct OnlinePlayerInfo;
struct XLiveSystem;
struct Object_3;
struct Object_4;
struct Object_5;

struct OnlinePlayerInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OnlinePlayerInfo) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x8C];
    u32 field_8C;
    u8 unknown_90[0x5D];
    u8 field_ED;
    u8 unknown_EE[0x36];
    u8 updateRequired;
    u8 unknown_125[0x3];
    OnlinePlayerInfo field_128;
    u8 unknown_12C[0x1AA9];
    u8 field_1BD5;
    u8 unknown_1BD6[0x6];
    u8 field_1BDC;
    u8 unknown_1BDD[0x14B];
    s32 field_1D28;
    u8 unknown_1D2C[0x14];
    float field_1D40;
    u8 unknown_1D44[0x4AC];
    s32 field_21F0;
};
static_assert(sizeof(XLiveSystem) == 0x21F4);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x10];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x7];
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
};
static_assert(sizeof(Object_4) == 0x3C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
#pragma pack(pop)
}
