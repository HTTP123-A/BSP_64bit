// ci_input.h - input actions, devices, gamepad force (exe: 0x00A90000..0x00A9AFFF, 0x004C4xxx). See PORT_STATUS.
// Layouts read from the listing:
//  InputManager (singleton [00F8BBF8], 24h): +4 actions, +8 count, +10h levels, +14h levelCount, +1Ch useLevels(b), +20h level
//  InputAction (30h): +1 active, +4 ctx ids, +8 ctx count, +10h bindings, +14h binding count, +1Ch/+20h previous value/down,
//                     +24h/+28h value/down, +2Ch gesture listener
//  Binding (34h): +0 enabled, +1 response curve, +4 device class, +0Ch device, +10h control, +14h unit scale, +18h/+1Ch
//                 "must be down" modifiers, +24h/+28h "must be up" modifiers, +30h sensitivity.  Modifier (14h): +8 device, +0Ch control
//  InputBackend ([00F8BBF4]): +4 device[3 classes][8], +64h any-class flag, +68h+24h*cls: wanted, +6Ch.. active device vector, +D4h rebind flag
#pragma once
#include "ci_env.h"

namespace ci {
enum : u32 { kMgr = ::game::exe::var::input::manager, kBackend = ::game::exe::var::inputDevices, kAfterUpdate = ::game::exe::var::input::afterUpdate, kRumbleOn = ::game::exe::var::input::shakesPads, kMouseInvert = ::game::exe::var::input::mouseInverted,
             kTap = ::game::exe::var::input::tapSeconds, kRepeat = ::game::exe::var::input::repeatSeconds, kRepeatStep = ::game::exe::var::input::repeatStepSeconds, kMouseScale = ::game::exe::var::input::mouseSpeed, kApp = int(::game::exe::var::application) };

namespace k {   // plain kernels, native64 may call these directly
// 00A91D60: stick pair -> square response
inline float AdjustPaired(float a, float b) {
    const float aa = std::fabs(a), ab = std::fabs(b), m = aa > ab ? aa : ab, inv = 1.0f / m;
    const float x = inv * a, y = inv * b;
    const float r = std::sqrt(y * y + x * x) * a;
    return r > 1.0f ? 1.0f : r;
}
// 00A92370 (A9255F..): response curve of a binding
inline float Curve(float v) {
    const float a = std::fabs(v);
    if (0.5f > a) return v * 0.25f;
    float x = float((double(a) - 0.5) * 0.875); x = float(double(x + x) + 0.125);
    return 0.0f > v ? -x : x;
}
// 00A92370 (A92614..): same sign -> larger magnitude, opposite sign -> sum
inline float Combine(float acc, float v) {
    if (v >= 0.0f && acc >= 0.0f) return v > acc ? v : acc;
    if (v <= 0.0f && acc <= 0.0f) return acc > v ? v : acc;
    return v + acc;
}
// 00A9A7F0: XInput stick axis, dead zone 1999h, rescaled to the full range
inline i16 StickAxis(i16 v) {
    if (v < 0x1999 && v > -0x1999) return 0;
    const int n = v > 0 ? int(v) - 0x1999 : int(v) + 0x1999;
    return i16(int(double(n) * 1.2499809265136719));
}
// 00A9A7F0 per stick, native input: value -1..1
struct Gesture { float sinceRelease, sinceChange; /* +14h, +18h */ };
}  // namespace k

template <class E> inline u32 Action(E& e, u32 idx) { return e.r32(e.r32(kMgr) + 4) + idx * 0x30; }
template <class E> inline bool Held(E& e, u32 a) { return e.r8(a + 0x28) && e.rf(a + 0x24) > 0.0f; }
template <class E> inline bool HeldPrev(E& e, u32 a) { return e.r8(a + 0x20) && e.rf(a + 0x1C) > 0.0f; }
// 004C43C0 / 004C5090 / 00535EE0 / 004C50D0 : stdcall(idx); 00534E90 : thiscall(mgr, idx)
template <class E> u32 WasPressed_4C43C0(E& e, u32 idx) { u32 a = Action(e, idx); return Held(e, a) && !HeldPrev(e, a); }
template <class E> u32 IsHeld_4C5090(E& e, u32 idx) { return Held(e, Action(e, idx)); }
template <class E> u32 WasReleased_535EE0(E& e, u32 idx) { u32 a = Action(e, idx); return !Held(e, a) && HeldPrev(e, a); }
template <class E> u32 DownEdge_4C50D0(E& e, u32 idx) { u32 a = Action(e, idx); return e.r8(a + 0x28) && !e.r8(a + 0x20); }
template <class E> u32 IsReleasedPositive_534E90(E& e, u32 mgr, u32 idx) { u32 a = e.r32(mgr + 4) + idx * 0x30; return !Held(e, a) && HeldPrev(e, a); }

// 00A92090: any bound device answers query +1Ch
template <class E> u32 HasDeviceQuery1C_A92090(E& e, u32 a) {
    for (u32 b = e.r32(a + 0x10), end = b + e.r32(a + 0x14) * 0x34; b != end; b += 0x34)
        if (u32 dev = e.r32(b + 0x0C)) if (e.vb(dev, 0x1C, {e.r32(b + 0x10)})) return 1;
    return 0;
}
// 00A92370
template <class E> void PollBindings_A92370(E& e, u32 a) {
    e.w32(a + 0x1C, e.r32(a + 0x24)); e.w8(a + 0x20, e.r8(a + 0x28)); e.wf(a + 0x24, 0.0f); e.w8(a + 0x28, 0);
    const bool q1c = HasDeviceQuery1C_A92090(e, a) != 0;
    const u32 first = e.r32(a + 0x10), end = first + e.r32(a + 0x14) * 0x34;
    bool unit = false;
    for (u32 b = first; b != end; b += 0x34) if (e.r8(b + 0x14)) { unit = true; break; }
    for (u32 b = first; b != end; b += 0x34) {
        if (!e.r8(b)) continue;
        bool ok = true;
        for (u32 m = e.r32(b + 0x18), me = m + e.r32(b + 0x1C) * 0x14; m != me; m += 0x14)
            if (!e.vb(e.r32(m + 8), 0x20, {e.r32(m + 0xC)})) { ok = false; break; }
        if (!ok) continue;
        for (u32 m = e.r32(b + 0x24), me = m + e.r32(b + 0x28) * 0x14; m != me; m += 0x14)
            if (u8(e.v(e.r32(m + 8), 0x20, {e.r32(m + 0xC)})) == 1) { ok = false; break; }
        if (!ok) continue;
        const u32 dev = e.r32(b + 0x0C), ctl = e.r32(b + 0x10);
        float v = e.vf(dev, 0x24, {ctl});
        if (v != 0.0f && !q1c && e.r32(b + 4) == 2 && ctl >= 0x3C && ctl <= 0x3F) {
            const u32 mate = ctl ^ 1;   // 3C<->3D, 3E<->3F
            if (!e.vb(dev, 0x1C, {mate})) v = k::AdjustPaired(v, e.vf(dev, 0x24, {mate}));
        }
        if (e.r8(b + 1)) v = k::Curve(v);
        v = (unit ? 1.0f : e.rf(b + 0x30)) * v;
        e.wf(a + 0x24, k::Combine(e.rf(a + 0x24), v));
        e.w8(a + 0x28, e.r8(a + 0x28) ? 1 : (e.vb(dev, 0x20, {ctl}) ? 1 : 0));
    }
}
// 00A91A50: tap / double tap / long hold / repeat. thiscall(listener, dt, held before, held now)
// EAX on return = the last flag it writes (+C), read by callers (b8 13/12)
template <class E> u32 Listener_A91A50(E& e, u32 L, float dt, u8 prev, u8 cur) {
    for (u32 o : {8, 0xA, 0xB, 0xD, 0xE, 0xF, 0x10}) e.w8(L + o, 0);
    const float tap = e.rf(kTap);
    const float t14 = e.rf(L + 0x14) + dt; e.wf(L + 0x14, t14);
    const float t18 = e.rf(L + 0x18) + dt; e.wf(L + 0x18, t18);
    if (t14 > tap || t18 > tap) { e.w8(L + 0x11, 0); e.w8(L + 0x12, 0); }
    if (cur) {
        const float h1 = e.rf(L + 0x1C) + dt; e.wf(L + 0x1C, h1);
        const float h2 = dt + e.rf(L + 0x20); e.wf(L + 0x20, h2);
        if (!prev) {
            const bool twice = e.r8(L + 0x11) != 0;
            e.w8(L + 0x13, 1);
            if (twice) e.w8(L + 0xA, 1);
            if (tap > t14) { e.w8(L + 8, 1); e.w8(L + 0x11, 1); }
            e.wf(L + 0x18, 0.0f);
        } else if (h2 > e.rf(kRepeat)) { e.w8(L + 0xE, 1); e.wf(L + 0x20, h2 - e.rf(kRepeatStep)); }
        if (h1 >= tap) {
            const bool first = e.r8(L + 0x13) != 0;
            e.w8(L + 0xF, 1);
            if (first) { e.w8(L + 0x10, 1); e.w8(L + 0x13, 0); }
        }
    } else {
        e.wf(L + 0x1C, 0.0f); e.wf(L + 0x20, 0.0f); e.w8(L + 0x13, 0);
        if (prev) {
            if (e.r8(L + 0x12)) e.w8(L + 0xD, 1);
            if (tap > t18) { e.w8(L + 0xB, 1); e.w8(L + 0x12, 1); }
            e.wf(L + 0x14, 0.0f);
        }
    }
    e.w8(L + 9, e.r8(L + 8) && !e.r8(L + 0xA));
    const u32 last = e.r8(L + 0xB) && !e.r8(L + 0xD) ? 1u : 0u;
    e.w8(L + 0xC, (u8)last);
    return last;
}
template <class E> void FeedListener(E& e, u32 a, float dt) {
    // the listener through its exe entry: the body the game runs there (our listen keeps its clocks in an owner), not a copy of it here
    if (u32 L = e.r32(a + 0x2C)) e.call(::game::exe::fn::camera::BSP_InputAction_UpdateListenerState, L, {bf(dt), u32(HeldPrev(e, a)), u32(Held(e, a))});
}
// 00A92C40 thiscall(mgr, dt)
template <class E> void ManagerUpdate_A92C40(E& e, u32 mgr, float dt) {
    e.v(e.r32(kBackend), 4, {bf(dt)});
    const u32 be = e.r32(kBackend); const u8 rebind = e.r8(be + 0xD4); e.w8(be + 0xD4, 0);
    if (rebind) e.call(::game::exe::fn::input::bindAgain, mgr);
    for (u32 a = e.r32(mgr + 4), n = 0; a != e.r32(mgr + 4) + e.r32(mgr + 8) * 0x30 && n < 0x10000; a += 0x30, ++n)
        if (e.r8(a + 1)) { PollBindings_A92370(e, a); FeedListener(e, a, dt); }
    if (u32 cb = e.r32(kAfterUpdate)) e.call(cb, 0);
}
// 00A92D40 thiscall(action, levels vector, use levels, level)
template <class E> void ActivateContext_A92D40(E& e, u32 a, u32 levels, u8 use, u32 level) {
    e.w8(a + 1, 0);
    for (u32 p = e.r32(a + 4), end = p + e.r32(a + 8) * 4; p != end; p += 4) {
        const u32 id = e.r32(p);
        if (id == 0xFFFFFFFFu || (use && e.r32(e.r32(levels) + id * 4) == level)) { e.w8(a + 1, 1); break; }
    }
    const u32 L = e.r32(a + 0x2C);
    if (!e.r8(a + 1)) {
        e.wf(a + 0x1C, 0); e.w8(a + 0x20, 0); e.wf(a + 0x24, 0); e.w8(a + 0x28, 0);
        if (L) { for (u32 o = 8; o <= 0x13; o++) e.w8(L + o, 0); for (u32 o = 0x14; o <= 0x20; o += 4) e.wf(L + o, 0); }
        return;
    }
    PollBindings_A92370(e, a);
    FeedListener(e, a, 1.0f);
    e.w32(a + 0x1C, e.r32(a + 0x24)); e.w8(a + 0x20, e.r8(a + 0x28));
}
template <class E> void RefreshContexts_A93020(E& e, u32 mgr) {
    for (u32 a = e.r32(mgr + 4), n = e.r32(mgr + 8); n; --n, a += 0x30) ActivateContext_A92D40(e, a, mgr + 0x10, e.r8(mgr + 0x1C), e.r32(mgr + 0x20));
}
template <class E> void SetContextLevel_A933F0(E& e, u32 mgr, u32 idx, u32 level) {
    e.w32(e.r32(mgr + 0x10) + idx * 4, level);
    u32 top = 1; const u32 p = e.r32(mgr + 0x10), n = e.r32(mgr + 0x14);
    for (u32 i = 0; i < n; i++) if (e.r32(p + 4 * i) > top) top = e.r32(p + 4 * i);
    e.w32(mgr + 0x20, top);
    RefreshContexts_A93020(e, mgr);
}
// ---- devices
template <class E> u32 ActiveCountReached_A90490(E& e, u32 be, u32 cls) {
    const u32 b = be + (cls * 9 + 0x1B) * 4, p = e.r32(b + 4);
    const u32 n = p ? u32(i32(e.r32(b + 8) - p) >> 2) : 0;
    return e.r32(be + cls * 36 + 0x68) == n;
}
template <class E> void UpdateDevices_A918A0(E& e, u32 be, float dt) {
    e.v(be, 0x10);
    for (u32 c = 0; c < 3; c++) for (u32 s = 0; s < 8; s++) {
        const u32 dev = e.r32(be + c * 32 + s * 4 + 4);
        if (!dev) continue;
        e.v(dev, 0x10, {bf(dt)});
        if (ActiveCountReached_A90490(e, be, c)) continue;
        if (!e.r8(be + 0x64) && c == 2 && !e.vb(dev, 0x28)) continue;
        e.call(::game::exe::fn::inputDevices::takeInUse, be, {c, s});
    }
}
template <class E> u32 GetDevice_4BA6D0(E& e, u32 be, u32 cls, u32 idx) {
    const u32 b = be + (cls * 9 + 0x1B) * 4, p = e.r32(b + 4);
    if (!p || idx >= u32(i32(e.r32(b + 8) - p) >> 2)) return 0;
    return e.r32(p + idx * 4);
}
template <class E> u32 AnyDeviceHasInput_A90F90(E& e, u32 be) {
    for (u32 c = 0; c < 3; c++)
        for (u32 p = e.r32(be + 0x70 + c * 36), end = e.r32(be + 0x74 + c * 36); p != end; p += 4)
            if (u32 dev = e.r32(p)) if (e.vb(dev, 0x28)) return 1;
    return 0;
}
template <class E> u32 AnyJoystickButton_A90180(E& e, u32 t) {
    for (u32 i = 0; i < 8; i++) if (u32 dev = e.r32(t + 0x44 + 4 * i)) if (e.vb(dev, 0x2C)) return 1;
    return 0;
}
template <class E> u32 IsAltDown_A2C100(E& e, u32 dev) { return e.vb(dev, 0x20, {0x38}) || e.vb(dev, 0x20, {0xB8}); }
template <class E> u32 InGameAllowsInput_604A20(E& e, u32 o) {
    const u32 s = e.r32(o + 0x900);
    return !(s == 7 || s == 6 || s == 3 || (s == 4 && !e.r8(o + 0x904)));
}
// keyboard: +0Ch state[256], +10Ch previous[256], +20Ch raw[256], +30Ch IDirectInputDevice8
template <class E> u32 KeyDown_A95E70(E& e, u32 kb, u32 ctl) { return e.r8(kb + 0x20C + ctl) != 0; }
template <class E> float KeyValue_A95E90(E& e, u32 kb, u32 ctl) { return e.vb(kb, 0x20, {ctl}) ? 1.0f : 0.0f; }
template <class E> u32 KeySelect_A95F10(E& e, u32 kb) { for (u32 i = 0; i < 256; i++) if (e.vb(kb, 0x20, {i})) return i; return 0xFFFFFFFFu; }
template <class E> u32 KeysActive_A95F00(E& e, u32 kb) { return e.v(kb, 0x28); }
template <class E> u32 KeyboardPoll_A9A4A0(E& e, u32 kb, float) {
    for (u32 i = 0; i < 256; i += 4) e.w32(kb + 0x20C + i, 0);
    u32 d = e.r32(kb + 0x30C);
    if (!d) return 0;
    if (i32(e.call(e.slot(d, 0x64), 0, {d})) < 0) { d = e.r32(kb + 0x30C); e.call(e.slot(d, 0x1C), 0, {d}); return 0; }
    d = e.r32(kb + 0x30C);
    e.call(e.slot(d, 0x24), 0, {d, 0x100, kb + 0x20C});
    for (u32 i = 0; i < 256; i += 4) e.w32(kb + 0x20C + i, (e.r32(kb + 0x20C + i) >> 7) & 0x01010101u);
    if (e.r8(e.r32(kApp) + 0x170)) for (u32 i = 0; i < 256; i += 4) e.w32(kb + 0x20C + i, 0);
    for (u32 i = 0; i < 256; i++) { e.w8(kb + 0x10C + i, e.r8(kb + 0xC + i)); e.w8(kb + 0xC + i, u8(e.v(kb, 0x20, {i}))); }
    return 1;
}
// mouse: +210h valid, +214h dx/dy/wheel, +220h buttons, +235h swapped
template <class E> u32 MouseButton(E& e, u32 m, u32 ctl) { return (e.r8(m + 0x235) && ctl <= 1) ? (ctl == 0 ? 1u : 0u) : ctl; }
template <class E> u32 MouseDown_A99F70(E& e, u32 m, u32 ctl) {
    if (!e.r8(m + 0x210)) return 0;
    if (ctl <= 7) return e.r8(m + 0x220 + MouseButton(e, m, ctl)) >> 7;
    if (ctl - 8 <= 2) return e.vf(m, 0x24, {ctl}) != 0.0f;
    return 0;
}
template <class E> float MouseValue_A99FE0(E& e, u32 m, u32 ctl) {
    if (!e.r8(m + 0x210)) return 0.0f;
    ctl = MouseButton(e, m, ctl);
    if (ctl <= 7) return (e.r8(m + 0x220 + ctl) & 0x80) ? 1.0f : 0.0f;
    float v = 0.0f;
    if (ctl == 8) v = float(e.ri(m + 0x214));
    else if (ctl == 9) { v = float(e.ri(m + 0x218)); if (e.r8(kMouseInvert)) v = -v; }
    else if (ctl == 10) v = float(-e.ri(m + 0x21C));
    return float(double(e.rf(kMouseScale)) / 100.0) * v;
}
// 00A9A7F0: +220h pad index, +228h XINPUT_STATE (sticks +230h..236h), +238h XINPUT_VIBRATION, +23Ch connected (r != ERROR_DEVICE_NOT_CONNECTED)
template <class E> u32 XInputPoll_A9A7F0(E& e, u32 d, float) {
    const u32 r = e.call(::game::exe::fn::xinput::getState, 0, {e.r32(d + 0x220), d + 0x228});
    e.w8(d + 0x23C, r != 0x48F);   // connected
    if (r) return 0;
    if (!e.r8(kRumbleOn)) { e.w16(d + 0x238, 0); e.w16(d + 0x23A, 0); }
    e.call(::game::exe::fn::xinput::setState, 0, {e.r32(d + 0x220), d + 0x238});
    for (u32 o = 0x230; o <= 0x236; o += 2) e.w16(d + o, u16(k::StickAxis(i16(e.r16(d + o)))));
    return 1;
}
// ---- gamepad force (rumble). Device: +20Ch std::map<u32, Request*> {+4 head}, +218h/+21Ch level of the two motors.
// node: +0 left +4 parent +8 right +0Ch key +10h value +15h nil. Request vtbl: 0 dtor, 4 channel, 8 strength, 0Ch expired, 10h update
template <class E> u32 TreeFirst(E& e, u32 map) { return e.r32(e.r32(map + 4)); }
template <class E> u32 TreeNext(E& e, u32 n) {
    if (!e.r8(e.r32(n + 8) + 0x15)) { n = e.r32(n + 8); while (!e.r8(e.r32(n) + 0x15)) n = e.r32(n); return n; }
    u32 p = e.r32(n + 4);
    while (!e.r8(p + 0x15) && n == e.r32(p + 8)) { n = p; p = e.r32(p + 4); }
    return p;
}
template <class E> u32 FindRequest_A94B50(E& e, u32 dev, u32 key) {
    const u32 head = e.r32(dev + 0x210); u32 best = head;
    for (u32 n = e.r32(head + 4); !e.r8(n + 0x15);) { if (e.r32(n + 0xC) < key) n = e.r32(n + 8); else { best = n; n = e.r32(n); } }
    return best == head || key < e.r32(best + 0xC) ? 0 : e.r32(best + 0x10);
}
template <class E, class F> void EachPad(E& e, F f) {   // active pads: backend +B8h..+BCh
    u32 be = e.r32(kBackend); const u32 p = e.r32(be + 0xB8); const i32 n = p ? i32(e.r32(be + 0xBC) - p) >> 2 : 0;
    for (i32 i = 0; i < n; i++) {
        be = e.r32(kBackend); const u32 q = e.r32(be + 0xB8);
        if (!q || u32(i) >= u32(i32(e.r32(be + 0xBC) - q) >> 2)) continue;
        if (u32 dev = e.r32(q + 4 * i)) if (f(dev)) return;
    }
}
template <class E> u32 FindCurrent_A94D40(E& e, u32 key) { u32 r = 0; EachPad(e, [&](u32 d) { r = FindRequest_A94B50(e, d, key); return r != 0; }); return r; }
template <class E> void ValidateHandle_A957D0(E& e, u32 h) { if (u32 key = e.r32(h)) if (!FindCurrent_A94D40(e, key)) e.w32(h, 0); }
template <class E> void RefreshChannel_A949A0(E& e, u32 dev, u32 ch) {
    if (!e.r8(kRumbleOn)) return;
    float m = 0.0f; const u32 map = dev + 0x20C;
    for (u32 n = TreeFirst(e, map); n != e.r32(map + 4); n = TreeNext(e, n)) {
        const float v = e.vf(e.r32(n + 0x10), 8);
        if (e.v(e.r32(n + 0x10), 4) == ch && v > m) m = v;
    }
    if (e.rf(dev + 0x218 + ch * 4) != m) { e.wf(dev + 0x218 + ch * 4, m); e.v(dev, 0x38, {ch, bf(m)}); }
}
template <class E> void PumpRequests_A954C0(E& e, u32 dev, float dt) {
    const float old[2] = {e.rf(dev + 0x218), e.rf(dev + 0x21C)};
    const u32 map = dev + 0x20C;
    u32 it = TreeFirst(e, map);
    e.wf(dev + 0x218, 0); e.wf(dev + 0x21C, 0);
    while (it != e.r32(map + 4)) {
        const u32 n = it; it = TreeNext(e, n);
        e.v(e.r32(n + 0x10), 0x10, {bf(dt)});
        if (e.vb(e.r32(n + 0x10), 0xC)) {
            if (u32 q = e.r32(n + 0x10)) e.v(q, 0, {1});
            const u32 mk = e.mark(); e.call(::game::exe::fn::input::eraseShake, map, {e.local(16), map, n}); e.release(mk);   // std::map::erase(iterator)
        } else if (e.r8(kRumbleOn)) {
            const u32 ch = e.v(e.r32(n + 0x10), 4); const float s = e.vf(e.r32(n + 0x10), 8);
            if (s > e.rf(dev + 0x218 + ch * 4)) e.wf(dev + 0x218 + ch * 4, s);
        }
    }
    if (e.r8(kRumbleOn)) for (u32 i = 0; i < 2; i++) { const float v = e.rf(dev + 0x218 + 4 * i); if (v != old[i]) e.v(dev, 0x38, {i, bf(v)}); }
}
template <class E> void PumpCurrent_A95960(E& e, float dt) { EachPad(e, [&](u32 d) { PumpRequests_A954C0(e, d, dt); return false; }); }
template <class E> void FadingUpdate_A93FC0(E& e, u32 r, float dt) { e.wf(r + 0x14, dt + e.rf(r + 0x14)); }
template <class E> u32 FadingExpired_8723D0(E& e, u32 r) { return e.rf(r + 0x14) >= e.rf(r + 0x10); }
template <class E> void AlternatingUpdate_A94510(E& e, u32 r, float dt) { e.wf(r + 0x24, float(std::fmod(double(dt + e.rf(r + 0x24)), double(e.rf(r + 0x1C) + e.rf(r + 0x18))))); }
template <class E> void InsertRequest_A95780(E& e, u32 dev, u32 key, u32 req) {
    const u32 mk = e.mark(), pair = e.local(16), out = e.local(16); e.w32(pair, key); e.w32(pair + 4, req);
    e.call(::game::exe::fn::input::insertShake, dev + 0x20C, {out, pair}); e.release(mk);      // std::map::insert
    RefreshChannel_A949A0(e, dev, e.v(req, 4));
}
// ---- devices / bindings (11/12 second batch)
// 00A97390 backend pre-tick: no-op ; 00A96360 keyboard device name -> "Keyboard" (00D5B6FC) ; 00A90EC0 backend slot 08h -> al 0
inline void BackendPreTickNoOp_A97390() {}
inline u32 KeyboardDeviceName_A96360() { return int(::game::exe::var::input::keyboardName); }
inline u32 BackendDefaultSlot08False_A90EC0() { return 0; }
// 00A934B0 thiscall(vector {+0 data, +4 count} of 34h bindings, binding** it): move the last binding into *it, destroy the last
template <class E> void BindingVectorSwapRemove_A934B0(E& e, u32 v, u32 it) {
    const u32 last = e.r32(v) + (e.r32(v + 4) - 1) * 0x34;
    if (e.r32(it) != last) e.call(::game::exe::fn::binding::assign, e.r32(it), {last});      // InputBinding_Assign
    e.call(::game::exe::fn::binding::end, e.r32(v) + e.r32(v + 4) * 0x34 - 0x34);           // InputBinding_Destruct
    e.w32(v + 4, e.r32(v + 4) - 1);
}
// 00A91E80 thiscall(action): re-resolve every binding's device (+4 class, +8 index -> +0Ch) and its modifiers (+0 class,
// +4 index -> +8); a binding is enabled (+0) only when all of them resolve.
template <class E> void RebindDeviceReferences_A91E80(E& e, u32 a) {
    for (u32 b = e.r32(a + 0x10); b != e.r32(a + 0x10) + e.r32(a + 0x14) * 0x34; b += 0x34) {
        e.w8(b, 0);
        if (e.r32(b + 4) == 0xFFFFFFFFu) continue;
        const u32 dev = GetDevice_4BA6D0(e, e.r32(kBackend), e.r32(b + 4), e.r32(b + 8));
        e.w32(b + 0xC, dev);
        if (!dev) continue;
        bool ok = true;
        for (u32 off : {0x18u, 0x24u}) {
            u32 m = e.r32(b + off);
            for (; m != e.r32(b + off) + e.r32(b + off + 4) * 0x14; m += 0x14) {
                const u32 d = GetDevice_4BA6D0(e, e.r32(kBackend), e.r32(m), e.r32(m + 4));
                e.w32(m + 8, d);
                if (!d) break;
            }
            if (m != e.r32(b + off) + e.r32(b + off + 4) * 0x14) { ok = false; break; }
        }
        if (ok) e.w8(b, 1);
    }
}
// 00A98780 thiscall(joystick, binding*) -> al. Joystick: +290h axis info (1Ch each, +18h range), +294h rest state, +298h state
// (DIJOYSTATE dwords). Binding: +0 kind, +4 index, +8 "against rest".
template <class E> u32 JoystickBindingDown_A98780(E& e, u32 j, u32 b) {
    const u32 kind = e.r32(b), i = e.r32(b + 4);
    const i32 v = e.ri(e.r32(j + 0x298) + i * 4);
    auto range = [&]() { return e.ri(e.r32(j + 0x290) + i * 28 + 0x18); };
    auto any = [&](std::initializer_list<i32> l) { for (i32 x : l) if (v == x) return 1u; return 0u; };
    switch (kind) {
    case 1: return v != 0;
    case 2: return e.r8(b + 8) ? u32(v != e.ri(e.r32(j + 0x294) + i * 4)) : u32(v != range() / 2);
    case 3: return v < range() / 4;
    case 4: return v > (range() * 3) / 4;
    case 5: return any({0x57E4, 0x6978, 0x7B0C});   // POV left
    case 6: return any({0x1194, 0x2328, 0x34BC});   // right
    case 7: return any({0x7B0C, 0, 0x1194});        // up
    case 8: return any({0x34BC, 0x4650, 0x57E4});   // down
    default: return 0;
    }
}
// 00A9A180 thiscall(mouse, dt) -> al. Mouse: +20Ch IDirectInputDevice8, +210h valid, +214h DIMOUSESTATE (14h), +228h.. sums,
// +234h cooperative level set, +235h buttons swapped, +238h double click time (s). App [0109CF04] +2Ch "re-read settings".
// Auto-test only (null for a player): sees the state just read, before the button history does.
inline void (*mouseStateFilter)(u8* state) = nullptr;
template <class E> u32 MousePoll_A9A180(E& e, u32 m, float) {
    e.w8(m + 0x210, 0);
    u32 d = e.r32(m + 0x20C);
    if (!d) return 0;
    if (!e.r8(m + 0x234)) {
        const u32 hwnd = e.call(::game::exe::fn::application::window, e.r32(kApp));                       // Platform_GetWindow
        e.call(e.slot(d, 0x34), 0, {e.r32(m + 0x20C), hwnd, 5});                // SetCooperativeLevel(EXCLUSIVE|FOREGROUND)
        e.w8(m + 0x234, 1);
    }
    const u32 app = e.r32(kApp);
    if (e.r8(app + 0x2C)) {
        e.w8(app + 0x2C, 0);
        e.w8(m + 0x235, e.call(e.r32(int(::game::exe::var::imports::getSystemMetrics)), 0, {0x17}) != 0);          // GetSystemMetrics(SM_SWAPBUTTON)
        e.wf(m + 0x238, float(double(e.call(e.r32(int(::game::exe::var::imports::getDoubleClickTime)), 0)) / 1000.0)); // GetDoubleClickTime() ms -> s
    }
    d = e.r32(m + 0x20C);
    if (i32(e.call(e.slot(d, 0x64), 0, {d})) < 0) { d = e.r32(m + 0x20C); e.call(e.slot(d, 0x1C), 0, {d}); return 0; }   // Poll / Acquire
    d = e.r32(m + 0x20C);
    if (i32(e.call(e.slot(d, 0x24), 0, {d, 0x14, m + 0x214})) >= 0) {                                                    // GetDeviceState
        if (mouseStateFilter) mouseStateFilter(reinterpret_cast<u8*>(uintptr_t{m + 0x214}));
        e.w8(m + 0x210, 1);
    }
    for (u32 k = 0; k < 3; k++) e.w32(m + 0x228 + 4 * k, e.r32(m + 0x228 + 4 * k) + e.r32(m + 0x214 + 4 * k));
    e.call(::game::exe::fn::mouse::updateButtonHistory, m);   // MouseDevice_UpdateButtonHistory
    return 1;
}
// 00A93440 thiscall(vector {+0 data, +4 count, +8 capacity} of 34h bindings, const binding* src): push_back (grow x2, min 1)
template <class E> void BindingVectorAppendCopy_A93440(E& e, u32 v, u32 src) {
    if (e.r32(v + 4) == e.r32(v + 8)) { i32 c = i32(e.r32(v + 8)) * 2; e.call(::game::exe::fn::binding::reserve, v, {u32(c > 1 ? c : 1)}); }   // Reserve
    const u32 dst = e.r32(v + 4) * 0x34 + e.r32(v);
    if (dst) e.call(::game::exe::fn::binding::copy, dst, {src});   // InputBinding_CopyConstruct
    e.w32(v + 4, e.r32(v + 4) + 1);
}
// 00A92E70 thiscall(dword vector {+0 data, +4 count, +8 capacity}, const vector* src) -> eax this: assign
template <class E> u32 ContextWordsAssign_A92E70(E& e, u32 v, u32 src) {
    e.call(::game::exe::fn::words::resize, v, {0});                    // DwordVector_Resize(0)
    e.call(::game::exe::fn::words::reserve, v, {e.r32(src + 4)});       // DwordVector_Reserve(n)
    for (i32 i = 0; i < e.ri(src + 4); i++) {
        const u32 from = e.r32(src) + 4 * u32(i);
        if (e.r32(v + 4) == e.r32(v + 8)) { i32 c = i32(e.r32(v + 8)) * 2; e.call(::game::exe::fn::words::reserve, v, {u32(c > 1 ? c : 1)}); }
        const u32 p = e.r32(v) + e.r32(v + 4) * 4;
        if (p) e.w32(p, e.r32(from));
        e.w32(v + 4, e.r32(v + 4) + 1);
    }
    return v;
}
// 00A90EE0 thiscall(backend, device): remove the device from the active list of its class (vt +8 -> class), set the
// rebind flag (+D4h) and call the backend callback +D8h (fastcall(class, -1)).
template <class E> void BackendRemoveActiveDevice_A90EE0(E& e, u32 be, u32 dev) {
    const u32 cls = e.v(dev, 8);
    const u32 vec = be + (cls * 9 + 0x1B) * 4;
    u32 it = e.r32(vec + 4);
    for (; it != e.r32(vec + 8); it += 4) if (e.r32(it) == dev) break;
    if (it == e.r32(vec + 8)) return;
    e.w8(be + 0xD4, 1);
    const i32 n = i32(e.r32(vec + 8) - (it + 4)) >> 2;
    if (n > 0) e.call(::game::exe::fn::other::memmove_s, 0, {it, u32(n) * 4, it + 4, u32(n) * 4});   // memmove_s(dst, size, src, count)
    e.w32(vec + 8, e.r32(vec + 8) - 4);
    if (u32 cb = e.r32(be + 0xD8)) { const u32 a[1] = {0}; e.raw(cb, cls, 0xFFFFFFFFu, a, 0, R_EAX); }
}
}  // namespace ci
