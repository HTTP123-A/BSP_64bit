// ue_update.h - per-frame UnitInstance update chain of the unit_entity port (port_unit_entity_1211, 11/12/2026).
// CHUA THU trong game. 008255B0 UnitInstance_Update -> 00834E90 UpdatePropellers -> 00834A70 UpdatePropellerSpray.
// Translated from bsp_vanilla.exe (capstone, asm/lin/<VA>.asm). Children stay in the exe and are called by ADDRESS
// (a hooked child = its port); a hybrid call-site patch is honoured with call_site() (see HOOK_NOTES.md).
#pragma once
#include "ue_unit.h"

namespace ue {

constexpr u32 kPointEffectStopChildren = ::game::exe::fn::pointEffect::stopAllParts;     // thiscall(fx)
constexpr u32 kEffectHandleRequestStop = ::game::exe::fn::effect::stop;     // thiscall(fx)
constexpr u32 kVector4fTransform = ::game::exe::fn::other::BSP_Vector4f_Transform;           // thiscall(in4)(out4, mat) ret 8 -> eax = out
constexpr u32 kSampleWaterHeight = ::game::exe::fn::sea::waveHeight;           // thiscall(water)(x, z) ret 8 -> st0
constexpr u32 kPointEffectSetWorldPoint = ::game::exe::fn::shot::touchWater;    // thiscall(fx)(vec3*) ret 4

// Target of the E8 call at `site` (a hybrid DLL may have re-pointed it, e.g. arrestor 0x825D7E); `def` if not E8.
template <class E> inline u32 call_site(E& e, u32 site, u32 def) {
    if (e.r8(site) != 0xE8) return def;
    return site + 5 + e.r32(site + 1);
}

// -0.0 - x as SSE subss: a NaN operand comes out quiet with its own sign, else the sign flips.
inline u32 abs_neg_subss(u32 xb) {
    if (is_nan_bits(xb)) return xb | 0x00400000u;
    return xb ^ 0x80000000u;
}
// |x| as SSE: x > 0 ? x : (-0.0 - x).
inline u32 abs_subss(u32 xb) { return fbits(xb) > 0.0f ? xb : abs_neg_subss(xb); }

// ---------------------------------------------------------------- 00834A70 BSP_UnitInstance_UpdatePropellerSpray (ship)(dt)
// For each propeller i < [cls+654h] with a live spray effect [ship+A00h+4i]: idle timer +A10h (rpm |[+980h]| < 0.01 ->
// timer -= dt, else 0.6); timer < 0 -> stop the effect. Else re-arm it at the propeller point (cls+650h, 12-byte
// records) projected through the ship matrix (+CCh), lifted to the water surface - 0.1 when under it, size 2|rpm|
// clamped to [0.1, 1].
template <class R, class E>
void unit_prop_spray_834a70(E& e, u32 s, u32 dtb) {
    const u32 axb = abs_subss(e.r32(s + 0x980));                        // 834A78..834A96
    const float ax = fbits(axb);
    const u32 cls = e.r32(s + 0x538);                                   // 834A9A
    if ((i32)e.r32(cls + 0x654) <= 0) return;                           // 834AB2 jle
    for (i32 i = 0; i < (i32)e.r32(cls + 0x654); ++i) {                 // 834C9F jl
        const u32 fx = e.r32(s + 0xA00 + 4 * (u32)i);                   // 834ADA
        if (!fx) continue;                                              // 834AE8
        if (0.01f > ax) e.wf(s + 0xA10, st<R>(ld<R>(e, s + 0xA10) - (R)fbits(dtb)));   // 834AFB
        else e.w32(s + 0xA10, ::game::exe::floatBits(0.6f));                             // 834B0D 0.6f (0xCE3D30)
        if (0.0f > e.rf(s + 0xA10)) {                                   // 834B20 comiss; jbe
            call_v(e, kPointEffectStopChildren, fx, {});                // 834B2B
            continue;
        }
        call_v(e, kEffectHandleRequestStop, fx, {});                    // 834B35
        if (e.r8(s + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, s, {});   // 834B45
        const u32 mark = e.local_mark();
        const u32 in = e.local(16), out = e.local(16), xyz = e.local(12);
        const u32 p = e.r32(cls + 0x650) + 0xC * (u32)i;                // 834B4A
        e.w32(in, e.r32(p)); e.w32(in + 4, e.r32(p + 4)); e.w32(in + 8, e.r32(p + 8));   // movss copies
        e.w32(in + 12, 0x3F800000u);                                    // 834B8B
        const u32 t = call_i(e, kVector4fTransform, in, {out, s + 0xCC});   // 834B91
        const float tx = fbits(x87copy(e.r32(t))), ty = fbits(x87copy(e.r32(t + 4)));
        const float tz = fbits(x87copy(e.r32(t + 8))), tw = fbits(x87copy(e.r32(t + 12)));
        const float inv = st<R>((R)1.0f / (R)tw);                       // 834BC0 fdivrp
        const float X = st<R>((R)tx * (R)inv);                          // 834BD0
        float Y = st<R>((R)ty * (R)inv);                                // 834BDC
        const float Z = st<R>((R)inv * (R)tz);                          // 834BE2
        const u32 water = e.r32(e.r32(kGame) + 0x19F0);                 // 834BEA
        const R h = (R)call_d(e, kSampleWaterHeight, water, {bitsf(X), bitsf(Z)});   // 834BFF
        const float h3 = st<R>(h + (R)3.0);                             // 834C04 fadd qword 3.0
        if (h3 > Y) {                                                   // 834C16 fcomi; jbe
            const float hm = st<R>((R)h3 - (R)3.0999999046325684);      // 834C1A fsub qword
            if (!(hm > Y)) Y = hm;                                      // 834C28 fcompi; ja
            const float v = st<R>((R)ax + (R)ax);                       // 834C46 fadd st0, st0
            float sz;
            if (0.10000000149011612 > (double)v) sz = fbits(::game::exe::floatBits(0.1f));   // 834C50 fld qword 0.1; 834C5C 0.1f
            else sz = v > 1.0f ? 1.0f : v;                              // 834C6C comiss; jbe
            e.wf(fx + 0x54, sz);                                        // 834C7B
            e.w32(fx + 0x50, 0x3F800000u);                              // 834C80
            e.wf(xyz, X); e.wf(xyz + 4, Y); e.wf(xyz + 8, Z);
            call_v(e, kPointEffectSetWorldPoint, fx, {xyz});            // 834C85
        }
        e.local_release(mark);
    }
}

// ---------------------------------------------------------------- smart pointer helpers (refcount at +4, vt0 = destroy)
template <class E> inline void ref_release(E& e, u32 p) {                  // e.g. 825664 / 8353AD
    if (!call_i(e, e.r32(kIatDec), 0, {p + 4})) call_v(e, vfn(e, p, 0), p, {});
}
template <class E> inline void ref_add(E& e, u32 p) { call_i(e, e.r32(kIatInc), 0, {p + 4}); }

// Fill a 4x4 identity at m (movss 1.0 / 0.0 stores).
template <class E> inline void ident16(E& e, u32 m) {
    for (u32 i = 0; i < 16; ++i) e.w32(m + 4 * i, (i % 5) == 0 ? 0x3F800000u : 0u);
}

// ---------------------------------------------------------------- 00834E90 BSP_UnitInstance_UpdatePropellers (ship)(dt)
// Rudders (nodes +107Ch..+1084h) take the rudder angle [+1088h], stepped towards cmd*pi/4 (cmd = [+FDCh] when AI
// [+61h] else [+984h]); four propellers (nodes +106Ch.., spin [+108Ch+4i]) spin towards a throttle target, start /
// stop their spray effect (+B44h+4i), and get a Z rotation; then bow / stern wave and spray (00834A70).
// Hybrid RUDDER_LAG (bsp_hybrid.exe: 0x834ED7 = call 0x122F132): the step is dt * C3 / clamp(C0*sqrt(mass), C1, C2)
// with C0..C3 at 0x122F004 (0.06, 1, 15, pi/4) and mass = [[ship+538h]+B0h]; rudder_lag_state() tells the variant.
constexpr u32 kStepTowards = ::game::exe::fn::math::stepTowards;                // thiscall(float* v)(target, maxstep) ret 8
constexpr u32 kNodeCopyLocalPosition = ::game::exe::fn::planes::placeOfPart;      // thiscall(node)(vec3* out) ret 4 -> eax
constexpr u32 kMatrixSetRotationFromEuler = ::game::exe::fn::matrix::setRotationFromEuler; // thiscall(m)(x, y, z) ret 0Ch
constexpr u32 kMatrixBuildRotationZ = ::game::exe::fn::matrix::buildRotationZ;       // ECX = out, EDX = float* angle -> eax
constexpr u32 kNodeGetLocalMatrix = ::game::exe::fn::ship::movePeriscope;         // thiscall(node) -> eax
constexpr u32 kMatrixMultiply4x4 = ::game::exe::fn::ship::multiplied;          // thiscall(a)(out, b) ret 8 -> eax
constexpr u32 kPointEffectCreateWithParentMatrix = ::game::exe::fn::effect::startOnNode;   // ECX = out holder, EDX = parent, (tmpl, m*, 1, 0, 0) ret 14h
constexpr u32 kRetainedReferenceAssign = ::game::exe::fn::effect::keepEffect;    // thiscall(slot)(holder*) ret 4
constexpr u32 kUpdateBowWave = ::game::exe::fn::ocean::UnitInstance_UpdateBowWave, kUpdateSternWave = ::game::exe::fn::ocean::UnitInstance_UpdateSternWave, kUpdatePropellerSpray = ::game::exe::fn::other::BSP_UnitInstance_UpdatePropellerSpray;
constexpr u32 kRudderLagSite = 0x834ED7, kRudderLagFn = ::game::exe::var::ultra::ultra_122F132, kRudderLagConst = ::game::exe::var::ultra::ultra_122F004;

// 0 = vanilla bytes (fld dword [esp+120h]), 1 = hybrid RUDDER_LAG call, -1 = something else (do not hook 00834E90).
template <class E> inline int rudder_lag_state(E& e) {
    const u8 b0 = e.r8(kRudderLagSite);
    if (b0 == 0xD9 && e.r8(kRudderLagSite + 1) == 0x84 && e.r8(kRudderLagSite + 2) == 0x24 &&
        e.r32(kRudderLagSite + 3) == 0x120u)
        return 0;
    if (b0 == 0xE8 && call_site(e, kRudderLagSite, 0) == kRudderLagFn) return 1;
    return -1;
}

template <class R, class E>
float rudder_step_dt(E& e, u32 s, u32 dtb) {
    if (rudder_lag_state(e) != 1) return fbits(x87copy(dtb));          // 834ED7 fld dt / 834EE1 fstp
    const R c0 = ld<R>(e, kRudderLagConst), c1 = ld<R>(e, kRudderLagConst + 4);
    const R c2 = ld<R>(e, kRudderLagConst + 8), c3 = ld<R>(e, kRudderLagConst + 12);
    const R v = (R)std::sqrt(ld<R>(e, e.r32(s + 0x538) + 0xB0)) * c0;  // 122F13F fld; fsqrt; fmul
    const R a = (c1 <= v || v != v) ? v : c1;                           // 122F153 fcomi; fcmovbe
    const R b = (c2 >= a) ? a : c2;                                     // 122F15F fcomi; fcmovnb (NaN -> c2)
    return st<R>((R)fbits(dtb) * (c3 / b));                             // 122F165 fdivr; fmulp; 834EE1 fstp
}

// Hybrid RADAR_SPIN (bsp_hybrid.exe 0x8350BD = jmp 0xCE1E00, return through [0xCE1FD4]: 0x8350C2 direct or
// 0x122F361 = RADAR3 "radar_3"). Table [0x109FF90]: 2048 x 32-byte entries {ship, model [ship+360h], item1, item2,
// ang1, ang2, item3, ang3}, open addressing from (ship >> 4) & 7FFh, 32 probes. Spin 0xCE1E8E (SSE): dt kept only in
// (0, 0.5], ang = dt*omega + ang wrapped to [0, 2pi), item pose = rotation (0, ang, 0) at its local position.
constexpr u32 kRadarSite = 0x8350BD, kRadarCave = ::game::exe::var::rdata::rdata_CE1E00, kRadarRet = ::game::exe::var::rdata::rdata_CE1FD4, kRadarRet0 = 0x8350C2,
              kRadar3 = ::game::exe::var::ultra::ultra_122F361, kRadarTable = ::game::exe::var::data::data_109FF90;
constexpr u32 kRadarOmega1 = ::game::exe::var::rdata::rdata_CE1FC0, kRadarOmega2 = ::game::exe::var::rdata::rdata_CE1FC4, kRadarTwoPi = ::game::exe::var::rdata::rdata_CE1FC8, kRadarDtMax = ::game::exe::var::rdata::rdata_CE1FD0,
              kRadarOmega3 = ::game::exe::var::rdata::rdata_CE1FD8;
// first bytes of the caves (capstone listing in HOOK_NOTES.md): mov eax,[109FF90h]; test eax,eax / pushfd; pushad
constexpr u8 kRadarCaveSig[8] = {0xA1, 0x90, 0xFF, 0x09, 0x01, 0x85, 0xC0, 0x74};
constexpr u8 kRadar3Sig[8] = {0x9C, 0x60, 0x8B, 0x3D, 0x90, 0xFF, 0x09, 0x01};

// 0 = vanilla (mov al,[ebp+61h]), 1 = RADAR_SPIN, 2 = RADAR_SPIN + RADAR3, -1 = unknown (do not hook 00834E90).
template <class E> inline int radar_state(E& e) {
    const u8 b0 = e.r8(kRadarSite);
    if (b0 == 0x8A && e.r8(kRadarSite + 1) == 0x45 && e.r8(kRadarSite + 2) == 0x61) return 0;
    if (b0 != 0xE9 || kRadarSite + 5 + e.r32(kRadarSite + 1) != kRadarCave) return -1;
    for (u32 i = 0; i < 8; ++i)
        if (e.r8(kRadarCave + i) != kRadarCaveSig[i]) return -1;
    const u32 ret = e.r32(kRadarRet);
    if (ret == kRadarRet0) return 1;
    if (ret != kRadar3) return -1;
    for (u32 i = 0; i < 8; ++i)
        if (e.r8(kRadar3 + i) != kRadar3Sig[i]) return -1;
    return 2;
}

template <class E> inline u32 radar_find(E& e, u32 tbl, u32 s) {
    u32 i = (s >> 4) & 0x7FF;                                           // CE1E0C
    for (int k = 0; k < 32; ++k) {
        const u32 ent = tbl + (i << 5);
        const u32 key = e.r32(ent);
        if (key == s) return e.r32(ent + 4) == e.r32(s + 0x360) ? ent : 0;   // CE1E37
        if (!key) return 0;                                             // CE1E2A
        i = (i + 1) & 0x7FF;
    }
    return 0;
}

template <class E> inline void radar_spin(E& e, u32 item, u32 angp, u32 dtb, u32 omega_b, u32 M, u32 pos) {
    float dt = fbits(dtb);
    if (!(dt > 0.0f) || dt > e.rf(kRadarDtMax)) dt = 0.0f;              // CE1E8E..CE1E9F
    float a = dt * fbits(omega_b);                                      // CE1EA2 mulss
    a = a + e.rf(angp);                                                 // CE1EA6 addss
    const float tp = e.rf(kRadarTwoPi);
    if (!(a < tp || a != a)) a = a - tp;                                // CE1EAA comiss; jb
    if (!(a >= 0.0f)) a = a + tp;                                       // CE1EBB comiss; jae
    e.wf(angp, a);                                                      // CE1EC8
    call_i(e, kNodeCopyLocalPosition, item, {pos});                     // CE1EE0 (reads the out buffer)
    for (u32 j = 0; j < 16; ++j) e.w32(M + 4 * j, (j % 5) == 0 ? 0x3F800000u : 0u);   // CE1EED rep stosd + diag
    call_v(e, kMatrixSetRotationFromEuler, M, {0u, bitsf(a), 0u});     // CE1F15
    e.w32(M + 48, e.r32(pos)); e.w32(M + 52, e.r32(pos + 4)); e.w32(M + 56, e.r32(pos + 8));
    call_v(e, vfn(e, item, 0x38), item, {M});                           // CE1F37
}

template <class E> inline void radar_update(E& e, int st, u32 s, u32 dtb) {
    const u32 tbl = e.r32(kRadarTable);
    if (!tbl) return;                                                   // CE1E07 / 122F36B
    const u32 mark = e.local_mark();
    const u32 M = e.local(64), pos = e.local(16);
    if (const u32 ent = radar_find(e, tbl, s)) {
        if (const u32 it = e.r32(ent + 8)) radar_spin(e, it, ent + 0x10, dtb, e.r32(kRadarOmega1), M, pos);
        if (const u32 it = e.r32(ent + 0xC)) radar_spin(e, it, ent + 0x14, dtb, e.r32(kRadarOmega2), M, pos);
    }
    if (st == 2) {
        if (const u32 ent = radar_find(e, tbl, s))
            if (const u32 it = e.r32(ent + 0x18)) radar_spin(e, it, ent + 0x1C, dtb, e.r32(kRadarOmega3), M, pos);
    }
    e.local_release(mark);
}

template <class R, class E>
void unit_update_propellers_834e90(E& e, u32 s, u32 dtb) {
    // 834EB7: 0x92D730([s+1018h]) result discarded (pure getter, not called).
    const u8 ai = e.r8(s + 0x61);
    const float rc = e.rf(s + (ai ? 0xFDC : 0x984));                    // 834EC5 / 834ECF
    const u32 mark = e.local_mark();
    const u32 M = e.local(64), pos = e.local(16), hold = e.local(4), ang = e.local(4), rz = e.local(64),
              mo = e.local(64);
    {
        const R k = (R)0.78539818525314331;                             // qword CEDCD0
        const float tgt = st<R>(((R)rc - (R)-1.0) * k - k);             // 834EEF fsub; 834F03 fmul st1; fsubp
        const float step = rudder_step_dt<R>(e, s, dtb);
        call_v(e, kStepTowards, s + 0x1088, {bitsf(tgt), bitsf(step)}); // 834F12
    }
    ident16(e, M);                                                      // 834F1A..834F84
    for (u32 k = 0; k < 3; ++k) {                                       // 834F22 / 834FEB / 835054
        const u32 n = e.r32(s + 0x107C + 4 * k);
        if (!n) continue;
        const u32 p = call_i(e, kNodeCopyLocalPosition, n, {pos});       // 834F91
        e.w32(M + 48, e.r32(p)); e.w32(M + 52, e.r32(p + 4)); e.w32(M + 56, e.r32(p + 8));   // movss copies
        call_v(e, kMatrixSetRotationFromEuler, M, {0u, x87copy(e.r32(s + 0x1088)), 0u});   // 834FCC (fldz / fld [esi])
        call_v(e, vfn(e, n, 0x38), n, {M});                             // 834FE1 SetLocalMatrix
    }
    if (const int rs = radar_state(e)) if (rs > 0) radar_update(e, rs, s, dtb);   // 8350BD (hybrid RADAR_SPIN)
    const float thr = e.rf(s + (ai ? 0xFC4 : 0x980));                   // 8350C4 / 8350CE
    const float rc2 = e.rf(s + (ai ? 0xFDC : 0x984));                   // 8350E0 / 8350EA
    const u32 cls = e.r32(s + 0x538);
    const float base = st<R>(ld<R>(e, cls + 0x6A0) * ld<R>(e, s + 0x1030) * (R)1.2000000476837158 + ld<R>(e, cls + 0x69C));
    const float athr = fbits(bitsf(thr) & 0x7FFFFFFFu);                 // 835120 and 7FFFFFFFh
    float c = st<R>((R)thr * (R)4.0);                                   // 835131 fmul qword 4
    if (-1.0f > c) c = -1.0f;                                           // 835145 fcompi; jbe
    else if (c > 1.0f) c = 1.0f;                                        // 8351AC comiss; jbe
    const float kk = st<R>((((R)1.0 - (R)athr) * (R)c) * (R)base * (R)rc2);   // 835167..835175
    const float dt = fbits(dtb);
    for (u32 i = 0; i < 4; ++i) {                                       // 835535 cmp ebx, 4
        const u32 w = s + 0x108C + 4 * i;                               // esi
        const u32 node = e.r32(w - 0x20);
        if (!node) continue;                                            // 83517E
        call_i(e, kNodeCopyLocalPosition, node, {pos});                 // 83518C (eax unused, reads the out buffer)
        const bool fwd = e.rf(pos) > 0.0f;                              // 83519D comiss; jbe
        const float w0 = fbits(e.r32(w) & 0x7FFFFFFFu);                 // 8351BB.. and 7FFFFFFFh
        const bool was = !(0.01f > w0);                                 // 8351DB comiss; ecx
        const float ks = fwd ? kk : fbits(abs_neg_subss(bitsf(kk)));    // 8351ED / 8351F5 subss(-0, k)
        const float ms = st<R>((R)dt * (R)5.0);                         // 835210 fmul qword 5
        const float tg = st<R>((R)ld<R>(e, cls + 0x6A0) * (R)thr + (R)ks);   // 835220..83522E
        const float wv = fbits(x87copy(e.r32(w)));                      // 835232 fld/fstp/fld
        const float d = fbits(bitsf(st<R>((R)wv - (R)tg)) & 0x7FFFFFFFu);   // 835244 fsubp st2; fstp; and
        if (ms > d) e.wf(w, tg);                                        // 835261 fcomi; jbe -> 835271 movss
        else if (tg > wv) e.wf(w, st<R>((R)wv + (R)ms));                // 83527B fcompi; faddp
        else e.wf(w, st<R>((R)wv - (R)ms));                             // 835283 fsubp
        const bool now = !(0.01f > fbits(e.r32(w) & 0x7FFFFFFFu));     // 83529F
        const u32 slot = w - 0x548;                                     // +B44h+4i
        if (was) {
            if (!now) {                                                 // 8353CD stop the spray effect
                const u32 fx = e.r32(slot);
                if (fx) {
                    call_v(e, kPointEffectStopChildren, fx, {});
                    e.w8(fx + 9, 1);
                }
                const u32 fx2 = e.r32(slot);
                if (fx2) {
                    ref_release(e, fx2);                                // 8353F9
                    e.w32(slot, 0);
                }
                e.w32(slot, 0);                                         // 835415
            }
        } else if (now) {
            const u32 tmpl = e.r32(cls + 0x6A4);                        // 8352C3
            if (tmpl) {                                                 // 8352D3
                ident16(e, M);                                          // 8352F0..83534A
                if (tmpl) ref_add(e, tmpl);                             // 83536C (smart ptr copy into the arg slot)
                const u32 a[5] = {tmpl, M, 1, 0, 0};
                const u32 h = e.call(kPointEffectCreateWithParentMatrix, hold, a, 5, RET_EAX, node).eax;   // 835378
                call_v(e, kRetainedReferenceAssign, slot, {h});         // 83538F
                const u32 t = e.r32(hold);                              // 835394
                if (t) {
                    ref_release(e, t);                                  // 8353AD
                    e.w32(hold, 0);
                }
            }
        }
        // 83541F: Z rotation by -(sign * dt * w), sign = +1 odd / -1 even propeller
        const float sg = (i & 1) ? 1.0f : -1.0f;                        // 835424 lea; fild
        const float an = st<R>((R)sg * (R)dt * ld<R>(e, w));            // 83543B fmul dt; fmul [esi]
        e.wf(ang, -an);                                                 // 83544C fchs
        const u32 r = e.call(kMatrixBuildRotationZ, rz, nullptr, 0, RET_EAX, ang).eax;   // 835452
        for (u32 j = 0; j < 16; ++j) e.w32(M + 4 * j, e.r32(r + 4 * j));   // 835457.. movss copies
        const u32 nd = e.r32(w - 0x20);                                 // 835500
        const u32 fn38 = vfn(e, nd, 0x38);
        const u32 lm = call_i(e, kNodeGetLocalMatrix, nd, {});           // 835510
        const u32 pm = call_i(e, kMatrixMultiply4x4, M, {mo, lm});       // 835522
        call_v(e, fn38, nd, {pm});                                      // 83552D
    }
    e.local_release(mark);
    call_v(e, kUpdateBowWave, s, {x87copy(dtb)});                       // 83554B
    call_v(e, kUpdateSternWave, s, {x87copy(dtb)});                     // 83555D
    call_v(e, kUpdatePropellerSpray, s, {x87copy(dtb)});                // 83556F
}

// ---------------------------------------------------------------- 008255B0 BSP_UnitInstance_Update (unit)(dt)
// 1 expiring attached effects ([+758h] x [+75Ch], times at [+74Ch]+0Ch*i+4 vs node+124h), 2 wreck bubbles while the
// camera is under water, 3 controller flag shift + effect intensity, 4 bow wakes (+9F0h/+9F4h) on the water,
// 5 damage smoke, 6 sinking: debris once both ends are 5 m under, hide flag node, hull-breach effects (5 points),
// 7 engine audio, timers, propellers (call site 0x825D7E, re-pointed by the arrestor DLL), effect group scalars.
constexpr u32 kTransformRefreshWorldMatrix = ::game::exe::fn::node::refreshWorld;   // thiscall(node)
constexpr u32 kGameSettingsGet = ::game::exe::fn::settings::get;               // -> eax
constexpr u32 kRandomUniformFloatRange = ::game::exe::fn::random::between;       // ECX = stream, (lo, hi) ret 8 -> st0
constexpr u32 kPointEffectCreate = ::game::exe::fn::planes::effectOnPart;             // ECX = out holder, EDX = parent, (tmpl, vec3*, 1, 0, 0) ret 14h
constexpr u32 kPublishEffectIntensity = ::game::exe::fn::effects::UnitInstance_PublishEffectIntensity;        // thiscall(unit)(f) ret 4
constexpr u32 kUnitControllerUpdateStub = ::game::exe::fn::other::BSP_UnitController_UpdateStub;      // thiscall(ctrl)(dt) ret 4 (body is `ret 4`)
constexpr u32 kPruneFinishedEffects = ::game::exe::fn::other::BSP_UnitInstance_PruneFinishedEffects;          // thiscall(unit)
constexpr u32 kUnitDamageSmokeTick = ::game::exe::fn::effects::BSP_UnitDamageSmoke_Tick;           // thiscall(unit+10A0h)(dt) ret 4
constexpr u32 kDynTransformExpand = ::game::exe::fn::other::Dyn_Transform_Expand3x4To4x4;            // thiscall(xf)(out4x4) ret 4
constexpr u32 kDynBodyGetMass = ::game::exe::fn::other::Dyn_Body_GetMass;                // thiscall(body) -> st0
constexpr u32 kSpawnSinkingWreckDebris = ::game::exe::fn::ships::BSP_UnitInstance_SpawnSinkingWreckDebris;       // ECX = [unit+C4h], EDX = m4x4*, (mass, dx, dy, dz) ret 10h
constexpr u32 kSceneNodeSetVisibilityFactor = ::game::exe::fn::node::setVisibility;  // thiscall(node)(f, rec) ret 8 (port: scene_lod fn 12)
constexpr u32 kVector3fTransformAffinePoint = ::game::exe::fn::ship::showImpact;  // thiscall(p)(out, m) ret 8 -> eax
constexpr u32 kUpdateEngineAudio = ::game::exe::fn::script::UnitInstance_UpdateEngineAudio, kUpdateTimers = ::game::exe::fn::ship::updateFort;   // thiscall(unit)(dt) ret 4
constexpr u32 kPropellersSite = ::game::exe::fn::other::fn_825D7E;                // call 0x834E90 (arrestor visual re-points it)
constexpr u32 kEffectGroupSetScalar = ::game::exe::fn::other::BSP_EffectGroup_SetScalar;          // thiscall(grp)(f) ret 4

template <class E> inline void refresh_node(E& e, u32 n) {
    if (!(e.r8(n + 0x5C) & 2)) call_v(e, kTransformRefreshWorldMatrix, n, {});   // e.g. 825600
}
template <class E> inline void refresh_pose(E& e, u32 u) {
    if (e.r8(u + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, u, {});         // e.g. 825A83
}

template <class R, class E>
void unit_instance_update_8255b0(E& e, u32 s, u32 dtb) {
    const float dt = fbits(dtb);
    const u32 dtc = x87copy(dtb);
    const u32 mark = e.local_mark();
    const u32 M = e.local(64), hold = e.local(4), A = e.local(12), B = e.local(12), mo = e.local(64),
              o1 = e.local(12), o2 = e.local(12), xm = e.local(64), tp = e.local(12);
    // ---- 1 (8255CD)
    for (u32 i = 0; i < e.r32(s + 0x75C); ++i) {                        // 8255D8 jbe / 825689 jb (unsigned)
        if (!e.r32(e.r32(s + 0x758) + 4 * i)) continue;                 // 8255E8
        const u32 node = e.r32(s + 0x4A4);
        refresh_node(e, node);
        const float t = e.rf(node + 0x124);                             // 82560D fld / fstp [esp+34h]
        const R v = ld<R>(e, e.r32(s + 0x74C) + 0xC * i + 4) + (R)t;    // 825621 fadd
        if (!((R)-0.5 > v)) continue;                                   // 825629 fld qword -0.5; fcompi; jbe
        const u32 fx = e.r32(e.r32(s + 0x758) + 4 * i);
        call_v(e, kPointEffectStopChildren, fx, {});                    // 825640
        e.w8(fx + 9, 1);
        const u32 arr = e.r32(s + 0x758);
        const u32 p = e.r32(arr + 4 * i);
        if (p) {
            ref_release(e, p);                                          // 82565A
            e.w32(arr + 4 * i, 0);
        }
        e.w32(arr + 4 * i, 0);                                          // 825674
    }
    // ---- 2 (82568F) wreck under a submerged camera: bubbles every random interval
    if (e.r8(s + 0x5D) != 0) {
        const u32 g = e.r32(kGame);
        const u32 cam = e.r32(g + 0x19FC);
        if (cam) {
            refresh_node(e, cam);
            if (0.0f > e.rf(cam + 0x124)) {                             // 8256CA comiss; jbe
                const float t = st<R>(ld<R>(e, s + 0xBC8) - (R)dt);     // 8256D9 fsub
                e.wf(s + 0xBC8, t);                                     // 8256E8 fst
                if (!(0.0f < t || t != t)) {                            // 8256F0 fcompi; jb
                    const u32 st1 = call_i(e, kGameSettingsGet, 0, {});  // 8256FA
                    const u32 hi = x87copy(e.r32(st1 + 0x650));
                    const u32 st2 = call_i(e, kGameSettingsGet, 0, {});  // 825709
                    const u32 lo = x87copy(e.r32(st2 + 0x64C));
                    const float r = (float)(R)call_d(e, kRandomUniformFloatRange, 1, {lo, hi});   // 82571D
                    e.wf(s + 0xBC8, r);                                 // 825722 fstp
                    const u32 cls = e.r32(s + 0x538);
                    const u32 tmpl = e.r32(cls + 0xF0);
                    if (tmpl) {                                         // 82573E
                        const u32 node = e.r32(s + 0x4A4);
                        ident16(e, M);                                  // 825761..8257C4
                        ref_add(e, tmpl);                               // 8257E9
                        const u32 a[5] = {tmpl, M, 1, 0, 0};
                        const u32 h = e.call(kPointEffectCreateWithParentMatrix, hold, a, 5, RET_EAX, node).eax;   // 8257F5
                        const u32 fx = e.r32(h);                        // 8257FA
                        const u32 t2 = e.r32(hold);                     // 8257FC
                        if (t2) ref_release(e, t2);                     // 825809
                        if (fx) e.w8(fx + 9, 1);                        // 825820
                    }
                }
            }
        }
    }
    // ---- 3 (825824)
    e.w8(s + 0x1011, e.r8(s + 0x1010));
    e.w8(s + 0x1010, 0);
    {
        float f = 1.0f;
        const float v = ctrl_body_axis_speed_92d730<R>(e, e.r32(s + 0x1018));   // 82584B (port)
        if (0.0f > v) f = 0.0f;                                         // 825852 fcompi; jbe
        call_v(e, kPublishEffectIntensity, s, {bitsf(f)});              // 82586B
    }
    // ---- 4 (825870) bow wakes
    if (e.r32(s + 0x9F0) && e.r32(s + 0x9F4) && e.r32(s + 0x4A4)) {
        u32 node = e.r32(s + 0x4A4);
        refresh_node(e, node);
        u32 cls = e.r32(s + 0x538);
        u32 p = call_i(e, kMatrixMultiply4x4, cls + 0x5B0, {mo, node + 0xF0});   // 8258CF
        e.w32(A, e.r32(p + 0x30)); e.w32(A + 4, e.r32(p + 0x34)); e.w32(A + 8, e.r32(p + 0x38));
        node = e.r32(s + 0x4A4);
        refresh_node(e, node);
        cls = e.r32(s + 0x538);
        p = call_i(e, kMatrixMultiply4x4, cls + 0x5F0, {mo, node + 0xF0});       // 825920
        e.w32(B, e.r32(p + 0x30)); e.w32(B + 4, e.r32(p + 0x34)); e.w32(B + 8, e.r32(p + 0x38));
        if (e.rf(A + 4) > -5.0f) {                                      // 825946 comiss; jbe
            u32 water = e.r32(e.r32(kGame) + 0x19F0);
            R h = (R)call_d(e, kSampleWaterHeight, water, {x87copy(e.r32(A)), x87copy(e.r32(A + 8))});   // 825972
            e.wf(A + 4, st<R>(h + (R)0.5));                             // 825977 fadd qword 0.5
            water = e.r32(e.r32(kGame) + 0x19F0);
            h = (R)call_d(e, kSampleWaterHeight, water, {x87copy(e.r32(B)), x87copy(e.r32(B + 8))});        // 82599F
            e.wf(B + 4, st<R>(h + (R)0.5));
        }
        call_v(e, kPointEffectSetWorldPoint, e.r32(s + 0x9F0), {A});    // 8259B9
        call_v(e, kPointEffectSetWorldPoint, e.r32(s + 0x9F4), {B});    // 8259C9
    }
    // ---- 5 (8259CE)
    call_v(e, kUnitControllerUpdateStub, e.r32(s + 0x1018), {dtc});     // 8259DF
    call_v(e, kPruneFinishedEffects, s, {});                            // 8259E6
    {
        const float f = s == e.r32(kPlayerUnit) ? 0.5f : 1.0f;          // 8259EB
        const float g = fbits(unit_intensity_scale_bits_6ff270(e, s));  // 825A05 (inline copy of 006FF270)
        e.wf(s + 0x10A4, st<R>((R)g * (R)f));                           // 825A35 fld; fmul; fstp
        call_v(e, kUnitDamageSmokeTick, s + 0x10A0, {dtc});             // 825A54
    }
    // ---- 6 (825A59) sinking
    if (e.r8(s + 0x5D) != 0) {
        u32 cls = e.r32(s + 0x538);
        const float m = st<R>(ld<R>(e, cls + 0xA0) * (R)0.5);           // 825A71 fmul qword 0.5
        refresh_pose(e, s);
        float t1 = st<R>(ld<R>(e, s + 0xCC + 0x24) * (R)m);             // 825A99
        refresh_pose(e, s);
        const float top = st<R>(ld<R>(e, s + 0x100) + (R)t1);           // 825AB4
        refresh_pose(e, s);
        t1 = st<R>(ld<R>(e, s + 0xCC + 0x24) * (R)m);                   // 825AD2
        refresh_pose(e, s);
        const float bot = st<R>(ld<R>(e, s + 0x100) - (R)t1);           // 825AE6
        const u32 gs = call_i(e, kGameSettingsGet, 0, {});               // 825AF4
        if (e.r8(gs + 0x680) != 0 && e.r8(e.r32(s + 0x1018) + 0x88) == 0 && -5.0f > top && -5.0f > bot) {
            e.w8(e.r32(s + 0x1018) + 0x88, 1);                          // 825B37
            u32 body = e.r32(e.r32(s + 0x1018) + 0x2C);
            for (u32 k = 0; k < 3; ++k) {                               // 825B51 0xC31F90 (leaf, inline)
                e.w32(o1 + 4 * k, e.r32(body + 0x38 + 4 * k));
                e.w32(o2 + 4 * k, e.r32(body + 0x44 + 4 * k));
            }
            const float dx = st<R>(ld<R>(e, o2) - ld<R>(e, o1));        // 825B56
            const float dy = st<R>(ld<R>(e, o2 + 4) - ld<R>(e, o1 + 4));   // 825B70
            const float dz = st<R>(ld<R>(e, o2 + 8) - ld<R>(e, o1 + 8));   // 825B7C
            body = e.r32(e.r32(s + 0x1018) + 0x2C);
            call_v(e, kDynTransformExpand, field8_c32000(e, body), {xm});   // 825B88 / 825B8F
            body = e.r32(e.r32(s + 0x1018) + 0x2C);
            const u32 deb = e.r32(s + 0xC4);
            const float mass = (float)(R)call_d(e, kDynBodyGetMass, body, {});   // 825BC0 / 825BCA fstp
            const u32 a[4] = {bitsf(mass), x87copy(bitsf(dx)), x87copy(bitsf(dy)), x87copy(bitsf(dz))};
            e.call(kSpawnSinkingWreckDebris, deb, a, 4, RET_VOID, xm);    // 825BCF
        }
        if (e.r32(s + 0x1170)) {                                        // 825BD4
            refresh_pose(e, s);
            if (-0.5f > e.rf(s + 0x100)) call_v(e, kSceneNodeSetVisibilityFactor, e.r32(s + 0x1170), {0u, 0u});   // 825C0C
        }
        cls = e.r32(s + 0x538);
        if (e.r32(cls + 0x6A8)) {                                       // 825C27
            for (u32 k = 0; k < 5; ++k) {                               // 825C42 / 825D47
                const u32 slot = s + 0xB54 + 4 * k, pt = s + 0xB68 + 0xC * k;
                if (e.r32(slot)) continue;                              // 825C4D
                u32 node = e.r32(s + 0x4A4);
                refresh_node(e, node);
                const u32 r = call_i(e, kVector3fTransformAffinePoint, pt, {tp, node + 0xF0});   // 825C74
                if (!(-2.0f > e.rf(r + 4))) continue;                   // 825C81 comiss; jbe
                const u32 c2 = e.r32(s + 0x538);
                node = e.r32(s + 0x4A4);
                const u32 tmpl = e.r32(c2 + 0x6A8);
                if (tmpl) ref_add(e, tmpl);                             // 825CBB
                const u32 a[5] = {tmpl, pt, 1, 0, 0};
                const u32 h = e.call(kPointEffectCreate, hold, a, 5, RET_EAX, node).eax;   // 825CC7
                const u32 nf = e.r32(h);
                const u32 old = e.r32(slot);
                if (old != nf) {                                        // 825CDD
                    e.w32(slot, nf);
                    if (nf) ref_add(e, nf);                             // 825CE9
                    if (old) ref_release(e, old);                       // 825CF7
                }
                const u32 t = e.r32(hold);                              // 825D09
                if (t) {
                    ref_release(e, t);
                    e.w32(hold, 0);
                }
            }
        }
    }
    e.local_release(mark);
    // ---- 7 (825D4D)
    call_v(e, kUpdateEngineAudio, s, {dtc});                            // 825D5A
    call_v(e, kUpdateTimers, s, {dtc});                                 // 825D6C
    call_v(e, call_site(e, kPropellersSite, ::game::exe::fn::other::BSP_UnitInstance_UpdatePropellers), s, {dtc});       // 825D7E (arrestor may re-point it)
    const u32 b = e.r32(s + 0xA14), n = e.r32(s + 0xA18);
    for (u32 p = b; p != b + 4 * n; p += 4) {                           // 825D94 cmp edi, ebp
        const u32 grp = e.r32(p);
        if (!grp) continue;
        const u32 v = x87copy(unit_intensity_scale_bits_6ff270(e, s));  // 825DA9 call 0x6FF270 (port) / fstp
        call_v(e, kEffectGroupSetScalar, grp, {v});                     // 825DB4
    }
}

}  // namespace ue
