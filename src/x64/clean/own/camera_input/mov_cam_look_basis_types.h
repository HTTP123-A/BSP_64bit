#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_mov_cam_look_basis {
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
struct MovCam {
    u8 unknown_0[0x84];
    Vec3 up;
    u8 unknown_90[0x304];
    Vec3 position;
};
#pragma pack(pop)
}
