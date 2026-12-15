#pragma once
#include "../auto/auto_support.h"

namespace game::h5cba50 {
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
