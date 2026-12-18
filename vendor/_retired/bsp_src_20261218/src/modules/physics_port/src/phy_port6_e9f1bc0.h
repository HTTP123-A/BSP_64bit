// phy_port6_e9f1bc0.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone, work/asm5/009f1bc0_*.asm).
// Kiem theo NGUONG trong harness Unicorn. CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

namespace p6e9f1bc0 {
using p5::xr;
// 415510 MinFloatByRef(ecx=&a, edx=&b): b > a ? a : b (NaN -> b). 415550 MaxFloatByRef: a > b ? a : b (NaN -> b). Inline.
inline float minref(float a, float b) { return b > a ? a : b; }
inline float maxref(float a, float b) { return a > b ? a : b; }
// BF7420 _ftol2: [109EEA4] (co SSE2 cua CRT) != 0 -> cvttsd2si (ngoai int32 / NaN -> 80000000h); == 0 -> fistp qword +
// sua ve cat (trunc) -> eax = dword thap cua int64 (ngoai int64 / NaN -> 0).
template <class E> u32 ftol2(E& e, double v) {
    if (e.r32(::game::exe::var::data::data_109EEA4)) {
        if (!(v > -2147483649.0 && v < 2147483648.0)) return 0x80000000u;
        return (u32)(i32)v;
    }
    if (!(v > -9223372036854775808.0 && v < 9223372036854775808.0)) return 0;
    return (u32)(uint64_t)(int64_t)v;
}
template <class E> bool is_kind(E& e, u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; }
template <class E> void refresh(E& e, u32 o) { if (e.r8(o + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, o, {}); }
template <class E> double turn_r(E& e, u32 u) { return call_d(e, ::game::exe::fn::unit::turnCircleRadiusAtThrottle, u, {fu(1.0f)}); }   // TurnCircleRadiusAtThrottle(1)
template <class E> u32 unit(E& e, u32 s) { return e.r32(e.r32(s) + 0xAA8); }
template <class E> void copy3x(E& e, u32 d, u32 src) { for (u32 i = 0; i < 3; ++i) e.w32(d + 4 * i, x87copy(e.r32(src + 4 * i))); }
inline float fsub(float a, float b) { return (float)((double)a - (double)b); }

struct Loc { u32 P2, OUT, V3, HIT, ST, EN, L88, L80, HR, MSG, GOAL; };

// ---- 9F1E36..9F1FFE: muc tieu A (O.b20 la loai 6). Ghi +1234h = 1 / 0.
template <class E> void target_a(E& e, u32 s, u32 A, u8 k8, const Loc& L) {
    u8 bl = 0;
    const u32 c740 = e.r32(A + 0x740);
    bool cp = true;
    if (c740) {
        const u32 cls = e.r32(unit(e, s) + 0x538);
        const i32 lim = (i32)e.r32(cls + 0x570);
        const i32 v = (i32)call_i(e, vfn(e, c740, 0x2C), c740, {});
        if (v < lim) {
            cp = false;
            const u32 nav = call_i(e, ::game::exe::fn::shipClass::navigationGroup570, e.r32(unit(e, s) + 0x538), {});
            const u32 r = call_i(e, ::game::exe::fn::avoidZoneGroup::offsetPointSequential, nav, {L.OUT, L.P2, fu(25.0f), 1});   // AvoidZoneGroup_OffsetPointSequential
            e.w32(s + 0x1228, e.r32(r));
            e.w32(s + 0x122C, 0);
            e.w32(s + 0x1230, e.r32(r + 4));
            const float a = fsub(fbits(x87copy(e.r32(s + 0x1228))), e.rf(L.P2));
            const float b = fsub(fbits(x87copy(e.r32(s + 0x1230))), e.rf(L.P2 + 4));
            const float q = (float)xr(xr((double)b * b) + xr((double)a * a));
            if (q > 1.0f) bl = 1;
        }
    }
    if (cp) {
        const u32 O = e.r32(s);
        e.w32(s + 0x1230, e.r32(O + 0xB34));
        e.w32(s + 0x122C, e.r32(O + 0xB30));
        e.w32(s + 0x1228, e.r32(O + 0xB2C));
    }
    if (k8 == 0 && is_kind(e, A, 8) && !bl && (call_i(e, ::game::exe::fn::mission::isSmallBoat, e.r32(e.r32(s) + 0xAAC), {}) & 0xFF) == 0) {
        const float k = e.r32(s + 0x1234) == 1 ? 2.1f : 1.9f;
        const double dist = e.rf(s + 0x11E0);
        const double r = xr(turn_r(e, unit(e, s)) * k);
        if (r > dist) {
            e.w32(s + 0x1234, 1);
            e.wf(s + 0x11F0, minref(fbits(x87copy(e.r32(s + 0x11F0))), fbits(x87copy(e.r32(s + 0x11E0)))));
            return;
        }
    }
    e.w32(s + 0x1234, 0);
}

// ---- 9F2003..9F2124: khong co A -> trang thai theo can cu (Bld = O.b20 loai 1Ch).
template <class E> void target_base(E& e, u32 s, u32 Bld) {
    if (!Bld) { e.w32(s + 0x1234, 0); return; }
    u32 O = e.r32(s);
    if (e.r32(e.r32(O + 0xAA8) + 0x54) == e.r32(e.r32(O + 0xB20) + 0x54)) { e.w32(s + 0x1234, 2); return; }
    const u32 C = e.r32(O + 0xAAC);
    if (call_i(e, vfn(e, C, 0x2C), C, {}) & 0xFF) {
        const float r2 = (float)xr(turn_r(e, unit(e, s)) * 2.0);   // fadd st0, st0
        const float m = maxref(300.0f, r2);
        const u32 U = unit(e, s);
        bool three = false;
        if (is_kind(e, U, 0xC) && (call_i(e, ::game::exe::fn::other::BSP_CommandBuilding_HasFreePad, Bld, {}) & 0xFF)) {   // CommandBuilding_HasFreePad
            const double sum = xr((double)(i32)e.r32(Bld + 0x7C4) + m);
            three = sum >= (double)e.rf(s + 0x11E0);                      // jb (CF=1 ca NaN) -> 4
        }
        e.w32(s + 0x1234, three ? 3u : 4u);
        if (0.0f > e.rf(s + 0x121C)) {
            e.w8(s + 0x11D6, 0);
            e.wf(s + 0x11D8, 1.0f);
            e.wf(s + 0x121C, 1.0f);
        }
        return;
    }
    O = e.r32(s);
    const u32 tk = e.r32(e.r32(O + 0xB20) + 0x54);
    e.w32(s + 0x1234, (e.r32(e.r32(O + 0xAA8) + 0x54) == tk || tk == 2) ? 2u : 0u);
}

// ---- 9F239A..9F272D: diem tiep can mac dinh = O.b2c; neu dang o trong vung tranh (zone) -> quet 60 huong (+10h, stride
// 4Ch) tim diem thoat gan nhat (AvoidZone_SegmentHit + raycast 904400).
template <class E> void approach_zone(E& e, u32 s, u32 Bld, u32 p58, u32 p60, const Loc& L) {
    const u32 O = e.r32(s);
    e.w32(s + 0x1228, e.r32(O + 0xB2C));
    e.w32(s + 0x122C, e.r32(O + 0xB30));
    e.w32(s + 0x1230, e.r32(O + 0xB34));
    const u32 nav = call_i(e, ::game::exe::fn::shipClass::navigationGroup570, e.r32(unit(e, s) + 0x538), {});
    const u32 zone = call_i(e, ::game::exe::fn::avoidZoneGroup::zoneContainingPoint, nav, {L.P2});                          // ZoneContainingPoint
    if (!zone) return;
    const u32 c5 = call_i(e, ::game::exe::fn::other::BSP_Entity_AsClass05OrNull, e.r32(e.r32(s) + 0xB20), {});           // Entity_AsClass05OrNull
    float best = fbits(0x7F7FFFFFu);
    const u32 g = call_i(e, ::game::exe::fn::ships::BSP_ShipAiApproach_GoalPoint, s, {L.OUT});                              // ShipAiApproach_GoalPoint
    const u32 gx = e.r32(g), gy0 = e.r32(g + 4), gz = e.r32(g + 8);
    const float h = c5 ? e.rf(e.r32(c5 + 0x538) + 0xA8) : 0.0f;
    const float mx = maxref(50.0f, h);
    e.w32(L.GOAL, gx);
    e.wf(L.GOAL + 4, (float)((double)mx + fbits(gy0)));
    e.w32(L.GOAL + 8, gz);
    e.w32(L.ST, gx);
    e.w32(L.ST + 4, gz);
    for (u32 i = 0; i < 60; ++i) {
        const u32 ep = s + 0x18 + 0x4C * i;
        const u32 U = unit(e, s);
        const float l10 = (float)((double)e.rf(U + 0x490) * 0.60000002384185791);
        const float l18 = (float)((double)e.rf(U + 0x490) - 600.0);
        u32 rng = l18 > l10 ? bitsf(l18) : bitsf(l10);
        if (Bld && e.r32(s + 0x1234) == 2) rng = bitsf((float)((double)(i32)e.r32(Bld + 0x7A0) - 600.0));
        const float dx = fbits(x87copy(e.r32(ep - 8))), dz = fbits(x87copy(e.r32(ep)));
        const float a = (float)((double)dx * 100000.0), b = (float)(100000.0 * (double)dz);
        e.wf(L.EN, (float)((double)a + e.rf(L.ST)));
        e.wf(L.EN + 4, (float)((double)e.rf(L.ST + 4) + b));
        call_v(e, ::game::exe::fn::ai::BSP_AvoidZone_SegmentHit, zone, {L.EN, L.ST, L.HIT, L.L88});                  // AvoidZone_SegmentHit
        const float px = (float)((double)fbits(x87copy(e.r32(ep - 8))) * 100.0);
        const float pz = (float)(100.0 * (double)e.rf(ep));
        e.wf(L.V3 + 4, 60.0f);
        e.wf(L.V3, (float)((double)px + e.rf(L.HIT)));
        e.wf(L.V3 + 8, (float)((double)e.rf(L.HIT + 4) + pz));
        call_v(e, ::game::exe::fn::hit::reset, L.HR, {});                                          // HitRecord_Reset
        const u32 G = e.r32(::game::exe::var::theGame);
        const u32 hit = call_i(e, ::game::exe::fn::hit::firstInWorld, e.r32(G + 0x19CC), {0x44, L.GOAL, L.V3, L.HR, 0}) & 0xFF;
        if (!hit) {
            e.wf(L.L80, fsub(e.rf(L.V3), e.rf(L.GOAL)));
            e.wf(L.L80 + 4, fsub(e.rf(L.V3 + 8), e.rf(L.GOAL + 8)));
            const float len1 = (float)call_d(e, ::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, L.L80, {});          // Vector2f_LengthWithCutoff
            if (fbits(rng) > len1) {
                e.wf(L.OUT, fsub(e.rf(L.V3), fbits(p58)));
                e.wf(L.OUT + 4, fsub(e.rf(L.V3 + 8), fbits(p60)));
                const float len2 = (float)call_d(e, ::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, L.OUT, {});
                if (best > len2) {
                    best = len2;
                    const float qx = (float)((double)fbits(x87copy(e.r32(ep - 8))) * 10.0);
                    const float qy = (float)((double)fbits(x87copy(e.r32(ep - 4))) * 10.0);
                    const float qz = (float)(10.0 * (double)e.rf(ep));
                    e.wf(s + 0x1228, (float)((double)qx + e.rf(L.HIT)));
                    e.wf(s + 0x122C, (float)xr((double)qy + 0.0));
                    e.wf(s + 0x1230, (float)((double)e.rf(L.HIT + 4) + qz));
                }
            }
        }
        call_v(e, ::game::exe::fn::hit::letGo, L.HR, {});                                          // HitRecord_Destroy
    }
}

// ---- 9F2124..9F272D: chon diem tiep can (1 lan, khi +11D6h == 0): 3 = ha canh vao pad, 4 = diem dung cho, khac = zone.
template <class E> void approach_point(E& e, u32 s, u32 Bld, u32 p58, u32 p60, const Loc& L) {
    if (e.r8(s + 0x11D6)) return;
    e.w8(s + 0x11D6, 1);
    {
        const u32 b = x87copy(e.r32(s + 0x11D8));
        e.w32(s + 0x11D8, 1.0f > fbits(b) ? 0x3F800000u : b);
    }
    u32 B2 = 0;
    {
        const u32 T = e.r32(e.r32(s) + 0xB20);
        if (T && is_kind(e, T, 0x1C)) B2 = e.r32(e.r32(s) + 0xB20);
    }
    const u32 st = e.r32(s + 0x1234);
    if (st == 3) {
        u32 Ua = unit(e, s);
        if (Ua && !is_kind(e, Ua, 0xC)) Ua = 0;
        call_v(e, ::game::exe::fn::other::BSP_CommandBuilding_ReleaseUnitPads, B2, {Ua});                                          // CommandBuilding_ReleaseUnitPads
        const u32 pad = call_i(e, ::game::exe::fn::commandBuilding::findPadForUnit, B2, {Ua, 0});                       // CommandBuilding_FindPadForUnit
        if (!pad) return;
        const u32 grp = e.r32(e.r32(Ua + 0x538) + 0x570);
        refresh(e, Ua);
        const u32 r = call_i(e, ::game::exe::fn::shipAi::landPadApproachPoint, pad, {L.V3, Ua + 0xFC, grp, fu(200.0f)});   // ShipAi_LandPadApproachPoint
        copy3x(e, s + 0x1228, r);
        const u32 U2 = unit(e, s);
        refresh(e, U2);
        const float a = fsub(e.rf(s + 0x1228), e.rf(U2 + 0xFC));
        const float b = fsub(e.rf(s + 0x122C), e.rf(U2 + 0x100));
        const float c = fsub(e.rf(s + 0x1230), e.rf(U2 + 0x104));
        e.wf(L.V3, a); e.wf(L.V3 + 4, b); e.wf(L.V3 + 8, c);
        const float len = (float)call_d(e, ::game::exe::fn::math::length, L.V3, {});                // Vector3_LengthFloatThreshold
        const float r25 = (float)xr(turn_r(e, unit(e, s)) * 2.5);
        const float m = maxref(300.0f, r25);
        if (!(m > len)) return;
        e.w8(e.r32(s) + 0x3FC, 0);
        if (e.r32(Ua + 0x1200)) return;
        const u32 msg = call_i(e, ::game::exe::fn::sessionMessage::landAtPadConstruct, L.MSG, {pad, B2});                  // SessionMessage_LandAtPad_Construct
        call_v(e, ::game::exe::fn::message::sendToHost, Ua, {msg, 7, 0});                                   // Session_RouteMessage (khong huy msg, nhu exe)
        return;
    }
    if (st == 4) {
        const u32 U = unit(e, s);
        const u32 grp = e.r32(e.r32(U + 0x538) + 0x570);
        refresh(e, U);
        const u32 r = call_i(e, ::game::exe::fn::other::BSP_CommandBuilding_NearestPadStandoffPoint, B2, {L.V3, U + 0xFC, grp});          // CommandBuilding_NearestPadStandoffPoint
        copy3x(e, s + 0x1228, r);
        return;
    }
    approach_zone(e, s, Bld, p58, p60, L);
}

// ---- 9F2795..9F2EA1: goc cung tron tiep can, huong, thong so profile vu khi (+1238h.., +127Ch..).
template <class E> void weapons_profile(E& e, u32 s, u32 A, u32 p58, u32 p5c, u32 p60, const Loc& L) {
    u32 O = e.r32(s);
    e.w32(L.OUT, p58);
    e.w32(L.OUT + 4, p60);
    e.wf(s + 0x11DC, (float)call_d(e, ::game::exe::fn::ships::BSP_ShipAi_ApproachArcCentre, O + 8, {L.OUT, s + 0x11D4, s + 0x11D5}));   // ShipAi_ApproachArcCentre
    if (e.r8(s + 0x1208)) {
        const u32 U = unit(e, s);
        const float dist = fbits(x87copy(e.r32(s + 0x11E0)));
        const float sp = fbits(x87copy(e.r32(U + 0x490)));
        const float lim = (float)((double)sp - 400.0);
        e.w8(s + 0x1209, (dist > lim && sp > dist) ? 1 : 0);
    }
    if (e.r32(s + 0x1234) == 2 && e.r8(s + 0x11D4) == 0 && e.r8(s + 0x11D5) == 0) {
        u32 Tt = 0;
        const u32 T = e.r32(e.r32(s) + 0xB20);
        if (T && is_kind(e, T, 0x1C)) Tt = e.r32(e.r32(s) + 0xB20);
        refresh(e, Tt);
        e.wf(L.V3, fsub(e.rf(Tt + 0xFC), fbits(p58)));
        e.wf(L.V3 + 4, fsub(e.rf(Tt + 0x100), fbits(p5c)));
        e.wf(L.V3 + 8, fsub(e.rf(Tt + 0x104), fbits(p60)));
        e.wf(s + 0x11DC, (float)call_d(e, ::game::exe::fn::other::BSP_Vector3_CompassHeading, L.V3, {}));                // Vector3_CompassHeading
    }
    {
        float h = (float)((double)e.rf(s + 0x11EC) + 0.052359879016876221);
        if (0.0f > h) h = (float)((double)h + 6.2831854820251465);
        const double v = xr(xr((double)h * 60.0) / 6.2831854820251465);
        e.w32(s + 0x11E8, ftol2(e, v));
    }
    O = e.r32(s);
    {
        u32 cls = e.r32(e.r32(O + 0xAA8) + 0x538);
        e.w32(s + 0x1244, x87copy(e.r32(cls + 0x4C)));
        cls = e.r32(e.r32(O + 0xAA8) + 0x538);
        e.wf(s + 0x1248, (float)call_d(e, vfn(e, cls, 0x24), cls, {}));
    }
    O = e.r32(s);
    e.w32(s + 0x1240, x87copy(e.r32(e.r32(O + 0xAA8) + 0x370)));
    e.w32(s + 0x123C, x87copy(e.r32(e.r32(O + 0xAA8) + 0x9C8)));
    e.wf(s + 0x125C, 5.0f);
    e.w32(s + 0x1258, x87copy(e.r32(e.r32(e.r32(O + 0xAA8) + 0x538) + 0x6B8)));
    e.wf(s + 0x1250, 20.0f);
    e.w32(s + 0x1238, x87copy(e.r32(s + 0x11E0)));
    e.wf(s + 0x1254, 30.0f);
    e.w32(s + 0x124C, x87copy(e.r32(s + 0x11DC)));
    e.w8(s + 0x1274, 1); e.w8(s + 0x1275, 1); e.w8(s + 0x1277, 1); e.w8(s + 0x1276, 1);
    e.w8(s + 0x1278, 0); e.w8(s + 0x1279, 0);
    e.wf(s + 0x1270, 0.0f);
    const u32 T = e.r32(O + 0xB20);
    u32 T5 = 0;
    if (T && is_kind(e, T, 5)) T5 = T;
    e.w32(s + 0x127C, x87copy(e.r32(s + 0x11E0)));
    e.wf(s + 0x12B4, 0.0f);
    e.w32(s + 0x1290, x87copy(e.r32(s + 0x11DC)));
    if (T5) {
        const u32 c5 = e.r32(T5 + 0x538);
        e.w32(s + 0x1288, x87copy(e.r32(c5 + 0x4C)));
        e.wf(s + 0x128C, (float)call_d(e, vfn(e, c5, 0x24), c5, {}));
        e.w32(s + 0x1284, x87copy(e.r32(T5 + 0x370)));
        e.w32(s + 0x1280, x87copy(e.r32(c5 + 0xA0)));
        if (is_kind(e, T5, 6)) e.w32(s + 0x129C, x87copy(e.r32(e.r32(T5 + 0x538) + 0x6B8)));
        else e.wf(s + 0x129C, 10000.0f);
    } else {
        e.wf(s + 0x1288, 0.0f);
        e.wf(s + 0x128C, 0.0f);
        e.wf(s + 0x1284, 10000.0f);
        e.wf(s + 0x129C, 10000.0f);
        e.wf(s + 0x1280, 100.0f);
    }
    auto WD = [&]() { return call_i(e, ::game::exe::fn::unitInstance::weaponDirectorDirect, unit(e, s), {}); };          // UnitInstance_WeaponDirectorDirect
    auto GA = [&]() { return e.r32(unit(e, s) + 0x6DC); };
    if (T) {
        u8 b = e.r8(WD() + 0x221);
        e.w8(s + 0x12B8, b);
        if (b) e.w8(s + 0x12B8, (u8)call_i(e, ::game::exe::fn::weapons::BSP_UnitGunneryAi_AnyCategoryAcceptsTarget, GA(), {T}));
        b = e.r8(WD() + 0x220);
        e.w8(s + 0x12B9, b);
        if (b) e.w8(s + 0x12B9, (u8)call_i(e, ::game::exe::fn::weapons::BSP_UnitGunneryAi_ArtilleryGroupAcceptsTarget, GA(), {T}));
        b = (A && e.r8(WD() + 0x223)) ? 1 : 0;
        e.w8(s + 0x12BB, b);
        if (b) e.w8(s + 0x12BB, (u8)call_i(e, ::game::exe::fn::weapons::BSP_UnitGunneryAi_DepthChargeGroupAcceptsTarget, GA(), {T}));
        e.wf(s + 0x12A0, 0.0f);
        b = (A && e.r8(WD() + 0x222)) ? 1 : 0;
        e.w8(s + 0x12BA, b);
        const float hp = (float)call_d(e, ::game::exe::fn::entity::health, unit(e, s), {});           // UnitInstance_GetHealth
        // 419010 Math_InterpolateClamped(0, 3, 0.4, 1, hp) ret 14h (ecx khong dung) - goi qua exe
        const float k20 = (float)call_d(e, ::game::exe::fn::math::rampThroughTwo, 0, {fu(0.0f), fu(3.0f), fu(0.4f), fu(1.0f), fu(hp)});
        if (e.r8(s + 0x12BA)) {
            b = (u8)call_i(e, ::game::exe::fn::weapons::BSP_UnitGunneryAi_TorpedoGroupAcceptsTarget, GA(), {T});
            e.w8(s + 0x12BA, b);
            if (b && T5) {
                const u32 pc = call_i(e, ::game::exe::fn::other::BSP_UnitInstance_FirstCategoryProjectileClass, unit(e, s), {7});            // FirstCategoryProjectileClass
                if (pc) {
                    e.wf(s + 0x12A0, (float)xr(call_d(e, ::game::exe::fn::weapons::BSP_Unit_TorpedoHitsToSink, T5, {pc, x87copy(e.r32(s + 0x1218))}) * k20));
                    if ((i32)call_i(e, ::game::exe::fn::unitInstance::readyTorpedoBarrels, unit(e, s), {}) > 0) {         // ReadyTorpedoBarrels
                        const i32 cnt = (i32)call_i(e, ::game::exe::fn::weapons::BSP_UnitInstance_CountOwnTorpedoesThreatening, unit(e, s), {T5});
                        float l28 = (float)((double)cnt * 0.5);
                        if (e.rf(s + 0x12A0) > l28) {
                            const i32 n = (i32)call_i(e, vfn(e, T5, 0x1D4), T5, {});
                            const float l24 = (float)((double)n / 5.0);
                            l28 = maxref(l28, l24);
                        }
                        const float rem = fsub(e.rf(s + 0x12A0), l28);
                        e.wf(s + 0x12A0, rem);
                        if (0.0f >= rem) e.w8(s + 0x12BA, 0);
                    }
                }
                if (e.r8(s + 0x12BA)) {
                    const u32 Uu = unit(e, s);
                    if ((i32)e.r32(Uu + 0x3E8) <= 0) {
                        e.w8(s + 0x12BA, 0);
                    } else {
                        const u32 gun = e.r32(e.r32(Uu + 0x3EC) + 8);
                        float acc = 0.0f;
                        if (gun) acc = (float)call_d(e, ::game::exe::fn::weapons::BSP_Gun_TorpedoBotAccuracyOrOne, gun, {7});    // Gun_TorpedoBotAccuracyOrOne
                        const u32 l24 = x87copy(e.r32(unit(e, s) + 0x44C));
                        const u32 gs = call_i(e, ::game::exe::fn::settings::get, unit(e, s), {});    // GameSettings_GetSingleton
                        e.wf(s + 0x12B4, (float)call_d(e, ::game::exe::fn::weapons::BSP_GameSettings_SelectWeaponHitAccuracy, gs, {7, x87copy(e.r32(s + 0x1280)), l24, x87copy(bitsf(acc))}));
                        const float er = (float)call_d(e, ::game::exe::fn::shipAi::rangeCurveEffectiveRange, s + 0x13B0, {});   // RangeCurveEffectiveRange
                        const float lim = (float)xr((double)maxref(300.0f, er) * k20);
                        if (e.rf(s + 0x12B4) > lim) e.wf(s + 0x12B4, lim);
                    }
                }
            }
        }
    } else {
        e.w8(s + 0x12B8, e.r8(WD() + 0x221));
        e.w8(s + 0x12B9, e.r8(WD() + 0x220));
        e.w8(s + 0x12BB, e.r8(WD() + 0x223));
        const u8 tb = e.r8(WD() + 0x222);
        e.w8(s + 0x12BA, tb);
        e.wf(s + 0x12A0, tb ? 5.0f : 0.0f);
        e.wf(s + 0x12B4, e.r8(s + 0x12BA) ? (float)((double)e.rf(unit(e, s) + 0x44C) * 0.80000001192092896) : 0.0f);
    }
}

// 95F080 Unit_BuildWeaponDamageRangeProfile(struct 44h theo gia tri, out, u8) ret 4Ch
template <class E> void build_profile(E& e, u32 ecx, u32 src, u32 out, u32 flag) {
    u32 a[19];
    for (u32 i = 0; i < 17; ++i) a[i] = e.r32(src + 4 * i);
    a[17] = out;
    a[18] = flag;
    e.call(::game::exe::fn::weapons::BSP_Unit_BuildWeaponDamageRangeProfile, ecx, a, 19, RET_VOID);
}
}  // namespace p6e9f1bc0

// =====================================================================================================================
// 009F1BC0 BSP_ShipAi_ApproachFrameState(float dt) thiscall ret 4. self = ShipAi approach (s[0] = O, O[AA8h] = U don vi,
// O[AACh] = lop xe, O[B20h] = muc tieu T, O.B2Ch.. = diem dich). Thu tu ma may:
//  1. +1220h/+1224h -= dt; +1210h = 9999; +11ECh = U.vt50(); dist = |O.b2c - U.pos| (xz, sqrt khi > 1e-10) -> +11E0h;
//     +11F0h = max(C.500*10, TurnCircle(1)*1.5); +11D8h -= dt (< 0 -> +11D6h = 0, +11D8h = Random(2, 3)).
//  2. A = T loai 6, Bld = T loai 1Ch; +121Ch -= dt. A -> target_a (+1234h = 1/0, ghi +1228h..). Khong A -> target_base
//     (+1234h = 0/2/3/4) roi approach_point (pad ha canh / diem dung / quet zone 60 huong).
//  3. +1204h theo +1234h; weapons_profile (+11DCh goc, +11E8h = ftol(goc*60/2pi), +1238h..+12BDh profile vu khi + ngu loi).
//  4. +1220h < 0 && +1234h == 0 && !+1208h -> 95F080(U; profile +127Ch, +12C0h, 1), +1220h = 1.5.
//     T: loai 5 -> +1250h = 20, +125Ch = 5, +1278/9h = 0, (+1234h == 0 && +1224h < 0 -> 9523B0, 95F080(T; +1238h,
//     +13B0h, 0), +1224h = 2); khong T -> 9523B0, +1224h = -1. U.6DCh -> 863780(+12BAh && +12B4h + 50 > +127Ch).
//  5. +11FCh: trang thai 2/4 -> (< 0 -> 1) ; khac -> -1. Trang thai 3 -> O.308h = 1.
// Inline: 415510/415550 (min/max theo tham chieu), BF7420 _ftol2. Ham con khac goi qua exe.
template <class E> void ship_ai_approach_frame_state(E& e, u32 s, float dt) {
    using namespace p6e9f1bc0;
    const u32 mk = e.local_mark();
    Loc L;
    L.P2 = e.local(8); L.OUT = e.local(16); L.V3 = e.local(16); L.HIT = e.local(8); L.ST = e.local(8); L.EN = e.local(8);
    L.L88 = e.local(4); L.L80 = e.local(8); L.HR = e.local(0x80); L.MSG = e.local(0x30); L.GOAL = e.local(16);

    e.wf(s + 0x1220, fsub(e.rf(s + 0x1220), dt));
    e.wf(s + 0x1210, 9999.0f);
    e.wf(s + 0x1224, fsub(e.rf(s + 0x1224), dt));
    u32 U = unit(e, s);
    e.wf(s + 0x11EC, (float)call_d(e, vfn(e, U, 0x50), U, {}));
    U = unit(e, s);
    refresh(e, U);
    const u32 p58 = x87copy(e.r32(U + 0xFC)), p5c = e.r32(U + 0x100), p60 = x87copy(e.r32(U + 0x104));
    const u32 O = e.r32(s);
    {
        const float dx = fsub(fbits(x87copy(e.r32(O + 0xB2C))), fbits(p58));
        const float dz = fsub(fbits(x87copy(e.r32(O + 0xB34))), fbits(p60));
        const float d2 = (float)xr(xr(xr((double)dx * dx) + 0.0) + xr((double)dz * dz));
        e.wf(s + 0x11E0, (double)d2 > 1e-10 ? (float)std::sqrt((double)d2) : 0.0f);   // BF7030 sqrt
    }
    e.w32(L.P2, e.r32(O + 0xB2C));
    e.w32(L.P2 + 4, e.r32(O + 0xB34));
    const u32 U8 = e.r32(O + 0xAA8);
    const u8 k8 = (u8)call_i(e, vfn(e, U8, 0x5C), U8, {8});
    {
        const u32 O2 = e.r32(s);
        const float l28 = (float)((double)e.rf(e.r32(O2 + 0xAAC) + 0x500) * 10.0);
        const float l14 = (float)xr(turn_r(e, e.r32(O2 + 0xAA8)) * 1.5);
        e.w32(s + 0x11F0, l14 > l28 ? bitsf(l14) : bitsf(l28));
    }
    {
        const float v = fsub(e.rf(s + 0x11D8), dt);
        e.wf(s + 0x11D8, v);
        if (0.0f > v) {
            e.w8(s + 0x11D6, 0);
            e.wf(s + 0x11D8, (float)call_d(e, ::game::exe::fn::random::between, 1, {fu(2.0f), fu(3.0f)}));   // Random_UniformFloatRange (ecx = 1)
        }
    }
    u32 A = e.r32(e.r32(s) + 0xB20);
    if (A && !is_kind(e, A, 6)) A = 0;
    u32 Bld = 0;
    {
        const u32 T = e.r32(e.r32(s) + 0xB20);
        if (T && is_kind(e, T, 0x1C)) Bld = e.r32(e.r32(s) + 0xB20);
    }
    e.wf(s + 0x121C, fsub(e.rf(s + 0x121C), dt));
    if (A) {
        target_a(e, s, A, k8, L);
    } else {
        target_base(e, s, Bld);
        approach_point(e, s, Bld, p58, p60, L);
    }
    // 9F272D
    {
        const u32 st = e.r32(s + 0x1234);
        u32 v;
        if (st == 1 || st == 3) v = 0;
        else if (st == 2 || st == 4) v = 1;
        else if (e.r8(s + 0x1208)) v = 2;
        else {
            const u32 k6 = call_i(e, ::game::exe::fn::models::BSP_ShipAiApproach_TargetIsKind6, s, {}) & 0xFF;                   // ShipAiApproach_TargetIsKind6
            v = (k6 || e.r8(::game::exe::var::script::landingCraftKeepGoingValue) != 0) ? 0u : 1u;
        }
        e.w32(s + 0x1204, v);
    }
    weapons_profile(e, s, A, p58, p5c, p60, L);
    // 9F2EA1
    e.wf(s + 0x1294, 20.0f);
    e.wf(s + 0x1298, 30.0f);
    e.w8(s + 0x12BC, 0);
    e.w8(s + 0x12BD, 1);
    if (0.0f > e.rf(s + 0x1220) && e.r32(s + 0x1234) == 0 && e.r8(s + 0x1208) == 0) {
        build_profile(e, unit(e, s), s + 0x127C, s + 0x12C0, 1);
        e.wf(s + 0x1220, 1.5f);
    }
    {
        const u32 T = e.r32(e.r32(s) + 0xB20);
        if (!T) {
            call_v(e, ::game::exe::fn::AI::fn_9523B0, s + 0x13B0, {});
            e.wf(s + 0x1224, -1.0f);
        } else if (is_kind(e, T, 5)) {
            e.wf(s + 0x1250, 20.0f);
            e.w8(s + 0x1278, 0);
            e.w8(s + 0x1279, 0);
            e.wf(s + 0x125C, 5.0f);
            if (e.r32(s + 0x1234) == 0 && 0.0f > e.rf(s + 0x1224)) {
                call_v(e, ::game::exe::fn::AI::fn_9523B0, s + 0x13B0, {});
                build_profile(e, T, s + 0x1238, s + 0x13B0, 0);
                e.wf(s + 0x1224, 2.0f);
            }
        }
    }
    {
        const u32 ga = e.r32(unit(e, s) + 0x6DC);
        if (ga) {
            u32 f = 0;
            if (e.r8(s + 0x12BA)) f = xr((double)e.rf(s + 0x12B4) + 50.0) > (double)e.rf(s + 0x127C) ? 1u : 0u;
            call_v(e, ::game::exe::fn::unitGunneryAi::setFlag7DClearGunTargets, ga, {f});                                       // UnitGunneryAi_SetFlag7DClearGunTargets (exe: chi al co nghia)
        }
    }
    {
        const u32 st = e.r32(s + 0x1234);
        if (st == 4 || st == 2) { if (0.0f > e.rf(s + 0x11FC)) e.wf(s + 0x11FC, 1.0f); }
        else e.wf(s + 0x11FC, -1.0f);
        if (st == 3) e.wf(e.r32(s) + 0x308, 1.0f);
    }
    e.local_release(mk);
}

template <class E>
int dispatch6_e9f1bc0(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::shipAi::approachFrameState: ship_ai_approach_frame_state(e, self, F(0)); return 0;
    default: return 1;
    }
}

}  // namespace phy
