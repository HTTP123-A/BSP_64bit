// user_sdl.cpp - see user_sdl.h (plan L5). SDL2 through dlopen, SDL 2.0.x event layout read from raw bytes (as native_input.cpp).
#include "user_sdl.h"
#include "x11_desk.h"
#include "native_input.h"   // clean/linux/native_player (build: -Iclean/linux/native_player)
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <dlfcn.h>
#include <map>
#include <mutex>

namespace usr {
namespace {
struct Api {
    int (*Init)(uint32_t) = nullptr; int (*InitSubSystem)(uint32_t) = nullptr; void (*Quit)() = nullptr; const char* (*GetError)() = nullptr;
    void* (*CreateWindow)(const char*, int, int, int, int, uint32_t) = nullptr; void (*DestroyWindow)(void*) = nullptr;
    int (*PollEvent)(void*) = nullptr; int (*PushEvent)(void*) = nullptr; const char* (*GetCurrentVideoDriver)() = nullptr;
    void (*ShowWindow)(void*) = nullptr; void (*HideWindow)(void*) = nullptr; void (*RaiseWindow)(void*) = nullptr; void (*SetWindowSize)(void*, int, int) = nullptr;
    void (*SetWindowPosition)(void*, int, int) = nullptr; void (*SetWindowBordered)(void*, int) = nullptr; void (*SetWindowTitle)(void*, const char*) = nullptr;
    void (*SetWindowGrab)(void*, int) = nullptr; int (*SetRelativeMouseMode)(int) = nullptr; int (*GetRelativeMouseMode)() = nullptr; int (*ShowCursor)(int) = nullptr;
    void (*StartTextInput)() = nullptr; void (*StopTextInput)() = nullptr; uint32_t (*GetWindowID)(void*) = nullptr; int (*GetDisplayBounds)(int, int*) = nullptr;
    int (*GetNumVideoDisplays)() = nullptr; const char* (*GetDisplayName)(int) = nullptr; int (*GetWindowDisplayIndex)(void*) = nullptr;
    int (*GameControllerRumble)(void*, uint16_t, uint16_t, uint32_t) = nullptr; int (*GetScancodeFromName)(const char*) = nullptr; const char* (*GetScancodeName)(int) = nullptr;
    int (*SetHint)(const char*, const char*) = nullptr; int (*SetWindowFullscreen)(void*, uint32_t) = nullptr; int (*GetKeyFromScancode)(int) = nullptr;
    void* (*GameControllerOpen)(int) = nullptr; void* (*GameControllerGetJoystick)(void*) = nullptr; int (*JoystickInstanceID)(void*) = nullptr;
    int (*GetWindowWMInfo)(void*, void*) = nullptr; void (*GetVersion)(uint8_t*) = nullptr; void (*GetWindowSize)(void*, int*, int*) = nullptr;
    bool load(std::string& why) {
        void* lib = dlopen("libSDL2-2.0.so.0", RTLD_NOW | RTLD_GLOBAL);   // global: the d3d9 facade / renderer (renderer/linux/win_shim_impl.cpp) finds SDL_GetWindowSizeInPixels there
        if (!lib) { why = std::string("no SDL2 (libSDL2-2.0.so.0): ") + dlerror(); return false; }
        bool ok = true;
        const auto get = [&](auto& f, const char* n, bool need) { f = reinterpret_cast<std::remove_reference_t<decltype(f)>>(dlsym(lib, n)); if (!f && need) { ok = false; why += std::string(" missing ") + n; } };
        get(Init, "SDL_Init", 1); get(InitSubSystem, "SDL_InitSubSystem", 1); get(Quit, "SDL_Quit", 1); get(GetError, "SDL_GetError", 1); get(CreateWindow, "SDL_CreateWindow", 1);
        get(DestroyWindow, "SDL_DestroyWindow", 1); get(PollEvent, "SDL_PollEvent", 1); get(PushEvent, "SDL_PushEvent", 1); get(GetCurrentVideoDriver, "SDL_GetCurrentVideoDriver", 1);
        get(ShowWindow, "SDL_ShowWindow", 1); get(HideWindow, "SDL_HideWindow", 1); get(RaiseWindow, "SDL_RaiseWindow", 1); get(SetWindowSize, "SDL_SetWindowSize", 1);
        get(SetWindowPosition, "SDL_SetWindowPosition", 1); get(SetWindowBordered, "SDL_SetWindowBordered", 1); get(SetWindowTitle, "SDL_SetWindowTitle", 1);
        get(SetWindowGrab, "SDL_SetWindowGrab", 1); get(SetRelativeMouseMode, "SDL_SetRelativeMouseMode", 1); get(GetRelativeMouseMode, "SDL_GetRelativeMouseMode", 1);
        get(ShowCursor, "SDL_ShowCursor", 1); get(StartTextInput, "SDL_StartTextInput", 1); get(StopTextInput, "SDL_StopTextInput", 1); get(GetWindowID, "SDL_GetWindowID", 1);
        get(GetDisplayBounds, "SDL_GetDisplayBounds", 1); get(GetScancodeFromName, "SDL_GetScancodeFromName", 1); get(GetScancodeName, "SDL_GetScancodeName", 1);
        get(GetNumVideoDisplays, "SDL_GetNumVideoDisplays", 1); get(GetDisplayName, "SDL_GetDisplayName", 0); get(GetWindowDisplayIndex, "SDL_GetWindowDisplayIndex", 1);
        get(GameControllerOpen, "SDL_GameControllerOpen", 0); get(GameControllerGetJoystick, "SDL_GameControllerGetJoystick", 0); get(JoystickInstanceID, "SDL_JoystickInstanceID", 0);
        get(GameControllerRumble, "SDL_GameControllerRumble", 0);   // SDL >= 2.0.9
        get(SetHint, "SDL_SetHint", 1); get(SetWindowFullscreen, "SDL_SetWindowFullscreen", 1); get(GetKeyFromScancode, "SDL_GetKeyFromScancode", 1);
        get(GetWindowWMInfo, "SDL_GetWindowWMInfo", 0); get(GetVersion, "SDL_GetVersion", 0); get(GetWindowSize, "SDL_GetWindowSize", 0);
        return ok;
    }
};
constexpr uint32_t kInitVideo = 0x20, kInitGameController = 0x2000, kWinHidden = 0x8, kWinVulkan = 0x10000000, kWinFullDesktop = 0x1001, kPosCentre = 0x2FFF0000;

struct Cls { uint32_t proc, style; };
struct Window { uint32_t h, proc, style, ex, parent, userdata; int x, y, w, hgt; bool shown; void* sdl; uint32_t sdlId; std::string title; bool bordered; std::map<int, uint32_t> extra; bool full = false, exclusive = false; };   // full: SDL keeps it over the whole screen; exclusive: for a full screen device (cover). extra: the class's window bytes (GetWindowLong index >= 0; the game keeps its object at 0)

std::recursive_mutex mx;
Api sdl; bool up = false; Options opt; std::string video;
std::map<std::string, Cls> classes; std::map<uint32_t, Window> windows; uint32_t nextHandle = 0x10000, focusH = 0, mainH = 0;
std::deque<Msg> queue; bool quitPosted = false; int quitCode = 0;
uint8_t keys[256]; bool toggles[256]; bool altDown = false;
int cursorCount = 0; bool clipOn = false, inFront = false, away = false; Grab last{};   // away: the desktop took the focus (FOCUS_LOST) and has not given it back
bool keyHold = false; uint32_t keyHoldUp = 0, keyAsked = 0;                              // Win, Alt+Tab, Alt+Esc, Ctrl+Esc: the mouse is let go before the desktop acts (mouse_clip_core.h)
bool textOn = true;                                                        // SDL starts with text input on
int (*keymap)(int) = nullptr;                                              // tests: another keyboard layout
int32_t mouseX = 0, mouseY = 0;
const char* plant() { static const char* p = std::getenv("NATIVE_INPUT_PLANT"); return p ? p : ""; }
bool planted(const char* what) { return std::strcmp(plant(), what) == 0; }

uint32_t now() { return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); }
template <class T> T at(const uint8_t* e, int off) { T v; std::memcpy(&v, e + off, sizeof v); return v; }
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }

