// imp_live.cpp - the real keyboard, mouse and controllers for the guest, behind boot\live.ini (live.h). Port of BSP.exe's input code (BSP_Source src/entry_x64/host/input_raw.cpp,
// pad_xinput.cpp and the reader in src/dll/features/entry_input.cpp) without the shared memory between two programs: one thread listens to Raw Input, the shims ask here.
// Keys count only while the guest's window is the one in front (same as the exe's DirectInput cooperative level "foreground").
#include "imp.h"
#include "live.h"
#include <xinput.h>
#include <share.h>
#include <atomic>
#include <map>
#include <mutex>
using namespace x32;
namespace x32 {
extern bool (*g_di_state)(int device, void* out, u32 bytes);
int live(const char* key, int def) {
    static const std::map<std::string, int> m = [] {
        std::map<std::string, int> r; std::wstring p(x32::home().begin(), x32::home().end()); p += L"boot\\live.ini";   // runtime/home.cpp if (GetFileAttributesW(p.c_str()) == INVALID_FILE_ATTRIBUTES) p = L"boot\\live.ini";   // beside the program: the guest's current folder is the game folder (tests: current folder)
            if (FILE* f = _wfsopen(p.c_str(), L"r", 0x40)) { char l[200], k[60]; int v; while (fgets(l, sizeof l, f)) if (l[0] != ';' && sscanf_s(l, " %59[^= ] = %d", k, 60u, &v) == 2) r[k] = v; fclose(f);
            std::string s; for (auto& x : r) s += " " + x.first + "=" + std::to_string(x.second); glog("boot\\live.ini:%s", s.c_str()); } return r; }();
    const auto i = m.find(key); return i == m.end() ? def : i->second;
}
}
namespace x32::input {
namespace {
constexpr u32 kPause = 0xC5, kSysRq = 0xB7, kNumLock = 0x45;   // DIK_*
// cur = the player's key now, rep = what the last poll told the game, n = changes the game has not seen yet (at most 4): a tap between two polls is not lost
struct Latch { bool cur, rep; u8 n; void set(bool d) { if (d != cur) { cur = d; n = n < 4 ? n + 1 : 3; } } bool take() { if (n) { rep = !rep; --n; } return rep; } void idle() { rep = false; n = cur ? 1 : 0; } };
std::mutex g_mx; Latch g_key[256], g_btn[8]; s32 g_x, g_y, g_wheel; bool g_active, g_skip45, g_haveAbs; LONG g_absX, g_absY; std::atomic<HWND> g_wnd{nullptr}; bool g_started; u32 g_events;

void active(bool on) {   // lock held. Going away lifts everything
    if (on == g_active) return; g_active = on; g_skip45 = g_haveAbs = false; if (on) return;
    for (Latch& k : g_key) k.set(false); for (Latch& k : g_btn) k.set(false);
}
u32 code(const RAWKEYBOARD& k) {   // scan code -> DIK_*: the same number, + 0x80 for the E0 keys, except Pause, NumLock and Alt+PrintScreen. 0 = not a key
    u32 make = k.MakeCode; bool e0 = (k.Flags & RI_KEY_E0) != 0, e1 = (k.Flags & RI_KEY_E1) != 0; const bool after1D = g_skip45; g_skip45 = false;
    if (make == 0) {               // software keys: only a virtual key
        const UINT v = k.VKey < 0xFF ? MapVirtualKeyW(k.VKey, MAPVK_VK_TO_VSC_EX) : 0; make = v & 0xFF; e0 = e0 || (v >> 8) == 0xE0; e1 = (v >> 8) == 0xE1;
        if ((k.VKey >= VK_PRIOR && k.VKey <= VK_DOWN) || k.VKey == VK_INSERT || k.VKey == VK_DELETE) e0 = true;
        if (e1 && make == 0x1D) return kPause; if (!make) return 0;
    }
    if (e1) { if (make != 0x1D) return 0; g_skip45 = true; return kPause; }                 // Pause = E1 1D, then 45
    if (after1D && make == 0x45) return 0; if (k.VKey == 0xFF || make > 0x7F) return 0;     // fake keys, keyboard overrun
    if (make == 0x45) return kNumLock; if (make == 0x54) return kSysRq; if (!e0) return make;
    if (make == 0x2A || make == 0x36) return 0; if (make == 0x46) return kPause; return make | 0x80;
}
void mouse(const RAWMOUSE& m) {
    LONG dx = m.lLastX, dy = m.lLastY;
    if (m.usFlags & MOUSE_MOVE_ABSOLUTE) {   // remote desktop, pen: 0..65535 over the screen
        const bool all = (m.usFlags & MOUSE_VIRTUAL_DESKTOP) != 0, none = m.usButtonFlags && !m.lLastX && !m.lLastY;
        const LONG x = MulDiv(m.lLastX, GetSystemMetrics(all ? SM_CXVIRTUALSCREEN : SM_CXSCREEN), 65535), y = MulDiv(m.lLastY, GetSystemMetrics(all ? SM_CYVIRTUALSCREEN : SM_CYSCREEN), 65535);
        dx = g_haveAbs && !none ? x - g_absX : 0; dy = g_haveAbs && !none ? y - g_absY : 0; if (!none) { g_absX = x; g_absY = y; g_haveAbs = true; }
    }
    g_x += dx; g_y += dy;
    for (u32 i = 0; i < 5; ++i) { const bool d = (m.usButtonFlags >> (2 * i)) & 1, u = (m.usButtonFlags >> (2 * i + 1)) & 1, was = g_btn[i].cur; if (u && was) g_btn[i].set(false); if (d) g_btn[i].set(true); if (u && !was) g_btn[i].set(false); }
    if (m.usButtonFlags & RI_MOUSE_WHEEL) g_wheel += (SHORT)m.usButtonData;               // +-120 per notch, as DirectInput's lZ
}
LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_INPUT) { alignas(8) BYTE b[sizeof(RAWINPUT) + 64]; UINT n = sizeof b; if (GetRawInputData((HRAWINPUT)l, RID_INPUT, b, &n, sizeof(RAWINPUTHEADER)) != (UINT)-1) feed(b, GetForegroundWindow() == g_wnd.load()); }
    return DefWindowProcW(h, m, w, l);
}
DWORD WINAPI listener(void*) {   // own thread with a message-only window: the guest's message loop never sees the input messages of a 1000 Hz mouse
    WNDCLASSW c{}; c.lpfnWndProc = proc; c.hInstance = GetModuleHandleW(nullptr); c.lpszClassName = L"guest64_input"; RegisterClassW(&c);
    const HWND h = CreateWindowExW(0, c.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, c.hInstance, nullptr);
    const RAWINPUTDEVICE d[2] = {{1, 6, RIDEV_INPUTSINK, h}, {1, 2, RIDEV_INPUTSINK, h}}; if (!h || !RegisterRawInputDevices(d, 2, sizeof d[0])) { glog("input: Raw Input not registered (%u): no keyboard and mouse", GetLastError()); return 0; }
    glog("input: keyboard and mouse from Raw Input"); MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) DispatchMessageW(&m); return 0;
}
}
void feed(const void* raw, bool inFront) { const RAWINPUT& r = *(const RAWINPUT*)raw; std::lock_guard l(g_mx); active(inFront); if (!inFront) return; ++g_events; if (r.header.dwType == RIM_TYPEKEYBOARD) { if (const u32 k = code(r.data.keyboard)) g_key[k].set(!(r.data.keyboard.Flags & RI_KEY_BREAK)); } else if (r.header.dwType == RIM_TYPEMOUSE) mouse(r.data.mouse); }
static volatile bool g_hold;                                    // the profile screen of xlive has the keys and the mouse: the game sees nobody touch them
void hold(bool on) { g_hold = on; }
bool take(int device, void* out, u32 bytes, bool inFront) {
    if (g_hold) inFront = false;
    std::lock_guard l(g_mx); active(inFront); u8* o = (u8*)out; memset(o, 0, bytes);
    if (device == 0) { for (u32 i = 0; i < 256; ++i) { const bool d = inFront && g_key[i].take(); if (!inFront) g_key[i].idle(); if (i < bytes) o[i] = d ? 0x80 : 0; } return inFront; }
    if (bytes < 16) return false; s32* p = (s32*)o; if (inFront) { p[0] = g_x; p[1] = g_y; p[2] = g_wheel; } g_x = g_y = g_wheel = 0;
    for (u32 i = 0; i < 8; ++i) { const bool d = inFront && g_btn[i].take(); if (!inFront) g_btn[i].idle(); if (12 + i < bytes) o[12 + i] = d ? 0x80 : 0; } return inFront;
}
void window(HWND h) {   // the guest's main window came up
    g_wnd.store(h); if (g_started || !live("input", 0)) return; g_started = true;
    g_di_state = [](int dev, void* out, u32 n) { const HWND target = g_wnd.load(); return take(dev, out, n, target && GetForegroundWindow() == target); };
    CloseHandle(CreateThread(nullptr, 0, listener, nullptr, 0, nullptr));
}
// posted=1 with window=0 (hidden test runs, tools/win4060): no OS input at all; a test driver in the same session posts WM_KEYDOWN/WM_KEYUP (wParam = virtual key),
// WM_LBUTTONDOWN/UP, WM_RBUTTONDOWN/UP, WM_MBUTTONDOWN/UP, WM_MOUSEWHEEL and WM_APP+1 (wParam, lParam = mouse dx, dy) to the message-only window "guest64_keys" of this process. They go into the same
// latches as Raw Input, so the game reads them through DirectInput exactly as real keys. The hidden window is always "in front" (the guest is told it is active).
namespace {
LRESULT CALLBACK posted_proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_KEYDOWN || m == WM_KEYUP) { RAWKEYBOARD k{}; k.VKey = (USHORT)w; k.Flags = m == WM_KEYUP ? RI_KEY_BREAK : 0; std::lock_guard g(g_mx); active(true); ++g_events; if (const u32 c = code(k)) g_key[c].set(m == WM_KEYDOWN); return 0; }
    if (m >= WM_LBUTTONDOWN && m <= WM_RBUTTONUP) { const int b = m <= WM_LBUTTONUP ? 0 : 1; std::lock_guard g(g_mx); active(true); ++g_events; g_btn[b].set(m == WM_LBUTTONDOWN || m == WM_RBUTTONDOWN); return 0; }
    if (m == WM_MBUTTONDOWN || m == WM_MBUTTONUP) { std::lock_guard g(g_mx); active(true); ++g_events; g_btn[2].set(m == WM_MBUTTONDOWN); return 0; }   // 23.12 binoc flight: the zoom toggle (stock key: mouse button 3)
    if (m == WM_MOUSEWHEEL) { std::lock_guard g(g_mx); active(true); ++g_events; g_wheel += (SHORT)HIWORD(w); return 0; }                                  // +-120 per notch, as Raw Input
    if (m == WM_APP + 1) { std::lock_guard g(g_mx); active(true); ++g_events; g_x += (s32)w; g_y += (s32)l; return 0; }
    return DefWindowProcW(h, m, w, l);
}
DWORD WINAPI posted_listener(void*) {
    WNDCLASSW c{}; c.lpfnWndProc = posted_proc; c.hInstance = GetModuleHandleW(nullptr); c.lpszClassName = L"guest64_keys"; RegisterClassW(&c);
    const HWND h = CreateWindowExW(0, c.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, c.hInstance, nullptr);
    glog("input: posted=1: keys and mouse from messages to guest64_keys %p (hidden test run, no OS input)", (void*)h); if (!h) return 0;
    MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) DispatchMessageW(&m); return 0;
}
}
void posted(HWND h) {   // window=0: the guest's main window came up (hidden)
    g_wnd.store(h); if (g_started || !live("posted", 0) || live("window", 0)) return; g_started = true;
    g_di_state = [](int dev, void* out, u32 n) { return take(dev, out, n, true); };
    CloseHandle(CreateThread(nullptr, 0, posted_listener, nullptr, 0, nullptr));
}
// ---- controllers: every call goes to the system's XInput; an empty slot is asked once a second only (asking it is slow)
namespace {
struct Dll { DWORD(WINAPI* get)(DWORD, XINPUT_STATE*) = nullptr; DWORD(WINAPI* set)(DWORD, XINPUT_VIBRATION*) = nullptr; void(WINAPI* enable)(BOOL) = nullptr; };
const Dll& xi() {
    static const Dll d = [] { Dll r; if (!live("pad", 0)) return r; for (const char* n : {"xinput1_4.dll", "xinput9_1_0.dll"}) if (const HMODULE m = LoadLibraryExA(n, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        r.get = (decltype(r.get))GetProcAddress(m, "XInputGetState"); r.set = (decltype(r.set))GetProcAddress(m, "XInputSetState"); r.enable = (decltype(r.enable))GetProcAddress(m, "XInputEnable"); glog("input: controllers from %s", n); break; }
        if (!r.get) glog("input: no XInput DLL, no controllers"); return r; }(); return d;
}
std::mutex g_px; u64 g_next[4]; bool g_there[4];
}
static_assert(sizeof(XINPUT_STATE) == 16 && sizeof(XINPUT_VIBRATION) == 4);   // the same in 32 bits
u32 pad_get(u32 i, void* state) {
    if (!xi().get) return ERROR_DEVICE_NOT_CONNECTED; std::lock_guard l(g_px); const u64 t = GetTickCount64(); if (!g_there[i] && t < g_next[i]) return ERROR_DEVICE_NOT_CONNECTED;
    const DWORD r = xi().get(i, (XINPUT_STATE*)state); const bool on = r == ERROR_SUCCESS; if (on && g_hold) memset(&((XINPUT_STATE*)state)->Gamepad, 0, sizeof(XINPUT_GAMEPAD)); if (on != g_there[i]) glog("input: controller %u %s", i, on ? "connected" : "gone"); g_there[i] = on; if (!on) g_next[i] = t + 1000; return r;
}
u32 pad_set(u32 i, void* vibration) { return xi().set && g_there[i] ? xi().set(i, (XINPUT_VIBRATION*)vibration) : ERROR_DEVICE_NOT_CONNECTED; }
void pad_enable(bool on) { if (xi().enable) xi().enable(on); }
}
