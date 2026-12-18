// phy_port4.h - luot 4 cua port_physics_1211 (11/12/2026): 64DD30 HudShipScreen45_Update (2259 lenh) chia khoi + cac ham
// trong remaining.txt. Dich tu ma may bsp_vanilla.exe (capstone, work/asm3 + work/asm4). Kiem theo NGUONG. CHUA THU trong game.
#pragma once
#include <limits>
#include "phy_math.h"
#include "phy_port3.h"

namespace phy {

// =====================================================================================================================
// 0064DD30 BSP_HudShipScreen45_Update(hud; float dt) thiscall, ret 4. HUD tau (man 45). Chia 8 khoi theo ma may:
//   K1 slide    64DD5F..64DE90  truot vao (+119h, +30h) -> AA8240(+F8h; vi tri noi suy)
//   K2 sight    64DE92..64E30C  ong ngam: hieu ung nay (+15Ch, E197F4/E197F0/E197E8, PointEffect 8687C0), B0CF80, 4DC940
//   K3 head     64E30C..64E415  64A960, +1ACh, 64ABD0, ga muc tieu +44h (415620 inline), 64A9F0(0.1)
//   K4 player   64E415..64F496  lenh nguoi choi: nut 98h (quay tau), menu lenh (Lua + hint AwardTracker), cum nut
//                               104h..127h -> +130h/+134h/+14Ch, bieu tuong hong (+BCh..+BFh) nhap nhay +10Ch
//   K5 menu     64F496..64F665  menu lenh mo (+157h): alpha +38h, nhap nhay +11Ch
//   K6 damage   64F665..64FD24  muc hu hong: +D4h/+C4h, 4 o +D8h (+150h), cac thanh F0h/E8h/ECh/F4h
//   K7 dir      64FD24..64FFA3  kim huong (64AAD0) + dao dong +124h/+12Ch theo dong ho QPC (1090AB0.vt14, E19808)
//   K8 gauges   64FFA3..6500C1  dong ho toc do/thiet bi/ngu loi (43B370), roi +188h = 0
// Thoat som (6500C8, KHONG ghi +188h): +5 == 0, +184h == 0, hint chua hien (690FD0) hoac hint dang hien = CF61C4.
// Inline: 438B10 (drv::sub_wrapped), 415620 (clamp3), 42BE90 (abs, -0 cho 0). Moi ham con khac goi qua exe.
// x87: cac phep tinh lam tron theo PC cua luong goi (xr: PC24 -> float, PC53 -> double); fstp dword -> (float).
namespace s45 {
inline double xr(double v) { return pc_mode() == PC24 ? (double)(float)v : v; }
inline float absr(float x) { return x > 0.0f ? x : -0.0f - x; }   // 42BE90
// fyl2x + frndint/f2xm1/fscale: 2^(y*log2(b)); t khong huu han -> NaN (inf - inf trong f2xm1)
inline float x87pow(float b, float y) {
    const double t = xr((double)y * std::log2((double)b));
    if (!std::isfinite(t)) return std::numeric_limits<float>::quiet_NaN();
    return (float)xr(std::exp2(t));
}
inline float clamp01(float r) { return 0.0f > r ? 0.0f : (r > 1.0f ? 1.0f : r); }
constexpr u32 gPlayerUnit = ::game::exe::var::playerObject, gHudRoot = ::game::exe::var::view, gSightT = ::game::exe::var::gameTime, gSightLast = ::game::exe::var::data::data_E197E8,
              gSightKick = ::game::exe::var::data::data_E197F4, gSightVel = ::game::exe::var::data::data_E197F0, gQpc = ::game::exe::var::timer, gDirTick = ::game::exe::var::data::data_E19808;

template <class E> void slide(E& e, u32 s, float dt) {
    if (e.r8(s + 0x119) == 0) return;
    const float t = (float)xr((double)e.rf(s + 0x30) - xr((double)dt * 3.0));
    e.wf(s + 0x30, t);
    const u32 u = e.r32(s + 0x184);
    if (0.0f > t || u == 0 || e.r16(s + 0xFC) != e.r16(u + 0x174)) e.wf(s + 0x30, 0.0f);
    const float t2 = e.rf(s + 0x30);
    if (t2 == 0.0f) {
        e.w8(s + 0x119, 0);
        call_v(e, ::game::exe::fn::widget::setPlace, e.r32(s + 0xF8), {s + 0x24});
        return;
    }
    const float k = (float)xr(1.0 - (double)t2);
    const float x5 = (float)xr((double)e.rf(s + 0x24) - 0.5), y5 = (float)xr((double)e.rf(s + 0x28) - 0.5);
    const float z0 = e.rf(s + 0x2C);
    const float zd = (float)xr((double)e.rf(s + 0x2C) - (double)z0);
    const float A = (float)xr((double)k * x5), B = (float)xr((double)y5 * k), C = (float)xr((double)k * zd);
    const u32 mk = e.local_mark();
    const u32 p = e.local(16);
    e.wf(p, (float)xr((double)A + 0.5));
    e.wf(p + 4, (float)xr((double)B + 0.5));
    e.wf(p + 8, (float)xr((double)C + z0));
    call_v(e, ::game::exe::fn::widget::setPlace, e.r32(s + 0xF8), {p});
    e.local_release(mk);
}

template <class E> void sight(E& e, u32 s, float dt) {
    const u32 G = call_i(e, ::game::exe::fn::settings::get, s, {});
    if (e.r32(s + 0x184) == 0 || e.r8(G + 0x44) == 0) {
        call_v(e, ::game::exe::fn::render::BSP_RenderService_SetSightBlur, e.r32(::game::exe::var::ship::updateSubmarine), {fu(0.0f), fu(0.0f)});
        return;
    }
    const float T = e.rf(gSightT);
    if (xr((double)T - e.rf(gSightLast)) > 0.10000000149011612) {
        const u32 im = call_i(e, ::game::exe::fn::input::get, 0, {});
        const u32 b = e.r32(im + 4) + 0x1CB0;
        if (e.r8(b + 0x28) != 0 && e.rf(b + 0x24) > 0.0f) {
            const float s14 = e.rf(vc(e, e.r32(s + 0x184), 0x114) + 0x1E4);
            const float s34 = e.rf(vc(e, e.r32(s + 0x184), 0x114) + 0x1E8);
            const float s20 = e.rf(vc(e, e.r32(s + 0x184), 0x114) + 0x1EC);
            float pick = 0.0f, v = 0.0f;
            bool hit = true;
            auto add15c = [&](u32 off) { e.wf(s + 0x15C, (float)xr((double)e.rf(G + off) + e.rf(s + 0x15C))); };
            if (0.10000000149011612 > xr((double)T - s20)) { pick = s20; add15c(0x48); v = e.rf(G + 0x64); }
            else if (0.10000000149011612 > xr((double)T - s34)) { pick = s34; add15c(0x4C); v = e.rf(G + 0x68); }
            else if (0.10000000149011612 > xr((double)T - s14)) { pick = s14; add15c(0x50); v = e.rf(G + 0x6C); }
            else hit = false;
            if (hit) {
                e.wf(gSightKick, (float)xr((double)v + e.rf(gSightKick)));
                e.wf(gSightLast, pick);
                const u32 mk = e.local_mark();
                const u32 out = e.local(16), M = e.local(64), slot = e.local(16);
                wm(e, M, identity());
                const u32 parent = e.r32(e.r32(s + 0x184) + 0x4A4);
                call_v(e, ::game::exe::fn::shared::fn_440490, slot, {s + 0xC + 4 * e.r32(::game::exe::var::data::data_E08CA8)});   // refptr copy vao o tham so
                const u32 r = e.call(::game::exe::fn::effect::startOnNode, out, std::initializer_list<u32>{e.r32(slot), M, 1, 0, 0}.begin(), 5,
                                     RET_EAX, parent).eax;
                const u32 h = e.r32(r);
                call_v(e, ::game::exe::fn::planes::releaseEffect, out, {});
                e.w8(h + 9, 1);
                e.local_release(mk);
            }
        }
    }
    {
        const u32 k = e.r32(e.r32(e.r32(gHudRoot) + 0x50) + 0x44);
        if (k == 1 || k == 2) e.wf(gSightKick, (float)xr((double)e.rf(gSightKick) - e.rf(G + 0x70)));
    }
    const double E0 = e.rf(gSightVel);
    const float acc = (float)xr(xr(-(double)e.rf(G + 0x5C) * E0) - xr((double)e.rf(G + 0x58) * e.rf(s + 0x15C)));
    const float E0n = (float)xr(E0 + xr((double)acc * dt));
    e.wf(gSightVel, E0n);
    const float v2 = (float)xr(xr((double)dt * E0n) + e.rf(s + 0x15C));
    e.wf(s + 0x15C, v2);
    if (v2 > 1.0f) e.wf(s + 0x15C, 1.0f);
    else if (4.9999998736893758e-05 > (double)v2) e.wf(s + 0x15C, 0.0f);
    float q = 0.0f;
    {
        const float x = e.rf(s + 0x15C);
        if (!(x == 0.0f)) q = x87pow(0.0f > x ? -0.0f - x : x, 1.0f);
    }
    {
        const float a2 = (float)xr((double)e.rf(G + 0x60) * e.rf(s + 0x15C));
        const float a1 = (float)xr(3.0 - xr((double)q + q));
        call_v(e, ::game::exe::fn::render::BSP_RenderService_SetSightBlur, e.r32(::game::exe::var::ship::updateSubmarine), {fu(a1), fu(a2)});
    }
    const float y = e.rf(G + 0x78);
    float pw = 0.0f;
    {
        const float x = e.rf(gSightKick);
        if (!(x == 0.0f)) pw = x87pow(0.0f > x ? -0.0f - x : x, y);
    }
    const float z = (float)xr(xr((double)e.rf(G + 0x74) * dt) * pw);
    const float Ek = e.rf(gSightKick);
    const float mn = Ek > z ? z : Ek;
    e.wf(gSightKick, (float)xr((double)Ek - mn));
    const float fov = (float)xr(1.0 - xr((double)e.rf(G + 0x7C) * e.rf(gSightKick)));
    call_v(e, ::game::exe::fn::session::setUnitView, e.r32(gGame), {fu(fov), 1});
}

template <class E> bool head(E& e, u32 s, float dt) {
    call_v(e, ::game::exe::fn::ships::BSP_HudShipScreen45_UpdateFormationIcon, s, {});
    e.w32(s + 0x1AC, e.r32(e.r32(e.r32(gHudRoot) + 0x4C) + 0x30) == 1 ? 1u : 0u);
    call_v(e, ::game::exe::fn::hud::BSP_HudWidgetQuadFade_Update, s + 0x18C, {fu(dt)});
    if (e.r8(s + 5) == 0 || e.r32(s + 0x184) == 0) return false;
    const u32 u = e.r32(s + 0x184);
    const float v = (float)xr(xr((double)e.rf(u + 0x980) + 0.5) / 1.5);
    const float tgt = hdg::clamp3(v, 0.0f, 1.0f);   // 415620
    const float cur = e.rf(s + 0x44);
    if (!(cur == tgt)) {
        const float d = (float)xr((double)tgt - cur);
        if (!(std::fabs(d) >= 0.001f)) e.wf(s + 0x44, tgt);
        else e.wf(s + 0x44, (float)xr((double)cur + xr((double)d / 3.0)));
    }
    call_v(e, ::game::exe::fn::planes::BSP_HudShipScreen45_UpdateThrottleIndicator, s, {fu(0.100000001f)});
    return true;
}

// nhap nhay bieu tuong hong (64F39A), chung cho 2 nhanh cua K4
template <class E> void damage_blink(E& e, u32 s, float dt) {
    if (!(e.r8(s + 0xBC) || e.r8(s + 0xBE) || e.r8(s + 0xBD) || e.r8(s + 0xBF))) return;
    const double d2 = xr((double)dt + dt);
    const float v = e.r8(s + 0x118) ? (float)xr(d2 + e.rf(s + 0x10C)) : (float)xr((double)e.rf(s + 0x10C) - d2);
    e.wf(s + 0x10C, v);
    const float v2 = e.rf(s + 0x10C);
    if (v2 > 0.699999988f) e.w8(s + 0x118, 0);
    if (0.20000000298023224 > (double)v2) e.w8(s + 0x118, 1);
    const u32 mk = e.local_mark();
    const u32 L = e.local(16);
    vc(e, e.r32(s + 0xAC), 0x54, {L});
    e.w32(L + 12, e.r32(s + 0x10C));
    for (u32 off : {0xACu, 0xB0u, 0xB4u, 0xB8u}) vc(e, e.r32(s + off), 0x50, {L});
    e.local_release(mk);
}

// 64E64F: kiem hint "CF61C4" (AwardTracker). false = thoat ham (6500C8).
template <class E> bool hint_gate(E& e) {
    if ((i32)e.r32(::game::exe::var::data::data_F8898C) <= 1) return true;
    const u32 mk = e.local_mark();
    const u32 S = e.local(16);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::text::REPAIR1STUSE});
    u32 at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
    const bool shown = (call_i(e, ::game::exe::fn::awardTracker::hasHintBeenShown, at, {S}) & 0xFF) != 0;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S, {});
    if (!shown) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::text::REPAIR1STUSE});
        at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
        call_v(e, ::game::exe::fn::awardTracker::triggerHint, at, {S, 1});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S, {});
        e.local_release(mk);
        return false;
    }
    at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
    const u32 r = call_i(e, ::game::exe::fn::awardTracker::copyActiveHintName, at, {S});
    const bool eq = (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, r, {::game::exe::var::text::REPAIR1STUSE}) & 0xFF) != 0;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S, {});
    e.local_release(mk);
    return !eq;
}

