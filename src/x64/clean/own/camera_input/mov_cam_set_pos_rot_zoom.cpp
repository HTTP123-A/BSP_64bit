// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mov_cam_set_pos_rot_zoom_calls.h"

namespace game::camera_input_mov_cam_set_pos_rot_zoom {
namespace {
// 7998C0
constexpr double kRadians = 0.01745329238474369;
constexpr s32 kSetMatrix = 13;                                            // virtual function

Matrix translation(float x, float y, float z) {
    return {{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {x, y, z, 1.0f}}};
}

void MovCam_SetPosRotZoom(MovCam* self, float x, float y, float z, float pitch, float yaw, float /* zoom */) {
    self->mode = 8;
    Matrix other = translation(0.0f, 0.0f, 0.0f);
    exe::Matrix_Copy4x4X87(&self->shake, &other);
    exe::CameraMover_SetShake(self, 0, 0, 0, 1.0f, 1.0f, 1.0f);
    const float yawAngle = float(yaw * kRadians), pitchAngle = float(pitch * kRadians);
    Matrix room{}, matrix{};
    exe::Matrix_Copy4x4X87(&other, exe::Matrix_BuildRotationY(&room, &yawAngle));
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationX(&room, &pitchAngle));
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_Multiply4x4(&matrix, &room, &other));
    other = translation(x, y, z);
    exe::Matrix_Copy4x4X87(&self->local, exe::Matrix_Multiply4x4(&matrix, &room, &other));
    self->worldIsFresh = 0;
    self->hasInverse = 0;
    for (auto* child = self->firstChild.get(); child; child = child->nextSibling.get()) exe::SceneNode_InvalidateSubtreePose(child);
    callVirtual(self->mover.get(), kSetMatrix, {&self->local});
    exe::MovCam_ResetMotion(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::movCam::setPosRotZoom), "camera_input_mov_cam_set_pos_rot_zoom", "MovCam_SetPosRotZoom", GAME_MEMBER(MovCam_SetPosRotZoom)},
};
const bool installed = install(rows);
}  // namespace
}
