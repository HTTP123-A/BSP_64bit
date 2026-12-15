// xships64b650e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships64b650e {
#pragma pack(push, 1)
struct ShipCaptainCamera;
struct Object_2;

struct ShipCaptainCamera {
    s32 hasTarget;
    u8 unknown_4[0xC];
    s32 yaw384;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x238];
    Ref<Object_2> ship;
    u8 unknown_3B0[0x3C];
    float field_3EC;
    float field_3F0;
    s32 field_3F4;
    u8 unknown_3F8[0x8];
    u8 field_400;
    u8 unknown_401[0x3];
};
static_assert(sizeof(ShipCaptainCamera) == 0x404);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