// 64E720: mo menu lenh neu Lua ShipClass[<+538h>.+70h].<CF5C88> khong phai true
template <class E> void open_order_menu(E& e, u32 s, u32 U) {
    const u32 mk = e.local_mark();
    const u32 L54 = e.local(32), LD0 = e.local(32), LBC = e.local(32), L94 = e.local(32), LA8 = e.local(32);
    const u32 g = call_i(e, ::game::exe::fn::lua::globals, e.r32(gGame) + 0x1A0C, {L54});
    call_i(e, ::game::exe::fn::lua::byName, g, {LD0, ::game::exe::var::text::VehicleClass});
    call_v(e, ::game::exe::fn::lua::end, L54, {});
    call_v(e, ::game::exe::fn::luaObject::construct, LBC, {});
    const u32 t = call_i(e, ::game::exe::fn::lua::byIndex, LD0, {L94, e.r32(e.r32(U + 0x538) + 0x70)});
    call_i(e, ::game::exe::fn::mission::valueAssign, LBC, {t});
    call_v(e, ::game::exe::fn::lua::end, L94, {});
    call_i(e, ::game::exe::fn::lua::byName, LBC, {LA8, ::game::exe::var::text::NoRepairGUI});
    bool skip = false;
    if (call_i(e, ::game::exe::fn::luaObject::isBoolean, LA8, {}) & 0xFF) skip = (call_i(e, ::game::exe::fn::mission::yesNo, LA8, {}) & 0xFF) == 1;
    if (!skip) {
        const u32 S18 = e.local(16), S3C = e.local(16), S24 = e.local(16), S34 = e.local(16), S4C = e.local(16);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S18, {::game::exe::var::text::REPPERMANENT});
        u32 at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
        const u32 r1 = call_i(e, ::game::exe::fn::awardTracker::copyActiveHintName, at, {S3C});
        u32 fl = 3;
        bool trig = false, tail = true;
        if (call_i(e, ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, r1, {S18}) & 0xFF) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S24, {::game::exe::var::text::REPAIR1STUSE});
            at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
            const u32 r2 = call_i(e, ::game::exe::fn::awardTracker::copyActiveHintName, at, {S34});
            fl = 0xF;
            if (call_i(e, ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, r2, {S24}) & 0xFF) { trig = true; tail = false; }
        }
        if (tail) {
            at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
            const u32 r3 = call_i(e, ::game::exe::fn::awardTracker::copyActiveHintName, at, {S4C});
            fl |= 0x10;
            trig = e.r32(r3) == 0;
        }
        if (fl & 0x10) call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S4C, {});
        if (fl & 8) call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S34, {});
        if (fl & 4) call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S24, {});
        if (fl & 2) call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S3C, {});
        if (fl & 1) call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S18, {});
        if (trig) {
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S24, {::game::exe::var::text::REPPERMANENT});
            at = call_i(e, ::game::exe::fn::hud::awards, 0, {});
            call_v(e, ::game::exe::fn::awardTracker::triggerHint, at, {S24, 0});
            call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, S24, {});
        }
        call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Close, e.r32(e.r32(gHudRoot) + 0x64), {});
        vc(e, e.r32(s + 0x38), 0x34, {1});
        const u32 C = e.local(16);
        for (int i = 0; i < 4; ++i) e.wf(C + 4 * i, 1.0f);
        call_v(e, ::game::exe::fn::shared::fn_AA85B0, e.r32(s + 0x38), {C});
        e.wf(s + 0x110, 0.0f);
        e.wf(s + 0x114, 0.0f);
        const bool b8 = vcb(e, U, 0x5C, {8});
        vc(e, e.r32(s + 0xA4), 0x34, {b8 ? 1u : 0u});
        vc(e, e.r32(s + 0xA8), 0x34, {b8 ? 0u : 1u});
        e.w32(s + 0x14C, 0);
        e.w8(s + 0x156, 1);
        e.w8(s + 0x157, 0);
        e.wf(s + 0x130, 0.0f);
        e.wf(s + 0x134, 0.0f);
        call_v(e, ::game::exe::fn::screens::showOnLevel3, 0, {0x45, 0});                                  // cdecl
        call_v(e, ::game::exe::fn::screens::openList, 0, {e.r32(gGame), 0x18, 0x19, 0});            // cdecl
        vc(e, e.r32(s + 0xA0), 0x34, {1});
    }
    call_v(e, ::game::exe::fn::lua::end, LA8, {});
    call_v(e, ::game::exe::fn::lua::end, LBC, {});
    call_v(e, ::game::exe::fn::lua::end, LD0, {});
    e.local_release(mk);
}

// 64EED8..64F0F2: cum nut 104h/105h/11Ch/11Dh/126h/127h -> +108h..+10Ah, +110h/+114h, +130h/+134h
template <class E> void order_axes(E& e, u32 s, float dt) {
    const u32 im = gGame;
    const float h104 = (float)call_d(e, ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, e.r32(im), {0x104});
    const float h105 = (float)call_d(e, ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, e.r32(im), {0x105});
    const float h11c = (float)call_d(e, ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, e.r32(im), {0x11C});
    const float h11d = (float)call_d(e, ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, e.r32(im), {0x11D});
    const float h126 = (float)call_d(e, ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, e.r32(im), {0x126});
    const float h127 = (float)call_d(e, ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, e.r32(im), {0x127});
    auto flags = [&](u8 a, u8 b, u8 c) { e.w8(s + 0x108, a); e.w8(s + 0x109, b); e.w8(s + 0x10A, c); };
    const float a127 = absr(h127);
    if (xr((double)absr(h126) + a127) > 0.80000001192092896) {
        if (0.0f > h127) {
            const float f = e.rf(s + 0x114);
            flags(0, 1, 0);
            e.wf(s + 0x130, 0.0f);
            if (0.10000000149011612 > (double)f) { e.wf(s + 0x110, 0.0f); e.wf(s + 0x114, -0.5f); e.wf(s + 0x134, -0.899999976f); }
            else { e.wf(s + 0x114, (float)xr((double)f - dt)); e.wf(s + 0x134, 0.0f); }
        } else if (h127 > 0.0f) {
            const float f = e.rf(s + 0x114);
            flags(0, 1, 0);
            e.wf(s + 0x130, 0.0f);
            if (f > -0.00999999978f) { e.wf(s + 0x110, 0.0f); e.wf(s + 0x114, 0.5f); e.wf(s + 0x134, 0.899999976f); }
            else { e.wf(s + 0x114, (float)xr((double)f + dt)); e.wf(s + 0x134, 0.0f); }
        } else if (0.0f > h126) {
            const float f = e.rf(s + 0x110);
            flags(0, 1, 0);
            e.wf(s + 0x134, 0.0f);
            if (f > -0.00999999978f) { e.wf(s + 0x110, 0.5f); e.wf(s + 0x114, 0.0f); e.wf(s + 0x130, -0.899999976f); }
            else { e.wf(s + 0x130, 0.0f); e.wf(s + 0x110, (float)xr((double)f + dt)); }
        } else if (h126 > 0.0f) {
            const float f = e.rf(s + 0x110);
            flags(0, 1, 0);
            e.wf(s + 0x134, 0.0f);
            if (0.00999999978f > f) { e.wf(s + 0x110, -0.5f); e.wf(s + 0x114, 0.0f); e.wf(s + 0x130, 0.899999976f); }
            else { e.wf(s + 0x130, 0.0f); e.wf(s + 0x110, (float)xr((double)f - dt)); }
        }
        return;
    }
    const float c = absr(h11d), d = absr(h11c);
    const double X = xr((double)d + c);
    const float e105 = absr(h105);
    const double Y = xr((double)absr(h104) + e105);
    if (X > Y) {
        flags(1, 0, 0);
        const float sv = (float)xr((double)e.rf(s + 0x130) + xr((double)h11c / 3.0));
        e.wf(s + 0x130, sv);
        const float tv = (float)xr(xr((double)h11d / 3.0) + e.rf(s + 0x134));
        e.wf(s + 0x134, tv);
        if (d > c) {
            if (sv > 0.550000012f) { e.wf(s + 0x130, 0.600000024f); e.wf(s + 0x134, 0.0f); }
            if (-0.550000012f > e.rf(s + 0x130)) { e.wf(s + 0x130, -0.600000024f); e.wf(s + 0x134, 0.0f); }
        } else {
            if (tv > 0.550000012f) { e.wf(s + 0x134, 0.600000024f); e.wf(s + 0x130, 0.0f); }
            if (-0.550000012f > e.rf(s + 0x134)) { e.wf(s + 0x134, -0.600000024f); e.wf(s + 0x130, 0.0f); }
        }
    } else if (Y > X) {
        e.wf(s + 0x130, h104);
        flags(0, 0, 1);
        e.wf(s + 0x134, h105);
    } else if (X == Y) {
        if (e.r8(s + 0x109) && 0.589999974f > absr(e.rf(s + 0x134)) && 0.589999974f > absr(e.rf(s + 0x130))) {
            e.wf(s + 0x134, 0.0f); e.wf(s + 0x130, 0.0f); e.wf(s + 0x110, 0.0f); e.wf(s + 0x114, 0.0f);
        }
        if (e.r8(s + 0x10A)) { e.wf(s + 0x130, 0.0f); e.wf(s + 0x134, 0.0f); }
    }
}

