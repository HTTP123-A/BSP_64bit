// phy_ship.h - tau/tau ngam/ship AI la + tien ich va cham (convex hull). Dich tu ma may bsp_vanilla.exe (capstone,
// 11/12/2026). Kiem theo NGUONG. CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "../../math_geom/src/mg_fast.h"   // mgf::X87Ops (x87 NaN rule), cung file phys_clean.h dung

namespace phy {

// _stricmp kieu "C" locale (game khong doi locale): so ASCII khong phan biet hoa thuong.
template <class E> int stricmp_mem(E& e, u32 a, const char* lit) {
    for (u32 i = 0;; ++i) {
        int ca = e.r8(a + i), cb = (unsigned char)lit[i];
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return ca - cb;
        if (!ca) return 0;
    }
}
// 00438E10 CString_CompareInsensitive(ecx = a, edx = b) voi b = chuoi hang cua exe (khac null).
template <class E> bool streq_i(E& e, u32 a, const char* lit) { return a != 0 && stricmp_mem(e, a, lit) == 0; }

// 006DFD60 UnitInstance_GetHullHeading -> st0
template <class E> float unit_hull_heading(E& e, u32 u) { return e.rf(u + 0x1050); }

// 0064B6D0 ShipCaptainCamera_Slot130_GetUnit -> eax
template <class E> u32 captain_cam_unit(E& e, u32 c) { return e.r8(c + 0x400) ? 0u : e.r32(c + 0x3AC); }

// 00922B70 Entity_CastToSubmarine -> eax (vcall +5Ch IsKind(8))
template <class E> u32 cast_to_submarine(E& e, u32 ent) {
    if (!ent) return 0;
    return vcb(e, ent, 0x5C, {8}) ? ent : 0u;
}

// 0093A3F0 RepairTask_EngineJamSeconds -> st0: vector<16 byte> o +18h..+1Ch, ban ghi co ten (+8) "EngineJam"
// -> +C (lay ban ghi CUOI khop). Khong co -> 0.
template <class E> float repair_engine_jam_seconds(E& e, u32 t) {
    float r = 0.0f;
    for (u32 i = 0;; ++i) {
        u32 b = e.r32(t + 0x18);
        if (!b || i >= ((e.r32(t + 0x1C) - b) >> 4)) break;
        u32 rec = b + i * 16, nm = e.r32(rec + 8);
        if (nm && stricmp_mem(e, nm, "EngineJam") == 0) r = e.rf(rec + 0xC);
    }
    return r;
}

// 00812B00 ShipUnit_IsCommandAvailable(name) thiscall ret 4 -> al
template <class E> u32 ship_command_available(E& e, u32 s, u32 name) {
    auto is = [&](const char* l) { return streq_i(e, name, l); };
    if (is("settarget") || is("clearorders")) return 1;
    if (is("cleartarget")) return call_i(e, vfn(e, e.r32(s + 0x738), 0x2C), e.r32(s + 0x738), {}) != 0;
    if (is("stop")) return 1;
    if (is("artillery")) {
        for (u32 g = e.r32(s + 0x48); g; g = e.r32(g + 0x44))
            if (vcb(e, g, 0x5C, {0x20}) && (call_i(e, ::game::exe::fn::gun::isArtillery, g, {}) & 0xFF) && (call_i(e, ::game::exe::fn::gun::isOperational, g, {}) & 0xFF))
                return 1;
        return 0;
    }
    if (is("moveto") || is("attackmove") || is("stop") || is("retreat") || is("repair") || is("ZigZag")) return 1;
    if (!is("torpedo")) return 0;
    for (u32 g = e.r32(s + 0x48); g; g = e.r32(g + 0x44))
        if (vcb(e, g, 0x5C, {0x20}) && e.r32(e.r32(g + 0x3F4) + 0x80) == 7 && (call_i(e, ::game::exe::fn::gun::isOperational, g, {}) & 0xFF))
            return 1;
    return 0;
}

// 009D5AE0 ShipAiPath_AnyPositiveSideAhead -> al. Cay nhi phan nut (+20 trai, +24 phai, +4 huong da chon,
// +14 co (char > 0 = co), +34/+38/+4C/+50 chi phi, +3C chi phi nut con). Chon huong luoi bieng roi di xuong.
template <class E> u32 shipai_any_positive_ahead(E& e, u32 self) {
    u32 n = e.r32(self + 0x20);
    while (n) {
        u32 l = e.r32(n + 0x20), r = e.r32(n + 0x24);
        if (!l && !r) return 0;
        if ((int8_t)e.r8(n + 0x14) > 0) return 1;
        if (e.r32(n + 4) == 0) {
            if (!l) e.w32(n + 4, r != 0);
            else if (!r) e.w32(n + 4, 0xFFFFFFFFu);
            else {
                float a = (float)((double)e.rf(n + 0x4C) + e.rf(n + 0x34) + e.rf(l + 0x3C));
                float b = (float)((double)e.rf(n + 0x50) + e.rf(n + 0x38) + e.rf(r + 0x3C));
                e.w32(n + 4, (b < a || a != a || b != b) ? 1u : 0xFFFFFFFFu);   // fcompi: jb khi < hoac NaN
            }
        }
        r = e.r32(n + 0x24);
        if (r && e.r32(n + 4) == 1) n = r;
        else if (l && e.r32(n + 4) == 0xFFFFFFFFu) n = l;
        else return 0;
    }
    return 0;
}

// 009D80C0 ShipAi_ObstacleNodePointInNearBox(pt) thiscall ret 4 -> al. Hop xoay 2D: tam +20/+24, truc +28/+2C va
// +30/+34, nua kich thuoc +38/+3C; +68 != 0 -> false.
template <class E> u32 shipai_point_in_near_box(E& e, u32 o, u32 pt) {
    if (e.r8(o + 0x68)) return 0;
    float dx = (float)((double)e.rf(pt) - e.rf(o + 0x20));
    float dy = (float)((double)e.rf(pt + 4) - e.rf(o + 0x24));
    float a = std::fabs((float)((double)e.rf(o + 0x28) * dx + (double)e.rf(o + 0x2C) * dy));
    if (!(e.rf(o + 0x38) >= a)) return 0;                    // jb: 38 < a hoac NaN
    float b = std::fabs((float)((double)dy * e.rf(o + 0x34) + (double)dx * e.rf(o + 0x30)));
    return e.rf(o + 0x3C) >= b ? 1u : 0u;
}

// 009F3DD0 ShipAi_SyncStateToCurrentCommand -> al
template <class E> u32 shipai_sync_state(E& e, u32 s) {
    u32 unit = e.r32(s + 0xB00);
    u32 wd = vc(e, unit, 0x114);
    u32 cmd = call_i(e, ::game::exe::fn::director::currentOrder, wd, {});
    if (e.r8(e.r32(s + 0xB00) + 0x184)) cmd = ::game::exe::var::script::setTurnsValue2;
    else if (!cmd) return 0;
    u32 sub = e.r32(s + 0x2264);
    if (vc(e, sub, 0x24) == cmd) return 0;
    call_v(e, ::game::exe::fn::ai::BSP_Bot_SubControllerForCommand, s, {cmd});
    return 1;
}

// 007C6E10 Plane_StallWarningLevel -> eax 0/1/2. v = Speed (vcall +38h) / class(+538h).+184h (toc do chet may).
template <class E> u32 plane_stall_warning(E& e, u32 p) {
    if (!vcb(e, p + 0x72C, 0x38)) return 0;
    u32 cls = e.r32(p + 0x538);
    float v = (float)(vcf(e, p, 0x38) / (double)e.rf(cls + 0x184));
    u32 t = call_i(e, ::game::exe::fn::settings::tuning, 0, {});
    if (e.rf(t + 0x22C) > v) return 2;
    t = call_i(e, ::game::exe::fn::settings::tuning, 0, {});
    if (e.rf(t + 0x230) > v) return 1;
    return 0;
}

// 00C48170 ConvexHull_TriangleNormal: thanh ghi ecx = a, eax = b, edx = c, esi = out (tra ve eax = out).
// Thu tu nhu asm (C48173..C481CE): e1 = b - a, e2 = a - c (KHONG phai c - a: dau cua so 0 khac);
// n = (e2y*e1z - e1y*e2z, e1x*e2z - e1z*e2x, e1y*e2x - e1x*e2y) fstp dword; l2 = (nx*nx + ny*ny) + nz*nz fstp dword;
// l = 4011D0 (sqrt float); l == 0 -> (1,0,0) (NaN -> chuan hoa); inv = 1/l fstp dword; out = (nx*inv, ny*inv, inv*nz).
// R = float (PC24) / double (PC53) theo pc_mode() cua luong goi: moi phep x87 lam tron mot lan theo R (nhu phy_port3);
// NaN: quy tac 2 toan hang cua x87 (mgf::X87Ops, cung bang cua phys_clean.h). sqrt = sqrtf (dung, NaN giu payload).
// Chua mo phong: mien mu 15 bit cua x87 o PC24 (gia tri trung gian < 1.2e-38 / > 3.4e38 bi lam tron kieu float).
template <class R, class E> u32 hull_triangle_normal_r(E& e, u32 a, u32 b, u32 c, u32 out) {
    using O = mgf::X87Ops<R>;
    auto copy = [&](u32 p) { return mgf::float_of(x87copy(e.r32(p))); };   // fld; fstp dword (NaN -> quiet)
    const R ax = copy(a), ay = copy(a + 4), az = copy(a + 8);
    const float e1x = (float)O::sub(e.rf(b), ax), e1y = (float)O::sub(e.rf(b + 4), ay), e1z = (float)O::sub(e.rf(b + 8), az);
    const float e2x = (float)O::sub(ax, e.rf(c)), e2y = (float)O::sub(ay, e.rf(c + 4)), e2z = (float)O::sub(az, e.rf(c + 8));
    auto cross = [](float p, float q, float r, float t) { return (float)O::sub(O::mul(p, q), O::mul(r, t)); };   // p*q - r*t
    const float nx = cross(e2y, e1z, e1y, e2z);
    const float ny = cross(e1x, e2z, e1z, e2x);
    const float nz = cross(e1y, e2x, e1x, e2y);
    const float l2 = (float)O::add(O::add(O::mul(nx, nx), O::mul(ny, ny)), O::mul(nz, nz));
    const float l = std::sqrt(l2);
    if (l == 0.0f) {
        e.wf(out, 1.0f); e.wf(out + 4, 0.0f); e.wf(out + 8, 0.0f);
        return out;
    }
    const float k = (float)O::div(R(1), l);
    e.wf(out, (float)O::mul(nx, k));
    e.wf(out + 4, (float)O::mul(ny, k));
    e.wf(out + 8, (float)O::mul(k, nz));
    return out;
}
template <class E> u32 hull_triangle_normal(E& e, u32 a, u32 b, u32 c, u32 out) {
    return pc_mode() == PC53 ? hull_triangle_normal_r<double>(e, a, b, c, out) : hull_triangle_normal_r<float>(e, a, b, c, out);
}

// 00C32860 ConvexHull_SelectExtrudable(eps) cdecl-thiscall ret 4 -> eax: mang con tro toan cuc 109EA00 (n o
// 109EA04); chon phan tu co +20h lon nhat (bo qua null); tra ve neu +20h > eps, khong thi 0.
template <class E> u32 hull_select_extrudable(E& e, float eps) {
    const u32 arr = e.r32(::game::exe::var::data::data_109EA00);
    const i32 n = (i32)e.r32(::game::exe::var::data::data_109EA04);
    u32 best = 0;
    for (i32 i = 0; i < n; ++i) {
        u32 p = e.r32(arr + 4 * i);
        if (!best) best = p;
        else if (p && e.rf(p + 0x20) > e.rf(best + 0x20)) best = p;
    }
    return e.rf(best + 0x20) > eps ? best : 0u;
}


// 00497B80 ShipIdleActors_Tick(arg bo qua) thiscall ret 4: vcall +0Ch (dang hien?) -> 494F30 Update, khong thi
// 487940 TrafficGroup_FlushPendingVisibility (ca hai thiscall khong doi so).
// exe ret 4: 1 tham so stack khong doc (chi push esi) -> nhan va bo qua.
template <class E> void ship_idle_actors_tick(E& e, u32 s, u32 /*arg0_khong_dung*/) {
    if (vcb(e, s, 0xC)) call_v(e, ::game::exe::fn::ships::BSP_ShipIdleActors_Update, s, {});
    else call_v(e, ::game::exe::fn::other::BSP_TrafficGroup_FlushPendingVisibility, s, {});
}

// 004462D0 GameDynamicsList_ApplyBuoyancyStep(arg bo qua) thiscall ret 4. vector<32 byte> o +14h..+18h, moi ban ghi:
// +0Ch than DYN, +1Ch he so. frac = phan chim cua hop bao (do cao nuoc tai tam - day) / chieu cao, kep [0,1];
// luc day len = khoi luong * 10 * frac / he so (C32050 AddForce), giam chan goc/thang = [E0819C] * frac.
// C32000 = hop (ma tran 3x3 o +4.., tam +24/+28/+2C), C31F90 = AABB cuc bo (min, max), 78CF20 = do cao nuoc.
// exe ret 4: 1 tham so stack ([esp+64h] sau khung) khong doc -> nhan va bo qua.
template <class E> void dyn_apply_buoyancy(E& e, u32 s, u32 /*arg0_khong_dung*/) {
    for (u32 i = 0;; ++i) {
        u32 b = e.r32(s + 0x14);
        if (!b || i >= ((e.r32(s + 0x18) - b) >> 5)) break;
        const u32 body = e.r32(b + i * 32 + 0xC);
        const u32 box = call_i(e, ::game::exe::fn::object::fieldAt8Accessor, body, {});
        const u32 world = e.r32(e.r32(gGame) + 0x19F0);
        const float hw = (float)call_d(e, ::game::exe::fn::sea::waveHeight, world, {x87copy(e.r32(box + 0x24)), x87copy(e.r32(box + 0x2C))});
        u32 mk = e.local_mark();
        u32 lo = e.local(16), hi = e.local(16);
        call_v(e, ::game::exe::fn::ship::sprayAbove, body, {lo, hi});
        const float sx = (float)((double)e.rf(hi) - e.rf(lo)), sy = (float)((double)e.rf(hi + 4) - e.rf(lo + 4)),
                    sz = (float)((double)e.rf(hi + 8) - e.rf(lo + 8));
        e.local_release(mk);
        const float ax = std::fabs(e.rf(box + 4)), ay = std::fabs(e.rf(box + 0x10)), az = std::fabs(e.rf(box + 0x1C));
        const float hh = (float)(((double)ay * sy + (double)ax * sx + (double)az * sz) * 0.5);
        const float y = e.rf(box + 0x28);
        const float bot = (float)((double)y - hh), top = (float)((double)hh + y);
        float frac = (float)(((double)hw - bot) / ((double)top - bot));
        if (0.0f > frac) frac = 0.0f;
        else if (frac > 1.0f) frac = 1.0f;
        const u32 rec = e.r32(s + 0x14) + i * 32;
        const double mass = call_d(e, ::game::exe::fn::other::Dyn_Body_GetMass, body, {});
        mk = e.local_mark();
        u32 f = e.local(16);
        e.wf(f, 0.0f);
        e.wf(f + 4, (float)(mass * 10.0 * frac / e.rf(rec + 0x1C)));
        e.wf(f + 8, 0.0f);
        call_v(e, ::game::exe::fn::ships::fn_C32050, body, {f});
        e.local_release(mk);
        call_v(e, ::game::exe::fn::other::Dyn_Body_SetAngularDamping, body, {bitsf((float)((double)e.rf(::game::exe::var::data::data_E0819C) * frac))});
        call_v(e, ::game::exe::fn::other::Dyn_Body_SetLinearDamping, body, {bitsf((float)((double)e.rf(::game::exe::var::data::data_E0819C) * frac))});
    }
}


// ---------------------------------------------------------------- la nho (tau / san bay / ship AI)
// 0082E960 ShipClass_TurnCircleRadiusAtThrottle(t) -> st0 = 82E890(t) * +520h
template <class E> float ship_turn_radius_at_throttle(E& e, u32 cls, u32 t) {
    return (float)(call_d(e, ::game::exe::fn::ships::BSP_ShipClass_ComputeRudderCurveDenominator, cls, {x87copy(t)}) * (double)e.rf(cls + 0x520));
}
// 0092BF30 UnitController_AddHullTorque(v*) -> jmp C35330 Dyn_Body_AddTorque(ecx = +2Ch)
template <class E> void unit_add_hull_torque(E& e, u32 c, u32 v) { call_v(e, ::game::exe::fn::physics::addTorque, e.r32(c + 0x2C), {v}); }
// 00828F20 ShipClass_DeriveTurnFields -> al. Can +4FCh > 0 va +4F8h > 0 (NaN di tiep): +524h = 4F8/4FC*0.5,
// +520h = 500/4F8, roi jmp 951F20 VehicleClass_DeriveConstantsDefault.
template <class E> u32 ship_derive_turn_fields(E& e, u32 c) {
    const float a = e.rf(c + 0x4FC), b = e.rf(c + 0x4F8);
    if (0.0f >= a || 0.0f >= b) return 0;
    e.wf(c + 0x524, (float)((double)b / a * 0.5));
    e.wf(c + 0x520, (float)((double)e.rf(c + 0x500) / b));
    return call_i(e, ::game::exe::fn::planes::deriveOfVehicle, c, {});
}
// 006D2A90 AirField_GetWorldPosition(out) -> eax = out. Co hangar dung duoc (6D2730) -> vcall +C4h(out).
template <class E> u32 airfield_world_position(E& e, u32 a, u32 out) {
    u32 h = call_i(e, ::game::exe::fn::planes::BSP_AirField_FindUsableHangarObject, a, {});
    if (h) { call_v(e, vfn(e, h, 0xC4), h, {out}); return out; }
    world_pose(e, a);
    for (int i = 0; i < 3; ++i) e.w32(out + 4 * i, x87copy(e.r32(a + 0xFC + 4 * i)));
    return out;
}
// 006D2040 AirField_GetHeading -> st0 = atan2(+94h, +9Ch)
template <class E> float airfield_heading(E& e, u32 a) { return (float)std::atan2((double)e.rf(a + 0x94), (double)e.rf(a + 0x9C)); }
// 009E0040 ShipAi_SetDesiredHeading(h): khoi ([ecx]+8): che do 1 (+1C4h), xoa ke hoach duong (9DA4E0),
// +1D8h = wrap(h) (605070), +1CCh = 0.
template <class E> void shipai_set_heading(E& e, u32 c, float h) {
    const u32 s = e.r32(c) + 8;
    if (e.r32(s + 0x1C4) != 1) { e.wf(s + 0x368, 0.0f); e.wf(s + 0x360, 0.0f); e.w32(s + 0x1C4, 1); }
    call_v(e, ::game::exe::fn::ships::BSP_ShipAi_ClearPathPlan, s, {});
    e.wf(s + 0x1D8, wrap_angle(h));
    e.w32(s + 0x1CC, 0);
}
// 009DFFB0 ShipAi_SetDesiredSteering(v): che do 0, xoa ke hoach, +1D4h = kep(v, -1, 1) (NaN giu).
template <class E> void shipai_set_steering(E& e, u32 c, float v) {
    const u32 s = e.r32(c) + 8;
    if (e.r32(s + 0x1C4) != 0) { e.wf(s + 0x368, 0.0f); e.wf(s + 0x360, 0.0f); e.w32(s + 0x1C4, 0); }
    call_v(e, ::game::exe::fn::ships::BSP_ShipAi_ClearPathPlan, s, {});
    if (-1.0f > v) v = -1.0f;
    else if (v > 1.0f) v = 1.0f;
    e.wf(s + 0x1D4, v);
}
// 00837DE0 GameplaySettings_GetShipTuningBlock -> eax = ecx + (choi don ? 80h : F0h)
template <class E> u32 ship_tuning_block(E& e, u32 c) { return c + (net_role(e) == 0 ? 0x80u : 0xF0u); }
// 00852FF0 SubmarineUnit_GetNavigationGroupAtDepth -> 82ADA0(ecx = class +538h, do sau +1268h)
template <class E> u32 sub_nav_group(E& e, u32 u) { return call_i(e, ::game::exe::fn::ship::createBody, e.r32(u + 0x538), {e.r32(u + 0x1268)}); }
// 0082ADC0 ShipClass_NavigationGroup570 -> 4120D0(ecx = 4218E0(), +570h)
template <class E> u32 ship_nav_group570(E& e, u32 c) {
    u32 m = call_i(e, ::game::exe::fn::zones::all, 0, {});
    return call_i(e, ::game::exe::fn::zones::ofKind, m, {e.r32(c + 0x570)});
}


// 00C51740 ConvexHull_PointAboveTriangle: ecx = tam giac (3 chi so int), edx = mang diem (12 byte), ebx = diem,
// stack eps (ret 4) -> eax. n = C48170(p[i1], p[i2], p[i0]); tra ve dot(diem - p[i0], n) > eps.
template <class E> u32 hull_point_above_triangle(E& e, u32 tri, u32 pts, u32 pt, float eps) {
    const u32 p0 = pts + 12 * e.r32(tri), p1 = pts + 12 * e.r32(tri + 4), p2 = pts + 12 * e.r32(tri + 8);
    u32 mk = e.local_mark();
    u32 n = e.local(16);
    hull_triangle_normal(e, p1, p2, p0, n);
    const float dx = (float)((double)e.rf(pt) - e.rf(p0)), dy = (float)((double)e.rf(pt + 4) - e.rf(p0 + 4)),
                dz = (float)((double)e.rf(pt + 8) - e.rf(p0 + 8));
    const float d = (float)((double)dx * e.rf(n) + (double)e.rf(n + 4) * dy + (double)e.rf(n + 8) * dz);
    e.local_release(mk);
    return d > eps ? 1u : 0u;
}


// 009D9E50 ShipAiPathPlan_RemainingLength(pt) thiscall ret 4 -> st0. Di xuong cay (+20h goc) toi da +34h+1 buoc theo
// huong chon nhu 9D5AE0 (khong xet co +14h); het nut -> +24h. Tra ve nut.+3Ch + |pt.xy - nut.(18h,1Ch)| (2D).
template <class E> float shipai_path_remaining(E& e, u32 self, u32 pt) {
    u32 n = e.r32(self + 0x20);
    if (!n) return 0.0f;
    const bool pc24 = pc_mode() == PC24;
    auto x = [pc24](double d) { return pc24 ? (double)(float)d : d; };   // one x87 operation at the caller's precision
    i32 k = (i32)e.r32(self + 0x34);
    if (k >= 0) {
        do {
            if (!n) { n = e.r32(self + 0x24); goto have; }
            u32 l = e.r32(n + 0x20), r = e.r32(n + 0x24);
            if (e.r32(n + 4) == 0) {
                if (!l) e.w32(n + 4, r != 0);
                else if (!r) e.w32(n + 4, 0xFFFFFFFFu);
                else {
                    float a = (float)(x((double)e.rf(n + 0x4C) + e.rf(n + 0x34)) + e.rf(l + 0x3C));
                    float b = (float)(x((double)e.rf(n + 0x50) + e.rf(n + 0x38)) + e.rf(r + 0x3C));
                    e.w32(n + 4, (b < a || a != a || b != b) ? 1u : 0xFFFFFFFFu);
                }
            }
            r = e.r32(n + 0x24);
            if (r && e.r32(n + 4) == 1) n = r;
            else if ((l = e.r32(n + 0x20)) && e.r32(n + 4) == 0xFFFFFFFFu) n = l;
            else n = 0;
        } while (--k >= 0);
        if (!n) n = e.r32(self + 0x24);
    }
have:
    const float dx = (float)((double)e.rf(pt) - e.rf(n + 0x18)), dy = (float)((double)e.rf(pt + 4) - e.rf(n + 0x1C));
    const float d2 = (float)(x((double)dx * dx) + x((double)dy * dy));
    const float d = d2 > 1e-10 ? std::sqrt(d2) : 0.0f;
    return (float)((double)e.rf(n + 0x3C) + d);
}

}  // namespace phy
