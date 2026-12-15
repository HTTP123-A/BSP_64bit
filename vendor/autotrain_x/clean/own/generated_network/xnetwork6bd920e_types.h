// xnetwork6bd920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6bd920e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BitCursor;
struct VehicleClass;
struct Object_5;
struct Object_6;
struct Object_7;
struct UnitHandle;

struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    Object_2 entries;
    Object_2 field_24;
    Object_2 field_28;
    Object_2 position;
};
static_assert(sizeof(SessionMessage) == 0x30);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_5 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_5) == 0x178);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct UnitHandle {
    u8 unknown_0[0x20];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(UnitHandle) == 0x24);
#pragma pack(pop)
}