// 64F0F2..64F39A: huong +14Ch (0..4) -> 5 nut +90h..+A0h + chu C0h
template <class E> void order_sector(E& e, u32 s) {
    const float a1 = absr(e.rf(s + 0x134));
    if (0.40000000596046448 > (double)a1 && 0.40000000596046448 > (double)absr(e.rf(s + 0x130))) {
        e.w32(s + 0x14C, 0);
    } else if ((double)a1 > (double)absr(e.rf(s + 0x130))) {
        const float v = e.rf(s + 0x134);
        if ((double)v > 0.40000000596046448) e.w32(s + 0x14C, 1);
        else if (-0.40000000596046448 > (double)v) e.w32(s + 0x14C, 4);
    } else {
        const float v = e.rf(s + 0x130);
        if ((double)v > 0.40000000596046448) e.w32(s + 0x14C, 3);
        else if (-0.40000000596046448 > (double)v) e.w32(s + 0x14C, 2);
    }
    for (u32 off : {0x90u, 0x94u, 0x98u, 0x9Cu, 0xA0u}) vc(e, e.r32(s + off), 0x34, {0});
    const u32 k = e.r32(s + 0x14C);
    u32 w = 0xA0, txt = ::game::exe::var::text::ingame_repair_body;
    if (k == 2) { w = 0x90; txt = ::game::exe::var::text::ingame_repair_armament; }
    else if (k == 4) { w = 0x98; txt = ::game::exe::var::text::ingame_repair_water; }
    else if (k == 1) { w = 0x9C; txt = 0; }
    else if (k == 3) { w = 0x94; txt = ::game::exe::var::text::ingame_repair_fire; }
    vc(e, e.r32(s + w), 0x34, {1});
    if (k == 1) {
        const u32 cls = e.r32(e.r32(gPlayerUnit) + 0x538);
        txt = vcb(e, cls, 0x18, {8}) ? ::game::exe::var::text::ingame_repair_periscope : ::game::exe::var::text::ingame_repair_engine;
    }
    call_v(e, ::game::exe::fn::widget::setText, e.r32(s + 0xC0), {txt, 1});
}

// K4 64E415..64F496. false = thoat ham.
template <class E> bool player(E& e, u32 s, float dt) {
    u32 U = e.r32(gPlayerUnit);
    if (U == 0) return true;
    if (!vcb(e, U, 0x5C, {6})) return true;
    if (!(call_i(e, ::game::exe::fn::unit::isLocalPlayersRole, e.r32(gPlayerUnit), {0}) & 0xFF)) return true;
    if (!vcb(e, e.r32(gPlayerUnit), 0x5C, {8})) {
        const u32 ed = e.r32(gPlayerUnit);
        bool go = (call_i(e, ::game::exe::fn::input::actionPressed, e.r32(gGame), {0x98}) & 0xFF) != 0;
        bool held = false;
        if (!go) {
            held = (call_i(e, ::game::exe::fn::camera::BSP_InputManager_IsActionHeld, e.r32(gGame), {0x98}) & 0xFF) != 0;
            go = held && e.rf(s + 0x160) >= 0.0f;
        }
        if (go) {
            const float x = e.rf(s + 0x160);
            if (0.0f > x) {
                e.w32(ed + 0x630, 0xFFFFFFFFu);
                e.wf(s + 0x160, dt);
                const u32 q = e.r32(e.r32(e.r32(gHudRoot) + 0x4C) + 0x40);
                const float nv = q ? -0.0f - e.rf(q + 0x384) : 0.0f;
                const float h = (float)call_d(e, vfn(e, ed, 0x50), ed, {});
                const float w = drv::sub_wrapped(nv, h);   // 438B10
                const u32 mk = e.local_mark();
                const u32 msg = e.local(64);
                const u32 m = call_i(e, ::game::exe::fn::network::BSP_SessionMessage7B_Construct, msg, {fu(-w)});
                call_v(e, ::game::exe::fn::message::sendToHost, ed, {m, 2, 0});
                e.local_release(mk);
            } else {
                const float x2 = (float)xr((double)x + dt);
                e.wf(s + 0x160, x2);
                if (x2 > 1.0f && (call_i(e, ::game::exe::fn::ships::ship_spectate_last_catapulted_009539e0, ed, {}) & 0xFF)) e.wf(s + 0x160, -1.0f);
            }
        } else if (e.rf(s + 0x160) >= 0.0f) {
            e.wf(s + 0x160, -1.0f);
            e.w32(ed + 0x630, 0xFFFFFFFFu);
        }
    }
    U = e.r32(gPlayerUnit);
    if (U == 0 || !vcb(e, U, 0x5C, {6})) return true;
    U = e.r32(gPlayerUnit);
    if (e.r8(e.r32(U + 0x538) + 0xD0) == 0) return true;
    if (e.r8(s + 0x157)) return true;
    bool menu_input = (call_i(e, ::game::exe::fn::camera::BSP_InputManager_IsActionHeld, e.r32(gGame), {0xEF}) & 0xFF) != 0;
    if (menu_input) {
        const u32 root = e.r32(gHudRoot);
        if (call_i(e, ::game::exe::fn::hud::BSP_HudOrderMenu_IsOpen, e.r32(root + 0x64), {}) & 0xFF) menu_input = false;
        else if (e.r8(e.r32(root + 0x5C) + 5) != 0) menu_input = false;
    }
    if (!menu_input) {
        if ((call_i(e, ::game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame, e.r32(gGame), {0xEF}) & 0xFF) && e.r8(s + 0x156)) {
            const u32 mk = e.local_mark();
            const u32 msg = e.local(64);
            const u32 m = call_i(e, ::game::exe::fn::network::BSP_SessionMessage160_Construct, msg, {e.r32(s + 0x14C)});
            call_v(e, ::game::exe::fn::message::sendToHost, e.r32(gPlayerUnit), {m, 7, 0});
            e.w8(s + 0x156, 0);
            e.w8(s + 0x157, 1);
            e.wf(s + 0x158, 0.0f);
            call_v(e, ::game::exe::fn::hudHintsScreen::dismiss, e.r32(e.r32(gHudRoot) + 0xA8), {});
            call_v(e, ::game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, call_i(e, ::game::exe::fn::hud::awards, 0, {}), {});
            e.local_release(mk);
        }
    } else {
        if (!hint_gate(e)) return false;
        if (e.r8(s + 0x156) == 0) open_order_menu(e, s, U);
        const u8 c = e.r8(e.r32(U + 0x538) + 0xD0);
        e.w8(s + 0xBC, 0); e.w8(s + 0xBD, 0); e.w8(s + 0xBF, 0); e.w8(s + 0xBE, 0);
        if (c) {
            if (vcb(e, U, 0x5C, {8})) e.w8(s + 0xBE, e.r32(U + 0x122C) == 2 ? 1 : 0);
            else e.w8(s + 0xBE, e.r8(U + 0x9E5));
            for (u32 m = e.r32(U + 0x48); m; m = e.r32(m + 0x44))
                if (vcb(e, m, 0x5C, {0x20}) && e.r8(m + 0x5D)) { e.w8(s + 0xBF, 1); break; }
            if (call_d(e, ::game::exe::fn::shared::fn_939F80, U + 0xA20, {}) > 0.89999997615814209) e.w8(s + 0xBC, 1);
            if (call_d(e, ::game::exe::fn::shared::fn_939F70, U + 0xA20, {}) > 0.89999997615814209) e.w8(s + 0xBD, 1);
        }
        call_v(e, ::game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Resume, e.r32(e.r32(gHudRoot) + 0x50), {});
        call_v(e, ::game::exe::fn::ships::BSP_HudShipScreen45_ClearTimedEntry, e.r32(e.r32(gHudRoot) + 0x40), {});
        vc(e, e.r32(s + 0xB0), 0x34, {e.r8(s + 0xBD) ? 1u : 0u});
        vc(e, e.r32(s + 0xB8), 0x34, {e.r8(s + 0xBE) ? 1u : 0u});
        vc(e, e.r32(s + 0xB4), 0x34, {e.r8(s + 0xBC) ? 1u : 0u});
        vc(e, e.r32(s + 0xAC), 0x34, {e.r8(s + 0xBF) ? 1u : 0u});
        order_axes(e, s, dt);
        order_sector(e, s);
    }
    damage_blink(e, s, dt);
    return true;
}

