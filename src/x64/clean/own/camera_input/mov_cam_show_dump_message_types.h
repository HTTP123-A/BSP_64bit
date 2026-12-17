#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_mov_cam_show_dump_message {
#pragma pack(push, 1)
struct Picture;
struct MovCam {
    u8 unknown_0[0x2C];
    Ref<Picture> dumpMessage;
    u8 unknown_30[0x50];
    float dumpMessageSeconds;
};
#pragma pack(pop)
}
