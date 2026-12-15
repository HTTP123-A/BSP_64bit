// xnetwork762580_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork762580 {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BreakupMessage;
struct UnitMessage;
struct BitCursor;
struct SessionMessage63;

struct Object_2 {
    u16 field_0;
};
static_assert(sizeof(Object_2) == 0x2);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0xC];
    u8 kind;
    u8 unknown_11[0x7];
    Object_2 name;
    u8 unknown_1A[0x2];
    u8 direction;
    u8 unknown_1D[0x3];
    Object_2 entries;
    u8 unknown_22[0x2];
    u32 field_24;
    u8 unknown_28[0x8];
    u32 field_30;
};
static_assert(sizeof(SessionMessage) == 0x34);
struct BreakupMessage {
    s32 field_0;
};
static_assert(sizeof(BreakupMessage) == 0x4);
struct UnitMessage {
    s32 table;
};
static_assert(sizeof(UnitMessage) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage63 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u16 field_2C;
    u8 unknown_2E[0x2];
};
static_assert(sizeof(SessionMessage63) == 0x30);
#pragma pack(pop)
}
