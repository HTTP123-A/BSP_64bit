// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mov_cam_steer_angles_calls.h"

namespace game::camera_input_mov_cam_steer_angles {
namespace {
// 794D60
float lengthOf(const Vec2& v) {
    const float square = v.y * v.y + v.x * v.x;
    return square > 1e-10 ? std::sqrt(square) : 0.0f;
}

// turns the camera by a stick: towards the speed it asks for, with limited acceleration
void MovCam_SteerAngles(MovCam* self, float stickX, float stickY, float fullStick, u8 isSquared, s32 device) {
    const Vec2 stick{stickX, stickY};
    const MovCamSettings* settings = self->settings.get();
    const float length = lengthOf(stick);
    const float wanted = settings->highestSpeed / fullStick * (length > fullStick ? fullStick : length);
    Vec2 speed{};
    exe::Vector2f_ScaleToLength(&speed, &stick, wanted);
    const Vec2 missing{speed.x - (self->speed.x - self->ownSpeed.x), speed.y - (self->speed.y - self->ownSpeed.y)};
    float part = lengthOf(missing) / (0.05f * settings->acceleration);
    if (part > 1.0f) part = 1.0f;
    if (isSquared != 0) part *= part;
    if (device != 0) {
        const float now = exe::Vector2f_LengthWithCutoff(&stick);
        self->stickLength = self->device != 0 && now > self->stickLength ? self->stickLength : now;
        self->field_3EC = 0.875f;
        self->device = device;
    }
    Vec2 room{};
    const Vec2* push = exe::Vector2f_ScaleToLength(&room, &missing, part * settings->acceleration);
    self->push.x += push->x;
    self->push.y += push->y;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovCam_SteerAngles), "camera_input_mov_cam_steer_angles", "MovCam_SteerAngles", GAME_MEMBER(MovCam_SteerAngles)},
};
const bool installed = install(rows);
}  // namespace
}
