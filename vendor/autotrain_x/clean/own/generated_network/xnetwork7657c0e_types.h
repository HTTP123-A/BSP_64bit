// xnetwork7657c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7657c0e {
#pragma pack(push, 1)
struct SessionMessage67;
struct SessionMessage68;
struct Object_4;
struct Object_6;
struct Object_7;
struct SessionMessage;
struct SessionMessage84;
struct BitCursor;
struct SessionMessage33;

struct SessionMessage67 {
    s32 field_0;
    u8 unknown_4[0x18];
    String field_1C;
};
static_assert(sizeof(SessionMessage67) == 0x24);
struct SessionMessage68 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x24];
    String field_3C;
};
static_assert(sizeof(SessionMessage68) == 0x44);
struct Object_4 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_4) == 0x18F0);
struct Object_6 {
    s32 field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 field_0;
};
static_assert(sizeof(Object_7) == 0x1);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    Object_6 name;
    Object_7 direction;
    u8 unknown_1D[0x3];
    u32 entries;
    s32 field_24;
    Object_7 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct SessionMessage84 {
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
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage84) == 0x2C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x8];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(SessionMessage33) == 0x38);
#pragma pack(pop)
}
