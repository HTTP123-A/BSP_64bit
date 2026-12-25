// host_left_out.cpp - for the Linux test host only (linux_sim.sh, bsp_linux_sim): what the units of left_out.txt, the renderer side and the Windows start give to the
// units that are built here. The test host has no screen, no renderer and no hook table, so each answers "not there"; the callers all know that answer.
// Without it the host did not link from B20.12 to B20.13 and gate step U4 had no result (25.12.2026). Weak: a program that links the real ones takes those.
#include "../jobs.h"
#include "../../d3d9/video_pace.h"
#include "../own/hot.h"
#include <cstdint>
#include <string>

#define WEAK __attribute__((weak))
namespace jobs {                                                              // no helpers: a plain loop on this thread
WEAK int helpers() { return 0; }
WEAK void run(int count, int, void (*work)(void*, int from, int to), void* what) { work(what, 0, count); }
WEAK bool open(int, int, void (*)(void*, int, int), void*) { return false; }
WEAK void close() {}
}  // namespace jobs
namespace fx::blast {                                                         // own/fx/ship_wake.cpp: picture only
WEAK int mode() { return 0; }
WEAK void remember(const void*, float) {}
WEAK void fire(float, const void*, float, float, float, float, float, float, float) {}
}  // namespace fx::blast
namespace weapons::missile::aam { WEAK bool playEffect(int, const hot::Vec3&, const hot::Vec3&) { return false; } }   // own/weapons/missiles/aam_lock.cpp
namespace weapons::missile { WEAK void forgetWidgets() {} }                    // own/weapons/missiles/missile_map.cpp, called when the screens of a mission go
namespace x32 {
struct Cpu; using Fn = void (*)(Cpu&);
WEAK Fn wrap_fn(std::uint32_t, Fn) { return nullptr; }                        // no such function: nothing is wrapped
WEAK const std::string& home() { static const std::string here = "."; return here; }
namespace ring { WEAK std::uint32_t host_word(std::uint32_t) { return 0; } }  // before the renderer runs
namespace video {
WEAK int fps_cap() { return 0; }
WEAK int vsync() { return 0; }
WEAK int refresh_hz() { return 0; }
WEAK Plan plan() { return {}; }
WEAK bool cap_selectable(int) { return true; }
WEAK bool set(int, int, bool) { return false; }
}  // namespace video
}  // namespace x32
