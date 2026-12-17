#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_input_device_manager_construct {
#pragma pack(push, 1)
struct DirectInput;
struct XInputDevice {
    u8 unknown_0[0x240];
};
struct InputDeviceManager {
    s32 vtable;
    u8 unknown_4[0xDC];
    Ref<DirectInput> directInput;
    u8 unknown_E4[0x4];
    s32 field_E8[3];
    u8 field_F4;
};
#pragma pack(pop)
}
