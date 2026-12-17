#pragma once
#include "../auto/auto_support.h"

namespace game::render_unit_wake_sample_at_distance {
#pragma pack(push, 1)
constexpr s32 kWakePoints = 40;                                           // a ring; current is the newest
struct WakePoint {
    Vec3 position;
    float angle;
    float length;                                                         // the way to the one before
    float strength;
};
struct UnitWake {
    u8 unknown_0[0x8];
    WakePoint points[kWakePoints];
    s32 current;
};
#pragma pack(pop)
}
