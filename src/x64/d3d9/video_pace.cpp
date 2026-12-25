// video_pace.cpp - frame cap + VSync of the Video options, applied live (fpscap 22/12/2026). Rules: video_plan.h; API: video_pace.h.
// Two places carry it out: the renderer's Present interval (ring::sync_hook -> r4_sync / R4Header.syncInterval, adaptive in the
// renderer's syncpace) and the xlive stub's frame limiter (BspXliveStub_SetFpsLimit). The game's own code is not touched: its
// simulation runs in fixed 0.05 s steps and interpolates the drawn poses, so any frame rate gives the same game speed.
#include "video_pace.h"
#include "ring.h"
#include "player_root.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>
#if defined(_WIN32)
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace x32 { const std::string& home(); }
namespace x32::gfx { int cfg_in(const char* section, const char* key, int def); }
bool BspXliveStub_SetFpsLimit(int fps);   // imports/imp_xlive.cpp

namespace x32::video {
namespace {
std::mutex g_mx;
std::atomic<int> g_cap{-1}, g_vsync{-1};   // -1 = not read yet
std::atomic<bool> g_set{false};            // [video] present or set() called
std::atomic<u32> g_window{0};
Plan g_plan;

void load() {
    if (g_cap.load() != -1) return;
    std::lock_guard<std::mutex> l(g_mx); if (g_cap.load() != -1) return;
    const int c = gfx::cfg_in("video", "fps_cap", -1), v = gfx::cfg_in("video", "vsync", -1);
    g_set = c >= 0 || v >= 0;
    g_vsync = NormVsync(v < 0 ? gfx::cfg_in("d3d9", "sync", 1) != 0 : v);
    g_cap = c < 0 ? 60 : NormCap(c);
}

int env_refresh() {
#if defined(_WIN32)
    char b[16]; const DWORD k = GetEnvironmentVariableA("BSP_REFRESH_HZ", b, sizeof b); const int n = k && k < sizeof b ? std::atoi(b) : 0;
#else
    const char* e = std::getenv("BSP_REFRESH_HZ"); const int n = e ? std::atoi(e) : 0;
#endif
    return n > 1 && n <= 1000 ? n : 0;
}

#if defined(_WIN32)
bool monitor_device(wchar_t (&dev)[32]) {
    const u32 w = g_window.load(); HWND h = w ? (HWND)(intptr_t)(int32_t)w : nullptr;
    HMONITOR m = h ? MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY) : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFOEXW mi{}; mi.cbSize = sizeof mi; if (!m || !GetMonitorInfoW(m, &mi)) return false;
    wcsncpy_s(dev, mi.szDevice, _TRUNCATE); return true;
}
int probe_refresh() {
    wchar_t dev[32]; DEVMODEW d{}; d.dmSize = sizeof d;
    if (!monitor_device(dev) || !EnumDisplaySettingsW(dev, ENUM_CURRENT_SETTINGS, &d)) return 0;
    return d.dmDisplayFrequency > 1 ? (int)d.dmDisplayFrequency : 0;   // 0 / 1 = "hardware default" (no answer)
}
int probe_rates(std::vector<int>& out) {
    wchar_t dev[32]; DEVMODEW cur{}; cur.dmSize = sizeof cur;
    if (!monitor_device(dev) || !EnumDisplaySettingsW(dev, ENUM_CURRENT_SETTINGS, &cur)) return 0;
    for (DWORD i = 0;; ++i) {
        DEVMODEW d{}; d.dmSize = sizeof d; if (!EnumDisplaySettingsW(dev, i, &d)) break;
        if (d.dmPelsWidth == cur.dmPelsWidth && d.dmPelsHeight == cur.dmPelsHeight && d.dmDisplayFrequency > 1) out.push_back((int)d.dmDisplayFrequency);
    }
    return (int)out.size();
}
#else
// Linux native (linux_p): SDL2 of the process, found at run time (no link dependency). SDL_DisplayMode = {Uint32 format; int w, h, refresh_rate; void* data}
struct SdlMode { uint32_t format; int w, h, refresh_rate; void* data; };
template <class F> F sdl(const char* name) {   // looked for again until the window side has loaded it (the first question may come before the window)
    static std::atomic<void*> lib{nullptr}; if (!lib.load()) lib = dlopen("libSDL2-2.0.so.0", RTLD_LAZY | RTLD_NOLOAD);
    return lib.load() ? (F)dlsym(lib.load(), name) : nullptr;
}
// the monitor the game's window is on, as on Windows (monitor_device); 0 = the first one, before there is a window
int display() {
    const u32 w = g_window.load(); void* const h = w && ring::window_of ? ring::window_of(w) : nullptr;
    auto f = sdl<int (*)(void*)>("SDL_GetWindowDisplayIndex"); const int i = h && f ? f(h) : 0; return i > 0 ? i : 0;
}
int probe_refresh() { auto f = sdl<int (*)(int, SdlMode*)>("SDL_GetCurrentDisplayMode"); SdlMode m{}; return f && f(display(), &m) == 0 && m.refresh_rate > 1 ? m.refresh_rate : 0; }
int probe_rates(std::vector<int>& out) {
    auto n = sdl<int (*)(int)>("SDL_GetNumDisplayModes"); auto g = sdl<int (*)(int, int, SdlMode*)>("SDL_GetDisplayMode"); auto c = sdl<int (*)(int, SdlMode*)>("SDL_GetCurrentDisplayMode");
    SdlMode cur{}; if (!n || !g || !c) return 0; const int at = display(); if (c(at, &cur) != 0) return 0;
    for (int i = 0, k = n(at); i < k; ++i) { SdlMode m{}; if (g(at, i, &m) == 0 && m.w == cur.w && m.h == cur.h && m.refresh_rate > 1) out.push_back(m.refresh_rate); }
    return (int)out.size();
}
#endif

// boot.ini (Windows: beside bin\; Linux: the run folder of bsp.sh) gets [video] fps_cap / vsync; other lines stay as they are. The launcher / bsp.sh read
// it flat (sections ignored). Linux has no boot.ini until the player changes something: made here, as perf_overlay_option.cpp does.
bool save_boot_ini(int cap, int vs) {
    const std::string path = player_root("boot.ini");
    FILE* in = std::fopen(path.c_str(), "rb");
#if defined(_WIN32)
    if (!in) return false;
#else
    if (!in && errno != ENOENT) return false;
#endif
    std::string t;
    if (in) {
        char b[4096];
        while (const size_t n = std::fread(b, 1, sizeof b, in)) t.append(b, n);
        const bool complete = std::feof(in) && !std::ferror(in);
        if (std::fclose(in) || !complete) return false;
    }
    const bool crlf = t.find("\r\n") != std::string::npos; const std::string nl = crlf ? "\r\n" : "\n";
    std::vector<std::string> lines; for (size_t a = 0; a <= t.size();) { size_t b = t.find('\n', a); if (b == std::string::npos) b = t.size(); std::string l = t.substr(a, b - a); if (!l.empty() && l.back() == '\r') l.pop_back(); if (b < t.size() || !l.empty()) lines.push_back(l); a = b + 1; }
    const auto key = [](const std::string& l) { const size_t e = l.find('='); if (e == std::string::npos || l.empty() || l[0] == ';' || l[0] == '[') return std::string(); std::string k = l.substr(0, e); while (!k.empty() && (unsigned char)k.back() <= ' ') k.pop_back(); size_t s = 0; while (s < k.size() && (unsigned char)k[s] <= ' ') ++s; return k.substr(s); };
    const std::string want[2] = {"fps_cap=" + std::to_string(cap), "vsync=" + std::to_string(vs)}; bool done[2] = {};
    for (auto& l : lines) { const std::string k = key(l); for (int i = 0; i < 2; ++i) if (k == (i ? "vsync" : "fps_cap")) { l = want[i]; done[i] = true; } }
    if (!done[0] || !done[1]) {
        size_t at = lines.size(); for (size_t i = 0; i < lines.size(); ++i) if (lines[i] == "[video]") { at = i + 1; break; }
        if (at == lines.size()) { lines.push_back("[video]"); at = lines.size(); }
        for (int i = 1; i >= 0; --i) if (!done[i]) lines.insert(lines.begin() + (ptrdiff_t)at, want[i]);
    }
    std::string o; for (auto& l : lines) o += l + nl;
    std::ofstream out(path + ".tmp", std::ios::binary); if (!out) return false; out << o; out.close(); if (!out) return false;   // disk full: the old file stays
#if defined(_WIN32)
    return MoveFileExA((path + ".tmp").c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return std::rename((path + ".tmp").c_str(), path.c_str()) == 0;
#endif
}

void apply_locked() {
    const Plan p = Compute(g_cap.load(), g_vsync.load(), refresh_hz());
    const bool limited = BspXliveStub_SetFpsLimit(p.limiter);
    const bool changed = p.word() != g_plan.word() || p.limiter != g_plan.limiter || p.refresh != g_plan.refresh || p.cap != g_plan.cap;
    g_plan = p;
    if (changed) glog("video: fps_cap %d, vsync %d (%s), monitor %d Hz -> present interval %u%s, frame limiter %s%s", p.cap, p.vsync, p.vsync == 0 ? "off" : p.vsync == 1 ? "on" : "adaptive",
                      p.refresh, p.interval, p.adaptive ? " adaptive" : "", limited ? (p.limiter ? std::to_string(p.limiter).append(" fps").c_str() : "off") : "off (xlive_stub.ini [limiter] fps=0)",
                      p.matched ? "" : " (cap does not divide the refresh: uneven frame times)");
}

// ring::sync_hook: the sync word for the renderer, ~0u when there is no [video] (old behaviour)
u32 hook(u32 window, u32) {
    load(); if (window) g_window = window;
    if (!g_set.load()) return ~0u;
    std::lock_guard<std::mutex> l(g_mx); apply_locked(); return g_plan.word();
}
const bool g_hooked = (ring::sync_hook = hook, true);
// the game's own Options Vsync checkbox (a device Reset with another present interval, not the first one): Off -> vsync off; On -> on
// (adaptive stays adaptive); saved like the Video menu's rows
void gameVsync(u32 interval) {
    load();
    const int now = g_vsync.load(), want = interval == 0 ? kVsyncOff : (now == kVsyncOff ? kVsyncOn : now);
    glog("video: the game's Vsync option -> present interval %u: vsync %d -> %d", interval, now, want);
    if (want != now) set(g_cap.load() < 0 ? 60 : g_cap.load(), want, true);
}
const bool g_gameHooked = (ring::game_vsync_hook = gameVsync, true);
}  // namespace

bool configured() { load(); return g_set.load(); }
int fps_cap() { load(); return g_cap.load(); }
int vsync() { load(); return g_vsync.load(); }
int refresh_hz() { const int e = env_refresh(); return e ? e : probe_refresh(); }
int refresh_rates(int* out, int max) {
    std::vector<int> v; if (const int e = env_refresh()) v.push_back(e); else probe_rates(v);
    std::sort(v.rbegin(), v.rend()); v.erase(std::unique(v.begin(), v.end()), v.end());
    const int n = std::min<int>((int)v.size(), max); for (int i = 0; i < n; ++i) out[i] = v[(size_t)i]; return n;
}
Plan plan() { load(); std::lock_guard<std::mutex> l(g_mx); return g_set.load() ? g_plan : Compute(g_cap.load(), g_vsync.load(), refresh_hz()); }
bool cap_selectable(int cap) { return CapSelectable(cap, vsync(), refresh_hz()); }
bool set(int cap, int vs, bool save) {
    if (cap < 0 || cap > 1000 || vs < 0 || vs > 2) return false;
    load();
    { std::lock_guard<std::mutex> l(g_mx); g_cap = NormCap(cap); g_vsync = vs; g_set = true; apply_locked(); }
    ring::resync();
    if (save && !save_boot_ini(g_cap.load(), vs)) glog("video: boot.ini not written (%s): the setting holds for this run only", player_root("boot.ini").c_str());
    return true;
}
void apply() { if (!configured()) return; { std::lock_guard<std::mutex> l(g_mx); apply_locked(); } ring::resync(); }
}  // namespace x32::video
