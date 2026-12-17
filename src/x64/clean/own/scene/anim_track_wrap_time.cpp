// by hand: fix_scene, 15.12.2026; the judge: proven
#include "anim_track_wrap_time_calls.h"

namespace game::scene_anim_track_wrap_time {
namespace {
// B75450
void AnimTrack_WrapTime(s32* to, float x1, float x2, float x3) {
    const float x = x3 - x2;
    if (x != 0.0f) {
        const float x4 = x2 + x1 - std::floor(x1 / x) * x;
        if (to) {
            const float x5 = !(x4 > x1) ? -0.5f : 0.5f;
            *to = -s32((x4 - x1) / x + x5);
        }
    }
    else if (to) *to = 0;
}

// ---- functions whose arguments come in registers
void enter_B75450(Cpu& c) { enterPrivate(c, 3, [&] { return AnimTrack_WrapTime(incoming<s32*>(c.esi), incomingArgument<float>(c, 0), incomingArgument<float>(c, 1), incomingArgument<float>(c, 2)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_AnimTrack_WrapTime), "scene_anim_track_wrap_time", "AnimTrack_WrapTime", enter_B75450},
};
const bool installed = install(rows);
}  // namespace
}
