// input_test.cpp - plan steps P2 and L5: SDL2 events reach the game's DirectInput / XInput answers (native_input.h) and the guest's window messages
// (imports/linux/user_sdl.h: window, event pump, message queue, grab, rumble). Synthetic events (SDL_PushEvent), no person at the keys:
//   xvfb-run -a ./input_test [--expect-fail]          last line: INPUT PASS | INPUT FAIL: <reasons>
// Cases:
//   keys   every key of input_keys.tsv: SDL's own scancode for the key's SDL name, pressed and let go; GetDeviceState must show exactly the DIK
//          number of dik.tsv (the Windows SDK's dinput.h) while down, and nothing after. A tap between two polls is not lost (latch).
//   mouse  movement sums (DIMOUSESTATE2 lX lY), wheel 120 a notch (lZ), buttons left/right/middle at bytes 12/13/14
//   pads   a controller added: button A, left stick down, right trigger full -> XINPUT_STATE; slot 1 not connected (1167); removed -> 1167
//   focus  the window loses the focus: keys go up and new presses do not count; back in front: they count again
// L5 (the guest's user32 side, imports/linux/user_sdl.*):
//   window the messages of a window that comes up; keys: WM_KEYDOWN/UP/SYSKEY* (VK, scan code, extended bit), GetKeyState; text: WM_CHAR of a typed name
//          (TEXTINPUT, UTF-8 to Windows-1252, Enter/Back from TranslateMessage); mouse messages; WM_CLOSE / WM_SIZE / WM_QUIT
//   grab   cursor hidden + clip + in front = mouse grab; focus lost: grab released, keys up (GetKeyState and DirectInput), motors stopped; back: grab again
//   rumble XInputSetState -> the rumble call of the pad
//   full   a window without a frame over the whole screen, or of a full screen device = SDL's full screen state; the desktop window's size
//   away   SetFocus while another program is in front; minimise / restore; Win and Alt+Tab let the mouse go
//   other  key names of another layout, GetKeyState's sign, keypad without NumLock, text input only with a text field open, Windows-1252
// Plants (--expect-fail must end "INPUT PLANT CAUGHT"): NATIVE_INPUT_PLANT=key (SDL's W gives DIK_Q), text (typed text gives no WM_CHAR),
//   grab (focus loss keeps the grab), keyup (focus loss keeps GetKeyState keys down), keyname (GetKeyNameText gives SDL names), layout (US names only),
//   full (the window is only moved and sized), steal (SetFocus takes the front from another program), ime (text input always on).
#include "native_input.h"
#include "user_sdl.h"   // imports/linux (build: -Iimports/linux)
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <time.h>
#include <vector>
#include <string>