void put(uint32_t hwnd, uint32_t msg, uint32_t wp, uint32_t lp) { queue.push_back({hwnd, msg, wp, lp, now(), mouseX, mouseY}); if (queue.size() > 4096) queue.pop_front(); }   // lock held
Window* find(uint32_t h) { auto i = windows.find(h); return i == windows.end() ? nullptr : &i->second; }
Window* byId(uint32_t id) { for (auto& [h, w] : windows) if (w.sdlId == id) return &w; return nullptr; }
Window* target(const uint8_t* e) { const uint32_t id = at<uint32_t>(e, 8); return id ? byId(id) : find(mainH); }   // no number: a pushed event (tests, input_script_linux.cpp). An unknown number: a window that is gone
uint32_t pack(int lo, int hi) { return (static_cast<uint32_t>(lo) & 0xFFFF) | (static_cast<uint32_t>(hi) << 16); }

// ---- the desktop's own pointer (x11_desk.h)
x11::Desk desk;
x11::Id xid(const Window& k) {                                             // the X window of an SDL window; 0 = not an X11 desktop. SDL_SysWMinfo: version (3 bytes), kind at 4 (2 = X11), Display* at 8, Window at 16
    if (video != "x11" || !sdl.GetWindowWMInfo || !sdl.GetVersion) return 0;
    alignas(8) uint8_t i[256] = {}; sdl.GetVersion(i); int kind; x11::Id w; if (!sdl.GetWindowWMInfo(k.sdl, i)) return 0;
    std::memcpy(&kind, i + 4, 4); std::memcpy(&w, i + 16, sizeof w); return kind == 2 ? w : 0;
}
void pin(Window& k, bool on) {                                             // lock held
    if (!on) { desk.off(); return; }
    if (planted("pin") || std::getenv("WAYLAND_DISPLAY") || std::getenv("SDL_MOUSE_RELATIVE_MODE_WARP")) return;   // the last: the player told SDL to measure the way the pointer goes
    if (const x11::Id w = xid(k)) desk.on(w, now());
}

// ---- the mouse grab: wanted while the window is in front, the game hid the cursor and the clip rule is on (imports/mouse_clip_core.h)
void applyGrab() {                                                         // lock held
    Window* w = find(mainH);
    const bool wanted = inFront && clipOn && cursorCount < 0 && w && !keyHold && !opt.hidden;
    last.wanted = wanted; last.cursorHidden = cursorCount < 0;
    if (!w) return;
    const bool apply = wanted || (planted("grab") && last.applied);        // plant: a focus loss keeps the grab
    if (apply != last.applied) { sdl.SetWindowGrab(w->sdl, apply); sdl.SetRelativeMouseMode(apply); last.applied = apply; last.relative = apply; pin(*w, apply); }
}
void setFront(bool on) {                                                   // lock held
    if (on == inFront) return;
    inFront = on; keyHold = false;
    if (!on && !planted("keyup")) { std::memset(keys, 0, sizeof keys); altDown = false; }   // focus lost: keys up
    applyGrab();
}