// K5 64F496..64F665
template <class E> void menu(E& e, u32 s, float dt) {
    if (e.r8(s + 0x157)) {
        const u32 mk = e.local_mark();
        const u32 L = e.local(16), L2 = e.local(16);
        vc(e, e.r32(s + 0x38), 0x54, {L});
        const float sv = (float)xr((double)e.rf(s + 0x158) + dt);
        e.wf(s + 0x158, sv);
        if (sv > 0.5f) e.wf(L + 12, (float)xr((double)e.rf(L + 12) - xr((double)dt + dt)));
        if (0.0f >= e.rf(L + 12)) {
            e.wf(L + 12, 1.0f);
            call_v(e, ::game::exe::fn::ships::BSP_HudShipScreen_CloseOrderMenu, s, {});
        }
        call_v(e, ::game::exe::fn::shared::fn_AA85B0, e.r32(s + 0x38), {L});
        const double d7 = xr((double)dt * 7.0);
        const float v = e.r8(s + 0x120) ? (float)xr(d7 + e.rf(s + 0x11C)) : (float)xr((double)e.rf(s + 0x11C) - d7);
        e.wf(s + 0x11C, v);
        const float v2 = e.rf(s + 0x11C);
        if ((double)v2 > 0.99000000953674316) e.w8(s + 0x120, 0);
        if (0.00999999978f > v2) e.w8(s + 0x120, 1);
        const u32 r = vc(e, e.r32(s + 0x90), 0x54, {L2});
        for (int i = 0; i < 4; ++i) e.w32(L + 4 * i, e.r32(r + 4 * i));
        e.w32(L + 12, e.r32(s + 0x11C));
        for (u32 off : {0x90u, 0x94u, 0x98u, 0x9Cu, 0xA0u}) vc(e, e.r32(s + off), 0x50, {L});
        e.local_release(mk);
        if (e.r8(s + 0x157)) return;
    }
    if (e.r8(s + 0x156) == 0) {
        const u32 root = e.r32(gHudRoot);
        const u32 o = e.r32(root + 0x64);
        if (e.r8(o + 0x81) == 0 && e.r8(o + 0x82) == 0) call_v(e, ::game::exe::fn::weaponGroups::suspend, e.r32(root + 0x50), {});
    }
}

// thanh muc (on: vt34(1) + ABE6E0 hoac muc AA8B00(2) +Ch = kep [0,1], +10h = 1)
template <class E> void bar(E& e, u32 s, u32 off, float r) {
    vc(e, e.r32(s + off), 0x34, {1});
    if (e.r8(s + 0x188)) {
        call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, e.r32(s + off), {fu(r), 0, 0, fu(1.0f)});
    } else {
        const u32 t = call_i(e, ::game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, e.r32(s + off), {2});
        e.wf(t + 0xC, clamp01(r));
        e.wf(t + 0x10, 1.0f);
    }
}

// G.+3E4h vector<{?, ?, char* name +8, float +Ch, ...} 14h byte>; kiem cua checked iterator nhu exe (BF6713)
template <class E> u32 jam_entry(E& e, u32 i) {
    const u32 G = call_i(e, ::game::exe::fn::settings::get, 0, {});
    const u32 beg = e.r32(G + 0x3E8);
    if (beg == 0 || i >= (u32)((i32)(e.r32(G + 0x3EC) - beg) / 20)) invalid_param(e);
    return e.r32(G + 0x3E8) + 20 * i;
}

// K6 64F665..64FD24
template <class E> void damage(E& e, u32 s, float dt) {
    if (e.r32(gPlayerUnit) == 0 || !vcb(e, e.r32(gPlayerUnit), 0x5C, {6})) return;
    const bool b8 = vcb(e, e.r32(gPlayerUnit), 0x5C, {8});
    vc(e, e.r32(s + 0xD4), 0x34, {b8 ? 1u : 0u});
    vc(e, e.r32(s + 0xC4), 0x34, {b8 ? 0u : 1u});
    switch (e.r32(e.r32(gPlayerUnit) + 0xA44)) {
    case 0: e.w32(s + 0x150, 0xFFFFFFFFu); break;
    case 4: e.w32(s + 0x150, 0); break;
    case 3: e.w32(s + 0x150, 1); break;
    case 5: case 1: e.w32(s + 0x150, 2); break;
    case 2: e.w32(s + 0x150, 3); break;
    default: break;
    }
    {
        const u32 mk = e.local_mark();
        const u32 L = e.local(16);
        const double d2 = xr((double)dt + dt);
        for (u32 i = 0; i < 4; ++i) {
            vc(e, e.r32(s + 0xD8 + 4 * i), 0x54, {L});
            const float al = e.rf(L + 12);
            if (i == e.r32(s + 0x150)) e.wf(L + 12, 1.0f > al ? (float)xr(d2 + al) : 1.0f);
            else e.wf(L + 12, al > 0.0f ? (float)xr((double)al - d2) : 0.0f);
            vc(e, e.r32(s + 0xD8 + 4 * i), 0x50, {L});
        }
        e.local_release(mk);
    }
    const u32 U = e.r32(gPlayerUnit);
    if (vcb(e, U, 0x5C, {8})) {
        const u32 G1 = call_i(e, ::game::exe::fn::settings::get, 0, {});
        const float x = e.rf(U + 0x125C);
        const u32 G2 = call_i(e, ::game::exe::fn::settings::get, 0, {});
        const float r = (float)xr(xr((double)e.rf(G1 + 0x4C4) - x) / e.rf(G2 + 0x4C4));
        if (r > 0.00999999978f && 0.99000000953674316 > (double)r) bar(e, s, 0xF0, r);
        else vc(e, e.r32(s + 0xF0), 0x34, {0});
    } else {
        float jam = 0.0f;
        for (u32 i = 0;; ++i) {
            const u32 G = call_i(e, ::game::exe::fn::settings::get, 0, {});
            const u32 beg = e.r32(G + 0x3E8);
            if (beg == 0 || i >= (u32)((i32)(e.r32(G + 0x3EC) - beg) / 20)) break;
            const u32 name = e.r32(jam_entry(e, i) + 8);
            if (name && (i32)call_i(e, ::game::exe::fn::other::stricmp, 0, {name, ::game::exe::var::text::EngineJam}) == 0) jam = e.rf(jam_entry(e, i) + 0xC);
        }
        const float r = (float)xr(call_d(e, ::game::exe::fn::planes::BSP_RepairTask_EngineJamSeconds, U + 0xA20, {}) / jam);
        if (r > 0.00999999978f) bar(e, s, 0xF0, r);
        else vc(e, e.r32(s + 0xF0), 0x34, {0});
    }
    {
        const float x = e.rf(U + 0xA60);
        const float r = (float)xr(call_d(e, ::game::exe::fn::shared::fn_939F80, U + 0xA20, {}) / x);
        if (r > 0.00999999978f) bar(e, s, 0xE8, r);
        else vc(e, e.r32(s + 0xE8), 0x34, {0});
    }
    {
        const float x = e.rf(U + 0xA5C);
        const float r = (float)xr(call_d(e, ::game::exe::fn::shared::fn_939F70, U + 0xA20, {}) / x);
        if (r > 0.00999999978f) bar(e, s, 0xEC, r);
        else vc(e, e.r32(s + 0xEC), 0x34, {0});
    }
    float best = 0.0f;
    for (u32 m = e.r32(U + 0x48); m; m = e.r32(m + 0x44)) {
        if (vcb(e, m, 0x5C, {4}) && !vcb(e, m, 0x5C, {0xF}) && vcb(e, m, 0x5C, {0x20}) &&
            e.r32(e.r32(m + 0x3F4) + 0x80) != 1 && e.r8(m + 0x378)) {
            const float q = e.rf(m + 0x36C);
            const double rr = xr(xr((double)q - e.rf(m + 0x370)) / q);
            if (rr > (double)best) best = (float)rr;
        }
    }
    if (best > 0.00999999978f) bar(e, s, 0xF4, best);
    else vc(e, e.r32(s + 0xF4), 0x34, {0});
}

// K7 64FD24..64FFA3
template <class E> void dir(E& e, u32 s) {
    if (e.r32(s + 0x184)) call_d(e, ::game::exe::fn::shared::fn_939F70, e.r32(s + 0x184) + 0xA20, {});
    if (e.r32(s + 0x184)) call_d(e, ::game::exe::fn::shared::fn_939F80, e.r32(s + 0x184) + 0xA20, {});
    const float d = e.r32(s + 0x184) ? (float)call_d(e, ::game::exe::fn::ships::BSP_HudShipScreen45_UpdateDirIcon, s, {}) : 0.0f;
    const float cur = e.rf(s + 0x128);
    if (!(cur == d)) {
        e.wf(s + 0x128, d);
        e.wf(s + 0x12C, (float)xr(xr(xr((double)cur - d) * 4.0) + e.rf(s + 0x12C)));
    }
    if (e.rf(s + 0x12C) == 0.0f) return;
    auto qpc_ms = [&]() {
        const u32 o = e.r32(gQpc);
        const u32 P = call_i(e, vfn(e, o, 0x14), o, {});
        const int64_t cnt = (int64_t)((uint64_t)e.r32(P) | ((uint64_t)e.r32(P + 4) << 32));
        const int64_t frq = (int64_t)((uint64_t)e.r32(P + 8) | ((uint64_t)e.r32(P + 12) << 32));
        const float t0 = (float)xr((double)cnt / (double)frq);
        return (float)xr((double)t0 * 1000.0);
    };
    const i32 n = (i32)(e.r32(gDirTick) + 0x21);
    double N = (double)n;
    if (n < 0) N = xr(N + 4294967296.0);
    if (!((double)qpc_ms() > N)) return;
    const float t1 = qpc_ms();
    const float vv = e.rf(s + 0x12C);
    int64_t ti = (int64_t)0x8000000000000000ull;   // fistp (cat): ngoai mien / NaN -> integer indefinite
    if (t1 > -9.2233720368547758e18f && t1 < 9.2233720368547758e18f) ti = (int64_t)t1;
    e.w32(gDirTick, (u32)(uint64_t)ti);
    const int sg = 0.0f > vv ? -1 : (vv > 0.0f ? 1 : 0);
    const float w = (float)xr((double)vv + sg);
    const float q = 0.0f > w ? (float)xr(-(double)w * w) : (float)xr((double)w * w);
    const float m = (float)xr((double)q * 10.0);
    float lim = m;
    if (-2.66666675f > m) lim = -2.66666675f;
    else if (m > 2.66666675f) lim = 2.66666675f;
    const float L = std::fabs(lim), negL = -L;
    const float sc = (float)xr((double)vv * 32.0);
    const float c = negL > sc ? negL : (sc > L ? L : sc);
    e.wf(s + 0x124, (float)xr(xr(xr(3.1415927410125732 * c) / 180.0) + e.rf(s + 0x124)));
    e.wf(s + 0x12C, (float)xr((double)vv - xr((double)c * 0.03125)));
}