namespace {
std::string bad; int checks = 0;
void fail(const std::string& why) { bad += (bad.empty() ? "" : "; ") + why; std::printf("  FAIL %s\n", why.c_str()); }
void expect(bool ok, const std::string& why) { ++checks; if (!ok) fail(why); }

struct Event { alignas(8) uint8_t b[56] = {}; Event(uint32_t type) { std::memcpy(b, &type, 4); } template <class T> Event& put(int at, T v) { std::memcpy(b + at, &v, sizeof v); return *this; } };
void push(Event e) { if (!usr::pushEvent(e.b)) fail("SDL_PushEvent failed"); }
void pump() { usr::pump(); }
uint32_t H = 0; std::string inputDir;                                 // the guest window; the data folder
struct Sdl { int GetScancodeFromName(const char* n) { return usr::scancodeFromName(n); } } sdl;
std::string keysDown(const uint8_t* s) { std::string r; for (int i = 0; i < 256; ++i) if (s[i]) { char b[8]; std::snprintf(b, sizeof b, " %02X", i); r += b; } return r.empty() ? " none" : r; }

std::map<std::string, int> readDik(const std::string& path) {
    std::map<std::string, int> m; std::ifstream f(path); std::string l;
    while (std::getline(f, l)) { if (l.empty() || l[0] == '#') continue; std::istringstream s(l); std::string n, v; s >> n >> v; m[n] = std::stoi(v, nullptr, 16); }
    return m;
}
void keysCase(const std::string& dir) {
    const auto dik = readDik(dir + "/dik.tsv");
    std::ifstream f(dir + "/input_keys.tsv"); std::string l; int keys = 0, wrong = 0;
    uint8_t state[256];
    native::input::take(0, state, 256);
    while (std::getline(f, l)) {
        if (l.empty() || l[0] == '#') continue;
        const size_t tab = l.find('\t'); const std::string name = l.substr(0, tab), want = l.substr(tab + 1);
        const int sc = name.rfind("sc:", 0) == 0 ? std::stoi(name.substr(3)) : sdl.GetScancodeFromName(name.c_str());
        const auto d = dik.find(want);
        if (sc <= 0 || d == dik.end()) { fail("keys: no SDL scancode for \"" + name + "\" or no " + want + " in dik.tsv"); continue; }
        ++keys;
        push(Event(0x300).put<int32_t>(16, sc)); pump(); native::input::take(0, state, 256);
        uint8_t should[256] = {}; should[d->second] = 0x80;
        const std::string got = keysDown(state); const bool downOk = std::memcmp(state, should, 256) == 0;
        push(Event(0x301).put<int32_t>(16, sc)); pump(); native::input::take(0, state, 256);
        const bool upOk = keysDown(state) == " none";
        ++checks;
        if (!downOk || !upOk) { ++wrong; char b[240]; std::snprintf(b, sizeof b, "keys: SDL \"%s\" (scancode %d) should be %s %02X, down showed%s, up showed%s", name.c_str(), sc, want.c_str(), d->second, got.c_str(), keysDown(state).c_str()); fail(b); }
    }
    // a tap between two polls: down and up before the game asks -> one poll shows it down, the next up
    const int w = sdl.GetScancodeFromName("Space");
    push(Event(0x300).put<int32_t>(16, w)); push(Event(0x301).put<int32_t>(16, w)); pump();
    native::input::take(0, state, 256); const bool first = state[0x39] == 0x80; native::input::take(0, state, 256); const bool second = state[0x39] == 0;
    expect(first && second, "keys: a tap between two polls was lost");
    std::printf("keys: %d keys pressed and let go, %d wrong; tap between polls %s\n", keys, wrong, first && second ? "kept" : "LOST");
    expect(keys >= 100, "keys: only " + std::to_string(keys) + " keys tested");
}
void mouseCase() {
    uint8_t m[20];
    native::input::take(1, m, 20);
    push(Event(0x400).put<int32_t>(28, 5).put<int32_t>(32, -3)); push(Event(0x400).put<int32_t>(28, 7).put<int32_t>(32, 1));
    push(Event(0x403).put<int32_t>(20, 2)); push(Event(0x401).put<uint8_t>(16, 1)); push(Event(0x401).put<uint8_t>(16, 3)); push(Event(0x401).put<uint8_t>(16, 2));
    pump(); native::input::take(1, m, 20);
    int32_t v[3]; std::memcpy(v, m, 12);
    std::printf("mouse: lX %d lY %d lZ %d buttons %02X %02X %02X %02X\n", v[0], v[1], v[2], m[12], m[13], m[14], m[15]);
    expect(v[0] == 12 && v[1] == -2, "mouse: movement not summed (want 12, -2)");
    expect(v[2] == 240, "mouse: wheel not 120 a notch (want 240)");
    expect(m[12] == 0x80 && m[13] == 0x80 && m[14] == 0x80 && m[15] == 0, "mouse: buttons left/right/middle not at bytes 12/13/14");
    push(Event(0x402).put<uint8_t>(16, 1)); push(Event(0x402).put<uint8_t>(16, 3)); push(Event(0x402).put<uint8_t>(16, 2)); pump();
    native::input::take(1, m, 20); std::memcpy(v, m, 12);
    expect(!v[0] && !v[1] && !v[2] && !m[12] && !m[13] && !m[14], "mouse: not back to rest after the next poll");
}
void padsCase() {
    native::input::setPadOpen(nullptr, nullptr);                           // the synthetic pad has no device behind it: device index = instance id
    uint8_t s[16];
    expect(native::input::padGet(0, s) == native::input::kNotConnected, "pads: slot 0 connected before any pad");
    push(Event(0x653).put<int32_t>(8, 7)); push(Event(0x651).put<int32_t>(8, 7).put<uint8_t>(12, 0));
    push(Event(0x650).put<int32_t>(8, 7).put<uint8_t>(12, 1).put<int16_t>(16, 32767)); push(Event(0x650).put<int32_t>(8, 7).put<uint8_t>(12, 5).put<int16_t>(16, 32767));
    push(Event(0x651).put<int32_t>(8, 7).put<uint8_t>(12, 11)); pump();
    const uint32_t r = native::input::padGet(0, s);
    uint16_t buttons; int16_t ly; std::memcpy(&buttons, s + 4, 2); std::memcpy(&ly, s + 10, 2);
    std::printf("pads: slot 0 answer %u, buttons %04X, left trigger %u, right trigger %u, left stick y %d; slot 1 answer %u\n", r, buttons, s[6], s[7], ly, native::input::padGet(1, s));
    expect(r == 0 && buttons == 0x1001 && s[7] == 255 && ly == -32767, "pads: XINPUT_STATE wrong (want A + dpad up = 1001, RT 255, LY -32767)");
    native::input::padEnable(false);
    expect(native::input::padGet(0, s) == 0, "disabled pad stays connected");
    for (int i = 4; i < 16; ++i) expect(!s[i], "disabled pad must be neutral");
    native::input::padEnable(true);
    expect(native::input::padGet(0, s) == 0 && s[7] == 255, "enable restores trigger");
    expect(native::input::padGet(1, s) == native::input::kNotConnected, "pads: slot 1 connected");
    push(Event(0x654).put<int32_t>(8, 7)); pump();
    expect(native::input::padGet(0, s) == native::input::kNotConnected, "pads: removed pad still connected");
}
void focusCase() {
    uint8_t state[256];
    const int a = sdl.GetScancodeFromName("A");
    push(Event(0x300).put<int32_t>(16, a)); pump(); native::input::take(0, state, 256);
    const bool downBefore = state[0x1E] == 0x80;
    push(Event(0x200).put<uint8_t>(12, 13)); pump();                        // FOCUS_LOST
    const bool inFront = native::input::take(0, state, 256); const bool liftedOnLoss = state[0x1E] == 0;
    push(Event(0x300).put<int32_t>(16, sdl.GetScancodeFromName("B"))); pump(); native::input::take(0, state, 256);
    const bool ignored = keysDown(state) == " none";
    push(Event(0x200).put<uint8_t>(12, 12)); push(Event(0x301).put<int32_t>(16, sdl.GetScancodeFromName("B"))); push(Event(0x301).put<int32_t>(16, a)); pump();   // back in front
    push(Event(0x300).put<int32_t>(16, a)); pump(); native::input::take(0, state, 256);
    const bool countsAgain = state[0x1E] == 0x80;
    push(Event(0x301).put<int32_t>(16, a)); pump(); native::input::take(0, state, 256);
    std::printf("focus: A down %s; focus lost: GetDeviceState %s, A lifted %s, B ignored %s; back in front: A counts %s\n", downBefore ? "yes" : "no", inFront ? "in front" : "not in front",
                liftedOnLoss ? "yes" : "no", ignored ? "yes" : "no", countsAgain ? "yes" : "no");
    expect(downBefore && !inFront && liftedOnLoss && ignored && countsAgain, "focus: keys not tied to the window being in front");
}
// ---- L5: what the guest's message loop gets (imports/linux/user_sdl.h)
std::vector<usr::Msg> drain(bool translate = false) {                       // the guest's loop: PeekMessage(remove), TranslateMessage
    std::vector<usr::Msg> r; usr::Msg m;
    while (usr::peek(m, 0, 0, 0, true)) { r.push_back(m); if (translate) usr::translate(m); if (m.msg == usr::WM_QUIT_) break; }
    if (translate) { while (usr::peek(m, 0, usr::WM_CHAR_, usr::WM_CHAR_, true)) r.push_back(m); }   // the WM_CHAR that translate() queued
    return r;
}
std::string hex(uint32_t v) { char b[16]; std::snprintf(b, sizeof b, "%X", v); return b; }
std::string names(const std::vector<usr::Msg>& v) { std::string s; for (const auto& m : v) s += " " + hex(m.msg); return s.empty() ? " none" : s; }
void windowCase() {
    // the window of createWindow comes up with the messages a Windows window hears (imp_user32.cpp ShowWindow): SHOWWINDOW ACTIVATEAPP ACTIVATE SETFOCUS SIZE MOVE
    const auto v = drain();
    std::printf("window: after create:%s; focus %s, client %u x %u\n", names(v).c_str(), usr::focus() == H ? "ours" : "none", v.size() > 4 ? (v[4].lp & 0xFFFF) : 0, v.size() > 4 ? (v[4].lp >> 16) : 0);
    expect(v.size() >= 6 && v[0].msg == 0x18 && v[1].msg == 0x1C && v[2].msg == 0x06 && v[2].wp == 1 && v[3].msg == 0x07 && v[4].msg == 0x05 && v[4].lp == (200u << 16 | 320u) && v[5].msg == 0x03, "window: the messages of a window that comes up are not SHOWWINDOW ACTIVATEAPP ACTIVATE SETFOCUS SIZE(320x200) MOVE");
    expect(usr::focus() == H && usr::isWindow(H) && usr::procOf(H) == 0x401000, "window: focus / class proc of the new window");
    int32_t r[4]; usr::getRect(H, r, true); expect(r[2] == 320 && r[3] == 200, "window: client rect");
}
void keyMessagesCase() {
    drain();
    const int a = sdl.GetScancodeFromName("A"), lctrl = sdl.GetScancodeFromName("Left Ctrl"), left = sdl.GetScancodeFromName("Left");
    push(Event(0x300).put<int32_t>(16, a)); push(Event(0x301).put<int32_t>(16, a));
    push(Event(0x300).put<int32_t>(16, lctrl)); push(Event(0x300).put<int32_t>(16, left)); push(Event(0x301).put<int32_t>(16, left)); push(Event(0x301).put<int32_t>(16, lctrl));
    pump();
    const auto v = drain();
    std::printf("keys messages:"); for (const auto& m : v) std::printf(" %X(%X,%08X)", m.msg, m.wp, m.lp); std::printf("\n");
    const bool ok = v.size() == 6 && v[0].msg == 0x100 && v[0].wp == 'A' && v[0].lp == 0x001E0001u && v[1].msg == 0x101 && v[1].wp == 'A' && v[1].lp == 0xC01E0001u &&
                    v[2].msg == 0x100 && v[2].wp == 0x11 && v[3].msg == 0x100 && v[3].wp == 0x25 && v[3].lp == (0x01000000u | (0x4Bu << 16) | 1u) && v[4].msg == 0x101 && v[5].wp == 0x11;
    expect(ok, "keys messages: WM_KEYDOWN/UP of A, Ctrl (generic VK 0x11) and Left (extended bit 24) are not as Windows gives them");
    push(Event(0x300).put<int32_t>(16, lctrl)); pump();
    expect((usr::keyState(0x11) & 0x80) && (usr::keyState(0xA2) & 0x80) && !(usr::keyState(0x41) & 0x80), "keys messages: GetKeyState of Ctrl while it is down");
    push(Event(0x301).put<int32_t>(16, lctrl)); pump(); expect(!(usr::keyState(0x11) & 0x80), "keys messages: GetKeyState of Ctrl after it is let go"); drain();
    const int lalt = sdl.GetScancodeFromName("Left Alt");
    push(Event(0x300).put<int32_t>(16, lalt)); push(Event(0x300).put<int32_t>(16, a)); push(Event(0x301).put<int32_t>(16, a)); push(Event(0x301).put<int32_t>(16, lalt)); pump();
    const auto w = drain(); const bool sys = w.size() == 4 && w[0].msg == 0x104 && w[0].wp == 0x12 && w[1].msg == 0x104 && w[2].msg == 0x105 && w[3].msg == 0x105;
    std::printf("alt: messages%s\n", names(w).c_str()); expect(sys, "keys messages: Alt held must give WM_SYSKEYDOWN / WM_SYSKEYUP");
    // every key of the table that has a DIK has a virtual key too (the game's UI reads VKs for its key names)
    std::ifstream f(inputDir + "/input_keys.tsv"); std::string l; int noVk = 0; std::string which;
    while (std::getline(f, l)) { if (l.empty() || l[0] == '#') continue; const std::string name = l.substr(0, l.find('\t')); const int sc = name.rfind("sc:", 0) == 0 ? std::stoi(name.substr(3)) : sdl.GetScancodeFromName(name.c_str()); if (sc > 0 && !usr::vkOf(sc)) { ++noVk; which += " " + name; } }
    std::printf("keys messages: %d keys without a virtual key:%s\n", noVk, which.empty() ? " none" : which.c_str());
    expect(noVk == 0, "keys messages: " + std::to_string(noVk) + " keys have no virtual key");
}
void keyNamesCase() {                                                 // GetKeyNameTextA = the Windows names (US layout), for every key of the table: the Controls menu shows them
    const auto dik = readDik(inputDir + "/dik.tsv");
    std::map<int, std::string> gold; { std::ifstream f(inputDir + "/../../../imports/linux/winkeynames.tsv"); std::string l; while (std::getline(f, l)) { const size_t t = l.find('\t'); if (t != std::string::npos) { if (!l.empty() && l.back() == 0x0D) l.pop_back(); gold[std::stoi(l.substr(0, t), nullptr, 16)] = l.substr(t + 1); } } }
    expect(gold.size() > 100, "key names: winkeynames.tsv not found or short");
    std::ifstream f(inputDir + "/input_keys.tsv"); std::string l; int n = 0, wrong = 0; std::string shown;
    while (std::getline(f, l)) {
        if (l.empty() || l[0] == '#') continue; const std::string want = l.substr(l.find('\t') + 1); const auto d = dik.find(want); if (d == dik.end() || !gold.count(d->second)) continue;
        const int v = d->second; const std::string got = usr::keyName(((v & 0x7F) << 16) | ((v & 0x80) << 17)); ++n;
        if (got != gold[v]) { ++wrong; if (shown.size() < 160) shown += " " + want + "=\"" + got + "\"(want \"" + gold[v] + "\")"; }
    }
    const auto nm = [](int v) { return usr::keyName(((v & 0x7F) << 16) | ((v & 0x80) << 17)); };
    std::printf("key names: %d keys against the Windows list, %d wrong%s; Esc \"%s\", Ctrl \"%s\", Right Ctrl \"%s\", Num 5 \"%s\", Page Up \"%s\", keypad = \"%s\" (VK %02X)\n", n, wrong, shown.c_str(), nm(0x01).c_str(), nm(0x1D).c_str(), nm(0x9D).c_str(), nm(0x4C).c_str(), nm(0xC9).c_str(), nm(0x8D).c_str(), usr::vkOf(103));
    expect(n >= 95 && wrong == 0, "key names: " + std::to_string(wrong) + " names differ from Windows:" + shown);
    expect(nm(0x01) == "Esc" && nm(0x1D) == "Ctrl" && nm(0x9D) == "Right Ctrl" && nm(0x4C) == "Num 5" && nm(0xC9) == "Page Up", "key names: Esc / Ctrl / Right Ctrl / Num 5 / Page Up are not the Windows names");
    expect(usr::vkOf(103) == 0x92, "key names: keypad = has no virtual key (VK_OEM_NEC_EQUAL 0x92)");
}
void textCase() {
    drain();
    // a typed name as SDL gives it: KEYDOWN, TEXTINPUT, KEYUP per letter; Enter has a key only (TranslateMessage makes its WM_CHAR); "é" comes as UTF-8
    const char* name = "Ann"; std::string typed;
    for (const char* p = name; *p; ++p) {
        const int sc = sdl.GetScancodeFromName(std::string(1, *p >= 'a' ? char(*p - 32) : *p).c_str());
        push(Event(0x300).put<int32_t>(16, sc)); Event t(0x303); t.b[12] = static_cast<uint8_t>(*p); push(t); push(Event(0x301).put<int32_t>(16, sc));
    }
    Event e(0x303); std::memcpy(e.b + 12, "\xC3\xA9", 3); push(e);
    const int ret = sdl.GetScancodeFromName("Return"), bs = sdl.GetScancodeFromName("Backspace");
    push(Event(0x300).put<int32_t>(16, bs)); push(Event(0x301).put<int32_t>(16, bs)); push(Event(0x300).put<int32_t>(16, ret)); push(Event(0x301).put<int32_t>(16, ret));
    pump();
    // the guest's loop: PeekMessage, TranslateMessage (queues WM_CHAR for Enter / Back), DispatchMessage; the WM_CHARs it sees in order
    usr::Msg m; std::string chars;
    while (usr::peek(m, 0, 0, 0, true)) { if (m.msg == usr::WM_CHAR_) { char b[8]; std::snprintf(b, sizeof b, "%02X ", m.wp); chars += b; } usr::translate(m); }
    std::printf("text: WM_CHAR of typed \"Ann\", e-acute, Backspace, Enter: %s\n", chars.c_str());
    expect(chars == "41 6E 6E E9 08 0D ", "text: WM_CHAR of the typed name is not 41 6E 6E E9 08 0D (got " + chars + ")");
}
void mouseMessagesCase() {
    drain();
    push(Event(0x400).put<int32_t>(20, 100).put<int32_t>(24, 50).put<int32_t>(28, 3).put<int32_t>(32, 2));
    push(Event(0x401).put<uint8_t>(16, 1).put<int32_t>(20, 100).put<int32_t>(24, 50)); push(Event(0x402).put<uint8_t>(16, 1).put<int32_t>(20, 100).put<int32_t>(24, 50));
    push(Event(0x401).put<uint8_t>(16, 3)); push(Event(0x403).put<int32_t>(20, 2));
    pump(); const auto v = drain();
    std::printf("mouse messages:"); for (const auto& m : v) std::printf(" %X(%X,%08X)", m.msg, m.wp, m.lp); std::printf("\n");
    const bool ok = v.size() == 5 && v[0].msg == 0x200 && v[0].lp == (50u << 16 | 100u) && v[1].msg == 0x201 && (v[1].wp & 1) && v[2].msg == 0x202 && v[3].msg == 0x204 && (v[3].wp & 2) && v[4].msg == 0x20A && (v[4].wp >> 16) == 240;
    expect(ok, "mouse messages: WM_MOUSEMOVE (x, y in lParam), WM_LBUTTONDOWN/UP, WM_RBUTTONDOWN (MK_ flags), WM_MOUSEWHEEL (240 in the high word) wrong");
    push(Event(0x402).put<uint8_t>(16, 3)); pump(); drain();
}
void lifeCase() {
    drain();
    push(Event(0x200).put<uint8_t>(12, 14)); pump();                         // SDL_WINDOWEVENT_CLOSE
    push(Event(0x100)); pump();                                              // SDL_QUIT
    usr::postQuit(7);
    const auto v = drain(); std::printf("life: close, quit, PostQuitMessage(7):%s\n", names(v).c_str());
    expect(v.size() == 3 && v[0].msg == 0x10 && v[1].msg == 0x10 && v[2].msg == 0x12 && v[2].wp == 7, "life: window close / SDL quit must give WM_CLOSE, and PostQuitMessage a WM_QUIT with its code after the others");
    push(Event(0x200).put<uint8_t>(12, 6).put<int32_t>(16, 640).put<int32_t>(20, 360)); pump();   // SIZE_CHANGED
    const auto s = drain(); int32_t r[4]; usr::getRect(H, r, true);
    expect(s.size() == 1 && s[0].msg == 5 && s[0].lp == (360u << 16 | 640u) && r[2] == 640 && r[3] == 360, "life: a resize must give WM_SIZE and a new client rect");
    usr::setPos(H, 0, 0, 320, 200, false, true); drain();
}
void grabCase() {
    drain(); native::input::focus(true);
    usr::clip(true);
    expect(!usr::grab().wanted, "grab: wanted while the cursor is still shown");
    const int n = usr::showCursor(false);                                    // the game hides the cursor (count -1)
    const auto g = usr::grab();
    std::printf("grab: cursor count %d, wanted %d applied %d relative(SDL) %d\n", n, g.wanted, g.applied, g.relative);
    expect(n == -1 && g.wanted && g.applied, "grab: hidden cursor + clip + in front must grab the mouse");
    push(Event(0x200).put<uint8_t>(12, 13)); pump();                         // FOCUS_LOST
    uint8_t keysNow[256]; native::input::take(0, keysNow, 256);
    const auto lost = usr::grab(); const auto v = drain();
    std::printf("grab: focus lost: wanted %d applied %d relative(SDL) %d; messages%s\n", lost.wanted, lost.applied, lost.relative, names(v).c_str());
    expect(!lost.wanted && !lost.applied && !lost.relative, "grab: focus lost must release the grab (and relative mode)");
    expect(v.size() == 3 && v[0].msg == 0x08 && v[1].msg == 0x06 && v[1].wp == 0 && v[2].msg == 0x1C && v[2].wp == 0 && usr::focus() == 0, "grab: focus lost must give WM_KILLFOCUS, WM_ACTIVATE(inactive), WM_ACTIVATEAPP(0)");
    push(Event(0x200).put<uint8_t>(12, 12)); pump();                         // FOCUS_GAINED
    const auto back = usr::grab(); const auto w = drain();
    expect(back.wanted && back.applied && usr::focus() == H, "grab: back in front the grab must come back");
    expect(w.size() == 3 && w[0].msg == 0x1C && w[0].wp == 1 && w[1].msg == 0x06 && w[2].msg == 0x07, "grab: focus gained must give WM_ACTIVATEAPP(1), WM_ACTIVATE, WM_SETFOCUS");
    expect(usr::showCursor(true) == 0 && !usr::grab().applied, "grab: showing the cursor again must release the grab");
    usr::clip(false);
}
void focusKeysCase() {                                                     // keys held while the focus goes: GetKeyState and DirectInput both lift them
    drain();
    const int d = sdl.GetScancodeFromName("D");
    push(Event(0x300).put<int32_t>(16, d)); pump(); uint8_t s[256]; native::input::take(0, s, 256);
    const bool before = (usr::keyState('D') & 0x80) && s[0x20] == 0x80;
    push(Event(0x200).put<uint8_t>(12, 13)); pump(); native::input::take(0, s, 256);
    const bool after = !(usr::keyState('D') & 0x80) && s[0x20] == 0;
    push(Event(0x300).put<int32_t>(16, sdl.GetScancodeFromName("E"))); pump(); const bool ignored = !(usr::keyState('E') & 0x80);
    push(Event(0x200).put<uint8_t>(12, 12)); push(Event(0x301).put<int32_t>(16, d)); pump(); drain();
    std::printf("focus keys: D down %s; focus lost: lifted %s, new key ignored %s\n", before ? "yes" : "no", after ? "yes" : "no", ignored ? "yes" : "no");
    expect(before && after && ignored, "focus keys: keys must go up (GetKeyState and DirectInput) when the focus is lost, and new ones must not count");
}
// ---- lxparity: what a player on another desktop, keyboard or language met
template <class F> F sym(const char* n) { return reinterpret_cast<F>(dlsym(RTLD_DEFAULT, n)); }
uint32_t sdlFlags(uint32_t h) { static const auto f = sym<uint32_t (*)(void*)>("SDL_GetWindowFlags"); return f ? f(usr::sdlWindow(h)) : 0; }
void fullScreenCase() {                                                    // the exe's own order of calls (0xBECEE0, 0xCE1840, 0xBED3F3) on a second window
    drain(); const int W = usr::metric(0), Hh = usr::metric(1); const auto isFull = [](uint32_t h) { return (sdlFlags(h) & 0x1001) == 0x1001; };
    const uint32_t w = usr::createWindow("bsptest", "full", usr::WS_CAPTION_, 0, 0, 0, W / 2, Hh / 2, 0, 0); int32_t r[4];
    expect(w && !isFull(w), "full screen: a window with a frame must not be full screen");
    usr::setLong(w, -16, 0x80000000u); usr::setPos(w, 0, 0, W, Hh, true, true); usr::show(w, true); usr::getRect(w, r, true);
    expect(isFull(w) && r[2] == W && r[3] == Hh, "full screen: a window without a frame over the whole screen (the exe's windowed mode) must get SDL's full screen state, or the panels of the desktop lie over it");
    usr::setPos(w, 10, 10, W / 2, Hh / 2, true, true); usr::getRect(w, r, true);
    expect(!isFull(w) && r[2] == W / 2, "full screen: a smaller place must leave it");
    usr::cover(w); drain();                                                // a full screen device with a smaller picture
    usr::setPos(w, 0, 0, W / 2, Hh / 2, true, true); usr::getRect(w, r, true);
    expect(isFull(w) && r[2] == W && r[3] == Hh, "full screen: SetWindowPos with the size of the picture (every activation) must not shrink the window of a full screen device");
    for (const auto& m : drain()) expect(m.hwnd != w || m.msg != usr::WM_SIZE_, "full screen: WM_SIZE without a change");
    usr::setPos(w, 0, 0, W, Hh, true, true); expect(isFull(w), "full screen: back to the exe's windowed mode");   // the device is windowed again: the place counts again
    usr::setPos(w, 0, 0, W / 2, Hh / 2, true, true); expect(!isFull(w), "full screen: after the device is windowed again a smaller place must count");
    usr::cover(w); usr::setLong(w, -16, usr::WS_CAPTION_); expect(!isFull(w), "full screen: a frame must leave it");
    const auto hint = sym<const char* (*)(const char*)>("SDL_GetHint"); const char* v = hint ? hint("SDL_VIDEO_MINIMIZE_ON_FOCUS_LOSS") : nullptr;
    expect(v && !std::strcmp(v, "0"), "full screen: the window must stay when it loses the focus, as on Windows");
    usr::destroyWindow(w); usr::setFocus(H); drain();
    int32_t d[4] = {-1, -1, -1, -1}, c[4] = {-1, -1, -1, -1}; const bool ok = usr::getRect(usr::kDesktop, d, false) && usr::getRect(usr::kDesktop, c, true);
    expect(ok && !d[0] && !d[1] && d[2] == W && d[3] == Hh && !std::memcmp(d, c, sizeof d), "full screen: the desktop window must have the size of the screen (the exe divides by it)");
    std::printf("full screen: screen %d x %d, desktop window %d x %d\n", W, Hh, d[2], d[3]);
}
void awayCase() {                                                          // another program in front; the exe calls SetFocus from its WM_SIZE (0xBED557)
    drain(); usr::clip(true); usr::showCursor(false);
    push(Event(0x200).put<uint8_t>(12, 13)); pump(); drain();
    usr::setFocus(H); const auto g = usr::grab();
    expect(!g.wanted && !g.applied && usr::focus() == 0, "away: SetFocus while another program is in front must not take the mouse or the focus");
    push(Event(0x200).put<uint8_t>(12, 12)); pump(); const auto v = drain(); bool told = false; for (const auto& m : v) told |= m.msg == usr::WM_ACTIVATE_ && m.wp == 1;
    std::printf("away: back in front:%s\n", names(v).c_str());
    expect(told, "away: back in front the game must hear WM_ACTIVATE(1), or it stays paused and silent");
    push(Event(0x200).put<uint8_t>(12, 7)); push(Event(0x200).put<uint8_t>(12, 9)); pump(); const auto z = drain();
    std::printf("away: minimised, restored:"); for (const auto& m : z) std::printf(" %X(%X,%08X)", m.msg, m.wp, m.lp); std::printf("\n");
    expect(z.size() == 2 && z[0].msg == 5 && z[0].wp == 1 && z[1].msg == 5 && z[1].wp == 0 && z[1].lp == (200u << 16 | 320u), "away: minimised / restored must give WM_SIZE 1 and WM_SIZE 0 with the size");
    // Win, Alt+Tab: the mouse is let go before the desktop acts, and taken again when it didn't
    const int win = sdl.GetScancodeFromName("Left GUI"), alt = sdl.GetScancodeFromName("Left Alt"), tab = sdl.GetScancodeFromName("Tab");
    expect(usr::grab().applied, "release keys: the mouse is held before");
    push(Event(0x300).put<int32_t>(16, win)); pump(); expect(!usr::grab().applied, "release keys: the Windows key must let the mouse go");
    push(Event(0x301).put<int32_t>(16, win)); pump(); struct timespec t{0, 300000000}; nanosleep(&t, nullptr); pump(); expect(usr::grab().applied, "release keys: the mouse must be held again after the key");
    push(Event(0x300).put<int32_t>(16, alt)); pump(); expect(usr::grab().applied, "release keys: Alt alone is a game key"); push(Event(0x300).put<int32_t>(16, tab)); pump(); expect(!usr::grab().applied, "release keys: Alt+Tab must let the mouse go");
    push(Event(0x301).put<int32_t>(16, tab)); push(Event(0x301).put<int32_t>(16, alt)); pump(); nanosleep(&t, nullptr); pump(); expect(usr::grab().applied, "release keys: held again after Alt+Tab without a change");
    usr::showCursor(true); usr::clip(false); drain();
}
int azerty(int sc) { return sc == 20 ? 'a' : sc == 4 ? 'q' : sc == 51 ? 'm' : sc == 31 ? 0xE9 : sc == 47 ? 0x40000000 : sc == 48 ? 0x0444 : sc - 4 + 'a'; }
void otherKeyboardsCase() {
    drain(); const auto nm = [](int v) { return usr::keyName(((v & 0x7F) << 16) | ((v & 0x80) << 17)); };
    usr::setKeymap(azerty);
    std::printf("layout: DIK_Q \"%s\", DIK_A \"%s\", DIK_SEMICOLON \"%s\", Num 7 \"%s\"\n", nm(0x10).c_str(), nm(0x1E).c_str(), nm(0x27).c_str(), nm(0x47).c_str());
    expect(nm(0x10) == "A" && nm(0x1E) == "Q" && nm(0x27) == "M" && nm(0x03) == "\xC9", "layout: the names of the letter keys must be those of the player's keyboard (AZERTY)");
    expect(nm(0x1A) == "[" && nm(0x1B) == "]" && nm(0x47) == "Num 7" && nm(0x1D) == "Ctrl", "layout: dead keys, letters outside Windows-1252 and the named keys keep the Windows names");
    usr::setKeymap(nullptr);
    const int alt = sdl.GetScancodeFromName("Left Alt"), k8 = sdl.GetScancodeFromName("Keypad 8"); push(Event(0x300).put<int32_t>(16, alt)); pump();
    expect(usr::keyStateShort(0xA4) < 0 && usr::keyStateShort(0xA5) == 0, "GetKeyState: a key that is down must be below 0 (the exe tests the sign of Alt at 0x68C685)");
    push(Event(0x301).put<int32_t>(16, alt)); pump(); expect(usr::keyStateShort(0xA4) == 0, "GetKeyState: Alt let go"); drain();
    push(Event(0x300).put<int32_t>(16, k8).put<uint16_t>(24, 0x1000)); push(Event(0x301).put<int32_t>(16, k8).put<uint16_t>(24, 0x1000)); push(Event(0x300).put<int32_t>(16, k8)); push(Event(0x301).put<int32_t>(16, k8)); pump();
    const auto v = drain(); expect(v.size() == 4 && v[0].wp == 0x68 && v[2].wp == 0x26 && v[2].lp == 0x00480001u, "keypad: 8 must be VK_NUMPAD8 with NumLock and VK_UP without");
    // text input only while the exe has a text field open: SDL hands the letters to an input method (ibus, fcitx) first, and the game would not get W A S D
    const auto state = sym<uint8_t (*)(uint32_t, int)>("SDL_EventState"); const auto on = [&] { return state && state(0x303, -1) == 1; };
    expect(!on(), "text input: must be off while no text field is open"); usr::textMode(true); expect(on(), "text input: must be on with a text field"); usr::textMode(false); expect(!on(), "text input: off again");
    usr::textOwn(true); usr::textMode(false); expect(on(), "text input: must stay on for our own screen (the profile name) whatever the exe has"); usr::textOwn(false); expect(!on(), "text input: off after our own screen");
    Event e(0x303); std::memcpy(e.b + 12, "\xE2\x80\x99\xC5\xA1\xC6\xB0", 8); push(e); pump(); std::string got; for (const auto& m : drain()) got += hex(m.wp) + " ";
    expect(got == "92 9A 3F ", "text: Windows-1252 of the quote and s-caron (92 9A), '?' for a letter it does not have; got " + got);
}
struct Rumble { void* ctl; int lo, hi; int n; } last{nullptr, -1, -1, 0};
void rumbleCase() {
    native::input::setPadOpen([](int i) -> void* { return reinterpret_cast<void*>(0x1000 + i); }, [](void* c) { return static_cast<int>(reinterpret_cast<uintptr_t>(c) - 0x1000); });
    native::input::setRumble([](void* c, uint16_t lo, uint16_t hi) { last = {c, lo, hi, last.n + 1}; });
    uint16_t vib[2] = {40000, 1000};
    expect(usr::padSet(0, vib) == native::input::kNotConnected, "rumble: slot 0 answered before any pad");
    push(Event(0x653).put<int32_t>(8, 5)); pump();
    expect(usr::padSet(0, vib) == 0 && last.ctl == reinterpret_cast<void*>(0x1005) && last.lo == 40000 && last.hi == 1000, "rumble: XInputSetState(0, 40000, 1000) must reach SDL_GameControllerRumble(controller, 40000, 1000)");
    expect(usr::padSet(1, vib) == native::input::kNotConnected, "rumble: slot 1 not connected");
    native::input::padEnable(false);
    expect(!last.lo && !last.hi, "disable must stop both motors");
    const int stopped = last.n;
    uint16_t pending[2] = {17, 23};
    expect(usr::padSet(0, pending) == 0 && last.n == stopped, "disabled vibration stays pending");
    native::input::padEnable(true);
    expect(last.lo == 17 && last.hi == 23, "enable restores latest vibration");
    const int before = last.n;
    push(Event(0x200).put<uint8_t>(12, 13)); pump();
    expect(last.n == before + 1 && last.lo == 0 && last.hi == 0, "rumble: the motors must stop when the window loses the focus");
    push(Event(0x200).put<uint8_t>(12, 12)); pump(); drain();
    std::printf("rumble: last call controller %p low %d high %d, %d calls\n", last.ctl, last.lo, last.hi, last.n);
    native::input::setRumble(nullptr); push(Event(0x654).put<int32_t>(8, 5)); pump();
}
}  // namespace

