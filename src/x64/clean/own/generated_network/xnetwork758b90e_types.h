// xnetwork758b90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork758b90e {
#pragma pack(push, 1)
struct AirOpsStockSnapshot;
struct SessionMessage;
struct Object_3;
struct BitCursor;
struct Object_5;
struct Object_6;
struct SessionMessage75;

struct AirOpsStockSnapshot {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(AirOpsStockSnapshot) == 0x28);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u16 entries;
    u8 field_22;
    u8 field_23;
    u8 unknown_24[0x108];
    AirOpsStockSnapshot field_12C;
};
static_assert(sizeof(SessionMessage) == 0x154);
struct Object_3 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_3) == 0x178);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct SessionMessage75 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage75) == 0x20);
#pragma pack(pop)
}
