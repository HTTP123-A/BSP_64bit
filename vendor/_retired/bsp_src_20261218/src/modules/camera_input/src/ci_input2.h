// ci_input2.h - round 2 input ports (port_camera_input_1211 round 2, claude3, 11/12/2026). CHUA THU trong game.
// Translated from the exe listing (capstone). DirectInput COM calls stay calls through the device vtable (slots +64h Poll,
// +1Ch Acquire, +24h GetDeviceState: stdcall with `this` pushed) - native64 routes them to job native_dinput_keys_1211.
#pragma once
#include "ci_input.h"

namespace ci {
namespace k {
// 00BF7420 _ftol2: truncate toward zero; out of range -> 0x80000000 (cvttsd2si)
inline i32 Ftol(double x) { return (x >= -2147483648.0 && x < 2147483648.0) ? i32(x) : i32(0x80000000u); }
}  // namespace k

// 00A98E30 thiscall(joy, dt) ret 4 -> al: DirectInput joystick poll.
//  +220h device, +22Ch control count, +280h state size, +290h object infos (1Ch each: +8 type 0 button / 1 axis / 2 POV,
//  +0Ch dead-zone remap, +18h range), +294h previous / +298h current state (dwords), +28Ch polled flag,
//  +B30h/+B34h first changed control / direction (binding capture), +B38h time of the last input + 60 s,
//  +B3Ch read XInput triggers too (+B40h / +B44h = LT / RT / 255).
template <class E> u32 JoystickPoll_A98E30(E& e, u32 j, float dt) {
    e.w8(j + 0x28C, 0);
    const u32 dev = e.r32(j + 0x220);
    if (!dev) return 0;
    if (i32(e.call(e.slot(dev, 0x64), 0, {dev})) < 0) {          // Poll
        const u32 d2 = e.r32(j + 0x220);
        e.call(e.slot(d2, 0x1C), 0, {d2});                        // Acquire
        return 0;
    }
    {
        const u32 dst = e.r32(j + 0x294), src = e.r32(j + 0x298), n = e.r32(j + 0x22C) * 4;
        for (u32 i = 0; i < n; i++) e.w8(dst + i, e.r8(src + i));  // memcpy (00BF7680): previous = current
    }
    const u32 d = e.r32(j + 0x220);
    if (i32(e.call(e.slot(d, 0x24), 0, {d, e.r32(j + 0x280), e.r32(j + 0x298)})) < 0) return 0;   // GetDeviceState
    e.w8(j + 0x28C, 1);
    const double kDead = 0.20000000298023224, kGain = 1.2500000046566129;
    for (i32 i = 0; i < e.ri(j + 0x22C); i++) {
        const u32 info = e.r32(j + 0x290) + 0x1C * u32(i);
        const u32 cur = e.r32(j + 0x298) + 4 * u32(i);
        if (e.r8(info + 0xC)) {
            const i32 v = e.ri(cur), half = e.ri(info + 0x18) / 2;
            const double h = float(half);
            if (v > half) {
                const i32 t = k::Ftol(h * kDead + h);
                e.w32(cur, u32(v < t ? half : k::Ftol(h + double(v - t) * kGain)));
            } else {
                const i32 t = k::Ftol(h - h * kDead);
                e.w32(cur, u32(v > t ? half : k::Ftol(h - double(t - v) * kGain)));
            }
        }
        if (e.ri(j + 0xB30) != -1) continue;
        const u32 ty = e.r32(info + 8), c = e.r32(cur);
        auto pick = [&](u32 dir) { e.w32(j + 0xB30, u32(i)); e.w32(j + 0xB34, dir); };
        if (ty == 0 && c != 0) { pick(0); continue; }
        if (ty == 1) {
            const i32 half2 = e.ri(info + 0x18) / 2;
            if (i32(c) != half2) { pick(i32(c) >= half2 ? 1 : 0); continue; }
        }
        if (c != e.r32(e.r32(j + 0x294) + 4 * u32(i))) { pick(0); continue; }
        if (ty == 2 && u16(c) != 0xFFFF && (c == 0 || c == 9000 || c == 18000 || c == 27000))
            pick(c == 27000 ? 0 : c == 9000 ? 1 : c == 0 ? 2 : 3);
    }
    for (u32 kq = 0; kq < 0x5A; kq++) {
        const float v = std::fabs(e.vf(j, 0x24, {kq}));        // QueryValue
        if (v > 0.25f) {
            const u32 q = e.v(e.r32(int(::game::exe::var::timer)), 0x14);          // clock: {i64 ticks, i64 frequency}
            const auto i64 = [&](u32 a) { return int64_t(uint64_t(e.r32(a)) | uint64_t(e.r32(a + 4)) << 32); };
            const float t = float(double(i64(q)) / double(i64(q + 8)));
            e.wf(j + 0xB38, float(double(t) + 60.0));
            break;
        }
    }
    if (e.r8(j + 0xB3C)) {
        const u32 mk = e.mark(), st = e.local(16);
        e.call(::game::exe::fn::xinput::getState, 0, {0, st});                          // XInputGetState(0, &state)
        e.wf(j + 0xB40, float(double(e.r8(st + 6)) / 255.0));
        e.wf(j + 0xB44, float(double(e.r8(st + 7)) / 255.0));
        e.release(mk);
    }
    return 1;
}

// 00A97FA0 thiscall(vec<GUID 16 B>, src*) ret 4: checked std::vector push_back (in place 00A97880 / grow 00A97F10).
//  The exe's 4th arg to 00A97880 is a tag byte (0) in an uninitialised dword: only the low byte is meaningful.
template <class E> void GuidVectorAppend_A97FA0(E& e, u32 v, u32 src) {
    const u32 b = e.r32(v + 4);
    const u32 size = b ? (e.r32(v + 8) - b) >> 4 : 0;
    if (b && size < ((e.r32(v + 0xC) - b) >> 4)) {
        const u32 end = e.r32(v + 8);
        const u32 a[4] = {src, v, src, 0};
        e.raw(int(::game::exe::fn::guids::put), end, 1, a, 4, R_EAX);                  // fastcall(dest, n = 1; src, alloc, src, tag)
        e.w32(v + 8, end + 16);
        return;
    }
    const u32 end = e.r32(v + 8);
    if (b > end) e.call(::game::exe::fn::crt::invalidParameter, 0);                          // _invalid_parameter_noinfo
    const u32 mk = e.mark(), it = e.local(4);
    e.call(::game::exe::fn::guids::insert, v, {it, v, end, src});                    // _Insert_n(out where, vec, end, src)
    e.release(mk);
}

// C strcmp over exe memory (00BF7FBF) -> <0 / 0 / >0
template <class E> int StrCmp(E& e, u32 a, u32 b) {
    for (;; a++, b++) { const u8 x = e.r8(a), y = e.r8(b); if (x != y) return x < y ? -1 : 1; if (!x) return 0; }
}
// input key {u32 id, const char* name}: equal when the ids match and (id == 0 or the names match)
template <class E> bool InputKeyEq(E& e, u32 in, u32 key) {
    const u32 a = e.r32(in), b = e.r32(key);
    if (a != b) return false;
    if (a == 0) return true;
    return StrCmp(e, e.r32(in + 4), e.r32(key + 4)) == 0;
}
// 006A9F70 thiscall(settings, device, input*) ret 8 -> al: is the input one of the two halves of an axis pair of the device.
//  Device entry = map(settings + 8)[device] (0055C110); pairs vector at entry +60h/+64h (16 B: +4 begin / +8 end of keys).
template <class E> u32 InputSettingsIsInAxisPair_6A9F70(E& e, u32 st, u32 device, u32 in) {
    const u32 ent = e.call(::game::exe::fn::inputSettings::ofDevice, st + 8, {device});
    const u32 vb = ent + 0x5C;
    u32 it = e.r32(ent + 0x60);
    if (it > e.r32(ent + 0x64)) e.call(::game::exe::fn::crt::invalidParameter, 0);
    for (;;) {
        const u32 last = e.r32(vb + 8);
        if (e.r32(vb + 4) > last) e.call(::game::exe::fn::crt::invalidParameter, 0);
        if (it == last) return 0;
        if (it >= e.r32(vb + 8)) e.call(::game::exe::fn::crt::invalidParameter, 0);
        { const u32 b = e.r32(it + 4); if (!b || !((e.r32(it + 8) - b) >> 3)) e.call(::game::exe::fn::crt::invalidParameter, 0); }
        if (InputKeyEq(e, in, e.r32(it + 4))) return 1;
        { const u32 b = e.r32(it + 4); if (!b || ((e.r32(it + 8) - b) >> 3) <= 1) e.call(::game::exe::fn::crt::invalidParameter, 0); }
        if (InputKeyEq(e, in, e.r32(it + 4) + 8)) return 1;
        if (it >= e.r32(vb + 8)) e.call(::game::exe::fn::crt::invalidParameter, 0);
        it += 16;
    }
}
}  // namespace ci