// two monitors (two_monitors.c, input_run.sh): the portrait one lies at 0,0, the main one 1280x720 at 720,193. L20.13 gave SDL the guest's 0,0 as it was
int monitorsMain(int want) {
    const auto place = [](uint32_t h, int* r) { static const auto p = sym<void (*)(void*, int*, int*)>("SDL_GetWindowPosition"), s = sym<void (*)(void*, int*, int*)>("SDL_GetWindowSize"); usr::pump(); p(usr::sdlWindow(h), r, r + 1); s(usr::sdlWindow(h), r + 2, r + 3); };
    const int mon[2][4] = {{720, 193, 1280, 720}, {0, 0, 720, 1152}}; const int* m = mon[want == 1]; const int any = static_cast<int>(0x80000000);
    const auto in = [&](const int* r) { return r[0] >= m[0] && r[1] >= m[1] && r[0] + r[2] <= m[0] + m[2] && r[1] + r[3] <= m[1] + m[3]; };
    std::printf("%s\n", usr::monitorText().c_str()); usr::registerClass("BSPTest", 0x401000, 0);
    expect(usr::metric(0) == m[2] && usr::metric(1) == m[3], "monitors: the screen's size must be that of the chosen monitor");
    int r[4]; const auto show = [&](const char* s) { std::printf("%s: %d x %d at %d,%d\n", s, r[2], r[3], r[0], r[1]); };
    const uint32_t a = usr::createWindow("bsptest", "anywhere", usr::WS_VISIBLE_ | usr::WS_CAPTION_, 0, any, any, 640, 480, 0, 0); place(a, r); show("no place asked"); expect(in(r), "monitors: a window without a place must come up on the chosen monitor"); usr::destroyWindow(a);
    const uint32_t w = usr::createWindow("bsptest", "game", usr::WS_CAPTION_, 0, 0, 0, 640, 480, 0, 0); usr::show(w, true); place(w, r); show("window at 0,0"); expect(r[0] == m[0] && r[1] == m[1], "monitors: 0,0 of the game is the corner of the chosen monitor");
    usr::setLong(w, -16, 0x80000000u); usr::setPos(w, 0, 0, m[2], m[3], true, true); place(w, r); show("full screen"); expect(r[0] == m[0] && r[1] == m[1] && r[2] == m[2] && r[3] == m[3], "monitors: full screen must fill the chosen monitor");
    usr::setPos(w, 10, 10, 640, 480, true, true); place(w, r); show("window again"); expect(r[0] == m[0] + 10 && r[1] == m[1] + 10, "monitors: out of full screen on the same monitor");
    usr::setPos(w, 0, 0, m[2], m[3], true, true); place(w, r); show("full screen again"); expect(r[0] == m[0] && r[1] == m[1] && r[2] == m[2], "monitors: back into full screen on the same monitor");
    std::printf("INPUT MONITORS %s\n", bad.empty() ? "PASS" : ("FAIL: " + bad).c_str()); usr::shutdown(); return bad.empty() ? 0 : 1;
}

