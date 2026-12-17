// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_engine_movie_screen_update_black_bars_calls.h"

namespace game::menu_hud_engine_movie_screen_update_black_bars {
namespace {
// 5CBD90
void HudEngineMovieScreen_UpdateBlackBars(HudEngineMovieScreen* self, float seconds) {
    if (self->field_8 != 0) {                                              // the bars come in
        self->field_C = float(double(seconds) * 0.0625 + self->field_C);
        if (self->field_C > self->field_1C) {
            self->field_8 = 0;
            self->field_C = self->field_1C;
        }
    }
    else if (self->field_9 != 0) {                                         // and go out
        self->field_C = float(self->field_C - double(seconds) / 20.0);
        if (self->field_C < 0.0f) {
            self->field_9 = 0;
            self->field_C = -0.01f;
        }
    }
    callVirtual(self->guiWidget_10.get(), 13 /* SetVisible */, {self->field_C > 0.0f});
    callVirtual(self->guiWidget_14.get(), 13 /* SetVisible */, {self->field_C > 0.0f});
    Vec3 place{-1.0f, self->field_C, -20.0f};
    exe::GuiWidget_SetResolvedPosition(self->guiWidget_10, &place);
    place = {-1.0f, 1.0f - self->field_C, -20.0f};
    exe::GuiWidget_SetResolvedPosition(self->guiWidget_14, &place);
    exe::RenderService_SetValue224(g_F8D39C, self->field_C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudEngineMovieScreen_UpdateBlackBars), "menu_hud_engine_movie_screen_update_black_bars", "HudEngineMovieScreen_UpdateBlackBars", GAME_MEMBER(HudEngineMovieScreen_UpdateBlackBars)},
};
const bool installed = install(rows);
}  // namespace
}
