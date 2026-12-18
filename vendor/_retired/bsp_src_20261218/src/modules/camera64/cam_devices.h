// cam_devices.h - one raw report of a device -> its state and what each control of it says (Panel): KeyboardStep, MouseStep, PadStep, StickStep.
// Reading the devices (DirectInput, XInput) stays outside.
#pragma once
#include "cam_mover.h"

namespace cam64 {

constexpr uint32_t kControls = 96;                // pads and sticks number their controls up to 0x5A
enum ReadResult : uint32_t { kReadNothing = 0, kReadLost = 1, kReadFailed = 2, kReadOk = 3 };   // no device, Poll() failed, GetDeviceState() failed, a report is there

inline void SetBit(uint32_t* bits, uint32_t i, bool on) { if (on) bits[i >> 5] |= 1u << (i & 31); else bits[i >> 5] &= ~(1u << (i & 31)); }
inline bool Bit(const uint32_t* bits, uint32_t i) { return (bits[i >> 5] >> (i & 31)) & 1u; }

struct Panel {                                    // the answers of one device
    float value[kControls] = {};
    uint32_t down[kControls / 32] = {};
    uint32_t relative[kControls / 32] = {};       // a control that counts from where it rested (only sticks have them)
    float Value(uint32_t c) const { return c < kControls ? value[c] : 0.0f; }
    bool Down(uint32_t c) const { return c < kControls && Bit(down, c); }
    bool Relative(uint32_t c) const { return c < kControls && Bit(relative, c); }
};

// ---- keyboard: control = DIK_ scan code
struct Keyboard {
    uint8_t now[256] = {}, before[256] = {};
    uint8_t raw[256] = {};
    uint32_t answered = 0;                        // the poll's result
    uint32_t down[8] = {};                        // of every key; its value is 1 or 0
};
struct KeyboardIn {
    uint32_t read = kReadOk;
    uint32_t blocked = 0;                         // the game must not see keys
    uint8_t report[256] = {};
};
inline float KeyValue(bool down) { return down ? 1.0f : 0.0f; }
template <class World> void KeyboardStep(Keyboard& k, const KeyboardIn& in, World&, Published&) {
    memset(k.raw, 0, sizeof k.raw);
    k.answered = in.read >= kReadFailed;                                      // the game does not look at the result of GetDeviceState
    if (k.answered) {
        for (int i = 0; i < 256; ++i) k.raw[i] = in.read == kReadOk && !in.blocked ? in.report[i] >> 7 : 0;
        memcpy(k.before, k.now, sizeof k.now);
        for (int i = 0; i < 256; ++i) k.now[i] = k.raw[i] != 0;
    }
    for (uint32_t i = 0; i < 256; ++i) SetBit(k.down, i, k.raw[i] != 0);
}

// ---- mouse: controls 0..7 buttons, 8 right, 9 down, 10 wheel
struct MouseReport { int32_t dx = 0, dy = 0, wheel = 0; uint8_t button[8] = {}; };   // DIMOUSESTATE2
struct Mouse {
    uint8_t now[256] = {}, before[256] = {};
    uint32_t valid = 0;
    MouseReport report;
    int32_t sum[3] = {};                          // all movement so far
    uint32_t owned = 0;                           // the device was asked for (SetCooperativeLevel)
    uint32_t swapped = 0;                         // left and right button changed in Windows
    float doubleClick = 0;                        // seconds
    uint32_t answered = 0;
    Panel panel;
};
struct MouseIn {
    uint32_t read = kReadOk;
    MouseReport report;
    uint32_t settingsChanged = 0;                 // Windows said its settings are new
    uint32_t swapButtons = 0, doubleClickMs = 500;
    uint32_t invertY = 0;
    float speed = 1;                              // percent
};
inline uint32_t MouseButton(const Mouse& m, uint32_t c) { return m.swapped && c <= 1 ? c ^ 1u : c; }
inline float MouseValue(const Mouse& m, const MouseIn& in, uint32_t c) {
    if (!m.valid) return 0.0f;
    c = MouseButton(m, c);
    if (c <= 7) return m.report.button[c] & 0x80 ? 1.0f : 0.0f;
    float v = 0.0f;
    if (c == 8) v = static_cast<float>(m.report.dx);
    else if (c == 9) { v = static_cast<float>(m.report.dy); if (in.invertY) v = -v; }
    else if (c == 10) v = static_cast<float>(static_cast<int32_t>(0u - static_cast<uint32_t>(m.report.wheel)));
    return in.speed / 100.0f * v;
}
inline bool MouseDown(const Mouse& m, const MouseIn& in, uint32_t c) {
    if (!m.valid) return false;
    if (c <= 7) return (m.report.button[MouseButton(m, c)] & 0x80) != 0;
    return c <= 10 && MouseValue(m, in, c) != 0.0f;
}
template <class World> void MouseStep(Mouse& m, const MouseIn& in, World&, Published&) {
    m.valid = 0;
    m.answered = 0;
    if (in.read != kReadNothing) {
        m.owned = 1;
        if (in.settingsChanged) {
            m.swapped = in.swapButtons != 0;
            m.doubleClick = static_cast<float>(in.doubleClickMs) / 1000.0f;
        }
    }
    if (in.read >= kReadFailed) {
        m.answered = 1;
        if (in.read == kReadOk) { m.report = in.report; m.valid = 1; }
        const int32_t d[3] = {m.report.dx, m.report.dy, m.report.wheel};      // a failed read counts the last movement again, as in the game
        for (int i = 0; i < 3; ++i) m.sum[i] = static_cast<int32_t>(static_cast<uint32_t>(m.sum[i]) + static_cast<uint32_t>(d[i]));
        memcpy(m.before, m.now, sizeof m.now);
        for (uint32_t i = 0; i < 256; ++i) m.now[i] = MouseDown(m, in, i);
    }
    for (uint32_t i = 0; i < kControls; ++i) { m.panel.value[i] = MouseValue(m, in, i); SetBit(m.panel.down, i, MouseDown(m, in, i)); }
}

// ---- XInput pad: controls 0..15 buttons (12, 13 = triggers), 3C..3F sticks
struct PadReport {                                // XINPUT_STATE
    uint32_t packet = 0;
    uint16_t buttons = 0;
    uint8_t trigger[2] = {};                      // left, right
    int16_t stick[4] = {};                        // left x, left y, right x, right y
};
struct Pad {
    PadReport report;                             // the sticks with the dead zone taken out
    uint16_t motor[2] = {};
    uint32_t connected = 0;
    uint32_t motorsSent = 0;                      // XInputSetState(motor) is due
    uint32_t answered = 0;
    Panel panel;
};
struct PadIn {
    uint32_t result = 0;                          // of XInputGetState: 0 = read, 0x48F = not connected
    PadReport report;                             // what is in the memory after that call
    uint32_t rumbleOn = 1;
    uint16_t mask[16] = {0x1000, 0x2000, 0x4000, 0x8000, 4, 8, 1, 2, 0x40, 0x80, 0x100, 0x200, 0xFFFF, 0xFFFF, 0x10, 0x20};   // A B X Y left right up down sticks shoulders - - start back
};
inline int16_t WithoutDeadZone(int16_t v) {                        // a fifth of the way does nothing, the rest is stretched to the full way
    constexpr int kDead = 0x1999;
    if (v < kDead && v > -kDead) return 0;
    const float a = (v > 0 ? v - kDead : v + kDead) * 1.2499809f;
    return static_cast<int16_t>(static_cast<int32_t>(a));
}
inline float PadValue(const Pad& p, const PadIn& in, uint32_t c) {
    constexpr float kUnit = 3.0517578e-05f;
    if (c == 12 || c == 13) return p.report.trigger[c - 12] / 255.0f;
    if (c < 16 && in.mask[c] != 0xFFFF) return p.report.buttons & in.mask[c] ? 1.0f : 0.0f;
    if (c < 0x3C || c > 0x3F) return 0.0f;
    const float v = p.report.stick[c - 0x3C];
    return (c & 1 ? -v : v) * kUnit;                                      // up is negative
}
inline bool PadDown(const Pad& p, const PadIn& in, uint32_t c) {
    const float v = std::abs(PadValue(p, in, c));
    return c < 16 ? v >= 0.1f : v >= 0.5f;
}
template <class World> void PadStep(Pad& p, const PadIn& in, World&, Published&) {
    p.connected = in.result != 0x48F;
    p.report = in.report;
    p.answered = in.result == 0;
    p.motorsSent = 0;
    if (p.answered) {
        if (!in.rumbleOn) p.motor[0] = p.motor[1] = 0;
        p.motorsSent = 1;
        for (int16_t& s : p.report.stick) s = WithoutDeadZone(s);
    }
    for (uint32_t i = 0; i < kControls; ++i) { p.panel.value[i] = PadValue(p, in, i); SetBit(p.panel.down, i, PadDown(p, in, i)); }
}

// ---- DirectInput stick: any number of objects (buttons, axes, hats); a table says which object makes a control
constexpr uint32_t kStickObjects = 144, kStickControls = 0x5A;
enum StickObjectKind : uint32_t { kStickButton = 0, kStickAxis = 1, kStickHat = 2 };
enum StickControlKind : uint32_t { kFromNothing = 0, kFromButton = 1, kFromAxis = 2, kFromAxisLow = 3, kFromAxisHigh = 4, kFromHatLeft = 5, kFromHatRight = 6, kFromHatUp = 7, kFromHatDown = 8 };
struct StickObject { int32_t low = 0, range = 0; uint8_t kind = 0, hasRange = 0; uint16_t pad = 0; };
struct StickControl { int16_t object = -1; uint8_t kind = 0, relative = 0; };
struct Stick {
    int32_t value[kStickObjects] = {};
    int32_t rest[kStickObjects] = {};             // the poll before
    uint32_t valid = 0;
    int32_t touched = -1;                         // the object the player moved (the options screen waits for it), -1 = waiting
    uint32_t touchedWay = 0;
    float busyUntil = 0;                          // one minute after the last movement
    float trigger[2] = {};                        // of an Xbox 360 pad, from XInput
    uint32_t answered = 0;
    Panel panel;
};
struct StickIn {
    uint32_t read = kReadOk;
    uint32_t objects = 0;
    StickObject object[kStickObjects];
    StickControl control[kStickControls];
    int32_t report[kStickObjects] = {};
    uint32_t blocked = 0;
    uint32_t isXbox = 0;
    uint8_t xboxTrigger[4] = {};                  // of XInput pad 0: left, right
    int64_t ticks = 0, ticksPerSecond = 1;        // the game's clock
};
inline int32_t Hat(int32_t degrees) { return degrees * 100; }
inline bool HatPoints(int32_t v, uint32_t kind) {
    switch (kind) {
    case kFromHatLeft: return v == Hat(225) || v == Hat(270) || v == Hat(315);
    case kFromHatRight: return v == Hat(45) || v == Hat(90) || v == Hat(135);
    case kFromHatUp: return v == Hat(315) || v == 0 || v == Hat(45);
    default: return v == Hat(135) || v == Hat(180) || v == Hat(225);
    }
}
inline bool StickSpecial(const StickIn& in, uint32_t c) { return in.isXbox && (c == 0x15 || c == 0x16 || c == 0x40); }
inline bool StickAnswers(const Stick& s, const StickIn& in, uint32_t c) { return s.valid && !in.blocked && c < kStickControls && in.control[c].kind != kFromNothing; }
inline bool StickDown(const Stick& s, const StickIn& in, uint32_t c) {
    if (StickSpecial(in, c)) return c != 0x40 && s.trigger[c - 0x15] > 0.5f;
    if (!StickAnswers(s, in, c)) return false;
    const StickControl& k = in.control[c];
    const int32_t v = s.value[k.object], range = in.object[k.object].range;
    switch (k.kind) {
    case kFromButton: return v != 0;
    case kFromAxis: return v != (k.relative ? s.rest[k.object] : range / 2);
    case kFromAxisLow: return v < range / 4;
    case kFromAxisHigh: return v > static_cast<int32_t>(static_cast<uint32_t>(range) * 3u) / 4;
    default: return k.kind <= kFromHatDown && HatPoints(v, k.kind);
    }
}
inline float StickValue(const Stick& s, const StickIn& in, uint32_t c) {
    if (StickSpecial(in, c)) return c == 0x40 ? 0.0f : s.trigger[c - 0x15];
    if (!StickAnswers(s, in, c)) return 0.0f;
    const StickControl& k = in.control[c];
    const int32_t v = s.value[k.object];
    const StickObject& o = in.object[k.object];
    const int32_t middle = o.range / 2;
    const auto part = [&] { return static_cast<float>(v - o.low) / static_cast<float>(o.range); };
    switch (k.kind) {
    case kFromButton: return v != 0 ? 1.0f : 0.0f;
    case kFromAxis: if (v == middle) return 0.0f; { const float p = part(); return p + p - 1.0f; }
    case kFromAxisLow: return v >= middle ? 0.0f : 1.0f - part();
    case kFromAxisHigh: return v <= middle ? 0.0f : part();
    default: return k.kind <= kFromHatDown && HatPoints(v, k.kind) ? 1.0f : 0.0f;
    }
}
// around the middle of an axis a fifth of the way does nothing, the rest is stretched
inline int32_t AxisWithoutDeadZone(int32_t v, int32_t range) {
    const int32_t middle = range / 2;
    const float h = static_cast<float>(middle);
    const float dead = h * 0.2f;
    if (v > middle) {
        const int32_t edge = static_cast<int32_t>((dead + h));
        return v < edge ? middle : static_cast<int32_t>(((v - edge) * 1.25f + h));
    }
    const int32_t edge = static_cast<int32_t>((h - dead));
    return v > edge ? middle : static_cast<int32_t>((h - (edge - v) * 1.25f));
}
// which object does the player move? Once found it stays until the options screen asks again
inline void NoticeTouched(Stick& s, const StickObject& o, int32_t i) {
    const int32_t v = s.value[i], middle = o.range / 2;
    if (s.touched != -1) return;
    const auto found = [&](uint32_t way) { s.touched = i; s.touchedWay = way; };
    if (o.kind == kStickButton && v != 0) return found(0);
    if (o.kind == kStickAxis && v != middle) return found(v >= middle);
    if (v != s.rest[i]) return found(0);
    if (o.kind != kStickHat) return;
    if (v == Hat(270)) found(0);
    else if (v == Hat(90)) found(1);
    else if (v == 0) found(2);
    else if (v == Hat(180)) found(3);
}
template <class World> void StickStep(Stick& s, const StickIn& in, World&, Published&) {
    s.valid = s.answered = 0;
    if (in.read >= kReadFailed) memcpy(s.rest, s.value, 4 * in.objects);
    if (in.read == kReadOk) {
        memcpy(s.value, in.report, 4 * in.objects);
        s.valid = s.answered = 1;
        for (uint32_t i = 0; i < in.objects; ++i) {
            if (in.object[i].hasRange) s.value[i] = AxisWithoutDeadZone(s.value[i], in.object[i].range);
            NoticeTouched(s, in.object[i], static_cast<int32_t>(i));
        }
        bool busy = false;
        for (uint32_t c = 0; c < kStickControls && !busy; ++c) busy = std::abs(StickValue(s, in, c)) > 0.25f;
        if (busy) s.busyUntil = static_cast<float>(static_cast<double>(in.ticks) / static_cast<double>(in.ticksPerSecond)) + 60.0f;
        if (in.isXbox) for (int i = 0; i < 2; ++i) s.trigger[i] = in.xboxTrigger[i] / 255.0f;
    }
    for (uint32_t i = 0; i < kControls; ++i) {
        s.panel.value[i] = StickValue(s, in, i);
        SetBit(s.panel.down, i, StickDown(s, in, i));
        SetBit(s.panel.relative, i, i < kStickControls && in.control[i].kind && in.control[i].relative);
    }
}
}  // namespace cam64
