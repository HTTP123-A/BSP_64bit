// user_sdl.cpp - see user_sdl.h (plan L5). SDL2 through dlopen, SDL 2.0.x event layout read from raw bytes (as native_input.cpp).
#include "user_sdl.h"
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
    int (*GameControllerRumble)(void*, uint16_t, uint16_t, uint32_t) = nullptr; int (*GetScancodeFromName)(const char*) = nullptr; const char* (*GetScancodeName)(int) = nullptr;
    void* (*GameControllerOpen)(int) = nullptr; void* (*GameControllerGetJoystick)(void*) = nullptr; int (*JoystickInstanceID)(void*) = nullptr;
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
        get(GameControllerOpen, "SDL_GameControllerOpen", 0); get(GameControllerGetJoystick, "SDL_GameControllerGetJoystick", 0); get(JoystickInstanceID, "SDL_JoystickInstanceID", 0);
        get(GameControllerRumble, "SDL_GameControllerRumble", 0);   // SDL >= 2.0.9
        return ok;
    }
};
constexpr uint32_t kInitVideo = 0x20, kInitGameController = 0x2000, kWinHidden = 0x8, kWinVulkan = 0x10000000, kPosUndef = 0x1FFF0000;

struct Cls { uint32_t proc, style; };
struct Window { uint32_t h, proc, style, ex, parent, userdata; int x, y, w, hgt; bool shown; void* sdl; uint32_t sdlId; std::string title; bool bordered; std::map<int, uint32_t> extra; };   // extra: the class's window bytes (GetWindowLong index >= 0; the game keeps its object at 0)

std::recursive_mutex mx;
Api sdl; bool up = false; Options opt; std::string video;
std::map<std::string, Cls> classes; std::map<uint32_t, Window> windows; uint32_t nextHandle = 0x10000, focusH = 0, mainH = 0;
std::deque<Msg> queue; bool quitPosted = false; int quitCode = 0;
uint8_t keys[256]; bool toggles[256]; bool altDown = false;
int cursorCount = 0; bool clipOn = false, inFront = false; Grab last{};
int32_t mouseX = 0, mouseY = 0;
const char* plant() { static const char* p = std::getenv("NATIVE_INPUT_PLANT"); return p ? p : ""; }
bool planted(const char* what) { return std::strcmp(plant(), what) == 0; }

uint32_t now() { return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); }
template <class T> T at(const uint8_t* e, int off) { T v; std::memcpy(&v, e + off, sizeof v); return v; }
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }

void put(uint32_t hwnd, uint32_t msg, uint32_t wp, uint32_t lp) { queue.push_back({hwnd, msg, wp, lp, now(), mouseX, mouseY}); if (queue.size() > 4096) queue.pop_front(); }   // lock held
Window* find(uint32_t h) { auto i = windows.find(h); return i == windows.end() ? nullptr : &i->second; }
Window* byId(uint32_t id) { for (auto& [h, w] : windows) if (w.sdlId == id) return &w; return nullptr; }
Window* target(const uint8_t* e) { const uint32_t id = at<uint32_t>(e, 8); Window* w = id ? byId(id) : nullptr; return w ? w : find(mainH); }
uint32_t pack(int lo, int hi) { return (static_cast<uint32_t>(lo) & 0xFFFF) | (static_cast<uint32_t>(hi) << 16); }

// ---- the mouse grab: wanted while the window is in front, the game hid the cursor and the clip rule is on (imports/mouse_clip_core.h)
void applyGrab() {                                                         // lock held
    Window* w = find(mainH);
    const bool wanted = inFront && clipOn && cursorCount < 0 && w;
    last.wanted = wanted; last.cursorHidden = cursorCount < 0;
    if (!w) return;
    const bool apply = wanted || (planted("grab") && last.applied);        // plant: a focus loss keeps the grab
    if (apply != last.applied) { sdl.SetWindowGrab(w->sdl, apply); sdl.SetRelativeMouseMode(apply); last.applied = apply; last.relative = apply; }
}
void setFront(bool on) {                                                   // lock held
    if (on == inFront) return;
    inFront = on;
    if (!on && !planted("keyup")) { std::memset(keys, 0, sizeof keys); altDown = false; }   // focus lost: keys up
    applyGrab();
}

