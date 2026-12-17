// by hand: fix_rest, 15.12.2026; the judge: proven
#include "hud_submarine_screen_update_calls.h"

namespace game::ships_hud_submarine_screen_update {
namespace {
// 650450
constexpr double kStep = 0.22689280907313028;                             // 13 degrees of the dial for one step
constexpr double kPi = 3.1415927f;
double dialStart() { return double(g_E08CB0) * kPi / 180.0; }

void HudSubmarineScreen_Update(HudSubmarineScreen* self, u32) {
    auto* viewed = g_E188D8.get();
    if (!viewed || !callVirtual<bool>(viewed, 23, {8})) return;
    auto* submarine = g_E188D8.get();
    const s32 wantedStep = submarine->field_1268;
    auto* warning = self->field_18.get();
    if (submarine->field_127C < 0.2f) {
        if (!callVirtual<bool>(warning, 14)) callVirtual(self->field_18.get(), 13, {1});
        exe::HudSubmarineScreen_PulseAlpha(self);
    }
    else if (callVirtual<bool>(warning, 14)) {
        callVirtual(self->field_18.get(), 19, {0.0f});
        callVirtual(self->field_18.get(), 13, {0});
        self->field_1C = 0;
        self->field_20 = 0.0f;
    }
    callVirtual(self->field_C.get(), 17, {float(-((3 - wantedStep) * kStep - dialStart()))});

    const float highest = submarine->depths[0], lowest = submarine->depths[3];
    if (submarine->worldValid == 0) exe::EntityPose_RefreshWorld(submarine);
    float depth = submarine->field_100;
    if (lowest > depth) depth = lowest;
    else if (depth > highest) depth = highest;
    s32 step = 1;
    while (step <= 3 && !(depth >= submarine->depths[step])) ++step;
    const float above = submarine->depths[step - 1];
    const float part = float((double(depth) - above) / (double(submarine->depths[std::min(step, 3)]) - above));
    callVirtual(self->field_10.get(), 17, {float(-((3.0 - (double(part) + (step - 1))) * kStep - dialStart()))});

    if (!(g_E19828 & 1)) {
        global<u32>(game::exe::var::data::data_E19828) |= 1;
        g_E19824 = 1.4660766f;
    }
    float air = submarine->field_127C;
    if (0.0f > air) air = 0.0f;
    else if (air > 1.0f) air = 1.0f;
    callVirtual(self->field_14.get(), 17, {float(0.5 * g_E19824 - double(g_E19824) * air)});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::HudSubmarineScreen_Update), "ships_hud_submarine_screen_update", "HudSubmarineScreen_Update", GAME_MEMBER(HudSubmarineScreen_Update)},
};
const bool installed = install(rows);
}  // namespace
}
