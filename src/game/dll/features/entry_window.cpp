// entry_window.cpp - mode s2 of BSP.exe (src\entry_x64): BSP.exe owns the window the player sees; the exe's own window exists as
// before (messages, sizes, DirectInput need it) but is never shown and never takes the focus. x64_s2s3_1312. CHUA THU in game.
// How: the exe's import slots of the window functions lead here (PatchIat, no byte patches), and a thread passes on what
// BSP.exe's window received (message queue of the control block) and tells BSP.exe what the game wants (cursor, text entry).
// Facts used (claude2 FACTS_exe.md): CreateWindowExA 0xBECFFE is the only window, ShowWindow 0xBED1B1 / 0xBEC0A4 / 0xBEC11B,
// SetForegroundWindow + SetFocus on WM_ACTIVATE / WM_SIZE / options, GetFocus == hwnd as the "has focus" test (0xB20C59,
// 0xB2ACAA: a device reset waits for it), GetKeyState(VK_LMENU) 0x68C67A, platform object [0x109CF04] +0x170 text entry,
// [0x109DB8E] "Windows cursor shown".
#include "entry_link.h"
#include "ultra.h"
#include "../../entry_x64/common/entry_ipc.h"

namespace ultra::entry {
namespace {
HWND g_game;                       // the exe's window
volatile LONG g_posted;
bool Ours(HWND h) { return h && h == g_game; }

// the real functions, read before the slots change (the tests run this file inside the program whose slots it takes)
struct Real {
    decltype(&::CreateWindowExA) CreateWindowExA = &::CreateWindowExA;
    decltype(&::ShowWindow) ShowWindow = &::ShowWindow;
    decltype(&::SetForegroundWindow) SetForegroundWindow = &::SetForegroundWindow;
    decltype(&::GetFocus) GetFocus = &::GetFocus;
    decltype(&::SetFocus) SetFocus = &::SetFocus;
    decltype(&::SetWindowPos) SetWindowPos = &::SetWindowPos;
    decltype(&::SetWindowLongA) SetWindowLongA = &::SetWindowLongA;
    decltype(&::GetKeyState) GetKeyState = &::GetKeyState;
    decltype(&::MessageBoxA) MessageBoxA = &::MessageBoxA;
    decltype(&::MessageBoxW) MessageBoxW = &::MessageBoxW;
} g_real;
uintptr_t g_platformAt = 0x109CF04, g_cursorAt = 0x109DB8E;

HWND WINAPI HookCreateWindowExA(DWORD ex, LPCSTR cls, LPCSTR title, DWORD style, int x, int y, int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID p) {
    if (parent || (style & WS_CHILD) || g_game) return g_real.CreateWindowExA(ex, cls, title, style, x, y, w, h, parent, menu, inst, p);
    const HWND r = g_real.CreateWindowExA((ex | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE) & ~static_cast<DWORD>(WS_EX_APPWINDOW), cls, title, style & ~static_cast<DWORD>(WS_VISIBLE),
                                   x, y, w, h, parent, menu, inst, p);
    if (r) {
        g_game = r;
        Block()->h.workerFlags = Block()->h.workerFlags | bspe::kWorkerHidden;
        SetWindow(r);
        Log("entry: the game's window %p stays hidden, BSP.exe's window %08X shows the picture", static_cast<void*>(r), Block()->h.hostWindow);
    }
    return r;
}
BOOL WINAPI HookShowWindow(HWND h, int cmd) { return Ours(h) ? TRUE : g_real.ShowWindow(h, cmd); }
BOOL WINAPI HookSetForegroundWindow(HWND h) { return Ours(h) ? TRUE : g_real.SetForegroundWindow(h); }
HWND WINAPI HookGetFocus() { return HostActive() && g_game ? g_game : g_real.GetFocus(); }
HWND WINAPI HookSetFocus(HWND h) { return Ours(h) ? HookGetFocus() : g_real.SetFocus(h); }
BOOL WINAPI HookSetWindowPos(HWND h, HWND after, int x, int y, int cx, int cy, UINT f) {
    if (!Ours(h)) return g_real.SetWindowPos(h, after, x, y, cx, cy, f);
    return g_real.SetWindowPos(h, nullptr, x, y, cx, cy, (f & ~static_cast<UINT>(SWP_SHOWWINDOW)) | SWP_NOACTIVATE | SWP_NOZORDER);
}
LONG WINAPI HookSetWindowLongA(HWND h, int i, LONG v) {
    if (Ours(h) && i == GWL_STYLE) v &= ~static_cast<LONG>(WS_VISIBLE);
    if (Ours(h) && i == GWL_EXSTYLE) v = (v | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE) & ~static_cast<LONG>(WS_EX_APPWINDOW | WS_EX_TOPMOST);
    return g_real.SetWindowLongA(h, i, v);
}
SHORT WINAPI HookGetKeyState(int vk) {
    bspe::EntryBlock* b = Block();
    if (!b->h.inputReady || !HostActive()) return 0;   // finish8 REMOVE_OLD: never the real keyboard (BSP.exe not feeding = logged as an error)
    const UINT sc = MapVirtualKeyA(static_cast<UINT>(vk), MAPVK_VK_TO_VSC_EX);
    const uint32_t dik = (sc & 0x7F) | ((sc & 0xFF00) == 0xE000 ? 0x80u : 0u);
    return dik && (b->snap.data.keys[dik] & 0x80) ? static_cast<SHORT>(0x8000) : static_cast<SHORT>(0);   // one byte: no seqlock needed
}
// its message boxes (crash, "already running") would open behind BSP.exe's window
int WINAPI HookMessageBoxA(HWND h, LPCSTR t, LPCSTR c, UINT f) { return g_real.MessageBoxA(Ours(h) ? nullptr : h, t, c, f | MB_SETFOREGROUND | MB_TOPMOST); }
int WINAPI HookMessageBoxW(HWND h, LPCWSTR t, LPCWSTR c, UINT f) { return g_real.MessageBoxW(Ours(h) ? nullptr : h, t, c, f | MB_SETFOREGROUND | MB_TOPMOST); }

struct GameState { bool platform, text, cursorShown; };
GameState Look() {
    GameState s{};
    __try {
        const auto* p = *reinterpret_cast<const uint8_t* const volatile*>(g_platformAt);
        if (p) { s.platform = true; s.text = p[0x170] != 0; s.cursorShown = *reinterpret_cast<const volatile uint8_t*>(g_cursorAt) != 0; }
    } __except (EXCEPTION_EXECUTE_HANDLER) { s = {}; }   // the object is gone while the game ends
    return s;
}
// posted: only what the exe's window procedure acts on (0xBED3B0)
bool Wanted(const bspe::EntryMsg& m, bool text) {
    switch (m.msg) {
    case WM_ACTIVATE: case WM_CLOSE: return true;
    case WM_ENTERSIZEMOVE: case WM_EXITSIZEMOVE: return true;   // finish8: +0x42 = 0 / 1, no frames while BSP.exe's window is dragged (0xBED718). CHUA THU in game
    case WM_SIZE: return m.wParam == SIZE_MINIMIZED || m.wParam == SIZE_RESTORED;
    case WM_CHAR: case WM_KEYDOWN: return text;
    default: return false;
    }
}
DWORD WINAPI LinkThread(void*) {
    bspe::EntryBlock* b = Block();
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);   // 4 ms naps, next to no work
    for (;;) {
        const GameState s = Look();
        if (s.platform) {
            const uint32_t c = s.cursorShown ? bspe::kCursorShown : bspe::kCursorHidden, t = s.text ? 1u : 0u;
            if (b->h.cursorState != c) b->h.cursorState = c;
            if (b->h.textMode != t) { b->h.textMode = t; Log("entry: text entry %s", t ? "on" : "off"); }
        }
        bspe::EntryMsg m;
        while (g_game && bspe::MsgPop(b, &m)) {
            if (!Wanted(m, s.text)) continue;
            LPARAM l = static_cast<LPARAM>(static_cast<int32_t>(m.lParam));
            if (m.msg == WM_ACTIVATE) l = 0;
            if (m.msg == WM_SIZE) { RECT r{}; GetClientRect(g_game, &r); l = MAKELPARAM(r.right, r.bottom); }   // the game's own size, not BSP.exe's
            PostMessageW(g_game, m.msg, m.wParam, l);                                                              // W: the characters are UTF-16
            InterlockedIncrement(&g_posted);
        }
        Sleep(4);
    }
}
template <class F> int Slot(const char* dll, const char* name, F* real, F* hook) {
    const bool ok = PatchIat(dll, reinterpret_cast<void*>(real), reinterpret_cast<void*>(hook));
    if (!ok) Log("entry: import %s of the game not found", name);
    return ok ? 1 : 0;
}
}  // namespace

