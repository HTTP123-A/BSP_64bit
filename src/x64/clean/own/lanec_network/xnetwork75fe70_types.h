// xnetwork75fe70_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75fe70 {
#pragma pack(push, 1)
struct SessionMessage86;
struct Object_3;
struct SessionMessage;
struct BitCursor;
struct LuaBinding;
struct ShipUnit;
struct ShipMessage;
struct SessionMessage109;
struct SessionMessage110;
struct UnitMessage;

struct SessionMessage86 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage86) == 0x4);
struct Object_3 {
    u8 field_0;
};
static_assert(sizeof(Object_3) == 0x1);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0xC];
    u8 kind;
    u8 unknown_11[0x7];
    u16 name;
    Object_3 field_1A;
    u8 unknown_1B[0x5];
    Object_3 entries;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    s32 position;
    s32 field_30;
    Object_3 field_34;
    u8 unknown_35[0x3];
    u16 field_38;
    u8 unknown_3A[0x2];
};
static_assert(sizeof(SessionMessage) == 0x3C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct LuaBinding {
    s32 slots;
};
static_assert(sizeof(LuaBinding) == 0x4);
struct ShipUnit {
    s32 field_0;
};
static_assert(sizeof(ShipUnit) == 0x4);
struct ShipMessage {
    s32 field_0;
};
static_assert(sizeof(ShipMessage) == 0x4);
struct SessionMessage109 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage109) == 0x4);
struct SessionMessage110 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage110) == 0x4);
struct UnitMessage {
    s32 table;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 unitId;
    u8 isFromGuest;
    u8 unknown_1B[0x1];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(UnitMessage) == 0x2C);
#pragma pack(pop)
}