// ---- the screen = the monitor the player chose (Options::monitor; SDL's 0 is the desktop's primary one). The guest's 0,0 is the corner of that monitor, which may
// lie elsewhere on the desktop: its corner is added on the way out, in every place that gives SDL a position (L20.13: createWindow did not, the window came
// up at the desktop's 0,0 = the owner's portrait side monitor, and full screen took that one)
int monitor() { const int n = up ? sdl.GetNumVideoDisplays() : 0; return opt.monitor > 0 && opt.monitor < n ? opt.monitor : 0; }
void screen(int* r) { r[0] = r[1] = 0; r[2] = 1280; r[3] = 720; int b[4] = {0, 0, 0, 0}; if (up && sdl.GetDisplayBounds(monitor(), b) == 0 && b[2] >= 640 && b[3] >= 480) std::memcpy(r, b, sizeof b); }   // offscreen / dummy drivers: a 1280x720 screen
void moveTo(Window& k, int x, int y, int w, int h, bool tell = false) {                       // lock held. The guest hears WM_MOVE / WM_SIZE only when something changed (M1: an offscreen loop of WM_MOVE / WM_SIZE)
    int s[4]; screen(s);
    const bool moved = x != k.x || y != k.y; k.x = x; k.y = y;             // tell: SDL hears the place even when the guest's numbers stay (into and out of full screen)
    if (moved || (tell && !planted("monitor"))) sdl.SetWindowPosition(k.sdl, s[0] + x, s[1] + y);
    if (moved) put(k.h, WM_MOVE_, 0, pack(x, y));
    if (w != k.w || h != k.hgt) { k.w = w; k.hgt = h; sdl.SetWindowSize(k.sdl, w, h); put(k.h, WM_SIZE_, 0, pack(w, h)); }
}
// a window without a frame as big as the screen is full screen on Windows (it lies over the taskbar). A Linux desktop keeps such a window under or beside
// its panels; only the full screen state puts it on top. The size is set first: without a window manager nobody else does it.
void full(Window& k, bool on) {                                            // lock held
    if (on) { int s[4]; screen(s); moveTo(k, 0, 0, s[2], s[3], !k.full); }
    if (on == k.full) return;
    k.full = on; if (!opt.hidden && !planted("full")) sdl.SetWindowFullscreen(k.sdl, on ? kWinFullDesktop : 0);
}
// a desktop may put a new window on the monitor of the terminal it was started from, and full screen then takes that one. Seen soon after the window came up:
// out of full screen, to the chosen monitor, in again (at most twice; later the player moves it himself)
int puts = 0; uint32_t shownAt = 0;
void settle(Window& k) {                                                   // lock held
    if (opt.hidden || !k.shown || puts >= 2 || now() - shownAt > 5000 || planted("monitor")) return;
    int s[4]; screen(s); const int d = k.full ? 0 : sdl.GetWindowDisplayIndex(k.sdl);   // in full screen SDL names the monitor it asked for, not where the desktop put it: place and size say that
    const ScreenSizes z = k.full ? screenSizes() : ScreenSizes{};                     // fractional scaling: SDL names the mode (3840x2160), the window is as big as the desktop shows there (5120x2880)
    if (k.full ? k.x == 0 && k.y == 0 && ((k.w == s[2] && k.hgt == s[3]) || (z.deskW && k.w == z.deskW && k.hgt == z.deskH)) : d < 0 || d == monitor()) return;
    ++puts; if (!k.full) { sdl.SetWindowPosition(k.sdl, s[0] + 40, s[1] + 40); return; }
    sdl.SetWindowFullscreen(k.sdl, 0); k.full = false; full(k, true);
}

const struct VkRow { int sc; uint8_t vk; } kVk[] = {
    {40, 0x0D}, {41, 0x1B}, {42, 0x08}, {43, 0x09}, {44, 0x20}, {45, 0xBD}, {46, 0xBB}, {47, 0xDB}, {48, 0xDD}, {49, 0xDC}, {50, 0xDC}, {51, 0xBA}, {52, 0xDE}, {53, 0xC0}, {54, 0xBC}, {55, 0xBE},
    {56, 0xBF}, {57, 0x14}, {70, 0x2C}, {71, 0x91}, {72, 0x13}, {73, 0x2D}, {74, 0x24}, {75, 0x21}, {76, 0x2E}, {77, 0x23}, {78, 0x22}, {79, 0x27}, {80, 0x25}, {81, 0x28}, {82, 0x26},
    {83, 0x90}, {84, 0x6F}, {85, 0x6A}, {86, 0x6D}, {87, 0x6B}, {88, 0x0D}, {99, 0x6E}, {100, 0xE2}, {101, 0x5D}, {103, 0x92}, {224, 0xA2}, {225, 0xA0}, {226, 0xA4}, {227, 0x5B}, {228, 0xA3}, {229, 0xA1}, {230, 0xA5}, {231, 0x5C},
    {133, 0xC2}, {135, 0xC1}, {136, 0x15}, {137, 0xDC}, {138, 0x1C}, {139, 0x1D},   // ABNT C2, C1, Kana, Yen, Convert, NonConvert
    {127, 0xAD}, {262, 0xAD}, {128, 0xAF}, {129, 0xAE}, {258, 0xB0}, {259, 0xB1}, {260, 0xB2}, {261, 0xB3}, {263, 0xB5}, {265, 0xB4}, {266, 0xB7}, {267, 0xB6},   // sound and media keys, mail, calculator, computer
    {268, 0xAA}, {269, 0xAC}, {270, 0xA6}, {271, 0xA7}, {272, 0xA9}, {273, 0xA8}, {274, 0xAB}, {282, 0x5F},   // browser keys, sleep
};
}  // namespace

