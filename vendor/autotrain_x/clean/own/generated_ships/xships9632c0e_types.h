// xships9632c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships9632c0e {
#pragma pack(push, 1)
struct Object_1;
struct ShipIdleRecord;
struct Object_3;
struct Object_4;
struct TrafficRecord;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<ShipIdleRecord> shipIdleRecord_4;
    Ref<ShipIdleRecord> shipIdleRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct ShipIdleRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipIdleRecord) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<ShipIdleRecord> shipIdleRecord_4;
    Ref<ShipIdleRecord> shipIdleRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<TrafficRecord> trafficRecord_4;
    Ref<TrafficRecord> trafficRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct TrafficRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficRecord) == 0x4);
#pragma pack(pop)
}
