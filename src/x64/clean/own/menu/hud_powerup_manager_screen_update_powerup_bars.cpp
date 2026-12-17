// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_powerup_manager_screen_update_powerup_bars_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_powerup_manager_screen_update_powerup_bars {
namespace {
// 617470
// the bars over the chosen powerup and its neighbours: how much of the waiting time is left
void HudPowerupManagerScreen_UpdatePowerupBars(HudPowerupManagerScreen* self) {
    const auto countOf = [](const Object_4* screen) { return screen->field_148 ? u32(screen->field_14C - s32(screen->field_148.address)) >> 2 : 0u; };
    const Object_4* screen = g_E198C4->field_C0.get();
    if (countOf(screen) == 0) return;
    float bars[4]{};
    const auto measure = [&](const Object_4* from, u32 powerup, s32 bar) {
        const s32 id = from->field_148.get()[s32(powerup)]->field_4;
        const float fraction = exe::PowerupSlotRecord_GetCooldownFraction(exe::STL_Map_Subscript(g_F88C30 + g_E188A8->field_18EC * 12 + 332, &id));
        if (fraction > 0.0f) bars[bar] = fraction;
    };
    u32 powerup = self->field_4;
    measure(screen, powerup, self->place);
    powerup = self->field_4;
    for (s32 bar = self->place - 1; bar >= 0; --bar) {                     // the ones before it, around the end
        screen = g_E198C4->field_C0.get();
        const u32 count = countOf(screen);
        powerup = (count + powerup - 1) % count;
        measure(screen, powerup, bar);
    }
    powerup = self->field_4;
    for (s32 bar = self->place + 1; bar < 4; ++bar) {                      // the ones behind it
        screen = g_E198C4->field_C0.get();
        const u32 count = countOf(screen);
        if (++powerup >= count) {
            if (count < 4) break;
            powerup = 0;
        }
        measure(screen, powerup, bar);
    }
    float left = g_E198C4->field_BC->field_2A8;
    if (self->field_3F != 0) {
        const double moved = self->field_3C != 0 ? 1.0 - self->field_40 : self->field_40 + 1.0;
        left = float(moved * left);
    }
    for (s32 bar = 0; bar < 4; ++bar) {
        if (bars[bar] == 0.0f) {
            callVirtual(g_E198C4->field_C0->bars[bar].get(), 13 /* SetVisible */, {0});
        }
        else {
            callVirtual(g_E198C4->field_C0->bars[bar].get(), 13 /* SetVisible */, {1});
            exe::GuiWidget_SetQuadFloats(g_E198C4->field_C0->bars[bar], bars[bar], g_E198C4->field_BC->field_2A4 - left, 0, 1.0f);
            if (g_E198C4->field_C0->field_20C == 0) callVirtual(g_E198C4->field_C0->bars[bar].get(), 19, {0.5f});
        }
        left = g_E198C4->field_BC->field_2A8 + left;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudPowerupManagerScreen_UpdatePowerupBars), "menu_hud_powerup_manager_screen_update_powerup_bars", "HudPowerupManagerScreen_UpdatePowerupBars", GAME_MEMBER(HudPowerupManagerScreen_UpdatePowerupBars)},
};
extern "C" const x32::Fn k3a_00617470 = GAME_MEMBER(HudPowerupManagerScreen_UpdatePowerupBars); extern "C" void k3_00617470(x32::Cpu& c) { k3a_00617470(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