uint32_t vkOf(int sc) {
    if (sc >= 4 && sc <= 29) return 'A' + (sc - 4);
    if (sc >= 30 && sc <= 38) return '1' + (sc - 30);
    if (sc == 39) return '0';
    if (sc >= 58 && sc <= 69) return 0x70 + (sc - 58);                     // F1..F12
    if (sc >= 104 && sc <= 115) return 0x7C + (sc - 104);                  // F13..F24
    if (sc >= 89 && sc <= 97) return 0x61 + (sc - 89);                     // keypad 1..9
    if (sc == 98) return 0x60;
    for (const VkRow& r : kVk) if (r.sc == sc) return r.vk;
    return 0;
}
namespace {
uint32_t keypadVk(int sc) { static const uint8_t k[11] = {0x23, 0x28, 0x22, 0x25, 0x0C, 0x27, 0x24, 0x26, 0x21, 0x2D, 0x2E}; return sc >= 89 && sc <= 99 ? k[sc - 89] : 0; }   // NumLock off or Shift: End Down PgDn Left Clear Right Home Up PgUp Ins Del
}
int32_t keyStateShort(int vk) { const uint8_t k = keyState(vk); return (k & 0x80 ? -128 : 0) | (k & 1); }
uint8_t keyState(int vk) { std::lock_guard<std::recursive_mutex> l(mx); if (vk < 0 || vk > 255) return 0; return static_cast<uint8_t>(keys[vk] | (toggles[vk] ? 1 : 0)); }
std::string keyName(uint32_t lp) {                                         // bits 16..23 = DIK number (the scan code), bit 24 = extended = DIK + 0x80; Windows names where Windows has one, SDL names for the rest (F13..)
    const uint32_t dik = ((lp >> 16) & 0x7F) | ((lp & 0x01000000) ? 0x80u : 0u);
    static const struct { uint32_t dik; const char* name; } kNames[] = {
#include "winkeynames.inc"
    };
    // keys that type a character carry the character of the player's layout, as on Windows (AZERTY: DIK_Q is "A"); a layout without a Western character there: the US name
    if (!planted("keyname") && !planted("layout") && (keymap || sdl.GetKeyFromScancode)) for (int sc = 4; sc <= 100; sc = sc == 39 ? 45 : sc == 56 ? 100 : sc + 1) if (native::input::dikOf(sc) == dik) {
        int c = keymap ? keymap(sc) : sdl.GetKeyFromScancode(sc); if ((c >= 'a' && c <= 'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7)) c -= 0x20;
        if ((c > 0x20 && c < 0x7F) || (c > 0xA0 && c <= 0xFF)) return std::string(1, static_cast<char>(c)); break; }
    if (!planted("keyname")) for (const auto& n : kNames) if (n.dik == dik) return n.name;   // Windows names, US layout (winkeynames.ps1)
    for (int sc = 1; sc < 512; ++sc) if (native::input::dikOf(sc) == dik) { const char* n = sdl.GetScancodeName ? sdl.GetScancodeName(sc) : ""; return n ? n : ""; }
    return "";
}

bool init(const Options& o, std::string& why) {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (up) return true;
    if (!sdl.load(why)) return false;
    sdl.SetHint("SDL_VIDEO_MINIMIZE_ON_FOCUS_LOSS", "0");                  // Windows: the full screen window stays when another one comes to the front
    if (sdl.Init(kInitVideo) != 0) { why = std::string("SDL_Init(video): ") + sdl.GetError(); return false; }
    video = sdl.GetCurrentVideoDriver() ? sdl.GetCurrentVideoDriver() : "?";
    const bool pads = o.pads && sdl.InitSubSystem(kInitGameController) == 0;         // SDL_CONTROLLERDEVICEADDED comes for every pad already plugged in
    if (pads && sdl.GameControllerOpen && sdl.GameControllerGetJoystick && sdl.JoystickInstanceID) {
        native::input::setPadOpen([](int i) -> void* { return sdl.GameControllerOpen(i); }, [](void* c) -> int { return sdl.JoystickInstanceID(sdl.GameControllerGetJoystick(c)); });
        if (sdl.GameControllerRumble) native::input::setRumble([](void* c, uint16_t lo, uint16_t hi) { sdl.GameControllerRumble(c, lo, hi, 0xFFFFFFFFu); });   // runs until set again, as XInput
    }
    opt = o; up = true; textOn = true; textMode(false); return true;
}
void shutdown() {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (!up) return;
    desk.off();
    for (auto& [h, w] : windows) sdl.DestroyWindow(w.sdl);
    windows.clear(); queue.clear(); classes.clear(); focusH = mainH = 0; inFront = away = keyHold = false; clipOn = false; cursorCount = 0; last = Grab{};
    std::memset(keys, 0, sizeof keys); sdl.Quit(); up = false;
}
const char* driver() { return video.c_str(); }
std::string monitorText() {
    std::lock_guard<std::recursive_mutex> l(mx); if (!up) return "no screen";
    const int n = sdl.GetNumVideoDisplays(), m = monitor(); std::string mine, rest;
    for (int i = 0; i < n; ++i) { int b[4] = {}; sdl.GetDisplayBounds(i, b); const char* name = sdl.GetDisplayName ? sdl.GetDisplayName(i) : nullptr;
        const std::string s = std::to_string(i) + " " + (name ? name : "?") + " " + std::to_string(b[2]) + "x" + std::to_string(b[3]) + " at " + std::to_string(b[0]) + "," + std::to_string(b[1]); if (i == m) mine = s; else rest += "; " + s; }
    return "monitor " + mine + (opt.monitor != m ? " (monitor=" + std::to_string(opt.monitor) + " is not there)" : "") + (rest.empty() ? "" : "; the others: " + rest.substr(2));
}
ScreenSizes screenSizes() {
    std::lock_guard<std::recursive_mutex> l(mx); ScreenSizes z; if (!up) return z;
    int b[4] = {}; const int m = monitor(); if (sdl.GetDisplayBounds(m, b) == 0) { z.modeW = z.deskW = b[2]; z.modeH = z.deskH = b[3]; }
    Window* k = find(mainH); if (k) { z.drawW = k->w; z.drawH = k->hgt; if (sdl.GetWindowSize) sdl.GetWindowSize(k->sdl, &z.drawW, &z.drawH); }
    if (video != "x11" || planted("sizes") || !desk.open()) return z;      // SDL's words, the best there is
    x11::Rect at{b[0], b[1], b[2], b[3]}, r, d; const x11::Id w = k ? xid(*k) : 0; if (w && desk.rect(w, r)) { z.drawW = r.w; z.drawH = r.h; if (k->shown) at = r; }
    int mw, mh; if (desk.monitorOf(at, d, mw, mh)) { z.modeW = mw; z.modeH = mh; z.deskW = d.w; z.deskH = d.h; }
    return z;
}
const char* lastError() { static thread_local std::string s; s = std::string(" (") + (sdl.GetError ? sdl.GetError() : "?") + ")"; return s.c_str(); }

void registerClass(const std::string& name, uint32_t proc, uint32_t style) { std::lock_guard<std::recursive_mutex> l(mx); classes[lower(name)] = {proc, style}; }
uint32_t createWindow(const std::string& cls, const std::string& title, uint32_t style, uint32_t ex, int x, int y, int w, int h, uint32_t parent, uint32_t) {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (!up) return 0;
    const auto c = classes.find(lower(cls));
    if (c == classes.end()) return 0;
    const bool vis = (style & WS_VISIBLE_) != 0;
    // client size = the size the guest asked for (AdjustWindowRect adds no frame: SDL's window has no Windows chrome)
    const bool anywhere = x == static_cast<int>(0x80000000) || y == static_cast<int>(0x80000000); int m[4]; screen(m); if (planted("monitor")) m[0] = m[1] = 0;
    const int at0 = anywhere ? static_cast<int>(kPosCentre) | monitor() : m[0] + x, at1 = anywhere ? at0 : m[1] + y;
    void* s = sdl.CreateWindow(title.c_str(), at0, at1, std::max(w, 1), std::max(h, 1), (vis && !opt.hidden ? 0u : kWinHidden) | (opt.vulkan ? kWinVulkan : 0u));
    if (!s && opt.vulkan) s = sdl.CreateWindow(title.c_str(), at0, at1, std::max(w, 1), std::max(h, 1), vis && !opt.hidden ? 0u : kWinHidden);   // a driver without Vulkan (offscreen, dummy): a plain window, the renderer then has no surface
    if (!s) return 0;
    const uint32_t hd = nextHandle; nextHandle += 4;
    Window win{hd, c->second.proc, style, ex, parent, 0, anywhere ? 0 : x, anywhere ? 0 : y, std::max(w, 1), std::max(h, 1), false, s, sdl.GetWindowID(s), title, (style & WS_CAPTION_) != 0};
    if (!win.bordered) sdl.SetWindowBordered(s, 0);
    windows[hd] = win; if (!mainH) mainH = hd;
    if (vis) show(hd, true);
    return hd;
}
void destroyWindow(uint32_t h) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* w = find(h); if (!w) return;
    if (mainH == h) desk.off();
    sdl.DestroyWindow(w->sdl); windows.erase(h);
    if (focusH == h) { focusH = 0; setFront(false); }
    if (mainH == h) mainH = 0;
}
bool isWindow(uint32_t h) { std::lock_guard<std::recursive_mutex> l(mx); return find(h) != nullptr; }
uint32_t procOf(uint32_t h) { std::lock_guard<std::recursive_mutex> l(mx); Window* w = find(h); return w ? w->proc : 0; }
void* sdlWindow(uint32_t h) { std::lock_guard<std::recursive_mutex> l(mx); Window* w = find(h); return w ? w->sdl : nullptr; }
bool show(uint32_t h, bool on) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* w = find(h); if (!w) return false;
    const bool was = w->shown; w->shown = on;
    if (opt.hidden) {} else if (on) { sdl.ShowWindow(w->sdl); if (!away) sdl.RaiseWindow(w->sdl); if (!was) shownAt = now(); } else sdl.HideWindow(w->sdl);
    if (on && !was) {                                                      // what a window hears when it comes up and gets the focus (imp_user32.cpp ShowWindow)
        put(h, WM_SHOWWINDOW_, 1, 0); put(h, WM_ACTIVATEAPP_, 1, 0); put(h, WM_ACTIVATE_, 1, 0); focusH = h; setFront(true); put(h, WM_SETFOCUS_, 0, 0);
        put(h, WM_SIZE_, 0, pack(w->w, w->hgt)); put(h, WM_MOVE_, 0, pack(std::max(w->x, 0), std::max(w->y, 0)));
    }
    if (!on && focusH == h) { focusH = 0; setFront(false); }
    return was;
}
void setPos(uint32_t h, int x, int y, int w, int hh, bool move, bool size) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* k = find(h); if (!k) return;
    const int nx = move ? x : k->x, ny = move ? y : k->y, nw = size ? std::max(w, 1) : k->w, nh = size ? std::max(hh, 1) : k->hgt; int s[4]; screen(s);
    if (!k->bordered && nx <= 0 && ny <= 0 && nx + nw >= s[2] && ny + nh >= s[3]) { k->exclusive = false; full(*k, true); return; }   // the exe's windowed mode is this too (patch BORDERLESS, 0xCE1840)
    if (k->exclusive) return;                                              // a full screen device keeps the screen: the exe asks for the picture's size here on every activation (0xBED41B)
    const bool was = k->full; full(*k, false); moveTo(*k, nx, ny, nw, nh, was);
}
void cover(uint32_t h) { std::lock_guard<std::recursive_mutex> l(mx); if (Window* k = find(h)) { k->exclusive = true; full(*k, true); } }
bool getRect(uint32_t h, int32_t* r, bool client) {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (h == kDesktop) { screen(r); r[0] = r[1] = 0; return true; }        // the exe takes the screen's shape (0xBECEE0) and the first resolution (0x8D8190) from it
    Window* w = find(h); if (!w) { r[0] = r[1] = r[2] = r[3] = 0; return false; }
    if (client) { r[0] = r[1] = 0; r[2] = w->w; r[3] = w->hgt; } else { r[0] = w->x; r[1] = w->y; r[2] = w->x + w->w; r[3] = w->y + w->hgt; }
    return true;
}
uint32_t getLong(uint32_t h, int i) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* w = find(h); if (!w) return 0;
    switch (i) { case -4: return w->proc; case -6: return 0x400000; case -16: return w->style | (w->shown ? WS_VISIBLE_ : 0); case -20: return w->ex; case -21: return w->userdata; default: { const auto e = w->extra.find(i); return i >= 0 && e != w->extra.end() ? e->second : 0; } }
}
uint32_t setLong(uint32_t h, int i, uint32_t v) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* w = find(h); if (!w) return 0;
    uint32_t old = 0;
    switch (i) {
    case -4: old = w->proc; w->proc = v; break;
    case -16: old = getLong(h, -16); w->style = v & ~WS_VISIBLE_; if (v & WS_VISIBLE_) show(h, true); { const bool b = (v & WS_CAPTION_) != 0; if (b != w->bordered) { w->bordered = b; if (b) { w->exclusive = false; full(*w, false); } sdl.SetWindowBordered(w->sdl, b); } } break;
    case -20: old = w->ex; w->ex = v; break;
    case -21: old = w->userdata; w->userdata = v; break;
    default: if (i >= 0) { old = w->extra[i]; w->extra[i] = v; } break;
    }
    return old;
}
uint32_t focus() { std::lock_guard<std::recursive_mutex> l(mx); return focusH; }
uint32_t setFocus(uint32_t h) { std::lock_guard<std::recursive_mutex> l(mx); const uint32_t o = focusH; if (find(h) && (!away || planted("steal"))) { focusH = h; setFront(true); } return o; }   // another program has the focus: as Windows, asking does not take it. (Taken, the return of the real focus would tell the game nothing and it stayed paused and silent)
int metric(int i) {
    std::lock_guard<std::recursive_mutex> l(mx);
    switch (i) {
    case 0: case 1: { int r[4]; screen(r); return i ? r[3] : r[2]; }       // SM_CXSCREEN, SM_CYSCREEN
    case 19: return 1;                                                      // SM_MOUSEPRESENT
    case 43: return 5;                                                      // SM_CMOUSEBUTTONS
    case 36: case 37: return 4;                                             // SM_CXDOUBLECLK, SM_CYDOUBLECLK
    case 5: case 6: return 0; case 7: case 8: return 0;                     // borders: the window has no frame
    case 80: return 1;                                                      // SM_CMONITORS
    default: return 0;
    }
}

