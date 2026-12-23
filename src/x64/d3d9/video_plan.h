// video_plan.h - frame cap and VSync of the Video options as numbers for the renderer and the frame limiter (fpscap 22/12/2026).
// Pure C++ (no Windows): tests/fpscap/fpscap_test.cpp checks it offline; d3d9/video_pace.cpp applies it.
//
// Why only the cap and the present interval change and nothing in the game: the simulation of BSP is frame-rate independent.
//   - ships, planes, shells, AI, mission clock: fixed steps of 0.05 s (20 Hz), BSP_Game_RunFixedSimulationSteps 0x875BB0
//     (game/frame/include/frame_clock.h); the remainder of a frame goes to the interpolation wave, which places the drawn
//     poses between two steps. More frames per second = more in-between pictures, the same steps.
//   - effects, particles, GUI, clouds, decals, bots, entity timers: the frame's dt (QPC ticks / frequency, Application_RunFrame
//     0x737A50), clamped at 0.05 s above by Game_ScaleFrameDelta 0x4C6E30 and never below. tests/fpscap: same clocks at 60..240.
//   The 60 fps of today is the xlive stub's limiter ([limiter] fps=60 of xlive_stub.ini, imports/imp_xlive.cpp LimitFrame).
//
// Keys (boot.ini, the launcher copies them to bin\boot\d3d9.ini [video]):
//   fps_cap = 60 | 75 | 120 | 144 | 165 | 0 (0 = no cap; any value 30..1000 is taken)
//   vsync   = 0 off (tearing allowed where the system can) | 1 on | 2 adaptive (on, but a late frame is shown at once)
#pragma once
#include <cstdint>

namespace x32::video {

constexpr int kCapChoices[] = {60, 75, 120, 144, 165, 0};   // the menu's list, in this order (0 = unlimited, last)
constexpr int kCapCount = 6;
enum Vsync : int { kVsyncOff = 0, kVsyncOn = 1, kVsyncAdaptive = 2 };
constexpr uint32_t kAdaptiveBit = 0x100;   // in the sync word (r4_sync / R4Header.syncInterval): low byte = DXGI interval

struct Plan {
    int cap = 60, vsync = kVsyncOn, refresh = 0;   // as asked; refresh of the monitor (0 = unknown)
    uint32_t interval = 1;                         // DXGI sync interval 0..4
    bool adaptive = false;
    int limiter = 60;                              // fps of the xlive frame limiter, 0 = off
    bool matched = true;                           // false: VSync on and the cap does not divide the refresh (uneven frame times)
    uint32_t word() const { return interval | (adaptive ? kAdaptiveBit : 0u); }
};

inline int NormCap(int cap) { return cap <= 0 ? 0 : cap < 30 ? 30 : cap > 1000 ? 1000 : cap; }
inline int NormVsync(int v) { return v < 0 ? kVsyncOn : v > 2 ? kVsyncAdaptive : v; }

// Rules:
//   VSync off: interval 0, the limiter holds the cap (0 = none).
//   VSync on / adaptive, refresh R known:
//     cap 0 or cap >= R - 1: interval 1, the screen paces; the limiter keeps the cap as a ceiling (60 on a 60 Hz screen = today).
//     cap < R and R = n * cap (+-1 Hz, n 2..4: 60 on 120, 60 on 180, 72 on 144): interval n, so every frame is shown n refreshes;
//       the limiter runs 3 % above the cap so that Present, not the limiter, sets the pace (no beat between two clocks).
//     other caps below R (75 on 144): interval 1 + limiter at the cap; frame times alternate (matched = false, the menu may say so).
//   refresh unknown (0): interval 1 + limiter at the cap.
inline Plan Compute(int cap, int vsync, int refresh) {
    Plan p; p.cap = NormCap(cap); p.vsync = NormVsync(vsync); p.refresh = refresh > 1 ? refresh : 0;
    p.adaptive = p.vsync == kVsyncAdaptive; p.limiter = p.cap; p.matched = true;
    if (p.vsync == kVsyncOff) { p.interval = 0; p.adaptive = false; return p; }
    p.interval = 1;
    const int R = p.refresh;
    if (!R || !p.cap || p.cap >= R - 1) return p;
    const int n = (R + p.cap / 2) / p.cap;
    if (n >= 2 && n <= 4 && (R - n * p.cap <= 1 && n * p.cap - R <= 1)) { p.interval = (uint32_t)n; p.limiter = p.cap + (p.cap * 3 + 99) / 100; return p; }
    p.matched = false;
    return p;
}

// Menu: a cap above the refresh does nothing with VSync on (the screen holds it at R): grey it. 0 (unlimited) stays selectable.
inline bool CapSelectable(int cap, int vsync, int refresh) {
    return NormVsync(vsync) == kVsyncOff || refresh <= 1 || cap <= 0 || cap <= refresh + 1;
}

}  // namespace x32::video
