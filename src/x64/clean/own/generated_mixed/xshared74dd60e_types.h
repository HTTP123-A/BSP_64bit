// xshared74dd60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared74dd60e {
#pragma pack(push, 1)
struct LiveEffectReferences;
struct LandVehicle;
struct Object_3;
struct UnitLeakManager;
struct LineOfSightTrigger;
struct TRIV;
struct Metric;
struct ZMemoryPooledObject_iostdnet;
struct MetricStringData;
struct SessionMessage;

struct LiveEffectReferences {
    s32 field_0;
};
static_assert(sizeof(LiveEffectReferences) == 0x4);
struct LandVehicle {
    u8 unknown_0[0x72C];
    LiveEffectReferences field_72C;
};
static_assert(sizeof(LandVehicle) == 0x730);
struct Object_3 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
    u8 unknown_18F0[0x8B4];
    s32 items_21A4[1];
};
static_assert(sizeof(Object_3) == 0x21A8);
struct UnitLeakManager {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(UnitLeakManager) == 0x24);
struct LineOfSightTrigger {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LineOfSightTrigger) == 0x4);
struct TRIV {
    s32 field_0;
};
static_assert(sizeof(TRIV) == 0x4);
struct Metric {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Metric) == 0x8);
struct ZMemoryPooledObject_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x4);
struct MetricStringData {
    s32 field_0;
    ZMemoryPooledObject_iostdnet field_4;
};
static_assert(sizeof(MetricStringData) == 0x8);
struct SessionMessage {
    u8 unknown_0[0x12C];
    u32 field_12C;
};
static_assert(sizeof(SessionMessage) == 0x130);
#pragma pack(pop)
}
