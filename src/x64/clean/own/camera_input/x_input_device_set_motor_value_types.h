#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_x_input_device_set_motor_value {
#pragma pack(push, 1)
struct XInputDevice;

struct XInputDevice {
    u8 unknown_0[0x238];
    u16 vibration;
    u16 field_23A;
};
static_assert(sizeof(XInputDevice) == 0x23C);
#pragma pack(pop)
}
