// user_test.cpp - the user32 / dinput8 / binkw32 imports of the Linux player called the way the exe calls them (words on the guest stack), on the small runtime
// clean/linux/media/media_rt.cpp. What is under them (messages, keys, grab) has its own test: clean/linux/native_player/input_test.cpp.
//   user_test main | off | hidden | bink        run by user_test.sh with SDL's dummy driver; last line USER PASS | USER FAIL <why>
//   main   desktop window's size, the exe's window start, GetKeyState's sign, Alt+F4, text field on / off, message box answers, keys through DirectInput
//   off    live.ini input=0 pad=0 window=0
//   hidden window=0 alone: not shown, active, scripted keys arrive
//   bink   the film library is found by the loader (LD_LIBRARY_PATH), not only below home()
#include "../../clean/linux/media/media_rt.h"
#include "../linux/user_sdl.h"
#include "../../clean/linux/native_player/native_input.h"
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
#include <string>
#include <sys/mman.h>
struct ma_engine;
using x32::u32; using x32::m32; using x32::m8;
namespace x32 { extern bool (*g_di_state)(int device, void* out, u32 bytes); void quit_add(const char*, void (*)(), u32) {} void quit_point() {} void window_cover(u32);
    namespace ring { void* (*window_of)(u32); } }
namespace {
std::string bad; void expect(bool ok, const char* why) { if (!ok) { bad += std::string(" ") + why + ";"; printf("  FAIL %s\n", why); } }
u32 user(const char* n, std::initializer_list<u32> a) { return mrt::call("user32", n, a); }
struct Ev { alignas(8) unsigned char b[56] = {}; Ev(u32 t) { memcpy(b, &t, 4); } template <class T> Ev& put(int at, T v) { memcpy(b + at, &v, sizeof v); return *this; } };
void push(const Ev& e) { usr::pushEvent(e.b); }
u32 peek(u32 msg) { return user("PeekMessageA", {msg, 0, 0, 0, 1}); }
void drain(u32 msg) { while (peek(msg)) {} }
u32 g_seen;                                                                // messages the window procedure got
void proc(x32::Cpu& c) { ++g_seen; c.eax = 0; c.esp += 4 + 16; }
u32 window() {                                                             // 0xBECEE0: class, window with a frame, then 0xCE1840: no frame, over the whole screen
    const u32 cls = mrt::mem(40), name = mrt::str("BSP"); m32(cls) = 0x2000; m32(cls + 4) = mrt::callback(proc); m32(cls + 12) = 24; m32(cls + 36) = name;
    expect(user("RegisterClassA", {cls}) != 0, "RegisterClassA");
    const u32 h = user("CreateWindowExA", {0, name, name, 0xC00000, 0, 0, 640, 480, 0, 0, 0x400000, 0}); expect(h && g_seen == 2, "CreateWindowExA (WM_NCCREATE, WM_CREATE)");
    user("SetWindowLongA", {h, (u32)-16, 0x80000000u}); user("SetWindowPos", {h, 0, 0, 0, user("GetSystemMetrics", {0}), user("GetSystemMetrics", {1}), 0x20}); user("ShowWindow", {h, 1}); return h;
}
u32 flags(u32 h) { auto f = (u32 (*)(void*))dlsym(RTLD_DEFAULT, "SDL_GetWindowFlags"); void* w = usr::sdlWindow(h); return f && w ? f(w) : 0; }
u32 keyboard() {                                                           // the exe's keyboard device (GUID_SysKeyboard)
    const u32 out = mrt::mem(4), g = mrt::mem(16); mrt::call("dinput8", "DirectInput8Create", {0, 0x800, 0, out, 0}); static const unsigned char id[16] = {0x61, 0x2B, 0x1D, 0x6F, 0xA0, 0xD5, 0xCF, 0x11, 0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0, 0};
    memcpy(x32::gp(g), id, 16); const u32 dev = mrt::mem(4); mrt::vcall(m32(out), 3, {g, dev, 0}); return m32(dev);
}
bool keyDown(u32 dev, int dik) { const u32 s = mrt::mem(256); mrt::vcall(dev, 9, {256, s}); return m8(s + dik) != 0; }
int finish() { if (mrt::bad_pops()) bad += " wrong stack pops;"; printf("USER %s%s\n", bad.empty() ? "PASS" : "FAIL", bad.c_str()); fflush(stdout); return bad.empty() ? 0 : 1; }

int mainCase() {
    const u32 h = window(), msg = mrt::mem(28), rc = mrt::mem(16), desk = user("GetDesktopWindow", {});
    const u32 w = user("GetSystemMetrics", {0}), hh = user("GetSystemMetrics", {1});
    for (const char* n : {"GetClientRect", "GetWindowRect"}) { memset(x32::gp(rc), 0, 16); const u32 r = user(n, {desk, rc}); expect(r && m32(rc + 8) == w && m32(rc + 12) == hh && w && hh, "the desktop window has no size: the exe's aspect ratio (0xBECEE0) is 0 / 0 and the first options.txt gets 0 x 0"); }
    expect((flags(h) & 0x1001) == 0x1001, "the exe's window without a frame is not full screen"); drain(msg);
    auto scan = [](const char* n) { return usr::scancodeFromName(n); }; const u32 kb = keyboard();
    push(Ev(0x300).put<int>(16, scan("Left Alt"))); push(Ev(0x300).put<int>(16, scan("W"))); drain(msg);
    expect((short)user("GetKeyState", {0xA4}) < 0 && (short)user("GetKeyState", {0xA5}) >= 0, "GetKeyState: Alt down must be below 0");
    expect(keyDown(kb, 0x11), "DirectInput: W down"); push(Ev(0x301).put<int>(16, scan("W")));
    push(Ev(0x300).put<int>(16, scan("F4"))); bool close = false;
    while (peek(msg)) { if (m32(msg + 4) == 0x104) user("DefWindowProcA", {m32(msg), m32(msg + 4), m32(msg + 8), m32(msg + 12)}); close |= m32(msg + 4) == 0x10; }
    expect(close && usr::isWindow(h), "Alt+F4 must give WM_CLOSE"); push(Ev(0x301).put<int>(16, scan("F4"))); push(Ev(0x301).put<int>(16, scan("Left Alt"))); drain(msg);
    const u32 plat = mrt::mem(0x200); m32(0x109CF04) = plat; peek(msg); expect(!usr::textActive(), "text input is on without a text field"); m8(plat + 0x170) = 1; peek(msg); expect(usr::textActive(), "text input is off with a text field open");
    m8(plat + 0x170) = 0; peek(msg); expect(!usr::textActive(), "text input stays on after the text field");
    const u32 t = mrt::str("text"), wt = x32::gwstr(L"wide text");
    expect(user("MessageBoxA", {0, t, t, 0}) == 1 && user("MessageBoxA", {0, t, t, 4}) == 6 && user("MessageBoxA", {0, t, t, 0x104}) == 7 && user("MessageBoxW", {0, wt, wt, 5}) == 4, "message box: the answer must be the default button, as on Windows");
    x32::window_cover(h); user("SetWindowPos", {h, (u32)-1, 0, 0, 640, 480, 0x20}); user("GetClientRect", {h, rc}); expect(m32(rc + 8) == w && (flags(h) & 0x1001) == 0x1001, "a full screen device: the window must keep the screen");
    return finish();
}
int hiddenCase() {                                                         // window=0 (test flights): not shown, but the game believes it is in front and scripted keys (input_script_linux.cpp) reach it
    mrt::set_live("window", 0); const u32 h = window(), msg = mrt::mem(28), kb = keyboard(); bool active = false; while (peek(msg)) active |= m32(msg + 4) == 6 && m32(msg + 8) == 1;
    expect(active && user("GetFocus", {}) == h, "window=0: the game must be active"); push(Ev(0x300).put<int>(16, usr::scancodeFromName("W"))); drain(msg); expect(keyDown(kb, 0x11), "window=0: a scripted key is lost");
    expect((flags(h) & 8) != 0, "window=0: the window is shown"); return finish();
}
int offCase() {
    mrt::set_live("input", 0); mrt::set_live("pad", 0); mrt::set_live("window", 0);
    const u32 h = window(), msg = mrt::mem(28), kb = keyboard(); drain(msg);
    push(Ev(0x300).put<int>(16, usr::scancodeFromName("W"))); drain(msg); expect(!keyDown(kb, 0x11), "input=0: the game still gets the keys");
    auto was = (u32 (*)(u32))dlsym(RTLD_DEFAULT, "SDL_WasInit"); expect(was && was(0x20) && !was(0x2000), "pad=0: SDL's controllers were started");
    expect((flags(h) & 8) && !(flags(h) & 4), "window=0: the window is shown"); expect(!usr::grab().applied, "window=0: the mouse is held");
    return finish();
}
int binkCase() {                                                           // libbink64.so of user_test.sh: the seven names, no decoder. A film then fails on its own content, not for want of the library
    mrt::set_live("films", 1); const u32 b = mrt::call("binkw32", "_BinkOpen@8", {mrt::str("no_such_film.bik"), 0}); expect(b != 0, "BinkOpen answers 0");
    expect(dlopen("libbink64.so", RTLD_NOW | RTLD_NOLOAD) != nullptr, "the film library in the loader's path was not loaded: every film is skipped");
    return finish();
}
}
namespace x32 { ma_engine* sound_engine() { return nullptr; } }
int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "main"; mrt::init("/nonexistent/home/");
    if (mmap((void*)0x109C000, 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void*)0x109C000) { printf("USER INFRA: 0109C000 is taken\n"); return 2; }   // the exe's Platform pointer (0x109CF04)
    return mode == "off" ? offCase() : mode == "hidden" ? hiddenCase() : mode == "bink" ? binkCase() : mainCase();
}