// ---- messages
void post(uint32_t hwnd, uint32_t msg, uint32_t wp, uint32_t lp) { std::lock_guard<std::recursive_mutex> l(mx); put(hwnd, msg, wp, lp); }
void postQuit(int code) { std::lock_guard<std::recursive_mutex> l(mx); quitPosted = true; quitCode = code; }
size_t queued() { std::lock_guard<std::recursive_mutex> l(mx); return queue.size(); }
void translate(const Msg& m) {
    if (m.msg != WM_KEYDOWN_ && m.msg != WM_SYSKEYDOWN_) return;
    uint32_t ch = 0;
    switch (m.wp) { case 0x0D: ch = 0x0D; break; case 0x08: ch = 0x08; break; case 0x09: ch = 0x09; break; case 0x1B: ch = 0x1B; break; default: break; }
    if (ch && m.msg == WM_KEYDOWN_) post(m.hwnd, WM_CHAR_, ch, m.lp);
}
bool peek(Msg& out, uint32_t hwnd, uint32_t lo, uint32_t hi, bool remove) {
    std::lock_guard<std::recursive_mutex> l(mx);
    pump();
    const auto ok = [&](const Msg& m) { return (!hwnd || m.hwnd == hwnd) && (!lo && !hi ? true : m.msg >= lo && m.msg <= hi); };
    for (auto i = queue.begin(); i != queue.end(); ++i) if (ok(*i)) { out = *i; if (remove) queue.erase(i); return true; }
    if (quitPosted && (!lo && !hi ? true : WM_QUIT_ >= lo && WM_QUIT_ <= hi)) { out = {0, WM_QUIT_, static_cast<uint32_t>(quitCode), 0, now(), 0, 0}; if (remove) quitPosted = false; return true; }
    return false;
}