bool OwnHostWindow() { const bspe::EntryBlock* b = Block(); return b && b->h.mode == bspe::kModeS2 && (b->h.hostFlags & bspe::kHostFlagWindow); }
bool HostActive() { const bspe::EntryBlock* b = Block(); return b && b->h.hostActive; }

void TestAddresses(uintptr_t platform, uintptr_t cursor) { g_platformAt = platform; g_cursorAt = cursor; }

void GameMode(uint32_t w, uint32_t h, bool fullscreen) {
    bspe::EntryBlock* b = Block();
    if (!b || (b->h.gameWidth == w && b->h.gameHeight == h && b->h.gameFullscreen == (fullscreen ? 1u : 0u) && b->h.gameModeSeq)) return;
    b->h.gameWidth = w; b->h.gameHeight = h; b->h.gameFullscreen = fullscreen ? 1u : 0u;
    bspe::StoreRelease(&b->h.gameModeSeq, b->h.gameModeSeq + 1);
    Log("entry: the game draws %ux%u, %s", w, h, fullscreen ? "fullscreen" : "windowed");
}

void InstallWindow() {
    int n = 0;
    n += Slot("USER32.dll", "CreateWindowExA", g_real.CreateWindowExA, &HookCreateWindowExA);
    n += Slot("USER32.dll", "ShowWindow", g_real.ShowWindow, &HookShowWindow);
    n += Slot("USER32.dll", "SetForegroundWindow", g_real.SetForegroundWindow, &HookSetForegroundWindow);
    n += Slot("USER32.dll", "SetFocus", g_real.SetFocus, &HookSetFocus);
    n += Slot("USER32.dll", "GetFocus", g_real.GetFocus, &HookGetFocus);
    n += Slot("USER32.dll", "SetWindowPos", g_real.SetWindowPos, &HookSetWindowPos);
    n += Slot("USER32.dll", "SetWindowLongA", g_real.SetWindowLongA, &HookSetWindowLongA);
    n += Slot("USER32.dll", "GetKeyState", g_real.GetKeyState, &HookGetKeyState);
    Slot("USER32.dll", "MessageBoxA", g_real.MessageBoxA, &HookMessageBoxA);
    Slot("USER32.dll", "MessageBoxW", g_real.MessageBoxW, &HookMessageBoxW);
    Block()->h.workerFlags = Block()->h.workerFlags | bspe::kWorkerPosts;
    if (HANDLE t = CreateThread(nullptr, 64 * 1024, &LinkThread, nullptr, 0, nullptr)) CloseHandle(t);   // runs after the loader is done
    Log("BSPCHECK entry_window_hooks=%d/8", n);
}
}  // namespace ultra::entry
