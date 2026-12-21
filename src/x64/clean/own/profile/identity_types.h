// xnetworka3e510e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3e510e {
#pragma pack(push, 1)
struct XenonSystemManager;
struct Object_2;
struct XLiveManager;
struct XLiveSystem;

struct XenonSystemManager {
    u8 unknown_0[0x8C];
    s32 items_8C[1];
    u8 items_90[128];
    u64 items_110[1];
    u8 unknown_118[0x1];
    u8 field_119;
    u8 field_11A;
    u8 unknown_11B[0x1];
    s32 field_11C;
    u8 unknown_120[0x298];
    s32 field_3B8;
};
static_assert(sizeof(XenonSystemManager) == 0x3BC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct XLiveManager {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x10];
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    u8 field_2F;
    u8 unknown_30[0x1];
    u8 field_31;
    u8 unknown_32[0x5E];
    u32 field_90;
    u8 unknown_94[0x85];
    u8 field_119;
    u8 field_11A;
    u8 unknown_11B[0x1];
    s32 field_11C;
    u8 field_120;
    u8 unknown_121[0x3];
    s32 field_124;
    u8 unknown_128[0x290];
    s32 field_3B8;
    u8 field_3BC;
    u8 unknown_3BD[0x3];
};
static_assert(sizeof(XLiveManager) == 0x3C0);
struct XLiveSystem {
    u8 unknown_0[0x3B0];
    s32 field_3B0;
    s32 field_3B4;
    s32 field_3B8;
};
static_assert(sizeof(XLiveSystem) == 0x3BC);
#pragma pack(pop)
}