// K8 64FFA3..6500C1
template <class E> void gauges(E& e, u32 s, float dt) {
    if (e.r32(s + 0x184) == 0) return;
    const float sp = (float)xr(call_d(e, ::game::exe::fn::body::axisSpeed, e.r32(e.r32(s + 0x184) + 0x1018), {}) * 1.9440000057220459);
    call_v(e, ::game::exe::fn::hud::BSP_HudDigitGauge_Update, e.r32(s + 0x78), {fu(sp), fu(dt)});
    if (e.r8(s + 0x105)) {
        call_v(e, ::game::exe::fn::hud::BSP_HudDigitGauge_Update, e.r32(s + 0x7C), {fu((float)(i32)e.r32(e.r32(s + 0x184) + 0x638)), fu(dt)});
    } else if (e.r8(s + 0x106)) {
        const u32 u = e.r32(s + 0x184);
        const i32 v = e.rf(u + 0x1124) == 0.0f ? (i32)e.r32(e.r32(u + 0x538) + 0x790) : 0;
        call_v(e, ::game::exe::fn::hud::BSP_HudDigitGauge_Update, e.r32(s + 0x7C), {fu((float)v), fu(dt)});
    } else if (e.r8(s + 0x104)) {
        const i32 n = (i32)call_i(e, ::game::exe::fn::other::BSP_Unit_CountDevices25Ready, e.r32(s + 0x184), {fu(dt)});   // ret 0: dt o lai = tham so 2 cua 43B370
        call_v(e, ::game::exe::fn::hud::BSP_HudDigitGauge_Update, e.r32(s + 0x7C), {fu((float)n), fu(dt)});
    }
    if (e.r8(s + 0x107)) {
        const i32 n = (i32)call_i(e, ::game::exe::fn::weapons::BSP_Unit_TorpedoStockTotal, e.r32(s + 0x184), {fu(dt)});   // ret 0, nhu tren
        call_v(e, ::game::exe::fn::hud::BSP_HudDigitGauge_Update, e.r32(s + 0x80), {fu((float)n), fu(dt)});
    }
}
}  // namespace s45

template <class E> void hud_ship45_update(E& e, u32 s, float dt) {
    s45::slide(e, s, dt);
    s45::sight(e, s, dt);
    if (!s45::head(e, s, dt)) return;
    if (!s45::player(e, s, dt)) return;
    s45::menu(e, s, dt);
    s45::damage(e, s, dt);
    s45::dir(e, s);
    s45::gauges(e, s, dt);
    e.w8(s + 0x188, 0);
}

// =====================================================================================================================
// Lo A (luot 4): ham nho trong remaining.txt, theo thu tu % inclusive. Moi ham dich tu work/asm4/<dia chi>_*.asm.
namespace lo4 {
// refptr: InterlockedDecrement qua IAT CE2220; = 0 -> vt0 (destructor)
template <class E> void ref_release(E& e, u32 p) {
    if (call_i(e, e.r32(::game::exe::var::imports::interlockedDecrement), 0, {p + 4}) == 0) call_v(e, e.r32(e.r32(p)), p, {});
}
// danh sach UnitList (std::list: node {next +0? , prev?, ...}; tim node co +8 == u roi 4837D0 erase)
template <class E> void detach_list(E& e, u32 s, u32 head_off) {
    call_v(e, ::game::exe::fn::ship::leaves, s, {});
    const u32 L = e.r32(s + 0x30);
    for (u32 n = e.r32(L + head_off + 4); n; n = e.r32(n + 4))
        if (e.r32(n + 8) == s) { call_v(e, ::game::exe::fn::list::erase, L + head_off, {n}); return; }
}
}  // namespace lo4

// 006E0060 BSP_Battleship_DetachFromWorldLists (ret 0): 6DFFC0 + xoa khoi list [+30h]+B4h
template <class E> void battleship_detach(E& e, u32 s) { lo4::detach_list(e, s, 0xB4); }
// 00758FE0 BSP_MotherShip_DetachFromWorldLists (ret 0): nhu tren, list +84h
template <class E> void mothership_detach(E& e, u32 s) { lo4::detach_list(e, s, 0x84); }

// 004ACFA0 BSP_ShipPart_Destruct (ret 0): vtable con, dung effect +188h (867B10, +9 = 1), nha refptr, 487380 base.
// `neg; sbb; test eax, E186ECh` = (fx != 0) (hang so E186EC khac 0).
template <class E> void ship_part_destruct(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CE6E10);
    e.w32(s + 0x10, ::game::exe::var::rdata::rdata_CE6DF8);
    e.w32(s + 0x24, ::game::exe::var::rdata::rdata_CE6DF0);
    u32 fx = e.r32(s + 0x188);
    if (fx) {
        call_v(e, ::game::exe::fn::pointEffect::stopAllParts, fx, {});
        e.w8(fx + 9, 1);
    }
    fx = e.r32(s + 0x188);
    if (fx) {
        lo4::ref_release(e, fx);
        e.w32(s + 0x188, 0);
    }
    call_v(e, ::game::exe::fn::other::BSP_ClassEntity37_DestructBase, s, {});
}

// 00963F90 BSP_SubmarineClass_Destruct (ret 0): nha refptr +80Ch, 963600 base
template <class E> void submarine_class_destruct(E& e, u32 s) {
    const u32 p = e.r32(s + 0x80C);
    if (p) {
        lo4::ref_release(e, p);
        e.w32(s + 0x80C, 0);
    }
    call_v(e, ::game::exe::fn::ships::BSP_ShipClass_DestructBase_00963600, s, {});
}

// 009CFF40 BSP_PilotBot_CreateTakeoffTask: REG ecx = a, edx = b; ret 0. new(4D4h) -> 9CF8E0(a, b) hoac 0.
template <class E> u32 pilot_create_takeoff_task(E& e, u32 a, u32 b) {
    const u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x4D4});   // cdecl
    return p ? call_i(e, ::game::exe::fn::planes::TakeoffTask_Construct, p, {a, b}) : 0;
}

// 009A2FB0 BSP_BotTaskCloseToShipFactory_Create(a0, a1) ret 8, ecx khong dung: new(554h) -> 9A2E50(a0, a1) hoac 0.
template <class E> u32 bot_close_to_ship_create(E& e, u32 a0, u32 a1) {
    const u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x554});
    return p ? call_i(e, ::game::exe::fn::ships::BSP_BotTaskCloseToShip_ConstructFromStream, p, {a0, a1}) : 0;
}

// 006FFFE0 BSP_DummySubmarineClass_CreateEntity(a0) ret 4: new(4BCh) BF55BE + memset 0 + 6FF800(a0); [r+314h] = cls.
template <class E> u32 dummy_sub_create_entity(E& e, u32 cls, u32 a0) {
    const u32 p = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {0x4BC});
    call_v(e, ::game::exe::fn::other::memset, 0, {p, 0, 0x4BC});
    const u32 r = p ? call_i(e, ::game::exe::fn::launch::makeDummySubmarine, p, {a0}) : 0;
    e.w32(r + 0x314, cls);
    return r;
}

// 0048BF80 BSP_LandingTroop_OnMemberEntityReleased(ent) ret 4. 3 std::list o +B4h (head +B8h, size +BCh, buoc 0Ch).
// Node: next +0, prev +4, +8 rec, +Ch ent, +18h obj. Xoa node DAU TIEN co +Ch == ent moi list (free BF65AC).
template <class E> void landing_troop_member_released(E& e, u32 s, u32 ent) {
    if (ent) {
        e.w32(s + 0x18, e.r32(::game::exe::var::gameTime));
        vc(e, ent, 0x114, {0});
    }
    for (u32 k = 0; k < 3; ++k) {
        const u32 L = s + 0xB8 + 0xC * k;
        u32 n = e.r32(e.r32(L));
        while (n != e.r32(L) && e.r32(n + 0xC) != ent) n = e.r32(n);
        if (n == e.r32(L)) continue;
        const u32 d = e.r32(n + 8);
        if (e.r8(d + 0x38)) {
            const u32 u = e.r32(e.r32(s + 0xD8));
            const u32 want = u ? u + 0x1E4 : 0;
            const u32 o = e.r32(n + 0x18);
            if (o != want && o) vc(e, o, 0, {1});
        }
        e.w32(e.r32(n + 4), e.r32(n));
        e.w32(e.r32(n) + 4, e.r32(n + 4));
        call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {n});   // cdecl free
        e.w32(L + 4, e.r32(L + 4) - 1);
    }
}

// 00761FF0 BSP_SessionMessage_SHIP_LEAK_Write(BitCursor*) ret 4
template <class E> void msg_ship_leak_write(E& e, u32 s, u32 w) {
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteByteBits, w, {e.r8(s + 0x10), 8});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteWordBits, w, {e.r16(s + 0x18), 0xC});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteBoolean, w, {e.r8(s + 0x1A)});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, w, {e.r32(s + 0x1C), 6});
    for (u32 off : {0x20u, 0x24u, 0x28u}) call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, w, {x87copy(e.r32(s + off)), 0, 1, 0x7F7FFFFFu, 0x20});
}

// 006D0050 BSP_MotherShipSite_HandleElevatorMessage(u32 up, plane, float t) ret 0Ch
template <class E> void mothership_elevator_message(E& e, u32 s, u32 up, u32 plane, u32 t) {
    const bool b = (up & 0xFF) != 0;
    const u32 el = s + 0x44;
    if (plane) {
        if (b) {
            const u32 h = e.r32(s + 0xB8);
            call_v(e, ::game::exe::fn::planes::placeOnDeck, plane, {h ? h + 0x1188 : 0u});
            call_v(e, ::game::exe::fn::planes::BSP_ElevatorPlatform_GoUpWithPlane, el, {plane});
        } else {
            call_v(e, ::game::exe::fn::planes::BSP_ElevatorPlatform_TakePlaneDown, el, {plane});
        }
    } else {
        call_v(e, b ? ::game::exe::fn::other::BSP_ElevatorPlatform_SendEmptyUp : ::game::exe::fn::other::BSP_ElevatorPlatform_SendEmptyDown, el, {});
    }
    if (net_role(e) == 2) call_v(e, ::game::exe::fn::other::BSP_ElevatorPlatform_StartTravel, el, {up, x87copy(t)});
}

// 0042DFD0 BSP_SubmarineCamera_CopyStateIfSameTarget(other) ret 4
template <class E> void subcam_copy_if_same(E& e, u32 s, u32 o) {
    const u32 t = e.r32(s + 0x3AC);
    e.w8(s + 0x404, 1);
    if (t != e.r32(o + 0x3AC)) return;
    call_v(e, ::game::exe::fn::ships::BSP_ShipCamera_CopyState, s, {o});
    for (u32 off : {0x3F8u, 0x3FCu, 0x400u}) e.w32(s + off, x87copy(e.r32(o + off)));
    e.w32(s + 0x40C, e.r32(o + 0x40C));
    e.w8(s + 0x405, 0);
}

