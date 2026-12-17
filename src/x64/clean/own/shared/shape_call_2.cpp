// by hand: fix_rest, 15.12.2026; the judge: proven
#include "shape_call_2_calls.h"

namespace game::shared_shape_call_2 {
namespace {
// C38470
double signOf(double v) { return v > 0.0 ? 1.0 : -1.0; }

// the corner of the box that lies farthest in this direction
Exact* function_C38470(BoxShape_Dyn* self, Exact* out, const Exact* direction, const Pose* pose) {
    const Exact right = exact(pose->turn.right), up = exact(pose->turn.up), front = exact(pose->turn.front);
    const Exact alongFront = front * (signOf(dot(*direction, front)) * self->half.z);
    const Exact alongUp = up * (signOf(dot(*direction, up)) * self->half.y);
    const Exact alongRight = right * (signOf(dot(*direction, right)) * self->half.x);
    *out = alongRight + exact(pose->place) + alongUp + alongFront;
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::motion::shapeCall2), "shared_shape_call_2", "function_C38470", GAME_MEMBER(function_C38470)},
};
const bool installed = install(rows);
}  // namespace
}
