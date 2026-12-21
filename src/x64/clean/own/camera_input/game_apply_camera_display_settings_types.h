#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_game_apply_camera_display_settings {
#pragma pack(push, 1)
struct Pair {
    s32 x, y;
};
struct Camera {
    u8 unknown_0[0x1C4];
    float viewAngle;
};
struct Viewport;
struct Game {
    u8 unknown_0[0x19FC];
    Ref<Camera> camera;
    u8 unknown_1A00[0x4];
    u8 movedViewKind[4];  // view::kindOf
};
struct DisplaySettings {
    u8 unknown_0[0x10];
    float aspect;
};
struct GlobalConfig {
    u8 unknown_0[0xF4];
    float viewFactors[8];
};
#pragma pack(pop)
}
