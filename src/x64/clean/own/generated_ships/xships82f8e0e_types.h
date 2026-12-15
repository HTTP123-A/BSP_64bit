// xships82f8e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82f8e0e {
#pragma pack(push, 1)
struct ShipClass;
struct Object_2;
struct ShipIdleRecord;
struct Object_4;
struct TrafficRecord;
struct Bad_alloc_std;
struct Exception_std;

struct ShipClass {
    u8 unknown_0[0x4];
    s32 maxRotAngleChangeRatio;
    s32 maxSpeed;
};
static_assert(sizeof(ShipClass) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ShipIdleRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ShipIdleRecord) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct TrafficRecord {
    s32 unit;
    s32 timer108;
    s32 dir10c;
    s32 field_C;
    s32 field_10;
    s32 heading118;
    s32 distance11c;
    s32 weight120;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(TrafficRecord) == 0x50);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
#pragma pack(pop)
}
