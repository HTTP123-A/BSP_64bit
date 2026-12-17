// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mov_cam_look_basis_calls.h"

namespace game::camera_input_mov_cam_look_basis {
namespace {
// 795300
// a rotation that looks from the camera to the target
Matrix* MovCam_LookBasis(MovCam* self, Matrix* out, Entity* target) {
    *out = {{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}};
    if (target->worldIsFresh == 0) exe::EntityPose_RefreshWorld(target);
    const float* place = target->world.m[3];
    const Vec3 way{place[0] - self->position.x, place[1] - self->position.y, place[2] - self->position.z};
    const float length = exe::Vector3f_Length(&way);
    const float factor = length > 0.0f ? 1.0f / length : 0.0f;
    float* forward = out->m[2];
    forward[0] = way.x * factor;
    forward[1] = way.y * factor;
    forward[2] = way.z * factor;
    const bool isSteep = !(std::fabs(forward[1]) < 0.9999000000025262);    // the up of the world would not do
    const Vec3& up = isSteep ? self->up : g_worldUp;
    out->m[1][0] = up.x;
    out->m[1][1] = up.y;
    out->m[1][2] = up.z;
    exe::Matrix_OrthonormalizeBasisRows(out);
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovCam_LookBasis), "camera_input_mov_cam_look_basis", "MovCam_LookBasis", GAME_MEMBER(MovCam_LookBasis)},
};
const bool installed = install(rows);
}  // namespace
}
