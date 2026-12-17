#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_engine_movie_screen_update_black_bars {
#pragma pack(push, 1)
struct HudEngineMovieScreen;
struct GuiWidget;
struct RenderService;

struct HudEngineMovieScreen {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
    float field_C;
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiWidget> guiWidget_14;
    u8 unknown_18[0x4];
    float field_1C;
};
static_assert(sizeof(HudEngineMovieScreen) == 0x20);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
#pragma pack(pop)
}
