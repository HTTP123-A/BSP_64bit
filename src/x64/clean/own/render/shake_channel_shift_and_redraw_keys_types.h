#pragma once
#include "../auto/auto_support.h"

namespace game::render_shake_channel_shift_and_redraw_keys {
#pragma pack(push, 1)
constexpr s32 kKeys = 5;
struct ShakeKey {
    Vec3 turn;
    float time;
};
struct ShakeChannel {
    u8 unknown_0[0x8];
    float step;                                                           // most time between two keys
    u8 isQuiet;
    u8 unknown_D[0x3];
    Vec3 strength;
    ShakeKey keys[kKeys];
};
#pragma pack(pop)
}
