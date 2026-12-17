// by hand: fix_rest, 15.12.2026; the judge: proven
#include "function_c47ca0_calls.h"

namespace game::shared_function_c47ca0 {
namespace {
// C47CA0
float dotOf(Vec3 a, Vec3 b) { return float(dot(exact(a), exact(b))); }    // rounded once, at the end

// the point of the upright cylinder that lies farthest in this direction
Vec3* function_C47CA0(CylinderShape_Dyn* self, Vec3* out, const Vec3* direction, const Pose* pose) {
    const Turn& turn = pose->turn;
    Vec3 side = turn.right * dotOf(*direction, turn.right) + turn.front * dotOf(*direction, turn.front);
    const float squared = dotOf(side, side);
    if (squared > 1e-06f) {
        const float length = exe::Math_SqrtFloat(squared);
        side = {side.x / length, side.y / length, side.z / length};
    }
    else side = {};
    const float height = self->halfHeight * (dotOf(*direction, turn.up) > 0.0f ? 1.0f : -1.0f);
    *out = turn.up * height + pose->place + side * self->radius;
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_C47CA0), "shared_function_c47ca0", "function_C47CA0", GAME_MEMBER(function_C47CA0)},
};
const bool installed = install(rows);
}  // namespace
}
