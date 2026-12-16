// by hand: autocpp, 15.12.2026; the judge: proven
#include "ha9a9c0_calls.h"

namespace game::ha9a9c0 {
namespace {
// A9A9C0
void XInputDevice_SetMotorValue(XInputDevice* self, s32 motor, s32 strength) {
    const u16 speed = u16(s32(double(floatOf(strength)) * 65535.0));
    if (motor == 0) self->field_23A = speed;
    else if (motor == 1) self->vibration = speed;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::XInputDevice_SetMotorValue), "auto_camera_and_input", "XInputDevice_SetMotorValue", GAME_MEMBER(XInputDevice_SetMotorValue)},
};
const bool installed = install(rows);
}  // namespace
}
