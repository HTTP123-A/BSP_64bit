#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_camera_position_aim_at_target_offset {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x3];
    Matrix world;
};
struct MovCamSettings {
    u8 unknown_0[0x54];
    float lead;
};
struct MovCam {
    u8 unknown_0[0x394];
    Vec3 position;
    u8 unknown_3A0[0x24];
    float pitch;
    float yaw;
    u8 unknown_3CC[0x94];
    float zoom;
    u8 unknown_464[0x6C];
    Ref<MovCamSettings> settings;
};
#pragma pack(pop)
}