namespace {
uint32_t ansiOf(uint32_t cp) {
    static const uint16_t k[32] = {0x20AC, 0, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0, 0x017D, 0, 0, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0, 0x017E, 0x0178};
    if (cp < 0x80 || (cp >= 0xA0 && cp <= 0xFF)) return cp;
    for (uint32_t i = 0; i < 32; ++i) if (k[i] == cp) return 0x80 + i;
    return '?';
}   // WM_CHAR of an ANSI window: Windows-1252
void textInput(Window& w, const uint8_t* utf8) {                           // lock held; SDL_TextInputEvent.text, UTF-8, up to 31 bytes
    if (planted("text")) return;
    for (const uint8_t* p = utf8; *p && p < utf8 + 32;) {
        uint32_t cp = *p, n = 1;
        if (cp >= 0xF0) { cp &= 7; n = 4; } else if (cp >= 0xE0) { cp &= 15; n = 3; } else if (cp >= 0xC0) { cp &= 31; n = 2; }
        for (uint32_t k = 1; k < n && p[k]; ++k) cp = (cp << 6) | (p[k] & 0x3F);
        p += n;
        if (cp >= 32 && cp != 127) put(w.h, WM_CHAR_, ansiOf(cp), 1);
    }
}
uint32_t mkFlags() { return (keys[1] & 0x80 ? 1u : 0u) | (keys[2] & 0x80 ? 2u : 0u) | (keys[0x10] & 0x80 ? 4u : 0u) | (keys[0x11] & 0x80 ? 8u : 0u) | (keys[4] & 0x80 ? 0x10u : 0u) | (keys[5] & 0x80 ? 0x20u : 0u) | (keys[6] & 0x80 ? 0x40u : 0u); }
}  // namespace

