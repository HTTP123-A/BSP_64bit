// port_ai_1211 lượt 5 (claude3, 11/12/2026): AI cluster ports, batch 18 (debug / HUD lớn).
// Translated from bsp_vanilla.exe machine code (work/asm5/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b13.h"

namespace aip {

// ---------------------------------------------------------------- NativeString helpers of the exe (calls kept)
// NativeString = {len +0, char* data +4}. Resize 41DD40 (this, n, 1), memcpy BF7680 (cdecl, ECX not compared),
// SizedStoragePool singleton 419CC0 (ECX not compared) + ReturnBlock BD1510 (pool, data, len+1, 1).
static const uint32_t B18_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize, B18_MEMCPY = ::game::exe::fn::other::memcpy, B18_POOL = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, B18_RETBLK = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,
                      B18_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign, B18_CONCAT = ::game::exe::fn::other::BSP_NativeString_Concat, B18_SPRINTF = ::game::exe::fn::other::sprintf;
template <class M> inline void b18_pool_ret(M& m, uint32_t data, uint32_t n1) {
    uint32_t pool = m.call(B18_POOL, 0);
    m.call(B18_RETBLK, pool, {data, n1, 1});
}
// NativeString destructor as inlined: data ? ReturnBlock(data, len + 1)
template <class M> inline void b18_str_free(M& m, uint32_t s) {
    uint32_t d = m.u32(s + 4);
    if (d) b18_pool_ret(m, d, m.u32(s) + 1);
}
// inlined strlen (bytes before the NUL)
template <class M> inline uint32_t b18_strlen(M& m, uint32_t p) {
    uint32_t n = 0;
    while (m.u8(p + n)) ++n;
    return n;
}
// NativeString tmp = cstr (zeroed, Resize(strlen), memcpy incl. NUL when data != 0)
template <class M> inline void b18_str_from(M& m, uint32_t tmp, uint32_t cstr) {
    m.w32(tmp, 0);
    m.w32(tmp + 4, 0);
    uint32_t n = b18_strlen(m, cstr);
    m.call(B18_RESIZE, tmp, {n, 1});
    uint32_t d = m.u32(tmp + 4), len = m.u32(tmp);
    if (d) m.call(B18_MEMCPY, 0, {d, cstr, len + 1});
}
// dst += {len, data}: old = dst.len; Resize(dst, len + old); memcpy(dst.data + old, data, len) (only when len != 0)
template <class M> inline void b18_str_append(M& m, uint32_t dst, uint32_t len, uint32_t data) {
    if (!len) return;
    uint32_t old = m.u32(dst);
    m.call(B18_RESIZE, dst, {len + old, 1});
    m.call(B18_MEMCPY, 0, {m.u32(dst + 4) + old, data, len});
}

// 00A2CDD0 BSP_AiDebug_GroupTargetText: thiscall(debug), RET 0, void. SEH frame.
// Builds the group/target debug text (header D23064 + D2305C id of group +560Ch, one line per 0ACh-byte record:
// sprintf D23048 {+A4h flag ? D23058 : CE3A0C, id of the +A8h group, (double)+0}, the +40h name, then +A0h-1 lines
// D23040 {(double)+4+4j, +46h+6j}, then "" (CE4390) concat) into NativeStrings that it frees again (text unused).
// Also: LeaderPoint A10C20 of the group and of every shown record group, DefaultTextStyle A2C050, static colour
// init (F8AA94 / F8AAE4 guards), pose refresh of the first member of the group.
template <class M> uint32_t aidbg_grouptext_a2cdd0(M& m, uint32_t g, const uint32_t*) {
    uint32_t G = m.u32(g + 0x560C);
    if (G == 0 || m.u32(G + 0x5644) == 0) return 0;
    uint32_t S1 = m.local(8), S0 = m.local(8), A = m.local(8), B = m.local(8), C = m.local(8), D = m.local(8);
    m.w32(S1, 0); m.w32(S1 + 4, 0);
    m.w32(S0, 0); m.w32(S0 + 4, 0);
    m.call(B18_ASSIGN, A, {::game::exe::var::rdata::rdata_D23064});
    uint32_t bi = m.call(::game::exe::fn::other::BSP_NativeString_FromInt, B, {m.u32(m.u32(g + 0x560C) + 0x5658)});
    uint32_t ci = m.callr(::game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, C, ::game::exe::var::rdata::rdata_D2305C, {bi});
    uint32_t r = m.call(B18_CONCAT, ci, {D, A});
    if (r != S1) {
        m.call(B18_RESIZE, S1, {m.u32(r), 1});
        if (m.u32(r)) m.call(B18_MEMCPY, 0, {m.u32(S1 + 4), m.u32(r + 4), m.u32(S1)});
    }
    b18_str_free(m, D);
    b18_str_free(m, C);
    b18_str_free(m, B);
    b18_str_free(m, A);
    m.call(::game::exe::fn::other::BSP_AiGroup_LeaderPoint, m.u32(g + 0x560C));
    uint32_t cnt = 0;
    uint32_t buf = m.local(0x100), E = m.local(8), F = m.local(8), H = m.local(8), I = m.local(8);
    if ((int32_t)m.u32(g + 0x5600) > 0) {
        uint32_t c = 0;                                  // ECX at DefaultTextStyle: clobbered (i = 0), then this
        for (uint32_t i = 0;;) {
            uint32_t p = g + 0xA8 + i * 0xAC;
            uint32_t mode = m.u32(g + 0x5608);
            if (mode && m.u32(p) && ((int32_t)mode > 1 || m.u8(p - 4))) {
                m.call(::game::exe::fn::hud::BSP_AiDebug_DefaultTextStyle, c);
                m.call(::game::exe::fn::other::BSP_AiGroup_LeaderPoint, m.u32(p));
            }
            int32_t lim = (int32_t)m.u32(g + 0x5604);
            if (lim > 0 && (int32_t)cnt >= lim) break;
            uint8_t fl = m.u8(p - 4);
            if (!fl) ++cnt;
            uint32_t rg = m.u32(p);
            uint32_t id = rg ? m.u32(rg + 0x5658) : 0;
            uint64_t d0 = f2d_bits(m.u32(p - 0xA8));
            m.call(B18_SPRINTF, 0, {buf, ::game::exe::var::text::s_d_3f, fl ? ::game::exe::var::rdata::rdata_D23058 : ::game::exe::var::strings::empty, id, (uint32_t)d0, (uint32_t)(d0 >> 32)});
            b18_str_from(m, E, buf);
            uint32_t ed = m.u32(E + 4), el = m.u32(E);
            m.call(B18_RESIZE, S0, {el, 1});
            if (el) m.call(B18_MEMCPY, 0, {m.u32(S0 + 4), ed, m.u32(S0)});
            if (ed) b18_pool_ret(m, ed, el + 1);
            if ((int32_t)m.u32(p - 8) > 1) {
                m.call(B18_ASSIGN, F, {p - 0x68});
                uint32_t fl2 = m.u32(F), fd = m.u32(F + 4);
                b18_str_append(m, S0, fl2, fd);
                if (fd) b18_pool_ret(m, fd, fl2 + 1);
                for (uint32_t j = 1; (int32_t)j < (int32_t)m.u32(p - 8); ++j) {
                    uint64_t d = f2d_bits(m.u32(p - 0xA4 + 4 * (j - 1)));
                    m.call(B18_SPRINTF, 0, {buf, ::game::exe::var::text::n3f_s, (uint32_t)d, (uint32_t)(d >> 32), p - 0x62 + 6 * (j - 1)});
                    b18_str_from(m, E, buf);   // the exe's temporary at +48h (same layout)
                    uint32_t sd = m.u32(E + 4), sl = m.u32(E);
                    b18_str_append(m, S0, sl, sd);
                    if (sd) b18_pool_ret(m, sd, sl + 1);
                }
            }
            m.w32(H, 0); m.w32(H + 4, 0);
            m.call(B18_RESIZE, H, {1, 1});
            uint32_t hd = m.u32(H + 4);
            if (hd) m.call(B18_MEMCPY, 0, {hd, ::game::exe::var::rdata::rdata_CE4390, m.u32(H) + 1});
            uint32_t ri = m.call(B18_CONCAT, S0, {I, H});
            uint32_t rl = m.u32(ri);
            if (rl) {
                uint32_t old = m.u32(S1);
                m.call(B18_RESIZE, S1, {rl + old, 1});
                uint32_t src = m.u32(ri + 4);
                m.call(B18_MEMCPY, 0, {m.u32(S1 + 4) + old, src, rl});
            }
            b18_str_free(m, I);
            if (hd) b18_pool_ret(m, hd, m.u32(H) + 1);
            c = g;
            ++i;
            if (!((int32_t)i < (int32_t)m.u32(g + 0x5600))) break;
        }
    }
    if (m.u32(g + 0x5600) != 0) {
        if (!(m.u8(::game::exe::var::data::data_F8AA94) & 1)) {
            uint32_t v = m.u32(::game::exe::var::rdata::rdata_D7A24C);
            m.w32(::game::exe::var::data::data_F8AA94, m.u32(::game::exe::var::data::data_F8AA94) | 1);
            m.w32(::game::exe::var::data::data_F8AA84, v); m.w32(::game::exe::var::data::data_F8AA88, v); m.w32(::game::exe::var::data::data_F8AA8C, v); m.w32(::game::exe::var::data::data_F8AA90, v);
        }
    } else if (!(m.u8(::game::exe::var::data::data_F8AAE4) & 1)) {
        uint32_t v = m.u32(::game::exe::var::rdata::rdata_D7A24C);
        m.w32(::game::exe::var::data::data_F8AAE4, m.u32(::game::exe::var::data::data_F8AAE4) | 1);
        m.w32(::game::exe::var::data::data_F8AAD4, v); m.w32(::game::exe::var::data::data_F8AAD8, v); m.w32(::game::exe::var::data::data_F8AADC, 0); m.w32(::game::exe::var::data::data_F8AAE0, v);
    }
    uint32_t G2 = m.u32(g + 0x560C);
    if (m.u32(G2 + 0x5644)) {
        uint32_t head = m.u32(G2 + 0x5640);
        uint32_t first = m.u32(head);
        if (first == head) m.call(CRT_INVPARAM, 0);   // ECX = head (not compared: CRT)
        uint32_t e = m.u32(first + 8);
        if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
    }
    b18_str_free(m, S0);
    b18_str_free(m, S1);
    return 0;
}

// ---------------------------------------------------------------- 00640D70 HUD target-section callout
// 8 corners c0..c7 of the box A/B (bit 2 -> x of B, bit 1 -> y of B, bit 0 -> z of B), 12-byte points, bits copied
template <class M> inline void b18_box_corners(M& m, uint32_t buf, const uint32_t* A, const uint32_t* B) {
    for (uint32_t c = 0; c < 8; ++c) {
        m.w32(buf + 12 * c, (c & 4) ? B[0] : A[0]);
        m.w32(buf + 12 * c + 4, (c & 2) ? B[1] : A[1]);
        m.w32(buf + 12 * c + 8, (c & 1) ? B[2] : A[2]);
    }
}
// screen bounds of the first n points: per point pose refresh (byte +C8h == 0 -> 414DB0, ECX = e),
// TransformAffinePoint 4142E0 (ECX = point, tmp, e+CCh), ProjectAndClip 638E50 (ECX = result, EDX = P {x, y}).
// x87 fcomi updates: max: !(cur > v) -> cur = v; min: !(v > cur) -> cur = v (NaN replaces). Values are bits.
struct B18Bounds { uint32_t minx, miny, maxx, maxy; };
template <class M> inline B18Bounds b18_project_bounds(M& m, uint32_t e, uint32_t pts, uint32_t n, uint32_t tmp,
                                                        uint32_t P) {
    B18Bounds b;
    b.minx = b.miny = m.u32(::game::exe::var::rdata::rdata_D7A248);
    b.maxx = b.maxy = m.u32(::game::exe::var::rdata::rdata_D7A244);
    for (uint32_t k = 0; k < n; ++k) {
        if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
        uint32_t r = m.call(::game::exe::fn::ship::showImpact, pts + 12 * k, {tmp, e + 0xCC});
        m.callr(::game::exe::fn::hud::project, r, P, {});
        uint32_t px = m.u32(P), py = m.u32(P + 4);
        if (!(a3::bitsf(b.maxx) > a3::bitsf(px))) b.maxx = px;
        if (!(a3::bitsf(b.maxy) > a3::bitsf(py))) b.maxy = py;
        if (!(a3::bitsf(px) > a3::bitsf(b.minx))) b.minx = px;
        if (!(a3::bitsf(py) > a3::bitsf(b.miny))) b.miny = py;
    }
    return b;
}
template <class M> inline void b18_ld3(M& m, uint32_t* v, uint32_t p) {
    v[0] = m.u32(p); v[1] = m.u32(p + 4); v[2] = m.u32(p + 8);
}

// 00640D70 BSP_InGameHudMarkers_UpdateTargetSectionCallout: thiscall(markers), RET 0, void. SEH frame.
// Target unit +20h (vt+5Ch(6) true, parts +14h != 1, other side than the player, seen by the controlled vehicle's
// sensors 804620 (EDX = position, stack 5)). Walks the visual class sections (+3Ch container of 8-byte slots ->
// object, vector<2Ch> at +8): parts of type 8/5/6 go into a local vector V (push_back 6403F0); a part whose 7 first
// box corners project around the screen centre (CE3800) and is the closest to the camera (+120h of the session
// camera, distance by Vector3f_Length 419440 of cam - 0.5*(A+B)) is chosen. Without one, the V part whose
// projected corner / centre lies within CE3910 of the screen centre (closest) is chosen. The chosen part's
// endpoints 638B20 give the projected box rectangle for EmitBoxMarker 63C620 (colour by type: 8 CECE48,
// 5 CECE24, 6 CECE0C) on the widget of AcquireMarkerWidgets 6407A0; V is passed by value and freed.
// V's first dword (allocator slot) is stack garbage in the exe: the port passes 0 (harness mask).
template <class M> uint32_t hud_sectioncallout_640d70(M& m, uint32_t t, const uint32_t*) {
    uint32_t e = m.u32(t + 0x20);
    if (e == 0) return 0;
    if (!(uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {6})) return 0;
    uint32_t parts = m.call(::game::exe::fn::unitInstance::getPartsObject, m.u32(t + 0x20));
    if (m.u8(parts + 0x14) == 1) return 0;
    e = m.u32(t + 0x20);
    uint32_t cam = m.u32(m.u32(::game::exe::var::theGame) + 0x19FC);
    uint32_t best = m.u32(::game::exe::var::rdata::rdata_D7A248);                     // [s+30h] best distance (bits)
    uint32_t bestItem = 0;                               // [s+14h]
    if (!(m.u8(cam + 0x5C) & 2)) m.call(::game::exe::fn::node::refreshWorld, cam);
    uint32_t cp[3];
    b18_ld3(m, cp, cam + 0x120);
    uint32_t V = m.local(16);
    m.w32(V + 4, 0); m.w32(V + 8, 0); m.w32(V + 12, 0);
    uint32_t veh = m.call(::game::exe::fn::hud::playerUnit, 0);
    bool done = false;                                   // false: leave through the vector dtor 63BED0
    if (veh && e) {
        uint32_t sess = m.u32(::game::exe::var::theGame);
        uint32_t pl = m.u32(sess + m.u32(sess + 0x18EC) * 4 + 0x18CC);
        if (m.u32(e + 0x54) != m.u32(pl + 0x28)) {
            uint32_t pos = m.call(::game::exe::fn::entity::worldPosition, e);
            uint32_t v2 = m.call(::game::exe::fn::hud::playerUnit, 0);
            if ((uint8_t)m.callr(::game::exe::fn::other::BSP_Unit_SensorsDetectPoint, v2, pos, {5})) done = true;
        }
    }
    if (!done) {
        m.call(::game::exe::fn::other::fn_63BED0, V);
        return 0;
    }
    const double K = m.f64(::game::exe::var::rdata::rdata_D7A280);
    uint32_t pts = m.local(9 * 12), tmp = m.local(16), P = m.local(8), D1 = m.local(12), D2 = m.local(12);
    uint32_t slot = m.local(4), it = m.local(8), T1 = m.local(8);
    uint32_t vc = m.call(::game::exe::fn::entity::getVisualClassField160, e);
    uint32_t ir = m.call(::game::exe::fn::menu::fn_63AC70, vc + 0x3C, {T1});
    uint32_t icont = m.u32(ir), icur = m.u32(ir + 4);
    m.w32(it, icont);
    m.w32(it + 4, icur);
    for (;;) {
        vc = m.call(::game::exe::fn::entity::getVisualClassField160, e);
        uint32_t C = vc + 0x3C, end = m.u32(vc + 0x44);
        if (m.u32(C + 4) > end) m.call(CRT_INVPARAM, 0);
        if (icont == 0 || icont != C) m.call(CRT_INVPARAM, 0);
        if (m.u32(it + 4) == end) break;
        uint32_t pr = m.call(::game::exe::fn::menu::fn_63ACE0, it);
        uint32_t pobj = m.u32(pr);
        if (pobj) {
            uint32_t iv = pobj + 8;
            for (uint32_t j = 0;; ++j) {
                uint32_t first = m.u32(iv + 4);
                if (first == 0) break;
                int32_t d = (int32_t)(m.u32(iv + 8) - first);
                uint32_t cnt = (uint32_t)(d / 44);
                if (j >= cnt) break;
                uint32_t item = m.call(::game::exe::fn::menu::fn_637660, iv, {j});
                uint32_t ty = m.u32(item + 4);
                if (ty != 8 && ty != 5 && ty != 6) continue;
                m.w32(slot, item);
                m.call(::game::exe::fn::other::fn_6403F0, V, {slot});
                uint32_t A[3], B[3];
                b18_ld3(m, A, m.u32(item + 0x20));
                b18_ld3(m, B, m.u32(item + 0x24));
                b18_box_corners(m, pts, A, B);
                B18Bounds bb = b18_project_bounds(m, e, pts, 7, tmp, P);
                float k5 = m.f32(::game::exe::var::rdata::rdata_CE3800);
                if (!(a3::bitsf(bb.maxy) > k5) || !(a3::bitsf(bb.maxx) > k5) || !(k5 > a3::bitsf(bb.miny)) ||
                    !(k5 > a3::bitsf(bb.minx)))
                    continue;
                uint32_t dv[3];
                for (int c = 0; c < 3; ++c) {
                    float sum = (float)xm_add(m, (double)q(B[c]), a3::bitsf(A[c]));
                    float mid = (float)xr_mul(m, (double)sum, K);
                    dv[c] = a3::fbits((float)xm_sub(m, (double)q(cp[c]), mid));
                }
                for (int c = 0; c < 3; ++c) m.w32(D1 + 4 * c, dv[c]);
                float len = m.callf(::game::exe::fn::other::BSP_Vector3f_Length, D1);
                if (!((double)q(best) > (double)len)) continue;
                for (int c = 0; c < 3; ++c) m.w32(D2 + 4 * c, dv[c]);
                best = a3::fbits(m.callf(::game::exe::fn::other::BSP_Vector3f_Length, D2));
                bestItem = item;
            }
        }
        if (icont == 0) m.call(CRT_INVPARAM, 0);
        if (m.u32(it + 4) >= m.u32(icont + 8)) m.call(CRT_INVPARAM, 0);
        m.w32(it + 4, m.u32(it + 4) + 8);
    }
    uint32_t ci = bestItem;
    best = m.u32(::game::exe::var::rdata::rdata_D7A248);
    if (ci == 0) {
        uint32_t Q = m.local(12), W = m.local(12);
        for (uint32_t i = 0;; ++i) {
            uint32_t first = m.u32(V + 4);
            if (first == 0 || i >= (uint32_t)((int32_t)(m.u32(V + 8) - first) >> 2)) break;
            uint32_t r = m.call(::game::exe::fn::menu::fn_637850, V, {i});
            uint32_t item = m.u32(r);
            uint32_t A[3], B[3];
            b18_ld3(m, A, m.u32(item + 0x20));
            b18_ld3(m, B, m.u32(item + 0x24));
            b18_box_corners(m, pts, A, B);
            for (int c = 0; c < 3; ++c)
                m.w32(pts + 96 + 4 * c,
                      a3::fbits((float)xr_mul(m, xm_add(m, (double)q(B[c]), a3::bitsf(A[c])), K)));
            for (uint32_t k = 0; k < 9; ++k) {
                if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
                uint32_t tr = m.call(::game::exe::fn::ship::showImpact, pts + 12 * k, {tmp, e + 0xCC});
                if (!(uint8_t)m.callr(::game::exe::fn::hud::project, tr, Q, {})) continue;
                uint32_t qx = m.u32(Q);
                m.w32(Q + 8, 0);
                m.w32(W, a3::fbits((float)xr_sub(m, K, (double)q(qx))));
                m.w32(W + 4, a3::fbits((float)xm_sub(m, K, m.f32(Q + 4))));
                m.w32(W + 8, 0);
                float len = m.callf(::game::exe::fn::other::BSP_Vector3f_Length, W);
                if (!(m.f32(::game::exe::var::rdata::rdata_CE3910) > len)) continue;
                if (!(a3::bitsf(best) > len)) continue;
                best = a3::fbits(len);
                ci = m.u32(m.call(::game::exe::fn::menu::fn_637850, V, {i}));
            }
        }
        if (ci == 0) {
            if (m.u32(V + 4)) m.call(::game::exe::fn::ship::deleteSlot, 0, {m.u32(V + 4)});
            return 0;
        }
    }
    uint32_t ty = m.u32(ci + 4), col;
    if (ty == 8) col = ::game::exe::var::text::ingame_sections_magazine;
    else if (ty == 5) col = ::game::exe::var::text::ingame_sections_engine;
    else if (ty == 6) col = ::game::exe::var::text::ingame_sections_fuel;
    else {
        m.call(::game::exe::fn::other::fn_63BED0, V);
        return 0;
    }
    uint32_t PA = m.local(12), PB = m.local(12);
    m.call(::game::exe::fn::hud::BSP_HudMarker_GetEndpoints_00638B20, ci, {PA, PB});
    uint32_t A[3], B[3];
    b18_ld3(m, A, PA);
    b18_ld3(m, B, PB);
    b18_box_corners(m, pts, A, B);
    B18Bounds bb = b18_project_bounds(m, e, pts, 7, tmp, P);
    uint32_t R = m.local(32);
    m.w32(R, bb.minx); m.w32(R + 4, bb.miny);
    m.w32(R + 8, bb.minx); m.w32(R + 12, bb.maxy);
    m.w32(R + 16, bb.maxx); m.w32(R + 20, bb.maxy);
    m.w32(R + 24, bb.maxx); m.w32(R + 28, bb.miny);
    uint32_t w = m.call(::game::exe::fn::hud::BSP_InGameHudMarkers_AcquireMarkerWidgets, t, {0});
    uint32_t str = m.local(8);
    m.call(B18_ASSIGN, str, {::game::exe::var::strings::empty});
    m.call(::game::exe::fn::hud::emitBox, w, {R, 3, 0, 1, col, 0, m.u32(str), m.u32(str + 4), 0, 0, m.u32(V + 4), m.u32(V + 8),
                         m.u32(V + 12), 0});
    if (m.u32(V + 4)) m.call(::game::exe::fn::ship::deleteSlot, 0, {m.u32(V + 4)});
    return 0;
}

// ---------------------------------------------------------------- 009F89F0 SquadronFreeAttackTargets_Load
// NativeString tmp = literal of known length n (Resize(n), memcpy(data, lit, len + 1)), then RunScript(L, &tmp, 0)
// B69D40, then tmp freed.
template <class M> inline void b18_run_script(M& m, uint32_t L, uint32_t tmp, uint32_t n, uint32_t lit) {
    m.w32(tmp, 0);
    m.w32(tmp + 4, 0);
    m.call(B18_RESIZE, tmp, {n, 1});
    uint32_t d = m.u32(tmp + 4);
    if (d) m.call(B18_MEMCPY, 0, {d, lit, m.u32(tmp) + 1});
    m.call(::game::exe::fn::mission::runFile, L, {tmp, 0});
    b18_str_free(m, tmp);
}

// 009F89F0 BSP_SquadronFreeAttackTargets_Load: thiscall(lists), RET 0, void. SEH frame.
// Opens a LuaStateOwner (B66BD0, Open B6A020(41h)), runs CE7CBC (1Dh chars) and D21C3C (30h chars), takes the
// global table D21C30 and reads 8 sub-tables (name -> set at this+off, insert 9F8960(&value)):
//   CFA700 +4, D06CA4 +74h, D06E1C +14h, D06EB0 +24h, D21C24 +34h, D21C14 +54h, D21C08 +44h, CFA714 +64h.
// Keys "%d" (FormatString4 9F6F40 into a 4-byte buffer) 0..23; a non-nil value is either a string (copied to a
// local buffer and looked up in the 97 names E0CD80[], -1 when absent) or an integer (GetInteger B66290).
template <class M> uint32_t sq_freeatk_load_9f89f0(M& m, uint32_t t, const uint32_t*) {
    // LuaStateOwner = 4C8h bytes (B66BD0 writes +4C4h; exe [esp+C4h] .. frame end 58Ch); LuaObject = 14h bytes
    // (flag byte +10h; exe G [esp+B0h] is 14h below L). Same sizes as hard_lift sq_load_9f89f0.
    uint32_t L = m.local(0x4D0), N = m.local(8), G = m.local(0x14), Root = m.local(0x14), Tab = m.local(0x14),
             Val = m.local(0x14), Tmp = m.local(0x14), key = m.local(4), slot = m.local(4), buf = m.local(0x400);
    m.call(::game::exe::fn::mission::constructScripts, L);
    m.call(::game::exe::fn::mission::openScripts, L, {0x41});
    b18_run_script(m, L, N, 0x1D, ::game::exe::var::text::Scripts_global_luaMW_init_lua);
    b18_run_script(m, L, N, 0x30, ::game::exe::var::text::Scripts_datatables_SquadronFreeAttackTar);
    uint32_t gl = m.call(::game::exe::fn::lua::globals, L, {G});
    m.call(::game::exe::fn::lua::byName, gl, {Root, ::game::exe::var::text::AttackLists});
    m.call(::game::exe::fn::lua::end, G);
    m.call(::game::exe::fn::luaObject::construct, Tab);
    m.call(::game::exe::fn::luaObject::construct, Val);
    static constexpr uint32_t NAMES[8] = {::game::exe::var::text::DepthCharge, ::game::exe::var::text::Strike, ::game::exe::var::text::DiveBomb, ::game::exe::var::text::LevelBomb, ::game::exe::var::text::TorpedoBomb, ::game::exe::var::text::NonFighterGun, ::game::exe::var::text::FighterGun, ::game::exe::var::text::Kamikaze};
    static const uint32_t OFFS[8] = {4, 0x74, 0x14, 0x24, 0x34, 0x54, 0x44, 0x64};
    for (int b = 0; b < 8; ++b) {
        uint32_t r = m.call(::game::exe::fn::lua::byName, Root, {Tmp, NAMES[b]});
        m.call(::game::exe::fn::mission::valueAssign, Tab, {r});
        m.call(::game::exe::fn::lua::end, Tmp);
        for (uint32_t i = 0; i < 0x18; ++i) {
            m.call(::game::exe::fn::other::BSP_FormatString4, b % 3 == 1 ? key : 0u, {key, ::game::exe::var::text::formatOfInteger, i});   // ECX: lea ecx (blocks 2, 5, 8)
            uint32_t r1 = m.call(::game::exe::fn::lua::byName, Tab, {Tmp, key});
            bool present = (uint8_t)m.call(::game::exe::fn::planes::luaIsNil, r1) == 0;
            m.call(::game::exe::fn::lua::end, Tmp);
            if (!present) continue;
            uint32_t r2 = m.call(::game::exe::fn::lua::byName, Tab, {Tmp, key});
            m.call(::game::exe::fn::mission::valueAssign, Val, {r2});
            m.call(::game::exe::fn::lua::end, Tmp);
            uint32_t v;
            if ((uint8_t)m.call(::game::exe::fn::script::BSP_LuaObject_IsString, Val)) {
                v = 0xFFFFFFFFu;
                uint32_t sp = m.call(::game::exe::fn::lua::text, Val);
                for (uint32_t k = 0;; ++k) {            // inline strcpy into the local buffer
                    uint8_t c = m.u8(sp + k);
                    m.w8(buf + k, c);
                    if (!c) break;
                }
                for (uint32_t k = 0; k < 0x61; ++k) {   // inline strcmp against the name table
                    uint32_t nm = m.u32(::game::exe::var::data::data_E0CD80 + 4 * k);
                    uint32_t j = 0;
                    for (;; ++j) {
                        uint8_t c = m.u8(buf + j);
                        if (c != m.u8(nm + j) || !c) break;
                    }
                    if (m.u8(buf + j) == m.u8(nm + j)) { v = k; break; }
                }
            } else {
                v = m.call(::game::exe::fn::scriptArgs::toInteger, Val);
            }
            m.w32(slot, v);
            m.call(::game::exe::fn::other::fn_9F8960, t + OFFS[b], {slot});
        }
    }
    m.call(::game::exe::fn::lua::end, Val);
    m.call(::game::exe::fn::lua::end, Tab);
    m.call(::game::exe::fn::lua::end, Root);
    m.call(::game::exe::fn::mission::endScripts, L);
    return 0;
}

// ---------------------------------------------------------------- 00536A90 HudFormationScreen_UpdateOrderLabels
// x87 st0 / st(i) ops at the thread precision (as ports_ai_b9 xm_* / xr_*): divide, reversed subtract with memory
template <class M> inline double b18_xr_div(M& m, double a, double b) {
    float r; if (a3::x87_nan2((float)a, (float)b, r, false)) return r; return x87_reg(m, a / b);
}
template <class M> inline double b18_xm_divr(M& m, double a, float b) {     // fdivr dword: b / st0
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, (double)b / a);
}
template <class M> inline double b18_xm_subr(M& m, double a, float b) {     // fsubr dword: b - st0
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, (double)b - a);
}
// x > 0 ? x : K - x with K = [D7A208] (-0.0): the exe's SSE "abs" (comiss / subss), bits
template <class M> inline uint32_t b18_abs(M& m, uint32_t x) {
    float f = a3::bitsf(x);
    if (f > 0.0f) return x;
    return a3::fbits(m.f32(::game::exe::var::rdata::rdata_D7A208) - f);
}