// 009D5FD0 BSP_ShipAiDebug_ColourRecordB (ret 0): mau tinh {0,1,1,1} o F8A6DC (guard F8A6EC bit 0), tra dia chi
template <class E> u32 shipai_debug_colour_b(E& e) {
    if ((e.r8(::game::exe::var::data::data_F8A6EC) & 1) == 0) {
        e.w32(::game::exe::var::data::data_F8A6EC, e.r32(::game::exe::var::data::data_F8A6EC) | 1);
        e.wf(::game::exe::var::data::data_F8A6DC, 0.0f);
        e.wf(::game::exe::var::data::data_F8A6E0, 1.0f);
        e.wf(::game::exe::var::data::data_F8A6E4, 1.0f);
        e.wf(::game::exe::var::data::data_F8A6E8, 1.0f);
    }
    return ::game::exe::var::data::data_F8A6DC;
}

// 00827FB0 BSP_ShipClass_LandsTroops (ret 0) -> al
template <class E> u32 ship_class_lands_troops(E& e, u32 s) {
    return (e.r32(s + 0x78C) != 0 && e.r32(s + 0x790) != 0) ? 1u : 0u;
}

// 009E2FB0 BSP_ShipAi_LatchCommandTarget(cmd) ret 4 -> eax = self. Diem = cmd+8 (neu byte cmd+1) hoac Vector3 0.
// Doi doi tuong: Observer 6952A0 (huy, ecx = cu, edx = self) / 694A60 (dang ky, ecx = moi, edx = self).
template <class E> u32 shipai_latch_target(E& e, u32 s, u32 c) {
    const u32 src = e.r8(c + 1) ? c + 8 : gZeroV3;
    const u32 v0 = e.r32(src), v1 = e.r32(src + 4), v2 = e.r32(src + 8);
    const u32 o = call_i(e, ::game::exe::fn::crew::orderedTarget, c, {});
    const u32 cur = e.r32(s + 0x14);
    if (cur != o) {
        if (cur) e.call(::game::exe::fn::entity::watchEnds, cur, nullptr, 0, RET_VOID, s);
        e.w32(s + 0x14, o);
        if (o) e.call(::game::exe::fn::entity::watch, o, nullptr, 0, RET_VOID, s);
    }
    e.w32(s + 0x18, v0);
    e.w32(s + 0x1C, v1);
    e.w32(s + 0x20, v2);
    return s;
}

// 009DCEB0 BSP_ShipAi_NeighbourPassBearing(float* pos2, float* dir2) ret 8. Node +74h/+75h co, +6Ch d^2, +70h huong.
// 9D8860(&P, dir) diem tua; neu dir.(P-pos) >= 0: 9D7AF0(&C, pos, +88h) goc qua; d^2 > 225 -> huong pi/2 - atan2(ey, ex)
// trong [0, 2pi) +- 5 do (438B10 khi +88h == 1, nguoc lai 438AA0).
template <class E> void shipai_neighbour_pass_bearing(E& e, u32 s, u32 pos, u32 dir) {
    e.w8(s + 0x75, 0);
    e.w8(s + 0x74, 0);
    const u32 mk = e.local_mark();
    const u32 P = e.local(16), C = e.local(16);
    call_i(e, ::game::exe::fn::ships::BSP_ShipAi_ObstacleNodeSupportPoint, s, {P, dir});
    const float ax = e.rf(pos), ay = e.rf(pos + 4);
    const float dx = (float)s45::xr((double)e.rf(P) - ax), dy = (float)s45::xr((double)e.rf(P + 4) - ay);
    const float dt = (float)s45::xr(s45::xr((double)e.rf(dir + 4) * dy) + s45::xr((double)e.rf(dir) * dx));
    if (!(0.0f > dt)) {
        const u32 side = e.r32(s + 0x88);
        const u32 r = call_i(e, ::game::exe::fn::ships::BSP_ShipAi_ObstacleNodePassCorner, s, {C, pos, side});
        const float cx = e.rf(r), cy = e.rf(r + 4);
        const float ex = (float)s45::xr((double)cx - ax), ey = (float)s45::xr((double)cy - ay);
        const float d2 = (float)s45::xr(s45::xr((double)ex * ex) + s45::xr((double)ey * ey));
        e.wf(s + 0x6C, d2);
        if ((double)d2 > 225.0) {
            const float a = (float)std::atan2((double)ey, (double)ex);
            float h = (float)s45::xr(1.5707963705062866 - a);
            if (0.0f > h) h = (float)s45::xr((double)h + 6.2831854820251465);
            e.wf(s + 0x70, h);
            e.wf(s + 0x70, side == 1 ? drv::sub_wrapped(h, 0.0872664675f) : drv::add_wrapped(h, 0.0872664675f));
            e.w8(s + 0x74, 1);
            e.w8(s + 0x75, 1);
        }
    }
    e.local_release(mk);
}

// 00604C20 BSP_HudPlaneScreen_HideIndicatorGrid (ret 0): +88h va 30 o +10h..+84h -> vt34(0)
template <class E> void hud_plane_hide_grid(E& e, u32 s) {
    if (e.r32(s + 0x88)) vc(e, e.r32(s + 0x88), 0x34, {0});
    for (u32 i = 0; i < 30; ++i)
        if (e.r32(s + 0x10 + 4 * i)) vc(e, e.r32(s + 0x10 + 4 * i), 0x34, {0});
}

// 005CDF40 BSP_HudEngineMovieScreen_CollectChildren(list) ret 4: 4D6790(ecx = list; self+18h)
template <class E> void hud_engine_movie_collect(E& e, u32 s, u32 list) { call_v(e, ::game::exe::fn::gui::addPage, list, {s + 0x18}); }

// 0080FFD0 BSP_UnitMessage_AddHullTorque_Construct(a, b, c) ret 0Ch -> eax = self (msg 93h, vtable D034C8)
template <class E> u32 msg_add_hull_torque_construct(E& e, u32 s, u32 a, u32 b, u32 c) {
    call_v(e, ::game::exe::fn::message::construct, s, {0x93});
    e.w16(s + 0x18, 0);
    e.w8(s + 0x1A, 0);
    e.w32(s + 0x1C, a);
    e.w32(s + 0x20, b);
    e.w32(s + 4, 1);
    e.w32(s, ::game::exe::var::rdata::rdata_D034C8);
    e.w32(s + 0x24, c);
    return s;
}

// 006BEFF0 BSP_AirOpsHolder_TakeoffLocalPoint(float* out, const V3* pt) ret 8: V = pt * M(self+48h) (4142E0 inline);
// out = (0 - V.x, 0 - V.y, +B4h * 0.5 - V.z)
template <class E> void airops_takeoff_local_point(E& e, u32 s, u32 out, u32 pt) {
    const V3 v = xpoint(rv(e, pt), rm(e, s + 0x48));   // 4142E0: ecx = diem (A1), ma tran = self+48h
    const float half = (float)s45::xr((double)e.rf(s + 0xB4) * 0.5);
    e.wf(out, 0.0f - v.x);
    e.wf(out + 4, 0.0f - v.y);
    e.wf(out + 8, half - v.z);
}

// 00829CD0 BSP_ShipIndexedPointArray_PushBack(const rec16*) ret 4. {ptr, size, cap}; day -> 829180(max(2cap, 1)).
template <class E> void ship_point_array_push(E& e, u32 s, u32 rec) {
    if (e.r32(s + 4) == e.r32(s + 8)) {
        i32 n = (i32)(e.r32(s + 8) * 2);
        if (!(n > 1)) n = 1;
        call_v(e, ::game::exe::fn::ships::BSP_ShipIndexedPointArray_ReserveCapacity, s, {(u32)n});
    }
    const u32 p = e.r32(s + 4) * 16 + e.r32(s);
    if (p) {
        for (u32 off : {0u, 4u, 8u}) e.w32(p + off, x87copy(e.r32(rec + off)));
        e.w32(p + 12, e.r32(rec + 12));
    }
    e.w32(s + 4, e.r32(s + 4) + 1);
}

// 006D3200 BSP_AirField_Update(dt) ret 4
template <class E> void airfield_update(E& e, u32 s, u32 dt) {
    if (e.r8(s + 0x5D) == 0) call_v(e, ::game::exe::fn::ship::stepAirBase, s + 0x72C, {x87copy(dt)});
    const u32 g = e.r32(gGame);
    const u32 d = e.r32(g + e.r32(g + 0x18EC) * 4 + 0x18CC);
    if (e.r32(d + 0x28) == e.r32(s + 0x54)) call_v(e, ::game::exe::fn::planes::updateHud, s, {fu(1.0f)});
}

// 006D0E90 BSP_AirFieldLockSingleton_ResetOnUnwind (ret 0)
template <class E> void airfield_lock_reset(E& e, u32 s) {
    e.w32(::game::exe::var::data::data_E19954, 0);
    e.w32(s, ::game::exe::vtable::NoTable);
}

// 006CFFF0 BSP_MotherShipSite_RouteElevatorMessage(a0, a1) ret 8: msg = 758B90(a1, a0); 77C2A0([+B8h]; msg, 5, 0)
template <class E> void mothership_route_elevator(E& e, u32 s, u32 a0, u32 a1) {
    const u32 mk = e.local_mark();
    const u32 msg = e.local(64);
    const u32 m = call_i(e, ::game::exe::fn::ships::BSP_SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Cons, msg, {a1, a0});
    call_v(e, ::game::exe::fn::message::sendToHost, e.r32(s + 0xB8), {m, 5, 0});
    e.local_release(mk);
}

// 00644240 BSP_HudShipScreen45_ClearTimedEntry (ret 0)
template <class E> void hud45_clear_timed_entry(E& e, u32 s) {
    if (!e.r32(s + 0x3C)) return;
    call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_DeleteTimedEntry, e.r32(s + 0x3C), {0});
    vc(e, e.r32(s + 0x3C), 0x4C, {fu(0.0f)});
}

// 006D2FF0 BSP_AirFieldLockSingleton_Construct (ret 0) -> eax = self
template <class E> u32 airfield_lock_construct(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CF8E48);
    e.w32(s + 4, call_i(e, ::game::exe::fn::effects::newLock, s, {}));
    return s;
}