void pump() {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (!up) return;
    if (desk.box) if (Window* m = find(mainH)) desk.hold(xid(*m), now());
    if (keyHold && !keyHoldUp && video == "x11" && !planted("keylost") && now() - keyAsked >= 100) { keyAsked = now(); if (!desk.desktopKeyDown()) keyHoldUp = std::max(now(), 1u); }   // the desktop kept the key-up for itself: without this the mouse stayed free until the next Win / Alt+Tab, a look left went to the other monitor and a click there took the focus
    if (keyHold && keyHoldUp && now() - keyHoldUp >= 250) { keyHold = false; applyGrab(); }   // let go again and the desktop did not take the focus
    alignas(8) uint8_t e[64];
    while (sdl.PollEvent(e)) {
        native::input::feedSdlEvent(e);                                    // DirectInput / XInput answers first (native_input.h)
        const uint32_t type = at<uint32_t>(e, 0);
        Window* w = target(e);
        if (!w && type != 0x100) continue;
        switch (type) {
        case 0x100: if (Window* m = find(mainH)) put(m->h, WM_CLOSE_, 0, 0); break;      // SDL_QUIT
        case 0x200: {                                                      // SDL_WINDOWEVENT
            const uint8_t what = e[12]; int scr[4]; screen(scr);
            if (what == 12) away = false; else if (what == 13) away = true;
            if (what == 12 && w && !(inFront && focusH == w->h)) { focusH = w->h; put(w->h, WM_ACTIVATEAPP_, 1, 0); put(w->h, WM_ACTIVATE_, 1, 0); put(w->h, WM_SETFOCUS_, 0, 0); setFront(true); }   // FOCUS_GAINED
            else if (what == 13 && w && inFront) { setFront(false); put(w->h, WM_KILLFOCUS_, 0, 0); put(w->h, WM_ACTIVATE_, 0, 0); put(w->h, WM_ACTIVATEAPP_, 0, 0); if (focusH == w->h) focusH = 0; }   // FOCUS_LOST
            else if (what == 6 && w && (std::max(at<int32_t>(e, 16), 1) != w->w || std::max(at<int32_t>(e, 20), 1) != w->hgt)) { w->w = std::max(at<int32_t>(e, 16), 1); w->hgt = std::max(at<int32_t>(e, 20), 1); put(w->h, WM_SIZE_, 0, pack(w->w, w->hgt)); }   // SIZE_CHANGED
            else if (what == 4 && w && (at<int32_t>(e, 16) - scr[0] != w->x || at<int32_t>(e, 20) - scr[1] != w->y)) { w->x = at<int32_t>(e, 16) - scr[0]; w->y = at<int32_t>(e, 20) - scr[1]; put(w->h, WM_MOVE_, 0, pack(w->x, w->y)); }                          // MOVED
            else if (what == 7 && w) put(w->h, WM_SIZE_, 1, 0);            // MINIMIZED: SIZE_MINIMIZED
            else if (what == 9 && w) put(w->h, WM_SIZE_, 0, pack(w->w, w->hgt));   // RESTORED
            else if (what == 14 && w) put(w->h, WM_CLOSE_, 0, 0);          // CLOSE
            if (w && (what == 4 || what == 6)) settle(*w);                 // moved or sized by the desktop
            break;
        }
        case 0x300: case 0x301: {                                          // SDL_KEYDOWN / UP: repeat byte at 13, scancode at 16
            const int sc = at<int32_t>(e, 16); const uint16_t mod = at<uint16_t>(e, 24); const uint32_t pad = !(mod & 0x1000) || (mod & 3) ? keypadVk(sc) : 0, vk = pad ? pad : vkOf(sc), dik = native::input::dikOf(sc); const bool down = type == 0x300, rep = e[13] != 0;
            if (!vk || !inFront) break;
            const uint8_t generic = (vk == 0xA0 || vk == 0xA1) ? 0x10 : (vk == 0xA2 || vk == 0xA3) ? 0x11 : (vk == 0xA4 || vk == 0xA5) ? 0x12 : 0;
            const bool was = (keys[vk] & 0x80) != 0;
            keys[vk] = down ? 0x80 : 0; if (!down) keys[vkOf(sc)] = 0;
            if (generic) keys[generic] = (keys[generic == 0x10 ? 0xA0 : generic == 0x11 ? 0xA2 : 0xA4] | keys[generic == 0x10 ? 0xA1 : generic == 0x11 ? 0xA3 : 0xA5]) & 0x80;
            if (down && !was && (vk == 0x14 || vk == 0x90 || vk == 0x91)) toggles[vk] = !toggles[vk];
            if (generic == 0x12) altDown = (keys[0x12] & 0x80) != 0;
            if (down && (vk == 0x5B || vk == 0x5C || (altDown && (vk == 0x09 || vk == 0x1B)) || (vk == 0x1B && (keys[0x11] & 0x80)))) { keyHold = true; keyHoldUp = 0; applyGrab(); }
            else if (!down && keyHold && (vk == 0x5B || vk == 0x5C || vk == 0x09 || vk == 0x1B || generic == 0x12)) keyHoldUp = std::max(now(), 1u);
            const bool sys = altDown && generic != 0x12 ? true : (generic == 0x12);                // Alt held: WM_SYSKEY*, as Windows does
            const uint32_t lp = 1u | ((dik & 0x7F) << 16) | ((dik & 0x80) ? 0x01000000u : 0u) | (altDown ? 0x20000000u : 0u) | ((down && (rep || was)) ? 0x40000000u : 0u) | (down ? 0u : 0xC0000000u);
            put(w->h, down ? (sys ? WM_SYSKEYDOWN_ : WM_KEYDOWN_) : (sys ? WM_SYSKEYUP_ : WM_KEYUP_), generic ? generic : vk, lp);
            break;
        }
        case 0x303: if (inFront) textInput(*w, e + 12); break;             // SDL_TEXTINPUT
        case 0x400: mouseX = at<int32_t>(e, 20); mouseY = at<int32_t>(e, 24); if (inFront) put(w->h, WM_MOUSEMOVE_, mkFlags(), pack(mouseX, mouseY)); break;   // SDL_MOUSEMOTION
        case 0x401: case 0x402: {                                          // SDL_MOUSEBUTTONDOWN / UP: button byte at 16 (1 left, 2 middle, 3 right, 4 X1, 5 X2)
            const uint8_t b = e[16]; const bool down = type == 0x401;
            static const uint8_t vkOfB[6] = {0, 1, 4, 2, 5, 6};
            if (b < 1 || b > 5) break;
            keys[vkOfB[b]] = down ? 0x80 : 0;
            if (!inFront) break;
            mouseX = at<int32_t>(e, 20); mouseY = at<int32_t>(e, 24);
            const uint32_t msg = b == 1 ? (down ? WM_LBUTTONDOWN_ : WM_LBUTTONUP_) : b == 3 ? (down ? WM_RBUTTONDOWN_ : WM_RBUTTONUP_) : b == 2 ? (down ? WM_MBUTTONDOWN_ : WM_MBUTTONUP_) : (down ? WM_XBUTTONDOWN_ : WM_XBUTTONUP_);
            put(w->h, msg, mkFlags() | (b >= 4 ? static_cast<uint32_t>(b - 3) << 16 : 0u), pack(mouseX, mouseY));
            break;
        }
        case 0x403: {                                                      // SDL_MOUSEWHEEL: y at 20, direction at 24
            int32_t y = at<int32_t>(e, 20); if (at<uint32_t>(e, 24) == 1) y = -y;
            if (inFront && y) put(w->h, WM_MOUSEWHEEL_, mkFlags() | (static_cast<uint32_t>(static_cast<uint16_t>(static_cast<int16_t>(120 * y))) << 16), pack(mouseX, mouseY));
            break;
        }
        default: break;
        }
    }
}

