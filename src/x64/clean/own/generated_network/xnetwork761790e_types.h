// xnetwork761790e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork761790e {
#pragma pack(push, 1)
struct ShipUnit;
struct BitCursor;
struct SessionMessage107;
struct Object_4;
struct SessionMessage109;
struct SessionMessage110;
struct SessionMessage;

struct ShipUnit {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(ShipUnit) == 0x38);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage107 {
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
    float field_20;
};
static_assert(sizeof(SessionMessage107) == 0x24);
struct Object_4 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_4) == 0x18F0);
struct SessionMessage109 {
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
    float field_20;
};
static_assert(sizeof(SessionMessage109) == 0x24);
struct SessionMessage110 {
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
    float field_20;
};
static_assert(sizeof(SessionMessage110) == 0x24);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage) == 0x20);
#pragma pack(pop)
}
