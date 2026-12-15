// xnetworka427d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka427d0e {
#pragma pack(push, 1)
struct XLiveVoice;
struct Object_3;
struct XLiveSystem;

struct XLiveVoice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct Object_3 {
    u8 unknown_0[0x1C02];
    u8 field_1C02;
    u8 unknown_1C03[0x149];
    u8 field_1D4C;
    u8 unknown_1D4D[0x3];
};
static_assert(sizeof(Object_3) == 0x1D50);
struct XLiveSystem {
    u8 items_0[4096];
    u8 unknown_1000[0xC12];
    u8 items_1C12[18];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x100];
    s32 field_1D28;
    u8 unknown_1D2C[0x30];
    u8 items_1D5C[448];
    u32 field_1F1C;
    u8 unknown_1F20[0x13C];
    u8 items_205C[1];
    u8 unknown_205D[0x3];
    u8 items_2060[1];
    u8 unknown_2061[0x3];
};
static_assert(sizeof(XLiveSystem) == 0x2064);
#pragma pack(pop)
}
