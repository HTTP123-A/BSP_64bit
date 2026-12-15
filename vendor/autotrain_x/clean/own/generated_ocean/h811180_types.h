#pragma once
#include "../auto/auto_support.h"

namespace game::h811180 {
#pragma pack(push, 1)
constexpr s32 kWakePoints = 40;                                           // a ring; current is the newest
struct WakePoint {
    Vec3 position;
    float angle;
    float length;                                                         // the way to the one before
    float strength;
};
struct Unit {
    u8 unknown_0[0xBD8];
    WakePoint wake[kWakePoints];
    s32 wakeCurrent;
};
#pragma pack(pop)
}
