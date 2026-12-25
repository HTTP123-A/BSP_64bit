#pragma once
#include "feature_bounds.h"
#include "../own/fx/night_light.h"
using namespace night_light;
using u32 = uint32_t;
using u8 = uint8_t;
#include "actions.inc"

struct Keys { bool shell, beam; };
template<class T> T rd(const bool* unit, int) { return static_cast<T>(*unit); }
inline Keys keys(Settings s, u32 key, const bool* playerUnit) {
    constexpr int kDeadAt = 0;
    auto pressed = [key](u32 action) { return key == action; };
#include "keys.inc"
    return {wantShell, toggleBeam};
}
