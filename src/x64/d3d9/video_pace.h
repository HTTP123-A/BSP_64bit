// video_pace.h - frame cap + VSync of the Video options, live (fpscap 22/12/2026). API for the Video menu (vmenu) and the log.
// Rules and keys: video_plan.h. Settings: [video] fps_cap / vsync of bin\boot\d3d9.ini (the launcher copies them from boot.ini);
// set(..., save=true) writes them back into boot.ini, so the next start keeps them.
// Without a [video] section (test runs started with a paths file) nothing changes: [d3d9] sync and the xlive stub's
// [limiter] fps act as before. [limiter] fps=0 in xlive_stub.ini (test switch "no cap") always wins over fps_cap.
#pragma once
#include "video_plan.h"

namespace x32::video {
bool configured();                      // d3d9.ini has [video] (or set() was called)
int fps_cap();                          // 0 = unlimited
int vsync();                            // kVsyncOff / kVsyncOn / kVsyncAdaptive
int refresh_hz();                       // refresh of the monitor showing the game, Hz (0 = unknown). BSP_REFRESH_HZ=<n> overrides (tests, Xvfb)
int refresh_rates(int* out, int max);   // refresh rates the monitor offers at the current resolution, highest first; returns how many
Plan plan();                            // what is applied now
bool cap_selectable(int cap);           // for the menu with the current vsync and refresh: false = grey (cap above refresh with VSync on)
// Apply at once (renderer sync interval + frame limiter) from any thread; save = also write boot.ini [video]. false = bad value
bool set(int cap, int vsync, bool save);
void apply();                           // again with the current values (after the window moved to another monitor, a Reset)
}