// 00536A90 BSP_HudFormationScreen_UpdateOrderLabels: thiscall(screen, float dt), RET 4, void. SEH frame.
// State +170h (0ECh / 0EFh active, 128h closed). While not committed (+169h == 0): the two sticks of the input
// manager (+30E4h, +3114h, +3564h, +3594h, +3744h, +3774h of InputManager+4) move the selection cursor
// (+140h..142h mode bytes, +144h..150h float axes) with dead zones; the cursor picks an order (+16Ch: 1 / 3 / 4)
// from the highlighted buttons (vt+38h of +D4h..+E8h); the 5 order labels (+FCh..+10Ch, vt+34h show, vt+50h colour)
// and the caption text (+F8h, GuiText_SetLocalisedCString ABBE50) follow the order. A confirm press (input record
// of the state, 30h bytes) commits: 0ECh toggles the group's member flag (+13Ch) or raises a prompt (531B00),
// 0EFh applies the formation shape (70EFD0) and broadcasts FORMATION_SET (77A080 / 77C880). While committed
// (+169h): fade-out of the panel (+164h, +15Ch / +160h pulse) through the rect of +A8h and the labels; closing
// sets +170h = 128h and hides all widgets (533A30).
template <class M> uint32_t hud_formlabels_536a90(M& m, uint32_t t, const uint32_t* a) {
    const uint32_t dtb = a[0];
    if (m.u32(t + 0x170) == 0x128) return 0;
    auto vfn = [&](uint32_t o, uint32_t off) -> uint32_t { return m.u32(m.u32(o) + off); };
    auto vb = [&](uint32_t field) -> bool {        // (+field)->vt+38h() -> AL
        uint32_t o = m.u32(t + field);
        return (uint8_t)m.call(vfn(o, 0x38), o) != 0;
    };
    auto setb3 = [&](uint8_t b0, uint8_t b1, uint8_t b2) {
        m.w8(t + 0x140, b0); m.w8(t + 0x141, b1); m.w8(t + 0x142, b2);
    };
    uint32_t st = m.u32(t + 0x170);
    if (st == 0xEC || st == 0xEF) {
        if (m.u8(t + 0x169) == 0) {
            auto inp = [&](uint32_t off) -> uint32_t {
                uint32_t ip = m.call(::game::exe::fn::input::get, 0);
                return m.u32(m.u32(ip + 4) + off);
            };
            uint32_t ia = inp(0x30E4), ib = inp(0x3114), ic = inp(0x3564), id = inp(0x3594), ie = inp(0x3744),
                     iff = inp(0x3774);
            const float fdt = a3::bitsf(dtb);
            double sumA = xm_add(m, (double)q(b18_abs(m, iff)), a3::bitsf(b18_abs(m, ie)));
            if (sumA > m.f64(::game::exe::var::rdata::rdata_CE3D40)) {
                float fe = a3::bitsf(ie), ff = a3::bitsf(iff);
                if (0.0f > ff) {
                    uint32_t v = a3::fbits(q(m.u32(t + 0x148)));
                    setb3(0, 1, 0);
                    m.w32(t + 0x14C, 0);
                    if (m.f64(::game::exe::var::rdata::rdata_D7A3A0) > (double)a3::bitsf(v)) {
                        m.w32(t + 0x148, m.u32(::game::exe::var::rdata::rdata_CE69D0)); m.w32(t + 0x144, 0); m.w32(t + 0x150, m.u32(::game::exe::var::rdata::rdata_CED6C8));
                    } else {
                        m.w32(t + 0x150, 0);
                        m.w32(t + 0x148, a3::fbits((float)xm_sub(m, (double)a3::bitsf(v), fdt)));
                    }
                } else if (ff > 0.0f) {
                    uint32_t v = m.u32(t + 0x148);
                    setb3(0, 1, 0);
                    m.w32(t + 0x14C, 0);
                    if (a3::bitsf(v) > m.f32(::game::exe::var::rdata::rdata_D7A300)) {
                        m.w32(t + 0x148, m.u32(::game::exe::var::rdata::rdata_CE3800)); m.w32(t + 0x144, 0); m.w32(t + 0x150, m.u32(::game::exe::var::rdata::rdata_CE3860));
                    } else {
                        m.w32(t + 0x150, 0);
                        m.w32(t + 0x148, a3::fbits((float)xm_add(m, (double)q(v), fdt)));
                    }
                } else if (0.0f > fe) {
                    uint32_t v = m.u32(t + 0x144);
                    setb3(0, 1, 0);
                    m.w32(t + 0x150, 0);
                    if (a3::bitsf(v) > m.f32(::game::exe::var::rdata::rdata_D7A300)) {
                        m.w32(t + 0x144, m.u32(::game::exe::var::rdata::rdata_CE3800)); m.w32(t + 0x148, 0); m.w32(t + 0x14C, m.u32(::game::exe::var::rdata::rdata_CED6C8));
                    } else {
                        m.w32(t + 0x14C, 0);
                        m.w32(t + 0x144, a3::fbits((float)xm_add(m, (double)q(v), fdt)));
                    }
                } else if (fe > 0.0f) {
                    uint32_t v = m.u32(t + 0x144);
                    setb3(0, 1, 0);
                    m.w32(t + 0x150, 0);
                    if (m.f32(::game::exe::var::rdata::rdata_D7A238) > a3::bitsf(v)) {
                        m.w32(t + 0x144, m.u32(::game::exe::var::rdata::rdata_CE69D0)); m.w32(t + 0x148, 0); m.w32(t + 0x14C, m.u32(::game::exe::var::rdata::rdata_CE3860));
                    } else {
                        m.w32(t + 0x14C, 0);
                        m.w32(t + 0x144, a3::fbits((float)xm_sub(m, (double)q(v), fdt)));
                    }
                }
            } else {
                double sB1 = xm_add(m, (double)q(b18_abs(m, id)), a3::bitsf(b18_abs(m, ic)));   // |d| + |c|
                double sB2 = xm_add(m, (double)q(b18_abs(m, ib)), a3::bitsf(b18_abs(m, ia)));   // |b| + |a|
                if (sB1 > sB2) {
                    const double K4 = m.f64(::game::exe::var::rdata::rdata_D7A2B0);
                    setb3(1, 0, 0);
                    double cd = b18_xr_div(m, (double)q(ic), K4);
                    uint32_t n14c = a3::fbits((float)xr_add(m, cd, (double)q(m.u32(t + 0x14C))));
                    m.w32(t + 0x14C, n14c);
                    double dd = b18_xm_divr(m, K4, a3::bitsf(id));
                    uint32_t n150 = a3::fbits((float)xm_add(m, dd, m.f32(t + 0x150)));
                    m.w32(t + 0x150, n150);
                    uint32_t ac = b18_abs(m, ic), ad = b18_abs(m, id);
                    if (a3::bitsf(ac) > a3::bitsf(ad)) {
                        if (a3::bitsf(n14c) > m.f32(::game::exe::var::rdata::rdata_CED6C4)) { m.w32(t + 0x14C, m.u32(::game::exe::var::rdata::rdata_CE3D30)); m.w32(t + 0x150, 0); }
                        if (m.f32(::game::exe::var::rdata::rdata_CED6C0) > m.f32(t + 0x14C)) { m.w32(t + 0x14C, m.u32(::game::exe::var::rdata::rdata_CED6BC)); m.w32(t + 0x150, 0); }
                    } else {
                        if (a3::bitsf(n150) > m.f32(::game::exe::var::rdata::rdata_CED6C4)) { m.w32(t + 0x150, m.u32(::game::exe::var::rdata::rdata_CE3D30)); m.w32(t + 0x14C, 0); }
                        if (m.f32(::game::exe::var::rdata::rdata_CED6C0) > m.f32(t + 0x150)) { m.w32(t + 0x150, m.u32(::game::exe::var::rdata::rdata_CED6BC)); m.w32(t + 0x14C, 0); }
                    }
                } else {
                    double x1 = xm_add(m, (double)q(b18_abs(m, id)), a3::bitsf(b18_abs(m, ic)));
                    double x2 = xm_add(m, (double)q(b18_abs(m, ib)), a3::bitsf(b18_abs(m, ia)));
                    if (x2 > x1) {
                        setb3(0, 0, 1);
                        m.w32(t + 0x14C, ia);
                        m.w32(t + 0x150, ib);
                    } else {
                        // the four stick values through AbsFloatByRef 42BE90 (ECX = &value, ST0)
                        uint32_t L10 = m.local(4), L14 = m.local(4), L2c = m.local(4), L3c = m.local(4);
                        m.w32(L10, id); m.w32(L14, ic); m.w32(L2c, ib); m.w32(L3c, ia);
                        float r1 = m.callf(::game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, L10);
                        float r2 = m.callf(::game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, L14);
                        double sCD = xm_add(m, (double)r2, r1);
                        float r3 = m.callf(::game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, L2c);
                        m.w32(L2c, a3::fbits(r3));
                        float r4 = m.callf(::game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, L3c);
                        double sAB = xm_add(m, (double)r4, r3);
                        if (sCD == sAB) {                          // fucomip + lahf / jp: equal (ordered)
                            if (m.u8(t + 0x141)) {
                                const float K = m.f32(::game::exe::var::rdata::rdata_CED6B8);
                                float x = m.callf(::game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, t + 0x150);
                                if (K > x) {
                                    float y = m.callf(::game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, t + 0x14C);
                                    if (K > y) {
                                        m.w32(t + 0x150, 0); m.w32(t + 0x14C, 0); m.w32(t + 0x144, 0); m.w32(t + 0x148, 0);
                                    }
                                }
                            }
                            if (m.u8(t + 0x142)) { m.w32(t + 0x150, 0); m.w32(t + 0x14C, 0); }
                        }
                    }
                }
            }
            // order chosen by the cursor
            const double K5 = m.f64(::game::exe::var::rdata::rdata_CE65D0), K6 = m.f64(::game::exe::var::rdata::rdata_CED6B0);
            if (K5 > (double)a3::bitsf(b18_abs(m, m.u32(t + 0x150))) &&
                K5 > (double)a3::bitsf(b18_abs(m, m.u32(t + 0x14C)))) {
                m.w32(t + 0x16C, 0);
            } else {
                uint32_t a150 = b18_abs(m, m.u32(t + 0x150)), a14c = b18_abs(m, m.u32(t + 0x14C));
                if (a3::bitsf(a150) > a3::bitsf(a14c)) {
                    if (K6 > (double)q(m.u32(t + 0x150)) && (vb(0xE8) || vb(0xE8) || vb(0xE8))) m.w32(t + 0x16C, 1);
                } else {
                    float h = q(m.u32(t + 0x14C));
                    if ((double)h > K5) {                   // fcomi against the K5 still on the x87 stack
                        if (vb(0xDC) || vb(0xE4)) m.w32(t + 0x16C, 4);
                    } else if (K6 > (double)h) {
                        if (vb(0xD4) || vb(0xD8) || vb(0xE0)) m.w32(t + 0x16C, 3);
                    }
                }
            }
            static const uint32_t LBL[5] = {0xFC, 0x100, 0x104, 0x108, 0x10C};
            for (uint32_t off : LBL) {
                uint32_t o = m.u32(t + off);
                m.call(vfn(o, 0x34), o, {0});
            }
            uint32_t s2 = m.u32(t + 0x16C), sc = m.u32(t + 0x170);
            if ((s2 == 2 && (sc == 0xEF || sc == 0xEC)) || (s2 == 1 && sc == 0xEC)) m.w32(t + 0x16C, 0);
            s2 = m.u32(t + 0x16C);
            uint32_t C = m.local(16);
            auto show = [&](uint32_t off, uint32_t arg) {    // vt+34h(arg), colour {1, 1, 1, 1} through vt+50h
                uint32_t o = m.u32(t + off);
                m.call(vfn(o, 0x34), o, {arg});
                uint32_t one = m.u32(::game::exe::var::rdata::rdata_D7A24C);
                m.w32(C, one); m.w32(C + 4, one); m.w32(C + 8, one); m.w32(C + 12, one);
                o = m.u32(t + off);
                m.call(vfn(o, 0x50), o, {C});
            };
            auto label = [&](uint32_t str) { m.call(::game::exe::fn::widget::setText, m.u32(t + 0xF8), {str, 1}); };
            if (s2 == 3) {
                show(0xFC, 1);
                sc = m.u32(t + 0x170);
                if (sc == 0xEF) {
                    label(::game::exe::var::text::ingame_formation_diamond);
                } else if (sc == 0xEC) {
                    uint32_t o = m.u32(m.u32(t + 0x138) + 0x14);
                    uint32_t x = m.call(vfn(o, 0x114), o);
                    uint32_t y = m.call(vfn(x, 0x50), x);
                    label(y == 0 ? ::game::exe::var::text::ingame_orders_defensive : ::game::exe::var::text::ingame_orders_aggressive);
                }
            } else if (s2 == 4) {
                sc = m.u32(t + 0x170);
                if (sc == 0xEC) { show(0x100, 1); label(::game::exe::var::text::ingame_formation_disband); }
                else if (sc == 0xEF) { show(0x100, 1); label(::game::exe::var::text::ingame_formation_column); }
            } else if (s2 == 1) {
                if (m.u32(t + 0x170) == 0xEF) { show(0x104, 1); label(::game::exe::var::text::ingame_formation_line); }
            } else if (s2 == 0) {
                for (int k = 0; k < 4; ++k) {
                    uint32_t o = m.u32(t + LBL[k]);
                    m.call(vfn(o, 0x34), o, {0});
                }
                show(0x10C, 1);
                label(::game::exe::var::text::ingame_orders_cancel);
                m.w32(t + 0x16C, 0);
            }
        }
        // confirm press (input record of the state)
        uint32_t sc = m.u32(t + 0x170);
        uint32_t ip = m.call(::game::exe::fn::input::get, 0);
        uint32_t rec = m.u32(ip + 4) + sc * 0x30;
        bool go = !(m.u8(rec + 0x28) && m.f32(rec + 0x24) > 0.0f) && m.u8(rec + 0x20) && m.f32(rec + 0x1C) > 0.0f;
        if (go) {
            m.w8(t + 0x168, 0);
            m.w8(t + 0x169, 1);
            m.w32(t + 0x164, 0);
            sc = m.u32(t + 0x170);
            if (sc == 0xEC) {
                if (m.u32(t + 0x16C) == 3 && (vb(0xD8) || vb(0xD4))) {
                    m.w32(t + 0x13C, (m.u32(t + 0x13C) - 1) & 1);
                    int32_t n = (int32_t)m.u32(m.u32(t + 0x138) + 0x4F8);
                    for (int32_t i = 0; i < n; ++i) {
                        uint32_t mb = m.call(::game::exe::fn::unitGroup::memberAt, m.u32(t + 0x138), {(uint32_t)i});
                        if (mb) {
                            uint32_t x = m.call(vfn(mb, 0x114), mb);
                            m.call(vfn(x, 0x54), x, {m.u32(t + 0x13C)});
                        }
                    }
                } else if (m.u32(t + 0x16C) == 4 && vb(0xDC)) {
                    uint32_t S24 = m.local(8), S2c = m.local(8), SA = m.local(8);
                    m.call(B18_ASSIGN, S24, {::game::exe::var::strings::empty});
                    m.call(B18_ASSIGN, S2c, {::game::exe::var::text::ingame_formation_areyousure});
                    m.call(B18_ASSIGN, SA, {::game::exe::var::strings::empty});
                    uint32_t scr = m.call(::game::exe::fn::mission::promptScreen, 0);
                    m.call(::game::exe::fn::menuPromptScreen::raise, scr, {2, S2c, 1, ::game::exe::fn::ai::BSP_HudFormationScreen_OnMoveToMarkerConfirm, 0, S24, 0, 0, m.u32(SA), m.u32(SA + 4), 1});
                    m.call(::game::exe::fn::other::BSP_NativeString_DestroyStorage, S2c);
                    m.call(::game::exe::fn::other::BSP_NativeString_DestroyStorage, S24);
                }
            } else if (sc == 0xEF) {
                uint32_t shape = 0;
                if (m.u32(t + 0x16C) == 3 && vb(0xE0)) shape = 3;
                else if (m.u32(t + 0x16C) == 1 && vb(0xE8)) shape = 1;
                else if (m.u32(t + 0x16C) == 4 && vb(0xE4)) shape = 2;
                if (shape) {
                    m.call(::game::exe::fn::unitGroup::applyFormationShape, m.u32(t + 0x138), {shape});
                    uint32_t msg = m.local(0x40);
                    uint32_t r = m.call(::game::exe::fn::sessionMessage::fORMATIONSETConstruct, msg, {m.u32(t + 0x138)});
                    m.call(::game::exe::fn::unitGroup::broadcastFormation, m.u32(m.u32(t + 0x138) + 0x14), {r});
                    m.call(::game::exe::fn::ai::BSP_SessionMessageFormation_Destruct, msg);
                }
            }
        }
    }
    // committed: fade of the panel
    if (m.u8(t + 0x169) == 0) return 0;
    uint32_t R = m.local(16);
    {
        uint32_t o = m.u32(t + 0xA8);
        m.call(vfn(o, 0x54), o, {R});
    }
    const double K7 = m.f64(::game::exe::var::rdata::rdata_D7A308);
    uint32_t dts = dtb;
    if (m.u32(t + 0x16C) == 0) {
        if (m.f32(::game::exe::var::rdata::rdata_D7A24C) > m.f32(t + 0x164)) m.w32(t + 0x164, m.u32(::game::exe::var::rdata::rdata_D7A24C));
        dts = a3::fbits((float)xr_mul(m, (double)q(dtb), K7));
    }
    uint32_t sf = a3::fbits((float)xr_add(m, (double)q(m.u32(t + 0x164)), (double)q(dts)));
    m.w32(t + 0x164, sf);
    if ((double)a3::bitsf(sf) > (double)m.f32(::game::exe::var::rdata::rdata_CE3800)) {
        double km = xr_mul(m, K7, (double)q(dts));
        m.w32(R + 0xC, a3::fbits((float)b18_xm_subr(m, km, m.f32(R + 0xC))));
    }
    for (int k = 0; k < 8; ++k) m.call(::game::exe::fn::input::get, 0);
    if (m.f32(R + 0xC) <= 0.0f) {
        m.w8(t + 0x169, 0);
        m.w8(t + 0x168, 0);
        m.w32(t + 0x170, 0x128);
        m.call(::game::exe::fn::ai::BSP_HudFormationScreen_HideAllWidgets, t);
        m.w32(R + 0xC, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    }
    m.call(::game::exe::fn::shared::fn_AA85B0, m.u32(t + 0xA8), {R});
    const double K8 = m.f64(::game::exe::var::rdata::rdata_CED5D8);
    double prod = x87_reg(m, (double)q(dts) * K8);
    uint32_t h15c = m.u8(t + 0x160) ? a3::fbits((float)xm_add(m, prod, m.f32(t + 0x15C)))
                                    : a3::fbits((float)xr_sub(m, (double)q(m.u32(t + 0x15C)), prod));
    m.w32(t + 0x15C, h15c);
    float s3c = q(h15c);
    if ((double)s3c > m.f64(::game::exe::var::rdata::rdata_CED5D0)) m.w8(t + 0x160, 0);
    if (m.f32(::game::exe::var::rdata::rdata_D7A238) > s3c) m.w8(t + 0x160, 1);
    if (m.u32(t + 0x16C) == 0) {
        m.w32(t + 0x15C, m.u32(::game::exe::var::rdata::rdata_CE3800));
        m.w8(t + 0x160, 1);
    }
    uint32_t R2 = m.local(16);
    {
        uint32_t o = m.u32(t + 0xFC);
        uint32_t p = m.call(vfn(o, 0x54), o, {R2});
        uint32_t w0 = m.u32(p), w1 = m.u32(p + 4), w2 = m.u32(p + 8);
        m.w32(R, w0); m.w32(R + 4, w1); m.w32(R + 8, w2);
        m.w32(R + 12, m.u32(t + 0x15C));
    }
    static const uint32_t LBL2[5] = {0xFC, 0x100, 0x104, 0x108, 0x10C};
    for (uint32_t off : LBL2) {
        uint32_t o = m.u32(t + off);
        m.call(vfn(o, 0x50), o, {R});
    }
    return 0;
}

}  // namespace aip
