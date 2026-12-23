// by hand: fix_menu, 15.12.2026; the judge: proven
// 22.12.2026 b20_binoc (scale_ranges world round 3, NOT BUILT, NOT FLOWN): [scale] binoc_levels / binoc_ease.
//   binoc_levels=N (0 = stock): the zoom button steps through N zoomed levels, each the same ratio (1 -> ... -> full
//     zoom = 1 / maximumZoom, ratio = maximumZoom^(1/N)), then back to 1. Stock = one jump 1 -> full (N = 1).
//   binoc_ease=K (0 = stock): button steps ease in log space, zoom = wanted * (zoom / wanted)^exp(-K dt) (constant
//     speed of the *picture*, not of the FOV factor), done within 0.3 %; the wheel / keys step in log space too, with
//     the stock full-range time (0.5 x axis per second over 1 - 1/maximumZoom). Stock: linear, 5 / s (0.15 s jump).
//   Shared by the binoculars and the sub view / periscope (same stepper, 3 more call sites): both get the levels.
#include "hud_binoculars_step_input_axes_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace game::menu_hud_binoculars_step_input_axes {
namespace {
struct ZoomCfg { int levels = 0; float ease = 0.0f; };
const ZoomCfg& zoomCfg() {
    static const ZoomCfg c = [] {
        ZoomCfg z;
        if (ultra::IniInt("scale", "enabled", 0) != 0) {
            const int n = ultra::IniInt("scale", "binoc_levels", 0);
            z.levels = n < 0 ? 0 : (n > 6 ? 6 : n);
            const float k = ultra::IniFloat("scale", "binoc_ease", 0.0f);
            z.ease = (k > 0.0f && k <= 60.0f) ? k : 0.0f;
        }
        ultra::Log("scale: binoc_levels %d, binoc_ease %.2f (0 = stock)", z.levels, z.ease);
        return z;
    }();
    return c;
}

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
            const ZoomCfg& cfg = zoomCfg();
            const float full = float(1.0 / maximumZoom);
            if (cfg.levels > 0 ? wanted > full * 1.001f : wanted > g_1252000) {
                if (keepWanted == 0) {
                    if (cfg.levels > 0) {
                        const double ratio = std::pow(double(maximumZoom), 1.0 / cfg.levels);
                        const float next = float(double(wanted) / ratio);
                        *wantedZoom = next < full * 1.001f ? full : next;
                    } else {
                        *wantedZoom = float(wanted - g_1252008);
                    }
                }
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
    else if (zoomCfg().ease > 0.0f && self->zoom > 0.0f) {
        const double full = 1.0 / maximumZoom;
        const double perFactor = std::log(1.0 / full) / (1.0 - full);              // same full-range time as stock
        const double z = double(self->zoom) * std::exp(double(axis) * 0.5 * seconds * perFactor);
        self->zoom = float(z > 1.0 ? 1.0 : (z < full ? full : z));
    }
    else if (axis > 0.0f) {
        exe::Math_StepTowards(self, 1.0f, float(double(axis) * 0.5 * seconds));
    }
    else {
        exe::Math_StepTowards(self, float(1.0 / maximumZoom), float(double(axis) * -0.5 * seconds));
    }
    if (!started && *moving == 0) return;
    if (zoomCfg().ease > 0.0f && self->zoom > 0.0f && *wantedZoom > 0.0f) {          // eased step (log space)
        const double wanted = *wantedZoom;
        const double r = std::log(double(self->zoom) / wanted) * std::exp(-double(zoomCfg().ease) * seconds);
        if (std::fabs(r) < 0.003) { self->zoom = float(wanted); *moving = 0; }
        else self->zoom = float(wanted * std::exp(r));
        return;
    }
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