const struct VkRow { int sc; uint8_t vk; } kVk[] = {
    {40, 0x0D}, {41, 0x1B}, {42, 0x08}, {43, 0x09}, {44, 0x20}, {45, 0xBD}, {46, 0xBB}, {47, 0xDB}, {48, 0xDD}, {49, 0xDC}, {50, 0xDC}, {51, 0xBA}, {52, 0xDE}, {53, 0xC0}, {54, 0xBC}, {55, 0xBE},
    {56, 0xBF}, {57, 0x14}, {70, 0x2C}, {71, 0x91}, {72, 0x13}, {73, 0x2D}, {74, 0x24}, {75, 0x21}, {76, 0x2E}, {77, 0x23}, {78, 0x22}, {79, 0x27}, {80, 0x25}, {81, 0x28}, {82, 0x26},
    {83, 0x90}, {84, 0x6F}, {85, 0x6A}, {86, 0x6D}, {87, 0x6B}, {88, 0x0D}, {99, 0x6E}, {100, 0xE2}, {101, 0x5D}, {103, 0x92}, {224, 0xA2}, {225, 0xA0}, {226, 0xA4}, {227, 0x5B}, {228, 0xA3}, {229, 0xA1}, {230, 0xA5}, {231, 0x5C},
};
}  // namespace

uint32_t vkOf(int sc) {
    if (sc >= 4 && sc <= 29) return 'A' + (sc - 4);
    if (sc >= 30 && sc <= 38) return '1' + (sc - 30);
    if (sc == 39) return '0';
    if (sc >= 58 && sc <= 69) return 0x70 + (sc - 58);                     // F1..F12
    if (sc >= 104 && sc <= 106) return 0x7C + (sc - 104);                  // F13..F15
    if (sc >= 89 && sc <= 97) return 0x61 + (sc - 89);                     // keypad 1..9
    if (sc == 98) return 0x60;
    for (const VkRow& r : kVk) if (r.sc == sc) return r.vk;
    return 0;
}
uint8_t keyState(int vk) { std::lock_guard<std::recursive_mutex> l(mx); if (vk < 0 || vk > 255) return 0; return static_cast<uint8_t>(keys[vk] | (toggles[vk] ? 1 : 0)); }
std::string keyName(uint32_t lp) {                                         // bits 16..23 = DIK number (the scan code), bit 24 = extended = DIK + 0x80; Windows names where Windows has one, SDL names for the rest (F13..)
    const uint32_t dik = ((lp >> 16) & 0x7F) | ((lp & 0x01000000) ? 0x80u : 0u);
    static const struct { uint32_t dik; const char* name; } kNames[] = {
#include "winkeynames.inc"
    };
    if (!planted("keyname")) for (const auto& n : kNames) if (n.dik == dik) return n.name;   // Windows names, US layout (winkeynames.ps1)
    for (int sc = 1; sc < 512; ++sc) if (native::input::dikOf(sc) == dik) { const char* n = sdl.GetScancodeName ? sdl.GetScancodeName(sc) : ""; return n ? n : ""; }
    return "";
}

bool init(const Options& o, std::string& why) {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (up) return true;
    if (!sdl.load(why)) return false;
    if (sdl.Init(kInitVideo) != 0) { why = std::string("SDL_Init(video): ") + sdl.GetError(); return false; }
    video = sdl.GetCurrentVideoDriver() ? sdl.GetCurrentVideoDriver() : "?";
    const bool pads = sdl.InitSubSystem(kInitGameController) == 0;         // SDL_CONTROLLERDEVICEADDED comes for every pad already plugged in
    if (pads && sdl.GameControllerOpen && sdl.GameControllerGetJoystick && sdl.JoystickInstanceID) {
        native::input::setPadOpen([](int i) -> void* { return sdl.GameControllerOpen(i); }, [](void* c) -> int { return sdl.JoystickInstanceID(sdl.GameControllerGetJoystick(c)); });
        if (sdl.GameControllerRumble) native::input::setRumble([](void* c, uint16_t lo, uint16_t hi) { sdl.GameControllerRumble(c, lo, hi, 0xFFFFFFFFu); });   // runs until set again, as XInput
    }
    opt = o; up = true; return true;
}
void shutdown() {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (!up) return;
    for (auto& [h, w] : windows) sdl.DestroyWindow(w.sdl);
    windows.clear(); queue.clear(); classes.clear(); focusH = mainH = 0; inFront = false; clipOn = false; cursorCount = 0; last = Grab{};
    std::memset(keys, 0, sizeof keys); sdl.Quit(); up = false;
}
const char* driver() { return video.c_str(); }
const char* lastError() { static thread_local std::string s; s = std::string(" (") + (sdl.GetError ? sdl.GetError() : "?") + ")"; return s.c_str(); }