// 00C5DF30 DYN_ConvexHull_Construct(a0, a1) ret 8 -> eax = self
template <class E> u32 hull_construct(E& e, u32 s, u32 a0, u32 a1) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, ::game::exe::fn::ships::DYN_ConvexHull_Replace_00C5DEB0, s, {a0, a1});
    return s;
}

// 007BAF90 BSP_PlaneUnitInstance_InitControlBlock(owner) ret 4 -> eax = self
template <class E> u32 plane_init_control_block(E& e, u32 s, u32 owner) {
    for (u32 o : {0x54u, 0x48u, 0x6Cu, 0x60u, 0x84u, 0x78u, 0x9Cu, 0x90u}) e.wf(s + o, 0.0f);
    for (u32 o : {0x5Cu, 0x58u, 0x74u, 0x70u, 0x8Cu, 0x88u, 0xA4u, 0xA0u, 0x98u, 0x50u, 0x80u, 0x68u}) e.wf(s + o, 1.0f);
    for (u32 o : {0xA8u, 0x4Cu, 0x7Cu, 0x64u}) e.wf(s + o, -1.0f);
    e.w32(s + 0xAC, owner);
    e.w8(s + 0x40, 1);
    e.wf(s + 0x94, 0.100000001f);
    return s;
}

// 009DFF40 BSP_ShipAi_SetHeadingAndDropPath(float h) ret 4 (b = self+8; 605070 wrap inline)
template <class E> void shipai_set_heading_drop_path(E& e, u32 s, u32 h) {
    const u32 b = s + 8;
    if (e.r32(b + 0x1C4) != 1) {
        e.wf(b + 0x368, 0.0f);
        e.wf(b + 0x360, 0.0f);
        e.w32(b + 0x1C4, 1);
    }
    call_v(e, ::game::exe::fn::ships::BSP_ShipAi_ClearPathPlan, b, {});
    e.wf(b + 0x1D8, wrap_angle(fbits(h)));
    e.w32(b + 0x1CC, 0);
}

// 007ED000 BSP_plane_squadron_noop: `ret 28h` (10 tham so stack, khong lam gi). 3 byte -> KHONG hook, chi native.
template <class E> void squadron_noop_28(E&, u32) {}

// 0045F970 BSP_EngineMovie_Advance(float dt) ret 4. dt > 1 -> 0.01. Trang thai +60h (0/3: dung; 2: nua toc do).
// Trung binh truot 21 mau: lich su 20 float +8h..+54h (cong tung buoc, lam tron float) + mau moi, chia 21; day lich su
// len 1 o; +4h += trung binh; +4h >= +0h -> 45F600 Stop, nguoc lai (ca NaN) 45C560 UpdateTracks.
template <class E> void engine_movie_advance(E& e, u32 s, u32 dtb) {
    float d = fbits(dtb);
    if (d > 1.0f) d = 0.00999999978f;
    const u32 k = e.r32(s + 0x60);
    if (k == 0 || k == 3) return;
    const float smp = k == 2 ? (float)s45::xr((double)d * 0.5) : d;
    float acc = 0.0f;
    for (u32 i = 0; i < 20; ++i) acc = (float)s45::xr((double)e.rf(s + 8 + 4 * i) + acc);
    const float avg = (float)s45::xr(s45::xr((double)acc + smp) / 21.0);
    for (u32 i = 0; i < 16; ++i) e.w32(s + 8 + 4 * i, x87copy(e.r32(s + 0xC + 4 * i)));
    e.w32(s + 0x48, e.r32(s + 0x4C));
    e.w32(s + 0x4C, e.r32(s + 0x50));
    e.w32(s + 0x50, e.r32(s + 0x54));
    e.wf(s + 0x54, smp);
    const float t = (float)s45::xr((double)e.rf(s + 4) + avg);
    e.wf(s + 4, t);
    if (t >= e.rf(s)) call_v(e, ::game::exe::fn::planes::BSP_EngineMovie_Stop, s, {});
    else call_v(e, ::game::exe::fn::planes::BSP_EngineMovie_UpdateTracks, s, {});
}

// 00810F60 BSP_Unit_InitializeDirectorAndHullDimensions (ret 0). WeaponDirector (new 250h + 8366D0) -> +738h;
// kich thuoc than +9CCh/+9C8h = 2*max(-x0, x1) tu hop cls+50h, hoac cls+A4h/+A0h; thiet bi theo +C0h.+4 (1/3).
template <class E> void unit_init_director_hull(E& e, u32 s) {
    call_v(e, ::game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, s, {});
    const u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x250});
    e.w32(s + 0x738, p ? call_i(e, ::game::exe::fn::weapons::BSP_WeaponDirector_Construct, p, {s}) : 0u);
    const u32 cls = e.r32(s + 0x538);
    if (cls) {
        const u32 b = e.r32(cls + 0x50);
        if (b) {
            const float a0 = -e.rf(b + 0x28), b0 = e.rf(b + 0x34);
            e.wf(s + 0x9CC, (float)s45::xr((double)(b0 > a0 ? b0 : a0) * 2.0));
            const float a1 = -e.rf(b + 0x30), b1 = e.rf(b + 0x3C);
            e.wf(s + 0x9C8, (float)s45::xr(2.0 * (double)(b1 > a1 ? b1 : a1)));
        } else {
            e.w32(s + 0x9CC, x87copy(e.r32(cls + 0xA4)));
            e.w32(s + 0x9C8, x87copy(e.r32(cls + 0xA0)));
        }
    }
    const u32 u = e.r32(s + 0xC0);
    if (u) {
        const u32 k = e.r32(u + 4);
        if (k == 1) {
            call_v(e, ::game::exe::fn::planes::addDevices, s, {0, 1, 0});
            if (net_role(e) != 2) vc(e, s, 0x210);
        } else if (k == 3 && net_role(e) != 2) {
            vc(e, s, 0x210);
        }
    }
}

// 00999F50 BSP_PilotBot_PrependActiveTask(task) ret 4. Mang {+58h data, +5Ch n, +60h cap}; day -> cap = 2cap+1,
// new BF55BE + free BF6989 (cdecl); chen task vao dau.
template <class E> void pilot_prepend_task(E& e, u32 s, u32 task) {
    const u32 n = e.r32(s + 0x5C), cap = e.r32(s + 0x60);
    if (n == cap) {
        const u32 nc = cap * 2 + 1;
        e.w32(s + 0x60, nc);
        const u32 p = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {nc * 4});
        if (p) e.w32(p, task);
        for (u32 i = 0; i < e.r32(s + 0x5C); ++i)
            if (p + 4 + 4 * i) e.w32(p + 4 + 4 * i, e.r32(e.r32(s + 0x58) + 4 * i));
        const u32 old = e.r32(s + 0x58);
        if (old) call_v(e, ::game::exe::fn::crt::free, 0, {old});
        e.w32(s + 0x5C, e.r32(s + 0x5C) + 1);
        e.w32(s + 0x58, p);
        return;
    }
    const u32 a = e.r32(s + 0x58) + n * 4;
    if (a) e.w32(a, e.r32(a - 4));
    for (u32 j = e.r32(s + 0x5C) - 1; j; --j) {
        const u32 c = e.r32(s + 0x58) + j * 4;
        e.w32(c, e.r32(c - 4));
    }
    e.w32(e.r32(s + 0x58), task);
    e.w32(s + 0x5C, e.r32(s + 0x5C) + 1);
}

// 00843FD0 STL_CopyBackwardShipyardHangars(first, last, dest_end) cdecl -> eax = dest_end - (last-first). Phan tu 10h,
// chep 3 dword +4/+8/+Ch (khong chep +0).
template <class E> u32 stl_copy_backward_hangars(E& e, u32 first, u32 last, u32 dend) {
    const u32 r = dend - (u32)(((i32)(last - first) >> 4) << 4);
    while (last != first) {
        last -= 0x10;
        dend -= 0x10;
        e.w32(dend + 4, e.r32(last + 4));
        e.w32(dend + 8, e.r32(last + 8));
        e.w32(dend + 0xC, e.r32(last + 0xC));
    }
    return r;
}

// 00848D70 BSP_Shipyard_CopyStockRecord(out, idx) ret 8 -> eax = out. vector<rec 20h> +774h/+778h (checked: BF6713).
template <class E> u32 shipyard_copy_stock_record(E& e, u32 s, u32 out, u32 idx) {
    const u32 b = e.r32(s + 0x774);
    if (b == 0 || idx >= (u32)((i32)(e.r32(s + 0x778) - b) >> 5)) invalid_param(e);
    const u32 src = idx * 32 + e.r32(s + 0x774);
    e.w32(out, ::game::exe::var::rdata::rdata_CF69A8);
    e.w32(out + 4, e.r32(src + 4));
    e.w32(out + 8, e.r32(src + 8));
    call_v(e, ::game::exe::fn::ships::fn_8484A0, out + 0xC, {src + 0xC});
    e.w32(out + 0x1C, e.r32(src + 0x1C));
    return out;
}

// 007CDF20 BSP_Plane_AttachLuaAndReadType (ret 0). +C0h.+4: 1 = tu bag (CF69AC so luong, CE4780 loai -> 964790(dl=1)
// -> 9552E0 loadout) ; 2 = tu ban ghi (+124h, phi doi +110h -> 521E30 -> 7ED0D0). 95A880(rec|0, 1, 0). Roi 7CDC70 va
// gom con kind 25h vao +974h[+994h].
template <class E> void plane_attach_lua_read_type(E& e, u32 s) {
    call_v(e, ::game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, s, {});
    const u32 o = e.r32(s + 0xC0);
    const u32 k = e.r32(o + 4);
    if (k == 1) {
        u32 rec = 0;
        if (call_i(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Contains, e.r32(o + 8), {::game::exe::var::planes::nameEquipment}) & 0xFF) {
            const u32 kind = e.r32(call_i(e, ::game::exe::fn::scenePropertyBag::find, e.r32(e.r32(s + 0xC0) + 8), {::game::exe::var::planes::nameType}) + 0xC);
            const u32 cnt = e.r32(call_i(e, ::game::exe::fn::scenePropertyBag::find, e.r32(e.r32(s + 0xC0) + 8), {::game::exe::var::planes::nameEquipment}) + 0xC);
            const u32 vcls = e.call(::game::exe::fn::unitClass::byNumber, kind, nullptr, 0, RET_EAX, 1).eax;   // fastcall ecx = kind, dl = 1
            e.w32(s + 0xC54, cnt);
            if ((i32)cnt > 0) rec = call_i(e, ::game::exe::fn::rack::loadoutOf, vcls, {cnt});
        }
        call_v(e, ::game::exe::fn::planes::addDevices, s, {rec, 1, 0});
    } else if (k == 2) {
        const u32 r = e.r32(o + 8);
        e.w32(s + 0xC54, e.r32(r + 0x124));
        const u32 h = e.r16(r + 0x110);
        if (h) {
            const u32 sq = call_i(e, ::game::exe::fn::entity::ofHandle, h, {});
            if (sq) {
                e.w32(s + 0x9D4, sq);
                const u32 v = e.r32(r + 0x120);
                e.w32(s + 0x9D8, v);
                call_v(e, ::game::exe::fn::planes::BSP_PlaneSquadron_InsertPlaneSorted, sq, {s, v});
            }
        }
    }
    call_v(e, ::game::exe::fn::planes::publishStep, s, {});
    for (u32 m = e.r32(s + 0x48); m; m = e.r32(m + 0x44))
        if (vcb(e, m, 0x5C, {0x25})) {
            const u32 i = e.r32(s + 0x994);
            e.w32(s + i * 4 + 0x974, m);
            e.w32(s + 0x994, e.r32(s + 0x994) + 1);
        }
}

