// pace_test.cpp - the real d3d9/video_pace.cpp outside the game: a frame cap / VSync chosen in the menu is in the player's boot.ini afterwards, and the
// refresh rate is that of the monitor the window is on. run.py: argv[1] = home folder with the last separator, argv[2] = cap, argv[3] = vsync.
#include "video_pace.h"
#include "ring.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#ifndef _WIN32
#include <dlfcn.h>
#endif
static std::string g_home;
namespace x32 { const std::string& home() { return g_home; } void glog(const char* f, ...) { va_list a; va_start(a, f); std::printf("log: "); std::vprintf(f, a); std::printf("\n"); va_end(a); } }
namespace x32 { int live(const char*, int def) { const char* m = std::getenv("MONITOR"); return m ? std::atoi(m) : def; } }   // live.ini monitor=
namespace x32::gfx { int cfg_in(const char*, const char*, int def) { return def; } }
bool BspXliveStub_SetFpsLimit(int) { return true; }
namespace x32::ring { u32 (*sync_hook)(u32, u32); void (*game_vsync_hook)(u32); void resync() {}
#ifndef _WIN32
void* (*window_of)(u32);
#endif
}
int main(int n, char** a) {
    if (n < 4) return 2; g_home = a[1];
#ifndef _WIN32
    if (!std::strcmp(a[1], "modes")) {                                          // the sizes the game may take (facade.cpp modes()) and the size of the screen it is on
        if (!std::getenv("NO_SDL")) dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL); d3d9p_fitMonitor() = std::getenv("FIT") != nullptr; d3d9p_wanted() = x32::live("monitor", 0);   // as facade.cpp modes() does with x32::screen_index
        DEVMODEW m{}; EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &m); std::printf("now %ux%u\n", m.dmPelsWidth, m.dmPelsHeight);
        for (DWORD i = 0; EnumDisplaySettingsW(nullptr, i, &m); ++i) std::printf("%ux%u\n", m.dmPelsWidth, m.dmPelsHeight);
        std::printf("read %d\n", int(d3d9p_monitorRead()));
        return 0;
    }
#endif
#ifndef _WIN32
    std::printf("before SDL: %d Hz\n", x32::video::refresh_hz());   // asked too early once: later answers must still come
    void* sdl = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL); static void* win = sdl ? dlsym(sdl, "window") : nullptr;
    x32::ring::window_of = [](x32::u32 h) -> void* { return h == 0x10 ? win : nullptr; };
#endif
    x32::ring::sync_hook(0x10, 1);
    const bool ok = x32::video::set(std::atoi(a[2]), std::atoi(a[3]), true); int r[8]; const int k = x32::video::refresh_rates(r, 8);
    std::printf("set %d\nrefresh %d\nrates", ok, x32::video::refresh_hz()); for (int i = 0; i < k; ++i) std::printf(" %d", r[i]); std::printf("\n"); return 0;
}