int main(int argc, char** argv) {
    const bool expectFail = argc > 1 && std::string(argv[1]) == "--expect-fail";
    std::string dir = argv[0]; dir = dir.find('/') == std::string::npos ? "." : dir.substr(0, dir.rfind('/'));
    if (const char* d = std::getenv("INPUT_DATA")) dir = d;
    inputDir = dir;
    std::string why;
    usr::Options o; if (argc > 2 && std::string(argv[1]) == "--monitors") o.monitor = std::atoi(argv[2]);
    o.vulkan = false;                                       // no card in this test: a plain X11 window
    if (!usr::init(o, why)) { std::printf("INPUT INFRA: no SDL (%s); run under xvfb-run\n", why.c_str()); return 2; }
    if (argc > 2 && std::string(argv[1]) == "--monitors") return monitorsMain(o.monitor);
    usr::registerClass("BSPTest", 0x401000, 0);
    H = usr::createWindow("bsptest", "input_test", usr::WS_VISIBLE_, 0, static_cast<int>(0x80000000), static_cast<int>(0x80000000), 320, 200, 0, 0);
    if (!H) { std::printf("INPUT INFRA: no window (%s)\n", why.c_str()); return 2; }
    std::printf("platform sdl2 %s; plant %s\n", usr::driver(), std::getenv("NATIVE_INPUT_PLANT") ? std::getenv("NATIVE_INPUT_PLANT") : "none");
    pump();                                                                // the window's own first events
    windowCase(); keysCase(dir); mouseCase(); padsCase(); focusCase(); keyMessagesCase(); keyNamesCase(); textCase(); mouseMessagesCase(); lifeCase(); grabCase(); focusKeysCase(); fullScreenCase(); awayCase(); otherKeyboardsCase(); rumbleCase();
    std::printf("input events taken: %d, checks %d\n", native::input::events(), checks);
    std::printf("INPUT %s\n", bad.empty() ? "PASS" : ("FAIL: " + bad).c_str());
    usr::shutdown();
    if (expectFail) { std::printf("INPUT PLANT %s\n", bad.empty() ? "MISSED" : "CAUGHT"); return bad.empty() ? 1 : 0; }
    return bad.empty() ? 0 : 1;
}
