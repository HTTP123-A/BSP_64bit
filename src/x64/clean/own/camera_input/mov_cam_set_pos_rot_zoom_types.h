#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_mov_cam_set_pos_rot_zoom {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> nextSibling;
};
struct CameraMover;
struct MovCam {
    u8 unknown_0[0x48];
    Ref<SceneNode> firstChild;
    u8 unknown_4C[0x28];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldIsFresh;
    u8 unknown_C9[0x43];
    u8 hasInverse;
    u8 unknown_10D[0xAF];
    Ref<CameraMover> mover;
    u8 unknown_1C0[0x1C4];
    s32 mode;
    u8 unknown_388[0x98];
    Matrix shake;
};
#pragma pack(pop)
}
