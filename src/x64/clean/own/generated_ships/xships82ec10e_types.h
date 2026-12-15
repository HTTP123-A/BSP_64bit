// xships82ec10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82ec10e {
#pragma pack(push, 1)
struct ShipTrafficRecord;
struct Object_2;
struct ShipIdleRecord;
struct TrafficRecord;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;

struct ShipTrafficRecord {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(ShipTrafficRecord) == 0x50);
struct Object_2 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_2) == 0x50);
struct ShipIdleRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipIdleRecord) == 0x4);
struct TrafficRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficRecord) == 0x4);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<ShipIdleRecord> shipIdleRecord_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<TrafficRecord> trafficRecord_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
