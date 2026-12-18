// ai_sq.h - hard_lift group ai_sq (namespace hl::ai_sq). CHUA THU trong game.
// 009F89F0 BSP_SquadronFreeAttackTargets_Load, 009FD570 BSP_Bot_FlyToPointHeading,
// 00A08020 BSP_Ai_CollectSpawnPointClassRecords. Every child stays in the exe except the CRT math leaves
// (_CIsqrt 0xBF7030, _CIatan2 0xBF701A, inline fsin/fcos), which the port computes (pure, no side effect).
#pragma once
#include "hl_core.h"
#include <cmath>

namespace hl {
namespace ai_sq {

template <class R> inline R ld(float v) { return (R)v; }        // fld dword
template <class R> inline float st(R v) { return (float)v; }    // fstp dword
inline u32 fbits_(float f) { return bf(f); }

// x87 heading wrap used 4x: v = (float)(K_PI2 - h); if (0 > v) v = (float)(v + K_2PI)
template <class R> inline float wrap_heading(R h) {
    float v = st<R>((R)1.5707963705062866 - h);
    if ((R)0 > ld<R>(v)) v = st<R>(ld<R>(v) + (R)6.2831854820251465);
    return v;
}

// =====================================================================================================
// 00A08020 BSP_Ai_CollectSpawnPointClassRecords: thiscall(ECX = owner, EDX = out record container,
//   [esp+4] filter object (vcall slot 0 (pos) -> al, 0 = none), [esp+8] int mode), ret 8, void.
// Collects the support sites (0x66E590 into a local std::list of site lists), skips sites rejected by the
// filter (world matrix refreshed first) or with byte +340h == 0, builds the supply class list of each site
// (0x84D560), filters the classes by mode (<0 all; 0: is(7); 1/2: is(0xA) and (+808h ? mode==2 : mode==1);
// 3: is(0xD); 4: is(0xE); 5: is(8); 6: is(0xF); >6 all) and pushes a 0x20 record
// {cls, 0, 0, u8 0, cls+134h, weight(class id), rand(lo +50h, hi +54h), 0} with 0xA078F0.
// Checked-iterator _invalid_parameter calls (0xBF6713) kept at the same points.
// =====================================================================================================
template <class E>
u32 collect_spawn_a08020(E& e, u32 self, u32 out, u32 filter, u32 mode_u) {
    const i32 mode = (i32)mode_u;
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x10);     // [esp+18h] std::list {alloc, head +4, size +8}
    const u32 L2 = e.local(0x10);    // [esp+24h] temp class list
    const u32 mat = e.local(0x40);   // [esp+64h] Multiply4x4 out
    const u32 rec = e.local(0x20);   // [esp+44h] record
    const u32 head0 = call_i(e, 0x6599C0, L, {});
    e.w32(L + 4, head0);
    e.w32(L + 8, 0);
    call_edx(e, 0x66E590, self, L, {0xFFFFFFFFu}, RET_VOID);
    u32 node = e.r32(e.r32(L + 4));
    auto vis = [&](u32 cls, u32 k) -> bool {
        const u32 a[1] = {k};
        return (u8)e.call(vfn(e, cls, 0x18), cls, a, 1, RET_EAX).eax != 0;
    };
    for (;;) {
        const u32 hd = e.r32(L + 4);
        if (node == hd) break;
        if (node == e.r32(L + 4)) call_v(e, 0xBF6713, L, {});
        u32 in = e.r32(e.r32(node + 0x10));
        for (;;) {
            if (in == e.r32(node + 0x10)) break;
            const u32 site = e.r32(in + 8);
            bool next = false;
            if (filter) {
                if (e.r8(site + 0xC8) == 0) {
                    u32 p = e.r32(site + 0x3C);
                    if (p) call_v(e, 0x414DB0, p, {});
                    p = e.r32(site + 0x3C);
                    u32 src = site + 0x74;
                    if (p) src = call_i(e, 0x413920, site + 0x74, {mat, p + 0xCC});
                    for (u32 k = 0; k < 16; ++k) e.w32(site + 0xCC + 4 * k, xcopy(e.r32(src + 4 * k)));
                    e.w8(site + 0xC8, 1);
                    e.w8(site + 0x10C, 0);
                }
                const u32 a[1] = {site + 0xFC};
                if ((u8)e.call(e.r32(e.r32(filter)), filter, a, 1, RET_EAX).eax) next = true;
            }
            if (!next && e.r8(site + 0x340) != 0) {
                call_v(e, 0x84D560, site, {L2, self, 0});
                u32 h2 = e.r32(L2 + 4);
                u32 cn = e.r32(h2);
                while (cn != h2) {
                    const u32 cls = call_edx(e, 0x964790, e.r32(cn + 8), 1, {}, RET_EAX).eax;
                    bool acc;
                    if (mode < 0) acc = true;
                    else if (mode == 0) acc = vis(cls, 7);
                    else if (mode == 1 || mode == 2) {
                        if (!vis(cls, 0xA)) acc = false;
                        else acc = e.r8(cls + 0x808) ? (mode == 2) : (mode == 1);
                    } else if (mode == 3) acc = vis(cls, 0xD);
                    else if (mode == 4) acc = vis(cls, 0xE);
                    else if (mode == 5) acc = vis(cls, 8);
                    else if (mode == 6) acc = vis(cls, 0xF);
                    else acc = true;
                    if (acc) {
                        const u32 id = e.call(vfn(e, cls, 0x1C), cls, nullptr, 0, RET_EAX).eax;
                        const double w = call_d(e, 0x9FDF30, id, {});
                        const u32 wb = xcopy(bf((float)w));
                        const u32 c134 = e.r32(cls + 0x134);
                        e.w32(rec + 0x00, cls);
                        e.w32(rec + 0x04, 0);
                        e.w32(rec + 0x08, 0);
                        e.w8(rec + 0x0C, 0);
                        e.w32(rec + 0x10, c134);
                        e.w32(rec + 0x14, wb);
                        e.w32(rec + 0x1C, 0);
                        const u32 t1 = call_i(e, 0xA371A0, c134, {});
                        const u32 hi = xcopy(e.r32(t1 + 0x54));
                        const u32 t2 = call_i(e, 0xA371A0, c134, {});
                        const u32 lo = xcopy(e.r32(t2 + 0x50));
                        const double r = call_d(e, 0xBD2F10, 1, {lo, hi});
                        e.w32(rec + 0x18, bf((float)r));
                        call_v(e, 0xA078F0, out, {rec});
                    }
                    h2 = e.r32(L2 + 4);
                    if (cn == h2) {
                        call_v(e, 0xBF6713, h2, {});
                        h2 = e.r32(L2 + 4);
                    }
                    cn = e.r32(cn);
                }
                // inline list clear + free of the temp list
                u32 first = e.r32(h2);
                e.w32(h2, h2);
                h2 = e.r32(L2 + 4);
                e.w32(h2 + 4, h2);
                h2 = e.r32(L2 + 4);
                e.w32(L2 + 8, 0);
                u32 cur = first;
                while (cur != h2) {
                    const u32 nx = e.r32(cur);
                    call_v(e, 0xBF65AC, h2, {cur});
                    h2 = e.r32(L2 + 4);
                    cur = nx;
                }
                call_v(e, 0xBF65AC, h2, {h2});
                e.w32(L2 + 4, 0);
            }
            if (in == e.r32(node + 0x10)) call_v(e, 0xBF6713, node, {});
            in = e.r32(in);
        }
        if (node == e.r32(L + 4)) call_v(e, 0xBF6713, L, {});
        node = e.r32(node);
    }
    call_v(e, 0x6654C0, L, {});
    const u32 h = e.r32(L + 4);
    const u32 ret = call_i(e, 0xBF65AC, h, {h});
    e.local_release(mk);
    return ret;
}

// =====================================================================================================
// 009F89F0 BSP_SquadronFreeAttackTargets_Load: thiscall(ECX = tables), ret 0, void (EAX = whatever Close left).
// Opens a Lua state, runs luaMW_init.lua and datatables\SquadronFreeAttackTargets.lua, then for 8 sub-tables
// of AttackLists reads entries "0".."23": nil -> skipped; string -> index in the entity type name table
// 0xE0CD80 (0x61 entries, -1 when not found); else integer; each value pushed with 0x9F8960(this + off, &v).
// All Lua / LuaObject children stay in the exe.
// =====================================================================================================
struct SqTab {
    u32 name;
    u32 off;
};

template <class E>
u32 sq_load_9f89f0(E& e, u32 self) {
    static const SqTab kTabs[8] = {{0xCFA700, 0x04}, {0xD06CA4, 0x74}, {0xD06E1C, 0x14}, {0xD06EB0, 0x24},
                                   {0xD21C24, 0x34}, {0xD21C14, 0x54}, {0xD21C08, 0x44}, {0xCFA714, 0x64}};
    const u32 mk = e.local_mark();
    const u32 LS = e.local(0x4D0);   // [esp+C4h] LuaStateOwner (Construct writes up to +4C4h)
    const u32 STR = e.local(0x10);   // [esp+14h] NativeString {len, ptr}
    const u32 NAME = e.local(0x10);  // [esp+10h] "%d" buffer (4 bytes)
    const u32 VAL = e.local(0x10);   // [esp+14h] reused as int
    const u32 GL = e.local(0x20);    // [esp+B0h] globals LuaObject
    const u32 O5C = e.local(0x20);   // [esp+5Ch] AttackLists
    const u32 O48 = e.local(0x20);   // [esp+48h] current sub-table
    const u32 O34 = e.local(0x20);   // [esp+34h] current entry
    const u32 T1C = e.local(0x20);   // [esp+1Ch] temporary
    const u32 BUF = e.local(0x100);  // [esp+70h] strcpy buffer
    call_v(e, 0xB66BD0, LS, {});
    call_v(e, 0xB6A020, LS, {0x41});
    const u32 scripts[2][2] = {{0xCE7CBC, 0x1D}, {0xD21C3C, 0x30}};
    for (int s = 0; s < 2; ++s) {
        e.w32(STR, 0);
        e.w32(STR + 4, 0);
        call_v(e, 0x41DD40, STR, {scripts[s][1], 1});
        const u32 p = e.r32(STR + 4);
        if (p) call_v(e, 0xBF7680, e.r32(STR) + 1, {p, scripts[s][0], e.r32(STR) + 1});
        call_v(e, 0xB69D40, LS, {STR, 0});
        const u32 q = e.r32(STR + 4);
        if (q) {
            const u32 n1 = e.r32(STR) + 1;
            const u32 pool = call_i(e, 0x419CC0, q, {});
            call_v(e, 0xBD1510, pool, {q, n1, 1});
        }
    }
    const u32 g = call_i(e, 0xB67980, LS, {GL});
    call_v(e, 0xB67800, g, {O5C, 0xD21C30});
    call_v(e, 0xB67700, GL, {});
    call_v(e, 0xB65F50, O48, {});
    call_v(e, 0xB65F50, O34, {});
    for (int t = 0; t < 8; ++t) {
        u32 r = call_i(e, 0xB67800, O5C, {T1C, kTabs[t].name});
        call_v(e, 0xB67690, O48, {r});
        call_v(e, 0xB67700, T1C, {});
        for (u32 i = 0; i < 0x18; ++i) {
            call_v(e, 0x9F6F40, 0, {NAME, 0xCE3A34, i});
            r = call_i(e, 0xB67800, O48, {T1C, NAME});
            const u8 nil = (u8)call_i(e, 0xB65FB0, r, {});
            call_v(e, 0xB67700, T1C, {});
            if (nil) continue;
            r = call_i(e, 0xB67800, O48, {T1C, NAME});
            call_v(e, 0xB67690, O34, {r});
            call_v(e, 0xB67700, T1C, {});
            u32 v;
            if ((u8)call_i(e, 0xB660A0, O34, {})) {
                v = 0xFFFFFFFFu;
                const u32 sp = call_i(e, 0xB662B0, O34, {});
                for (u32 k = 0;; ++k) {   // strcpy to the stack buffer
                    const u8 c = e.r8(sp + k);
                    e.w8(BUF + k, c);
                    if (!c) break;
                }
                for (u32 j = 0; j < 0x61; ++j) {
                    const u32 ts = e.r32(0xE0CD80 + 4 * j);
                    bool eq = true;
                    for (u32 k = 0;; ++k) {
                        const u8 a = e.r8(BUF + k), b = e.r8(ts + k);
                        if (a != b) { eq = false; break; }
                        if (!a) break;
                    }
                    if (eq) { v = j; break; }
                }
            } else {
                v = call_i(e, 0xB66290, O34, {});
            }
            e.w32(VAL, v);
            call_v(e, 0x9F8960, self + kTabs[t].off, {VAL});
        }
    }
    call_v(e, 0xB67700, O34, {});
    call_v(e, 0xB67700, O48, {});
    call_v(e, 0xB67700, O5C, {});
    const u32 ret = call_i(e, 0xB669A0, LS, {});
    e.local_release(mk);
    return ret;
}

// =====================================================================================================
// 009FD570 BSP_Bot_FlyToPointHeading: thiscall(ECX = bot, [esp+4] float3* target, [esp+8] entity,
//   [esp+Ch] float altA, [esp+10h] float* turnSign, [esp+14h] float altB, [esp+18h] float gain), ret 18h,
//   returns the heading (st0, [0, 2pi)).
// lookahead p = pos + 3 * vel (vcall +34h); every 20 calls (bot+8 countdown) rebuilds the observer vector
// bot+0Ch with the game units (list game+19CCh -> +64h) closer than radius+100 (except id == entity+54h);
// sums an avoidance vector from the observers (dist > 1 and < radius+100, InterpolateClamped weight, scaled
// by unit +464h+474h+478h); direction to target, height term (altB - altA > -200 -> wrapped heading +
// turn from InterpolateClamped, may flip *turnSign), world-edge push (NearWorldEdge / WorldEdgeOverrun),
// result = wrap(pi/2 - atan2(z, x)).
// x87 step by step (R = float PC24 / double PC53); sqrt / atan2 / sin / cos computed here (exe: CRT / fsin).
// =====================================================================================================
template <class R, class E>
double fly_9fd570(E& e, u32 self, const u32* A) {
    const u32 tgt = A[0], ent = A[1], pturn = A[3];
    const float altA = fb(A[2]), altB = fb(A[4]), gain = fb(A[5]);
    const R K3 = (R)3.0, K100 = (R)100.0;
    const u32 mk = e.local_mark();
    const u32 vbuf = e.local(0x20);   // [G+54h] vcall out / observer element (0x18)
    const u32 tc = e.local(0x10);     // [G+6Ch] target copy (passed to the world-edge children)
    const u32 mat = e.local(0x40);    // [G+78h] Multiply4x4 out
    u32 a1[1] = {vbuf};
    const u32 vp = e.call(vfn(e, ent, 0x34), ent, a1, 1, RET_EAX).eax;
    const float v0 = e.rf(vp), v1 = e.rf(vp + 4), v2 = e.rf(vp + 8);
    const float s0 = st<R>(ld<R>(v0) * K3);
    const float s1 = st<R>(ld<R>(v1) * K3);
    const float s2 = st<R>(K3 * ld<R>(v2));
    if (e.r8(ent + 0xC8) == 0) call_v(e, 0x414DB0, ent, {});
    const float tx = st<R>(ld<R>(e.rf(ent + 0xFC)) + ld<R>(s0));
    const u32 eid = e.r32(ent + 0x54);
    const float ty = st<R>(ld<R>(e.rf(ent + 0x100)) + ld<R>(s1));
    const i32 cnt = (i32)e.r32(self + 8) - 1;
    e.w32(self + 8, (u32)cnt);
    const float tz = st<R>(ld<R>(e.rf(ent + 0x104)) + ld<R>(s2));
    e.w32(tc, xcopy(bf(tx)));
    e.w32(tc + 4, xcopy(bf(ty)));
    e.w32(tc + 8, xcopy(bf(tz)));

    // ---- observer rebuild (countdown went negative)
    if (cnt < 0) {
        const u32 vec = self + 0xC;
        e.w32(self + 8, 0x14);
        call_v(e, 0x7B4500, vec, {0});
        const u32 game = e.r32(0xE188A8);
        u32 node = e.r32(e.r32(game + 0x19CC) + 0x64);
        while (node) {
            const u32 u = e.r32(node + 8);
            if (e.r32(u + 0x54) != eid) {
                if (e.r8(u + 0xC8) == 0) call_v(e, 0x414DB0, u, {});
                const float dx = st<R>(ld<R>(tx) - ld<R>(e.rf(u + 0xFC)));
                const float dz = st<R>(ld<R>(tz) - ld<R>(e.rf(u + 0x104)));
                R a = ld<R>(dx) * ld<R>(dx);
                a = a + (R)0;
                const float d2 = st<R>(a + ld<R>(dz) * ld<R>(dz));
                u32 p = (e.rf(u + 0x448) > e.rf(u + 0x444)) ? u + 0x448 : u + 0x444;
                if (!(e.rf(p) > e.rf(u + 0x434))) p = u + 0x434;
                const float r = fb(xcopy(e.r32(p)));
                const float r2 = st<R>(ld<R>(r) + K100);
                if (ld<R>(r2) * ld<R>(r2) > ld<R>(d2)) {
                    call_v(e, 0x9A1CA0, vbuf, {u});
                    e.w32(vbuf, 0xCF5C94);
                    call_v(e, 0x9FCFD0, vec, {vbuf});
                    call_v(e, 0x64A610, vbuf, {});
                }
            }
            node = e.r32(node + 4);
        }
    }

    // ---- avoidance sum over the observers
    float AX = fb(e.r32(0xF87574)), AY = fb(e.r32(0xF87578)), AZ = fb(e.r32(0xF8757C));
    float best = -1.0f;
    const i32 n = (i32)e.r32(self + 0x10);
    if (n > 0) {
        u32 off = 0;
        for (i32 i = 0; i < n; ++i, off += 0x18) {
            const u32 u = e.r32(e.r32(self + 0xC) + off + 0x14);
            if (!u) continue;
            if (e.r8(u + 0xC8) == 0) {
                u32 p = e.r32(u + 0x3C);
                if (p) call_v(e, 0x414DB0, p, {});
                p = e.r32(u + 0x3C);
                u32 src = u + 0x74;
                if (p) src = call_i(e, 0x413920, u + 0x74, {mat, p + 0xCC});
                call_v(e, 0x4134F0, u + 0xCC, {src});
                e.w8(u + 0xC8, 1);
                e.w8(u + 0x10C, 0);
            }
            const float dx = st<R>(ld<R>(tx) - ld<R>(e.rf(u + 0xFC)));
            const float dz = st<R>(ld<R>(tz) - ld<R>(e.rf(u + 0x104)));
            R a = ld<R>(dx) * ld<R>(dx);
            a = a + (R)0;
            const float d2 = st<R>(a + ld<R>(dz) * ld<R>(dz));
            float dist = 0.0f;
            if ((double)d2 > 1e-10) dist = (float)std::sqrt((double)d2);
            const u32 slot = e.r32(self + 0xC) + off + 0x14;
            const u32 uu = e.r32(slot);
            u32 p = (e.rf(uu + 0x448) > e.rf(uu + 0x444)) ? uu + 0x448 : uu + 0x444;
            if (!(e.rf(p) > e.rf(uu + 0x434))) p = uu + 0x434;
            const float rad = e.rf(p);
            if (!(dist > 1.0f)) continue;
            const R r100 = ld<R>(rad) + K100;
            const R dd = ld<R>(dist);
            if (!(r100 > dd)) continue;
            const float nx = st<R>(ld<R>(dx) / dd);
            const float ny = st<R>((R)0 / dd);
            const float nz = st<R>(ld<R>(dz) / dd);
            const float q = st<R>(dd / r100);
            const double kr = call_d(e, 0x419010, p, {fbits_(0.7f), fbits_(1.0f), fbits_(1.0f), 0u, xcopy(bf(q))});
            const float k = (float)kr;
            const u32 u2 = e.r32(slot);
            float nx2 = st<R>(ld<R>(k) * ld<R>(nx));
            float ny2 = st<R>(ld<R>(k) * ld<R>(ny));
            float nz2 = st<R>(ld<R>(k) * ld<R>(nz));
            const float s = st<R>((ld<R>(e.rf(u2 + 0x474)) + ld<R>(e.rf(u2 + 0x464))) + ld<R>(e.rf(u2 + 0x478)));
            nx2 = st<R>(ld<R>(nx2) * ld<R>(s));
            ny2 = st<R>(ld<R>(s) * ld<R>(ny2));
            nz2 = st<R>(ld<R>(nz2) * ld<R>(s));
            if (ld<R>(s) > ld<R>(best)) best = s;
            AX = st<R>(ld<R>(nx2) + ld<R>(AX));
            AY = st<R>(ld<R>(AY) + ld<R>(ny2));
            AZ = st<R>(ld<R>(nz2) + ld<R>(AZ));
        }
        if (best > 0.0f) {
            const R a = ld<R>(AX), b = ld<R>(AY), c = ld<R>(AZ);
            const float m2 = st<R>((a * a + b * b) + c * c);
            float len = 0.0f;
            if ((double)m2 > 1e-10) len = (float)std::sqrt((double)m2);
            const float v = (len > best) ? len : best;
            const float t = st<R>(ld<R>(v) / K3);
            AX = st<R>(ld<R>(AX) / ld<R>(t));
            AZ = st<R>(ld<R>(AZ) / ld<R>(t));
        }
    }

    // ---- direction to the target point
    const float dxp = st<R>(ld<R>(tx) - ld<R>(e.rf(tgt)));
    const float dzp = st<R>(ld<R>(tz) - ld<R>(e.rf(tgt + 8)));
    const float z0 = st<R>((R)0 * (R)0);   // [G+14h] = 0 (also the +0 term of the world-edge length)
    const float dx2 = st<R>(ld<R>(dxp) * ld<R>(dxp));
    const R sx = ld<R>(dx2) + ld<R>(z0);
    const float dz2 = st<R>(ld<R>(dzp) * ld<R>(dzp));
    const float d2t = st<R>(sx + ld<R>(dz2));
    const float dist2 = (float)std::sqrt((double)d2t);
    const float inv = (dist2 > 0.0f) ? st<R>((R)1 / ld<R>(dist2)) : 0.0f;
    const float ux = st<R>(ld<R>(dxp) * ld<R>(inv));
    const float uz = st<R>(ld<R>(inv) * ld<R>(dzp));
    float D2C = ux, D34 = uz;
    const float dh = st<R>(ld<R>(altB) - ld<R>(altA));
    if ((double)dh > -200.0) {
        const float dhp = st<R>(ld<R>(dh) * ld<R>(gain));
        const float h0 = (float)std::atan2((double)uz, (double)ux);
        const float hd = wrap_heading<R>(ld<R>(h0));
        if (best > 0.0f) {
            const float h1 = (float)std::atan2((double)AZ, (double)AX);
            const float ah = wrap_heading<R>(ld<R>(h1));
            const float diff = (float)call_d(e, 0x438B10, 0, {bf(hd), bf(ah)});
            if ((double)diff > 0.10000000149011612) {
                if (e.rf(pturn) > 0.0f) e.wf(pturn, -1.0f);
            } else if (-0.10000000149011612 > (double)diff) {
                if (0.0f > e.rf(pturn)) e.wf(pturn, 1.0f);
            }
        }
        const u32 kPi = 0x40490FDBu, k300 = fbits_(300.0f), km200 = fbits_(-200.0f);
        const R i1 = (R)call_d(e, 0x419010, 0, {km200, 0u, k300, kPi, xcopy(bf(dhp))});
        const float turn = st<R>(i1 * ld<R>(e.rf(pturn)));
        const R r2 = (R)call_d(e, 0x438AA0, 0, {xcopy(bf(hd)), xcopy(bf(turn))});
        const float hn = wrap_heading<R>(r2);
        const float c = (float)std::cos((double)hn);
        const float sn = (float)std::sin((double)hn);
        const float mm = (float)call_d(e, 0x419010, 0, {km200, fbits_(1.0f), k300, fbits_(4.0f), xcopy(bf(dhp))});
        D2C = st<R>(ld<R>(c) * ld<R>(mm));
        D34 = st<R>(ld<R>(mm) * ld<R>(sn));
    }
    const u32 game = e.r32(0xE188A8);
    float dirx = st<R>(ld<R>(D2C) + ld<R>(AX));
    float dirz = st<R>(ld<R>(D34) + ld<R>(AZ));
    if ((u8)call_i(e, 0x681F40, game, {tc, fbits_(500.0f)})) {
        const R o = (R)call_d(e, 0x9FA510, game, {tc, fbits_(500.0f)});
        const float ov = st<R>(o / (R)60.0);
        const float wx = st<R>(ld<R>(e.rf(game + 0x7128)) + ld<R>(e.rf(game + 0x711C)));
        const float wz = st<R>(ld<R>(e.rf(game + 0x7130)) + ld<R>(e.rf(game + 0x7124)));
        const float cx = st<R>(ld<R>(wx) * (R)0.5);
        const float cz = st<R>((R)0.5 * ld<R>(wz));
        e.wf(tc, cx);
        e.wf(tc + 8, cz);
        const float ex = st<R>(ld<R>(cx) - ld<R>(tx));
        const float ez = st<R>(ld<R>(cz) - ld<R>(tz));
        const float ex2 = st<R>(ld<R>(ex) * ld<R>(ex));
        const R se = ld<R>(ex2) + ld<R>(z0);
        const float ez2 = st<R>(ld<R>(ez) * ld<R>(ez));
        const float d2e = st<R>(se + ld<R>(ez2));
        const float len = (float)std::sqrt((double)d2e);
        const float iv = (len > 0.0f) ? st<R>((R)1 / ld<R>(len)) : 0.0f;
        const float nx = st<R>(ld<R>(ex) * ld<R>(iv));
        const float nz = st<R>(ld<R>(iv) * ld<R>(ez));
        const float px = st<R>(ld<R>(nx) * ld<R>(ov));
        const float pz = st<R>(ld<R>(ov) * ld<R>(nz));
        dirx = st<R>(ld<R>(px) + ld<R>(dirx));
        dirz = st<R>(ld<R>(pz) + ld<R>(dirz));
    }
    const float h = (float)std::atan2((double)dirz, (double)dirx);
    const float res = wrap_heading<R>(ld<R>(h));
    e.local_release(mk);
    return (double)res;
}

}  // namespace ai_sq
}  // namespace hl
