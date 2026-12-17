#pragma once
#include "../auto/auto_support.h"

namespace game::effects_hud_plane_effects_screen_enter {
#pragma pack(push, 1)
struct Unit;
struct RenderService;
struct GameTuning {
    u8 unknown_0[0xD8];
    Vec3 planeTransition;
};
struct Object_4 {
    u8 unknown_0[0x1C4];
    float field_1C4;
};
struct Game {
    u8 unknown_0[0x19FC];
    Ref<Object_4> field_19FC;
};
struct HudPlaneEffectsScreen {
    u8 unknown_0[0x1C];
    u8 field_1C[0x40];
    s32 field_5C;
    u8 unknown_60[0x1C];
    float field_7C;
    float field_80;
    float field_84;
    Vec3 transitionBefore;
    u8 unknown_94[0x24];
    Ref<Unit> unit;
    u8 unknown_BC[0x40];
    s32 hasCockpit;
    u8 unknown_100[0x4];
    u8 field_104;
};
#pragma pack(pop)
}
