// xshared7416b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared7416b0e {
#pragma pack(push, 1)
struct SessionMessage;
struct LandConvoy;
struct LandFort;
struct VehicleClass;
struct BitCursor;
struct LandingShip;
struct LandVehicle;
struct NetEntityCreateMessage;
struct Object_9;

struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x18];
    u16 direction;
    u16 field_1E;
    u8 unknown_20[0xF0];
    s32 field_110;
    u8 unknown_114[0x14];
    s32 field_128;
};
static_assert(sizeof(SessionMessage) == 0x12C);
struct LandConvoy {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandConvoy) == 0x4);
struct LandFort {
    u8 unknown_0[0x74C];
    s32 field_74C;
};
static_assert(sizeof(LandFort) == 0x750);
struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
    u8 unknown_70[0x4];
    s32 field_74;
    s32 field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    u8 unknown_84[0x10];
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    u8 unknown_A0[0x14];
    s32 field_B4;
    u8 unknown_B8[0x24];
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
    s32 field_FC;
    s32 field_100;
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    u8 unknown_110[0x4];
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    u8 field_120;
    u8 unknown_121[0x7];
    s32 field_128;
    s32 field_12C;
    s32 field_130;
};
static_assert(sizeof(VehicleClass) == 0x134);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct LandingShip {
    u8 unknown_0[0x1198];
    s32 field_1198;
    s32 field_119C;
    s32 field_11A0;
};
static_assert(sizeof(LandingShip) == 0x11A4);
struct LandVehicle {
    u8 unknown_0[0x538];
    Ref<Object_9> field_538;
};
static_assert(sizeof(LandVehicle) == 0x53C);
struct NetEntityCreateMessage {
    s32 field_0;
};
static_assert(sizeof(NetEntityCreateMessage) == 0x4);
struct Object_9 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_9) == 0x74);
#pragma pack(pop)
}
