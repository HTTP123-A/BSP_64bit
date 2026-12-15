// xnetwork71c7a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork71c7a0e {
#pragma pack(push, 1)
struct Object_2;
struct WeaponDirector;
struct BitCursor;
struct GameUnitSetCommandMessage;
struct Object_5;
struct SessionMessage96;
struct Object_8;
struct SessionMessage95;
struct CommandControllerStateMessage;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct WeaponDirector {
    u8 unknown_0[0x1C];
    Object_2 cruiseThrust;
    u8 unknown_1D[0x3];
    Object_2 ownerUnit;
    u8 unknown_21[0x3];
    s32 field_24;
};
static_assert(sizeof(WeaponDirector) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct GameUnitSetCommandMessage {
    u8 unknown_0[0x1C];
    Object_2 field_1C;
    u8 unknown_1D[0x3];
    Object_2 field_20;
    u8 unknown_21[0x4];
    u8 field_25;
    u16 field_26;
    s32 field_28;
    Vec3 field_2C;
    float field_38;
};
static_assert(sizeof(GameUnitSetCommandMessage) == 0x3C);
struct Object_5 {
    u8 unknown_0[0x2];
    Object_2 field_2;
    u8 unknown_3[0x5];
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct SessionMessage96 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(SessionMessage96) == 0x24);
struct Object_8 {
    float field_0;
};
static_assert(sizeof(Object_8) == 0x4);
struct SessionMessage95 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    Object_2 field_1C;
    u8 unknown_1D[0x3];
    Object_8 field_20;
    Object_8 field_24;
    Object_8 field_28;
    Object_2 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(SessionMessage95) == 0x30);
struct CommandControllerStateMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandControllerStateMessage) == 0x4);
#pragma pack(pop)
}
