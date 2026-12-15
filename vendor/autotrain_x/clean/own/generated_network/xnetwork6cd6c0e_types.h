// xnetwork6cd6c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6cd6c0e {
#pragma pack(push, 1)
struct Object_2;
struct AirOps;
struct UnitHandle;
struct Object_4;
struct VehicleClass;
struct Object_6;
struct Object_8;
struct MotherShip;
struct BitCursor;
struct SessionMessage;
struct Object_11;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct AirOps {
    u8 unknown_0[0x3C];
    Ref<Object_6> field_3C;
    Object_2 field_40;
    u8 unknown_48[0x98];
    u8 field_E0;
    u8 field_E1;
    u8 unknown_E2[0x2];
    s32 field_E4;
};
static_assert(sizeof(AirOps) == 0xE8);
struct UnitHandle {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xF];
    Ref<VehicleClass> vehicleClass_20;
    s32 field_24;
};
static_assert(sizeof(UnitHandle) == 0x28);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_8 {
    s32 field_0;
};
static_assert(sizeof(Object_8) == 0x4);
struct MotherShip {
    u8 unknown_0[0x1C];
    Object_8 field_1C;
    float field_20;
};
static_assert(sizeof(MotherShip) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x1];
    u16 field_1E;
    float entries;
    u8 unknown_24[0x9C];
    s32 field_C0;
};
static_assert(sizeof(SessionMessage) == 0xC4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
