// native_input.cpp - see native_input.h (plan step P2). The latches, the mouse sums and the "only in front" rule are those of
// src/x64/imports/imp_live.cpp (Windows x64 player), so the game sees the same DirectInput / XInput answers on both systems.
#include "native_input.h"
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace native::input {
namespace {
// SDL_Scancode (USB HID usage) -> DIK_* (dinput.h). Every key the game can bind; others give 0 (DirectInput has none either).
struct Pair { int sdl; uint8_t dik; };
constexpr Pair kKeys[] = {
    {4, 0x1E}, {5, 0x30}, {6, 0x2E}, {7, 0x20}, {8, 0x12}, {9, 0x21}, {10, 0x22}, {11, 0x23}, {12, 0x17}, {13, 0x24}, {14, 0x25}, {15, 0x26}, {16, 0x32},   // A..M
    {17, 0x31}, {18, 0x18}, {19, 0x19}, {20, 0x10}, {21, 0x13}, {22, 0x1F}, {23, 0x14}, {24, 0x16}, {25, 0x2F}, {26, 0x11}, {27, 0x2D}, {28, 0x15}, {29, 0x2C},   // N..Z
    {30, 0x02}, {31, 0x03}, {32, 0x04}, {33, 0x05}, {34, 0x06}, {35, 0x07}, {36, 0x08}, {37, 0x09}, {38, 0x0A}, {39, 0x0B},   // 1..9, 0
    {40, 0x1C}, {41, 0x01}, {42, 0x0E}, {43, 0x0F}, {44, 0x39}, {45, 0x0C}, {46, 0x0D}, {47, 0x1A}, {48, 0x1B}, {49, 0x2B}, {50, 0x2B},   // Return Escape Backspace Tab Space - = [ ] \ NonUS#
    {51, 0x27}, {52, 0x28}, {53, 0x29}, {54, 0x33}, {55, 0x34}, {56, 0x35}, {57, 0x3A},   // ; ' ` , . / CapsLock
    {58, 0x3B}, {59, 0x3C}, {60, 0x3D}, {61, 0x3E}, {62, 0x3F}, {63, 0x40}, {64, 0x41}, {65, 0x42}, {66, 0x43}, {67, 0x44}, {68, 0x57}, {69, 0x58},   // F1..F12
    {70, 0xB7}, {71, 0x46}, {72, 0xC5}, {73, 0xD2}, {74, 0xC7}, {75, 0xC9}, {76, 0xD3}, {77, 0xCF}, {78, 0xD1},   // PrintScreen(SysRq) ScrollLock Pause Insert Home PageUp Delete End PageDown
    {79, 0xCD}, {80, 0xCB}, {81, 0xD0}, {82, 0xC8},   // Right Left Down Up
    {83, 0x45}, {84, 0xB5}, {85, 0x37}, {86, 0x4A}, {87, 0x4E}, {88, 0x9C},   // NumLock, keypad / * - + Enter
    {89, 0x4F}, {90, 0x50}, {91, 0x51}, {92, 0x4B}, {93, 0x4C}, {94, 0x4D}, {95, 0x47}, {96, 0x48}, {97, 0x49}, {98, 0x52}, {99, 0x53},   // keypad 1..9, 0, .
    {100, 0x56}, {101, 0xDD}, {103, 0x8D}, {104, 0x64}, {105, 0x65}, {106, 0x66},   // NonUS\ (OEM_102), Application, keypad =, F13..F15
    {133, 0x7E}, {135, 0x73}, {136, 0x70}, {137, 0x7D}, {138, 0x79}, {139, 0x7B},   // Brazilian keypad . and / \\ ? key (ABNT C2, C1), Japanese Kana, Yen, Convert, NonConvert
    {127, 0xA0}, {262, 0xA0}, {128, 0xB0}, {129, 0xAE}, {258, 0x99}, {259, 0x90}, {260, 0xA4}, {261, 0xA2}, {263, 0xED}, {265, 0xEC}, {266, 0xA1}, {267, 0xEB},   // Mute (two SDL numbers), volume, next, previous, stop, play, media, mail, calculator, computer
    {268, 0xE5}, {269, 0xB2}, {270, 0xEA}, {271, 0xE9}, {272, 0xE8}, {273, 0xE7}, {274, 0xE6}, {282, 0xDF},   // browser search, home, back, forward, stop, refresh, favorites; sleep
    {224, 0x1D}, {225, 0x2A}, {226, 0x38}, {227, 0xDB}, {228, 0x9D}, {229, 0x36}, {230, 0xB8}, {231, 0xDC},   // LCtrl LShift LAlt LGUI RCtrl RShift RAlt RGUI
};
struct Table { uint8_t dik[512] = {}; Table() { for (const Pair& p : kKeys) dik[p.sdl] = p.dik; const char* plant = std::getenv("NATIVE_INPUT_PLANT"); if (plant && std::strcmp(plant, "key") == 0) dik[26] = 0x10; } };
const Table& table() { static const Table t; return t; }

// cur = the key now, rep = what the last poll told the game, n = changes the game has not seen yet (at most 4): imp_live.cpp's Latch
struct Latch {
    bool cur = false, rep = false; uint8_t n = 0;
    void set(bool d) { if (d != cur) { cur = d; n = n < 4 ? n + 1 : 3; } }
    bool take() { if (n) { rep = !rep; --n; } return rep; }
    void idle() { rep = false; n = cur ? 1 : 0; }
};
struct Pad { bool on = false; int instance = -1; void* ctl = nullptr; uint16_t lo = 0, hi = 0; uint32_t packet = 0; uint16_t buttons = 0; uint8_t lt = 0, rt = 0; int16_t lx = 0, ly = 0, rx = 0, ry = 0; };
std::mutex mx; Latch keys[256], btns[8]; int32_t mx_ = 0, my_ = 0, wheel_ = 0; bool front = true; int taken = 0; Pad pads[4];
PadOpen padOpen = nullptr; int (*padInstance)(void*) = nullptr; RumbleFn rumble = nullptr; bool held = false, padEnabled = true;

void active(bool on) {                                                     // lock held. Going away lifts everything
    if (on == front) return;
    front = on; if (on) return;
    if (rumble) for (Pad& p : pads) if (p.on && p.ctl && (p.lo || p.hi)) rumble(p.ctl, 0, 0);   // the motors stop with the window
    for (Latch& k : keys) k.set(false);
    for (Latch& k : btns) k.set(false);
}
int16_t flip(int16_t v) { return v == -32768 ? 32767 : static_cast<int16_t>(-v); }   // SDL: down is +, XInput: up is +
uint8_t trigger(int16_t v) { return v <= 0 ? 0 : static_cast<uint8_t>(v * 255 / 32767); }
Pad* padOf(int instance) { for (Pad& p : pads) if (p.on && p.instance == instance) return &p; return nullptr; }
// SDL_GameControllerButton -> XINPUT_GAMEPAD_*
constexpr uint16_t kPadButtons[15] = {0x1000, 0x2000, 0x4000, 0x8000, 0x0020, 0x0000, 0x0010, 0x0040, 0x0080, 0x0100, 0x0200, 0x0001, 0x0002, 0x0004, 0x0008};

template <class T> T at(const uint8_t* e, int off) { T v; std::memcpy(&v, e + off, sizeof v); return v; }
}  // namespace

uint32_t dikOf(int sdlScancode) { return sdlScancode >= 0 && sdlScancode < 512 ? table().dik[sdlScancode] : 0; }
int buttonOf(int b) { switch (b) { case 1: return 0; case 3: return 1; case 2: return 2; case 4: return 3; case 5: return 4; default: return -1; } }   // left right middle X1 X2
void focus(bool inFront) { std::lock_guard<std::mutex> l(mx); active(inFront); }
void setPadOpen(PadOpen f, int (*instanceOf)(void*)) { padOpen = f; padInstance = instanceOf; }
void setRumble(RumbleFn f) { rumble = f; }
void padEnable(bool on) {
    std::lock_guard<std::mutex> l(mx);
    if (padEnabled == on) return;
    padEnabled = on;
    for (Pad& p : pads) if (p.on) {
        ++p.packet;
        if (rumble && p.ctl && (!on || (front && !held)))
            rumble(p.ctl, on ? p.lo : 0, on ? p.hi : 0);
    }
}
void hold(bool on) { std::lock_guard<std::mutex> l(mx); held = on; }
uint32_t padSet(uint32_t slot, const void* vib) {
    std::lock_guard<std::mutex> l(mx);
    if (slot > 3 || !pads[slot].on) return kNotConnected;
    Pad& p = pads[slot]; uint16_t v[2]; std::memcpy(v, vib, 4);
    p.lo = v[0]; p.hi = v[1];
    if (rumble && p.ctl && front && !held && padEnabled) rumble(p.ctl, p.lo, p.hi);
    return 0;
}
int events() { std::lock_guard<std::mutex> l(mx); return taken; }

bool feedSdlEvent(const void* event) {
    const uint8_t* e = static_cast<const uint8_t*>(event);
    const uint32_t type = at<uint32_t>(e, 0);
    std::lock_guard<std::mutex> l(mx);
    switch (type) {
    case 0x200: {                                                          // SDL_WINDOWEVENT: event byte at 12; 12 FOCUS_GAINED, 13 FOCUS_LOST
        const uint8_t what = e[12];
        if (what == 12) active(true); else if (what == 13) active(false);
        return false;
    }
    case 0x300: case 0x301: {                                              // SDL_KEYDOWN / UP: repeat byte at 13, keysym.scancode at 16
        if (e[13]) return true;                                            // a held key's repeats: DirectInput has no such thing
        const uint32_t k = dikOf(at<int32_t>(e, 16));
        if (front && k) { keys[k].set(type == 0x300); ++taken; }
        return true;
    }
    case 0x400:                                                            // SDL_MOUSEMOTION: xrel at 28, yrel at 32
        if (front) { mx_ += at<int32_t>(e, 28); my_ += at<int32_t>(e, 32); ++taken; }
        return true;
    case 0x401: case 0x402: {                                              // SDL_MOUSEBUTTONDOWN / UP: button byte at 16
        const int b = buttonOf(e[16]);
        if (front && b >= 0) { btns[b].set(type == 0x401); ++taken; }
        return true;
    }
    case 0x403: {                                                          // SDL_MOUSEWHEEL: y at 20, direction at 24 (1 = flipped)
        int32_t y = at<int32_t>(e, 20); if (at<uint32_t>(e, 24) == 1) y = -y;
        if (front) { wheel_ += 120 * y; ++taken; }
        return true;
    }
    case 0x650: {                                                          // SDL_CONTROLLERAXISMOTION: which at 8, axis byte at 12, value at 16
        Pad* p = padOf(at<int32_t>(e, 8)); if (!p) return true;
        const int16_t v = at<int16_t>(e, 16);
        switch (e[12]) { case 0: p->lx = v; break; case 1: p->ly = flip(v); break; case 2: p->rx = v; break; case 3: p->ry = flip(v); break; case 4: p->lt = trigger(v); break; case 5: p->rt = trigger(v); break; default: return true; }
        ++p->packet; ++taken;
        return true;
    }
    case 0x651: case 0x652: {                                              // SDL_CONTROLLERBUTTONDOWN / UP: which at 8, button byte at 12
        Pad* p = padOf(at<int32_t>(e, 8)); const uint8_t b = e[12];
        if (!p || b >= 15 || !kPadButtons[b]) return true;
        if (type == 0x651) p->buttons |= kPadButtons[b]; else p->buttons &= static_cast<uint16_t>(~kPadButtons[b]);
        ++p->packet; ++taken;
        return true;
    }
    case 0x653: {                                                          // SDL_CONTROLLERDEVICEADDED: which = device index
        const int index = at<int32_t>(e, 8);
        int instance = index; void* ctl = nullptr;
        if (padOpen) { ctl = padOpen(index); if (!ctl) return true; if (padInstance) instance = padInstance(ctl); }
        if (padOf(instance)) return true;
        for (Pad& p : pads) if (!p.on) { p = Pad{}; p.on = true; p.instance = instance; p.ctl = ctl; break; }
        return true;
    }
    case 0x654:                                                            // SDL_CONTROLLERDEVICEREMOVED: which = instance id
        if (Pad* p = padOf(at<int32_t>(e, 8))) *p = Pad{};
        return true;
    default: return false;
    }
}

bool take(int device, void* out, uint32_t bytes) {
    std::lock_guard<std::mutex> l(mx);
    const bool inFront = front && !held;
    uint8_t* o = static_cast<uint8_t*>(out); std::memset(o, 0, bytes);
    if (device == 0) {
        for (uint32_t i = 0; i < 256; ++i) { const bool d = inFront && keys[i].take(); if (!inFront) keys[i].idle(); if (i < bytes) o[i] = d ? 0x80 : 0; }
        return inFront;
    }
    if (bytes < 16) return false;
    if (inFront) { const int32_t v[3] = {mx_, my_, wheel_}; std::memcpy(o, v, sizeof v); }
    mx_ = my_ = wheel_ = 0;
    for (uint32_t i = 0; i < 8; ++i) { const bool d = inFront && btns[i].take(); if (!inFront) btns[i].idle(); if (12 + i < bytes) o[12 + i] = d ? 0x80 : 0; }
    return inFront;
}
uint32_t padGet(uint32_t slot, void* state) {
    std::lock_guard<std::mutex> l(mx);
    if (slot > 3 || !pads[slot].on) return kNotConnected;
    const Pad& p = pads[slot];
    uint8_t* s = static_cast<uint8_t*>(state);
    const bool hide = !front || held || !padEnabled;                                             // like imp_live.cpp's hold: a pad in the background reaches nobody
    const uint32_t packet = p.packet; const uint16_t buttons = hide ? 0 : p.buttons;
    const int16_t axes[4] = {hide ? int16_t(0) : p.lx, hide ? int16_t(0) : p.ly, hide ? int16_t(0) : p.rx, hide ? int16_t(0) : p.ry};
    std::memcpy(s, &packet, 4); std::memcpy(s + 4, &buttons, 2); s[6] = hide ? 0 : p.lt; s[7] = hide ? 0 : p.rt; std::memcpy(s + 8, axes, 8);
    return 0;
}
}  // namespace native::input

// for the boot (plan B1): the DirectInput and XInput answers, by C names
extern "C" bool bsp_native_di_state(int device, void* out, uint32_t bytes) { return native::input::take(device, out, bytes); }
extern "C" uint32_t bsp_native_pad_get(uint32_t slot, void* state) { return native::input::padGet(slot, state); }
extern "C" uint32_t bsp_native_pad_set(uint32_t slot, const void* vibration) { return native::input::padSet(slot, vibration); }
