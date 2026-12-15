// xnetwork763f50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork763f50e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BitCursor;
struct LuaBinding;
struct WeaponDirector;
struct Object_6;
struct SessionMessage21;
struct SessionMessage22;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    Object_2 field_1A;
    u8 unknown_1B[0x5];
    s32 entries;
    s32 field_24;
    u16 field_28;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct LuaBinding {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 maximum00d7a248;
    Object_2 field_1A;
    u8 unknown_1B[0x5];
    u16 field_20;
    u8 unknown_22[0x2];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(LuaBinding) == 0x2C);
struct WeaponDirector {
    u8 unknown_0[0x10];
    u8 targetChangeGate;
    u8 unknown_11[0x7];
    u16 cruiseSteerOrHeading;
    Object_2 field_1A;
    u8 unknown_1B[0x5];
    u16 ownerUnit;
    Object_2 field_22;
    u8 unknown_23[0x5];
};
static_assert(sizeof(WeaponDirector) == 0x28);
struct Object_6 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_6) == 0x18F0);
struct SessionMessage21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
};
static_assert(sizeof(SessionMessage21) == 0x20);
struct SessionMessage22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage22) == 0x18);
#pragma pack(pop)
}
