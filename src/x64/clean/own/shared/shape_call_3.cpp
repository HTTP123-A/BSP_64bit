// by hand: fix_rest, 15.12.2026; the judge: proven
#include "shape_call_3_calls.h"

namespace game::shared_shape_call_3 {
namespace {
// C38810
// the point of the upright cylinder that lies farthest in this direction
Exact* function_C38810(CylinderShape_Dyn* self, Exact* out, const Exact* direction, const Pose* pose) {
    const Exact right = exact(pose->turn.right), up = exact(pose->turn.up), front = exact(pose->turn.front);
    Exact side = front * dot(*direction, front) + right * dot(*direction, right);
    const double squared = dot(side, side);
    if (squared > 1e-07) {
        const double length = std::sqrt(squared);
        side = {side.x / length, side.y / length, side.z / length};
    }
    else side = {};
    const double height = (dot(*direction, up) > 0.0 ? 1.0 : -1.0) * self->halfHeight;
    *out = up * height + exact(pose->place) + side * self->radius;
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::motion::shapeCall3), "shared_shape_call_3", "function_C38810", GAME_MEMBER(function_C38810)},
};
const bool installed = install(rows);
}  // namespace
}
