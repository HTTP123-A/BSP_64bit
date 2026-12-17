// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_binoculars_step_input_axes_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_binoculars_step_input_axes {
namespace {
// 51EAA0
void HudBinoculars_StepInputAxes(HudBinoculars* self, float* wantedZoom, float maximumZoom, float seconds, u8* moving, u8* zoomingIn, u8* zoomingOut, u8 keepWanted) {
    const bool hasAxis = exe::InputAction_HasDeviceQuery1C(advance(exe::InputManager_GetSingleton(self)->field_4.get(), 5568))
        || exe::InputAction_HasDeviceQuery1C(advance(exe::InputManager_GetSingleton(0)->field_4.get(), 10752));
    const float inward = exe::InputManager_GetSingleton(0)->field_4->field_15E4;
    const bool toggled = exe::InputAction_WasPressedThisFrame(224) || (*zoomingIn != 0 && *zoomingOut != 0);
    const float axis = float(double(inward) - exe::InputManager_GetSingleton(0)->field_4->field_2A24);
    bool started = false;
    if (inward == 0.0f) {
        if (toggled) {
            const float wanted = *wantedZoom;
            if (wanted > g_1252000) {
                if (keepWanted == 0) *wantedZoom = float(wanted - g_1252008);
                *zoomingOut = 1;
                *zoomingIn = 0;
                *moving = 1;
                started = true;
            }
            else {
                *wantedZoom = 1.0f;
                *zoomingIn = 1;
                *zoomingOut = 0;
                *moving = 0;
                self->zoom = *wantedZoom;
                if (g_E198C4->field_84) {
                    g_E198C4->field_84->field_1C = 1;
                    callVirtual(g_E198C4->field_84->field_20.get(), 13, {0});
                }
            }
        }
    }
    else if (hasAxis) {
        const float smallest = float(1.0 / maximumZoom);
        self->zoom = float((double(axis) + 1.0) * (1.0 - smallest) * 0.5 + smallest);
    }
    else if (axis > 0.0f) {
        exe::Math_StepTowards(self, 1.0f, float(double(axis) * 0.5 * seconds));
    }
    else {
        exe::Math_StepTowards(self, float(1.0 / maximumZoom), float(double(axis) * -0.5 * seconds));
    }
    if (!started && *moving == 0) return;
    const double step = double(seconds) * 5.0;
    if (*zoomingIn != 0) {
        const float zoom = float(step + self->zoom);
        self->zoom = zoom;
        const float wanted = *wantedZoom;
        if (zoom > wanted) {
            self->zoom = wanted;
            *moving = 0;
        }
    }
    else if (*zoomingOut != 0) {
        const float zoom = float(self->zoom - step);
        self->zoom = zoom;
        const float wanted = *wantedZoom;
        if (wanted > zoom) {
            self->zoom = wanted;
            *moving = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_HudBinoculars_StepInputAxes), "menu_hud_binoculars_step_input_axes", "HudBinoculars_StepInputAxes", GAME_REGISTERS(HudBinoculars_StepInputAxes)},
};
extern "C" const x32::Fn k3a_0051EAA0 = GAME_REGISTERS(HudBinoculars_StepInputAxes); extern "C" void k3_0051EAA0(x32::Cpu& c) { k3a_0051EAA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
