// bomb_sight_view.h - the picture of the bomb sight: the chase camera looks from under the plane at the place where the bombs fall
// (own/weapons/bomb_sight.cpp writes it every HUD frame, ChaseStep of cam_plane.h uses it; nobody writes it = the game's camera).
#pragma once
#include "cam_mover.h"

namespace cam64 {
struct BombSightView {
    uint32_t plane = 0;                           // the plane the sight belongs to
    int stepsLeft = 0;                            // camera steps it still holds: a HUD that stopped lets go by itself
    float below = 0;                              // metres of the eye under the plane
    Vec3 to{};                                    // from the plane to the place it looks at
};
inline BombSightView g_bombSightView;
constexpr int kBombSightSteps = 4;

// the flight's direction is up in the picture, whatever the plane's roll
inline bool BombSightPose(BombSightView& v, uint32_t plane, const Vec3& planePos, Mat4& pose) {
    if (!plane || v.plane != plane || v.stepsLeft <= 0) return false;
    --v.stepsLeft;
    const Vec3 eye = {planePos.x, planePos.y - v.below, planePos.z};
    const Vec3 to = planePos + v.to - eye, ahead = {v.to.x, 0.0f, v.to.z};
    if (SumSq(ahead) < 1.0f || to.y > -1.0f) return false;                             // no way ahead or nothing below: no picture
    pose.SetPos(eye);
    pose.SetRow(2, NormalizedFloor(to));
    pose.SetRow(1, NormalizedFloor(ahead));
    Orthonormalize(pose);
    return true;
}
}  // namespace cam64
