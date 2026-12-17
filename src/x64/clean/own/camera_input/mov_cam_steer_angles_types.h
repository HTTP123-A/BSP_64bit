#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_mov_cam_steer_angles {
#pragma pack(push, 1)
struct Vec2 {
    float x;
    float y;
};
struct MovCamSettings {
    u8 unknown_0[0x38];
    float highestSpeed;
    u8 unknown_3C[0x14];
    float acceleration;
};
struct MovCam {
    u8 unknown_0[0x3CC];
    Vec2 speed;
    Vec2 push;
    Vec2 ownSpeed;                                                        // the part of speed that does not come from the player
    s32 device;
    float stickLength;
    float field_3EC;
    u8 unknown_3F0[0xE0];
    Ref<MovCamSettings> settings;
};
#pragma pack(pop)
}