void registerClass(const std::string& name, uint32_t proc, uint32_t style) { std::lock_guard<std::recursive_mutex> l(mx); classes[lower(name)] = {proc, style}; }
uint32_t createWindow(const std::string& cls, const std::string& title, uint32_t style, uint32_t ex, int x, int y, int w, int h, uint32_t parent, uint32_t) {
    std::lock_guard<std::recursive_mutex> l(mx);
    if (!up) return 0;
    const auto c = classes.find(lower(cls));
    if (c == classes.end()) return 0;
    const bool vis = (style & WS_VISIBLE_) != 0;
    // client size = the size the guest asked for (AdjustWindowRect adds no frame: SDL's window has no Windows chrome)
    void* s = sdl.CreateWindow(title.c_str(), x == static_cast<int>(0x80000000) ? kPosUndef : x, y == static_cast<int>(0x80000000) ? kPosUndef : y, std::max(w, 1), std::max(h, 1), (vis ? 0u : kWinHidden) | (opt.vulkan ? kWinVulkan : 0u));
    if (!s && opt.vulkan) s = sdl.CreateWindow(title.c_str(), x == static_cast<int>(0x80000000) ? kPosUndef : x, y == static_cast<int>(0x80000000) ? kPosUndef : y, std::max(w, 1), std::max(h, 1), vis ? 0u : kWinHidden);   // a driver without Vulkan (offscreen, dummy): a plain window, the renderer then has no surface
    if (!s) return 0;
    const uint32_t hd = nextHandle; nextHandle += 4;
    Window win{hd, c->second.proc, style, ex, parent, 0, x, y, std::max(w, 1), std::max(h, 1), false, s, sdl.GetWindowID(s), title, (style & WS_CAPTION_) != 0};
    if (!win.bordered) sdl.SetWindowBordered(s, 0);
    windows[hd] = win; if (!mainH) mainH = hd;
    sdl.StartTextInput();
    if (vis) show(hd, true);
    return hd;
}
void destroyWindow(uint32_t h) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* w = find(h); if (!w) return;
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
    if (on) { sdl.ShowWindow(w->sdl); sdl.RaiseWindow(w->sdl); } else sdl.HideWindow(w->sdl);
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
    if (move && (x != k->x || y != k->y)) { k->x = x; k->y = y; sdl.SetWindowPosition(k->sdl, x, y); put(h, WM_MOVE_, 0, pack(x, y)); }   // as Windows: WM_MOVE only when it moved (M1: an offscreen loop of WM_MOVE / WM_SIZE)
    if (size && (std::max(w, 1) != k->w || std::max(hh, 1) != k->hgt)) { k->w = std::max(w, 1); k->hgt = std::max(hh, 1); sdl.SetWindowSize(k->sdl, k->w, k->hgt); put(h, WM_SIZE_, 0, pack(k->w, k->hgt)); }
}
void getRect(uint32_t h, int32_t* r, bool client) {
    std::lock_guard<std::recursive_mutex> l(mx);
    Window* w = find(h); if (!w) { r[0] = r[1] = r[2] = r[3] = 0; return; }
    if (client) { r[0] = r[1] = 0; r[2] = w->w; r[3] = w->hgt; } else { r[0] = w->x; r[1] = w->y; r[2] = w->x + w->w; r[3] = w->y + w->hgt; }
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
    case -16: old = getLong(h, -16); w->style = v & ~WS_VISIBLE_; if (v & WS_VISIBLE_) show(h, true); { const bool b = (v & WS_CAPTION_) != 0; if (b != w->bordered) { w->bordered = b; sdl.SetWindowBordered(w->sdl, b); } } break;
    case -20: old = w->ex; w->ex = v; break;
    case -21: old = w->userdata; w->userdata = v; break;
    default: if (i >= 0) { old = w->extra[i]; w->extra[i] = v; } break;
    }
    return old;
}
uint32_t focus() { std::lock_guard<std::recursive_mutex> l(mx); return focusH; }
uint32_t setFocus(uint32_t h) { std::lock_guard<std::recursive_mutex> l(mx); const uint32_t o = focusH; if (find(h)) { focusH = h; setFront(true); } return o; }
int metric(int i) {
    std::lock_guard<std::recursive_mutex> l(mx);
    switch (i) {
    case 0: case 1: { int r[4] = {0, 0, 1280, 720}; if (up && (sdl.GetDisplayBounds(0, r) != 0 || r[2] < 640 || r[3] < 480)) { r[0] = r[1] = 0; r[2] = 1280; r[3] = 720; } return i ? r[3] : r[2]; }   // offscreen / dummy drivers: a 1280x720 screen   // SM_CXSCREEN, SM_CYSCREEN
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
uint32_t ansiOf(uint32_t cp) { if (cp < 0x80 || (cp >= 0xA0 && cp <= 0xFF)) return cp; if (cp == 0x20AC) return 0x80; return '?'; }   // WM_CHAR of an ANSI window: Windows-1252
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
    alignas(8) uint8_t e[64];
    while (sdl.PollEvent(e)) {
        native::input::feedSdlEvent(e);                                    // DirectInput / XInput answers first (native_input.h)
        const uint32_t type = at<uint32_t>(e, 0);
        Window* w = target(e);
        if (!w && type != 0x100) continue;
        switch (type) {
        case 0x100: if (Window* m = find(mainH)) put(m->h, WM_CLOSE_, 0, 0); break;      // SDL_QUIT
        case 0x200: {                                                      // SDL_WINDOWEVENT
            const uint8_t what = e[12];
            if (what == 12 && w && !(inFront && focusH == w->h)) { focusH = w->h; put(w->h, WM_ACTIVATEAPP_, 1, 0); put(w->h, WM_ACTIVATE_, 1, 0); put(w->h, WM_SETFOCUS_, 0, 0); setFront(true); }   // FOCUS_GAINED
            else if (what == 13 && w && inFront) { setFront(false); put(w->h, WM_KILLFOCUS_, 0, 0); put(w->h, WM_ACTIVATE_, 0, 0); put(w->h, WM_ACTIVATEAPP_, 0, 0); if (focusH == w->h) focusH = 0; }   // FOCUS_LOST
            else if (what == 6 && w && (std::max(at<int32_t>(e, 16), 1) != w->w || std::max(at<int32_t>(e, 20), 1) != w->hgt)) { w->w = std::max(at<int32_t>(e, 16), 1); w->hgt = std::max(at<int32_t>(e, 20), 1); put(w->h, WM_SIZE_, 0, pack(w->w, w->hgt)); }   // SIZE_CHANGED
            else if (what == 4 && w && (at<int32_t>(e, 16) != w->x || at<int32_t>(e, 20) != w->y)) { w->x = at<int32_t>(e, 16); w->y = at<int32_t>(e, 20); put(w->h, WM_MOVE_, 0, pack(w->x, w->y)); }                          // MOVED
            else if (what == 14 && w) put(w->h, WM_CLOSE_, 0, 0);          // CLOSE
            break;
        }
        case 0x300: case 0x301: {                                          // SDL_KEYDOWN / UP: repeat byte at 13, scancode at 16
            const int sc = at<int32_t>(e, 16); const uint32_t vk = vkOf(sc), dik = native::input::dikOf(sc); const bool down = type == 0x300, rep = e[13] != 0;
            if (!vk || !inFront) break;
            const uint8_t generic = (vk == 0xA0 || vk == 0xA1) ? 0x10 : (vk == 0xA2 || vk == 0xA3) ? 0x11 : (vk == 0xA4 || vk == 0xA5) ? 0x12 : 0;
            const bool was = (keys[vk] & 0x80) != 0;
            keys[vk] = down ? 0x80 : 0;
            if (generic) keys[generic] = (keys[generic == 0x10 ? 0xA0 : generic == 0x11 ? 0xA2 : 0xA4] | keys[generic == 0x10 ? 0xA1 : generic == 0x11 ? 0xA3 : 0xA5]) & 0x80;
            if (down && !was && (vk == 0x14 || vk == 0x90 || vk == 0x91)) toggles[vk] = !toggles[vk];
            if (generic == 0x12) altDown = (keys[0x12] & 0x80) != 0;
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

int showCursor(bool on) {
    std::lock_guard<std::recursive_mutex> l(mx);
    const int before = cursorCount; cursorCount += on ? 1 : -1;
    if ((before < 0) != (cursorCount < 0) && up) sdl.ShowCursor(cursorCount < 0 ? 0 : 1);
    applyGrab(); return cursorCount;
}
void clip(bool on) { std::lock_guard<std::recursive_mutex> l(mx); clipOn = on; applyGrab(); }
Grab grab() { std::lock_guard<std::recursive_mutex> l(mx); applyGrab(); Grab g = last; g.relative = up && sdl.GetRelativeMouseMode() != 0; return g; }
uint32_t padSet(uint32_t slot, const void* v) { return native::input::padSet(slot, v); }
bool pushEvent(const void* e) { alignas(8) uint8_t b[64] = {}; std::memcpy(b, e, 56); return up && sdl.PushEvent(b) == 1; }
int scancodeFromName(const char* n) { return up ? sdl.GetScancodeFromName(n) : 0; }
}  // namespace usr