// 0060CF90 BSP_HudPlaneSpawnScreen_AttachPlane(plane) ret 4. Observer 694A60 (ecx = doi tuong, edx = self+8);
// camera +1Ch (new 3CCh + 432750, vtables CF4930/CF4914/CF490C/CF48F4; 923870(0, world, I)) ; 60CD50; 4BC410.
template <class E> void hud_plane_spawn_attach(E& e, u32 s, u32 plane) {
    e.w32(s + 0x20, plane);
    if (plane) {
        e.call(::game::exe::fn::entity::watch, plane, nullptr, 0, RET_VOID, s + 8);
        const u32 x = vc(e, s, 0x28);
        if (x) {
            e.call(::game::exe::fn::entity::watch, x, nullptr, 0, RET_VOID, s + 8);
            e.w32(s + 0x24, e.call(::game::exe::fn::planes::airBaseOf, x, nullptr, 0, RET_EAX, 0).eax);   // dl = 0
        }
    }
    if (e.r32(s + 0x1C) == 0) {
        const u32 p = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {0x3CC});
        call_v(e, ::game::exe::fn::other::memset, 0, {p, 0, 0x3CC});
        if (p) {
            call_v(e, ::game::exe::fn::camera::BSP_CameraMover_ConstructBase, p, {});
            e.w32(p, ::game::exe::var::rdata::rdata_CF4930);
            e.w32(p + 0x10, ::game::exe::var::rdata::rdata_CF4914);
            e.w32(p + 0x24, ::game::exe::var::rdata::rdata_CF490C);
            e.w32(p + 0x170, ::game::exe::var::rdata::rdata_CF48F4);
        }
        e.w32(s + 0x1C, p);
        const u32 mk = e.local_mark();
        const u32 M = e.local(64);
        wm(e, M, identity());
        call_v(e, ::game::exe::fn::entity::enterScene, p, {0, e.r32(e.r32(gGame) + 0x19CC), M});
        e.local_release(mk);
        e.call(::game::exe::fn::entity::watch, e.r32(s + 0x1C), nullptr, 0, RET_VOID, s + 8);
    }
    const u32 a = e.r32(s + 0x24);
    call_v(e, ::game::exe::fn::planes::BSP_PlaneSpawnCamera_SetTargets, e.r32(s + 0x1C), {a ? e.r32(a + 0x7C) : 0u, e.r32(s + 0x20)});
    call_v(e, ::game::exe::fn::camera::BSP_Game_SetCameraMover, e.r32(gGame), {e.r32(s + 0x1C)});
}

// 00762FB0 BSP_SessionMessage_PLANE_HIT_Read(stream) ret 4. Con tro bit = stream+4: 428C70 byte(+10h,8), 428E30
// word(+18h,12), 428D70 bool(+1Ah), bool(+1Ch), 428D10 dword(+20h,3), 4294F0 float[3] (+24h, +30h; 3,0,1,FLT_MAX,20h).
template <class E> void msg_plane_hit_read(E& e, u32 s, u32 st) {
    const u32 c = st + 4;
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, c, {s + 0x10, 8});
    call_v(e, ::game::exe::fn::reader::bits, c, {s + 0x18, 0xC});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadBoolean, c, {s + 0x1A});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadBoolean, c, {s + 0x1C});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, c, {s + 0x20, 3});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, c, {s + 0x24, 3, 0, 1, 0x7F7FFFFFu, 0x20});
    call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, c, {s + 0x30, 3, 0, 1, 0x7F7FFFFFu, 0x20});
}

// 0081BFE0 BSP_SessionMessage_SHIP_CREATE_Instantiate (ret 0) -> eax = entity. 964790(ecx = u16 +1Eh, dl = 1), vt+28h
// (u16 +1Ch); ten +C0h (C string) -> NativeString entity+154h (41DD40 resize(len, 0) + memcpy cdecl).
template <class E> u32 msg_ship_create_instantiate(E& e, u32 s) {
    const u32 vcls = e.call(::game::exe::fn::unitClass::byNumber, e.r16(s + 0x1E), nullptr, 0, RET_EAX, 1).eax;
    const u32 ent = vc(e, vcls, 0x28, {e.r16(s + 0x1C)});
    const u32 str = e.r32(s + 0xC0);
    u32 n = 0;
    if (str) while (e.r8(str + n)) ++n;
    const u32 ns = ent + 0x154;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, ns, {n, 0});
    const u32 d = e.r32(ns + 4);
    if (d) call_v(e, ::game::exe::fn::other::memcpy, 0, {d, str, e.r32(ns)});
    return ent;
}

// 007E1E20 BSP_PlaneNeighbours_Construct(plane) ret 4 -> eax = self. TickSubnode (876020, ecx = plane+310h|0), 3 list
// vtable D06C58, tham so 3/2/1/400, tan(5 do) -> +98h, bo dem ngau nhien +7Ch/+84h/+80h = U(0,p)+p (BD2F10 ecx = 1).
template <class E> u32 plane_neighbours_construct(E& e, u32 s, u32 plane) {
    const u32 tick = plane ? plane + 0x310 : 0u;
    e.w32(s, ::game::exe::var::rdata::rdata_CFD99C);
    e.w32(s + 4, 0); e.w32(s + 8, 0); e.w32(s + 0xC, 0);
    e.w8(s + 0x10, 0); e.w8(s + 0x11, 1);
    e.w32(s + 0x14, 0); e.w32(s + 0x18, 2);
    call_v(e, ::game::exe::fn::step::move, tick, {s});
    e.w32(s, ::game::exe::var::rdata::rdata_D06B88);
    for (u32 b = 0x1C; b <= 0x5C; b += 0x20) {
        e.w32(b + s + 4, 0); e.w32(b + s + 8, 0); e.w32(b + s + 0xC, 0);
        e.w8(b + s + 0x10, 0);
        e.w32(b + s + 0x14, 0); e.w32(b + s + 0x18, 0); e.w32(b + s + 0x1C, 0);
        e.w32(b + s, ::game::exe::var::rdata::rdata_D06C58);
    }
    e.wf(s + 0x88, 3.0f); e.wf(s + 0x8C, 2.0f); e.wf(s + 0x90, 1.0f); e.wf(s + 0x94, 400.0f);
    e.wf(s + 0x98, (float)call_d(e, ::game::exe::fn::other::BSP_Math_TangentX87Float, 0, {fu(0.0872664675f)}));
    e.w32(s + 0xA0, 0); e.w32(s + 0xA4, 0); e.w32(s + 0xA8, 0); e.w32(s + 0xB0, 0);
    e.w8(s + 0xAC, 1);
    e.w32(s + 0x9C, ::game::exe::vtable::Watcher);
    e.wf(s + 0xB8, 0.0f); e.wf(s + 0xBC, 0.0f); e.wf(s + 0xC0, 0.0f); e.wf(s + 0xC4, 0.0f);
    e.w8(s + 0xC8, 0);
    static const u32 src[3] = {0x88, 0x8C, 0x90}, dst[3] = {0x7C, 0x84, 0x80};
    for (int i = 0; i < 3; ++i) {
        const u32 pb = e.r32(s + src[i]);
        const double r = call_d(e, ::game::exe::fn::random::between, 1, {0, pb});
        e.wf(s + dst[i], (float)s45::xr(r + (double)e.rf(s + src[i])));
    }
    return s;
}

// 009E4F90 BSP_ShipAiSubAttack_Construct(owner) ret 4 -> eax = self. 3 khoi trang thai (+0, +34h, +58h; vt D218C0->
// D2195C, D218F0, D21920; con D21880), registry +20h (411E20, vt D2198C), +C8h = 1, +CCh = -U(0,1), +D0h vt D05704,
// +D4h = self+34h -> vt+4 ; 411E70 them (D21950, +34h), (CE6798, +58h).
template <class E> u32 shipai_sub_attack_construct(E& e, u32 s, u32 own) {
    auto blk = [&](u32 b) {
        e.w32(b + 4, own);
        e.w32(b + 0xC, 0); e.w32(b + 0x10, 0); e.w32(b + 0x14, 0); e.w32(b + 0x1C, 0);
        e.w8(b + 0x18, 1);
        e.w32(b + 8, ::game::exe::var::rdata::rdata_D21880);
    };
    blk(s);
    e.w32(s, ::game::exe::var::rdata::rdata_D218C0);
    call_v(e, ::game::exe::fn::other::BSP_BotStateRegistry_Construct, s + 0x20, {});
    e.w32(s + 0x20, ::game::exe::var::rdata::rdata_D2198C);
    e.w32(s, ::game::exe::var::rdata::rdata_D2195C);
    blk(s + 0x34);
    e.w32(s + 0x34, ::game::exe::var::rdata::rdata_D218F0);
    blk(s + 0x58);
    e.w32(s + 0x58, ::game::exe::var::rdata::rdata_D21920);
    e.wf(s + 0xC8, 1.0f);
    const double r = call_d(e, ::game::exe::fn::random::between, 1, {0, fu(1.0f)});
    e.w32(s + 0xD0, ::game::exe::var::rdata::rdata_D05704);
    e.wf(s + 0xCC, (float)-r);
    e.w32(s + 0xD4, s + 0x34);
    // vt D218F0+4 (vua gan o tren) = 7B3DB0 chi la `ret` -> bo loi goi (khong co tac dung)
    call_v(e, ::game::exe::fn::other::BSP_BotStateRegistry_Add, s + 0x20, {::game::exe::var::text::approach, s + 0x34});
    call_v(e, ::game::exe::fn::other::BSP_BotStateRegistry_Add, s + 0x20, {::game::exe::var::text::fire, s + 0x58});
    return s;
}

}  // namespace phy
