// by hand: fix_rest, 15.12.2026; the judge: proven
#include "dyn_convex_hull_stable_support_vertex_calls.h"
#include "../auto/auto_containers.h"   // Vec3 operators (auto_support.h no longer brings vectors.h, buildfarm d46389a04)

namespace game::ships_dyn_convex_hull_stable_support_vertex {
namespace {
// 40C790
// the direction, tipped by 1/40 towards a point of the circle that side and other span
Vec3 tipped(const Vec3& direction, Vec3 side, Vec3 other, float degrees) {
    const double angle = float(degrees * 0.017453293005625408);
    const Vec3 rim = side * float(std::sin(angle)) + other * float(std::cos(angle));
    return direction + rounded(exact(rim) * 0.02500000037252903);
}

// the point of the hull that is farthest along the direction and stays so when the direction is tipped a little. state: 3 = proven stable, 0 = left out
s32 DYN_ConvexHull_StableSupportVertex(Vec3* direction, s32 points, s32 count, Ref<s32>* state) {
    for (;;) {
        const s32 best = exe::DYN_ConvexHull_FilteredSupportVertex(points, direction, count, state);
        if (state->get()[best] == 3) return best;
        Vec3 side{};
        exe::DYN_ConvexHull_OrthogonalVector(&side, direction);
        const Vec3 other = rounded(cross(exact(side), exact(*direction)));
        s32 last = -1;
        for (float degrees = 0.0f; degrees <= 360.0f; degrees += 45.0f) {
            Vec3 probe = tipped(*direction, side, other, degrees);
            const s32 found = exe::DYN_ConvexHull_FilteredSupportVertex(points, &probe, count, state);
            if (last == best && found == best) {
                state->get()[best] = 3;
                return best;
            }
            if (last != -1 && last != found) {                            // look closer at the part of the circle in between
                for (float between = degrees - 40.0f; between <= degrees; between += 5.0f) {
                    Vec3 closer = tipped(*direction, side, other, between);
                    const s32 next = exe::DYN_ConvexHull_FilteredSupportVertex(points, &closer, count, state);
                    if (last == best && next == best) {
                        state->get()[best] = 3;
                        return best;
                    }
                    last = next;
                }
            }
            last = found;
        }
        state->get()[best] = 0;
    }
}

// ---- functions whose arguments come in registers
void enter_40C790(Cpu& c) { enterPrivate(c, 3, [&] { return DYN_ConvexHull_StableSupportVertex(incoming<Vec3*>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<Ref<s32>*>(c, 2)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::DYN_ConvexHull_StableSupportVertex_0040C790), "ships_dyn_convex_hull_stable_support_vertex", "DYN_ConvexHull_StableSupportVertex", enter_40C790},
};
const bool installed = install(rows);
}  // namespace
}