static bool exeText, ownText;
static void textApply() { const bool on = exeText || ownText || planted("ime"); if (!up || on == textOn) return; textOn = on; if (on) sdl.StartTextInput(); else sdl.StopTextInput(); }
void textMode(bool on) { std::lock_guard<std::recursive_mutex> l(mx); exeText = on; textApply(); }
void textOwn(bool on) { std::lock_guard<std::recursive_mutex> l(mx); ownText = on; textApply(); }
bool textActive() { std::lock_guard<std::recursive_mutex> l(mx); return textOn; }

int showCursor(bool on) {
    std::lock_guard<std::recursive_mutex> l(mx);
    const int before = cursorCount; cursorCount += on ? 1 : -1;
    if ((before < 0) != (cursorCount < 0) && up) sdl.ShowCursor(cursorCount < 0 ? 0 : 1);
    applyGrab(); return cursorCount;
}
void clip(bool on) { std::lock_guard<std::recursive_mutex> l(mx); clipOn = on; applyGrab(); }
Grab grab() { std::lock_guard<std::recursive_mutex> l(mx); applyGrab(); Grab g = last; g.relative = up && sdl.GetRelativeMouseMode() != 0; g.held = desk.box; return g; }
uint32_t padSet(uint32_t slot, const void* v) { return native::input::padSet(slot, v); }
bool pushEvent(const void* e) { alignas(8) uint8_t b[64] = {}; std::memcpy(b, e, 56); return up && sdl.PushEvent(b) == 1; }
void setKeymap(int (*f)(int)) { keymap = f; }
int scancodeFromName(const char* n) { return up ? sdl.GetScancodeFromName(n) : 0; }
}  // namespace usr
// the renderer asks (bsp_r4host.cpp, weak symbol): panel w h, desktop w h, window w h; it scales once, to the panel's own pixels
extern "C" void bsp_screen_sizes(int32_t o[6]) { const usr::ScreenSizes z = usr::screenSizes(); o[0] = z.modeW; o[1] = z.modeH; o[2] = z.deskW; o[3] = z.deskH; o[4] = z.drawW; o[5] = z.drawH; }
