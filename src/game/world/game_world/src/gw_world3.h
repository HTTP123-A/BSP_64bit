#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// gw_world3.h - game_world port, luot 3 (port_game_world_1211, claude3, 11/12/2026). CHUA THU trong game.
//
// Same rules as gw_world2.h (capstone listings in MOD\agents\claude3\port_game_world_1211\asm, template<class E> over the
// u32-address Env, unported children through the exe address). x87 chains: every register op goes through rnd() (one
// rounding at the caller's precision, PC24 keeps the 15-bit exponent), every FSTP dword through st().
// SEH frames (B6F440 / B6F5A0): the exe registers fs:[0] for the unwind funclet (CC1A01 / CC1A31) only; children do not
// throw in the game (operator new aborts), the port has no frame (same choice as B724E0 lot 2).
#pragma once
#include "gw_world2.h"
#include "../../../shared/ocean_snap_post.h"   // finish9_sea_1412 DRAFT_2: [ocean] snap_early post points

namespace gw {

// SSE `subss (-0.0), x` used by the exe as |x| for x <= 0: exact -x, NaN comes out quiet with its own sign.
inline float neg0_sub(float x) {
    u32 b = bitsf(x);
    if (is_nan_bits(b)) return fbits(b | 0x00400000u);
    return fbits(b ^ 0x80000000u);
}

// ------------------------------------------------------------------ 0077C540 Replication_FlushQueuedRows (ret 0)
// 1) zero the 64 per-level counters F1B050; 2) every replicator of list [F87198] with byte +5C: for each row of its
//    list +2A4 whose ([row+8]+50h)->+0C == 8, replicator->vt[180h](&row[8]); 3) levels 63..0: for i < count[L] (re-read)
//    obj[L][i]->vt[188h](arg[L][i], byte[L][i]); 4) byte [F87150] = (int)[F876B0] % 12 (value read before step 3).
template <class E>
void replication_flush_rows_77c540(E& e) {
    for (u32 i = 0; i < 0x40; ++i) e.w32(::game::exe::var::data::data_F1B050 + 4 * i, 0);
    u32 node = e.r32(e.r32(::game::exe::var::data::data_F87198));
    while (node != e.r32(::game::exe::var::data::data_F87198)) {
        const u32 rep = e.r32(node + 8);
        if (e.r8(rep + 0x5C)) {
            const u32 lst = rep + 0x2A4;
            u32 it = e.r32(e.r32(rep + 0x2A8));
            for (;;) {
                if (it == e.r32(lst + 4)) break;
                if (it == e.r32(lst + 4)) invalid_param(e);
                const u32 c = e.r32(e.r32(it + 8) + 0x50);
                if (e.r32(c + 0x0C) == 8) call_v(e, vfn(e, rep, 0x180), rep, {it + 8});
                if (it == e.r32(lst + 4)) invalid_param(e);
                it = e.r32(it);
            }
        }
        if (node == e.r32(::game::exe::var::data::data_F87198)) invalid_param(e);
        node = e.r32(node);
    }
    const u32 tick = e.r32(::game::exe::var::stepNumber);
    for (int L = 63; L >= 0; --L) {
        const u32 cnt = ::game::exe::var::data::data_F1B050 + 4u * (u32)L;
        for (i32 i = 0; i < (i32)e.r32(cnt); ++i) {
            const u32 by = e.r8(::game::exe::var::data::data_F1B150 + 0x300u * (u32)L + (u32)i);
            const u32 obj = e.r32(::game::exe::var::data::data_F57150 + 0xC00u * (u32)L + 4u * (u32)i);
            const u32 fn = vfn(e, obj, 0x188);
            call_v(e, fn, obj, {e.r32(::game::exe::var::data::data_F27150 + 0xC00u * (u32)L + 4u * (u32)i), by});
        }
    }
    e.w8(::game::exe::var::data::data_F87150, (u8)((i32)tick % 12));
}

// ------------------------------------------------------------------ 0077EC20 Replication_ApplyPendingEntityCreates
template <class E>
void replication_apply_creates_77ec20(E& e) {
    if (e.r32(::game::exe::var::data::data_F871A8) == 0) return;
    u32 head = e.r32(::game::exe::var::data::data_F871A4);
    u32 it = e.r32(head);
    while (it != head) {
        const u32 msg = e.r32(it + 8);
        const u32 id = e.r16(msg + 0x1C);
        u32 idx, tab;
        if ((i32)id >= (i32)e.r32(::game::exe::var::data::endOfFirstUnits)) { idx = id - e.r32(::game::exe::var::planes::highNumbers); tab = e.r32(::game::exe::var::data::secondUnitTable); }
        else { idx = id - e.r32(::game::exe::var::planes::lowNumbers); tab = e.r32(::game::exe::var::data::firstUnitTable); }
        if (e.r32((idx << 4) + tab + 0x0C) != 0) {
            call_v(e, ::game::exe::fn::planes::complain, 0, {::game::exe::var::text::Duplicated_Create_d_received, id});                  // cdecl log "entity %d exists"
        } else {
            const u32 ent = call_i(e, vfn(e, msg, 0x1C), msg, {});
            if (e.r8(msg + 0x88)) {
                for (u32 i = 0; i < 9; ++i) {
                    const u32 v = e.r32(msg + 0x8C + 4 * i);
                    call_v(e, vfn(e, ent, 0x154), ent, {i, v});
                }
            }
            call_v(e, ::game::exe::fn::network::BSP_NetEntity_AddPeerHolder, ent, {e.r32(msg + 0x14)});           // NetEntity_AddPeerHolder
            u32 p = call_i(e, kNew, 0, {0x0C});
            if (p) {
                e.w32(p, ::game::exe::var::rdata::rdata_D03D94);
                e.w32(p + 8, msg);
                e.w32(p + 4, 2);
            } else {
                p = 0;
            }
            e.w32(ent + 0xC0, p);
            const u32 sm = e.r32(::game::exe::var::units::spawnManager);
            if (sm && e.r32(ent + 0x28C) != 0) call_v(e, ::game::exe::fn::scene::SpawnManager_RemoveRequestForEntity, sm, {ent});   // SpawnManager_RemoveRequestForEntity
        }
        head = e.r32(::game::exe::var::data::data_F871A4);
        if (it == head) { invalid_param(e); head = e.r32(::game::exe::var::data::data_F871A4); }
        it = e.r32(it);
    }
    // clear the pending list (head stays, nodes freed)
    u32 n = e.r32(head);
    e.w32(head, head);
    const u32 h2 = e.r32(::game::exe::var::data::data_F871A4);
    e.w32(h2 + 4, h2);
    const bool any = n != e.r32(::game::exe::var::data::data_F871A4);
    e.w32(::game::exe::var::data::data_F871A8, 0);
    if (any) {
        for (;;) {
            const u32 nx = e.r32(n);
            call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {n});                              // free (cdecl)
            if (nx == e.r32(::game::exe::var::data::data_F871A4)) break;
            n = nx;
        }
    }
    // resolve list F899CC (+4 head)
    const u32 L = ::game::exe::var::entityRegistry::object;
    u32 c = e.r32(e.r32(::game::exe::var::data::data_F899D0));
    for (;;) {
        if (c == e.r32(::game::exe::var::data::data_F899D0)) break;
        if (c == e.r32(L + 4)) invalid_param(e);
        const u32 o = e.r32(c + 8);
        const u32 ok = call_i(e, vfn(e, o, 0x5C), o, {2});
        if (ok & 0xFF) {
            if (c == e.r32(L + 4)) invalid_param(e);
            call_v(e, ::game::exe::fn::network::Replication_ResolvePendingCreate, e.r32(c + 8), {});                  // Replication_ResolvePendingCreate
        }
        if (c == e.r32(L + 4)) invalid_param(e);
        c = e.r32(c);
    }
}

// ------------------------------------------------------------------ 00B6F440 Node_Destroy (ret 0)
template <class E>
void node_destroy_b6f440(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D62C88);
    const u32 att = e.r32(s + 0xA0);
    if (att) {
        call_v(e, ::game::exe::fn::scene::leaveGroup, att, {s});                               // NodeAttachment_UnregisterModel
        e.w32(s + 0xA0, 0);
    }
    call_v(e, ::game::exe::fn::node::putBelow, s, {0});                                     // Node_SetParent(0)
    const u32 root = e.r32(s + 0xA4);
    bool kids = true;
    if (root == 0) {
        if (e.r32(s + 0x30) != 0) kids = false;
    } else if (e.r32(s + 0x30) == 0) {
        call_v(e, ::game::exe::fn::other::BSP_NodeRootList_Unlink, root, {s});                              // NodeRootList_Unlink
    }
    if (kids) {
        u32 k = e.r32(s + 0x34);
        e.w32(s + 0xA4, 0);
        while (k) {
            call_v(e, ::game::exe::fn::ship::initModel, k, {0});                             // Node_PropagateRootRegistration
            k = e.r32(k + 0x3C);
        }
    }
    const u32 rc = e.r32(s + 0x130);
    if (rc) {
        if (call_i(e, e.r32(kIatDecrement), 0, {rc + 4}) == 0) call_v(e, vfn(e, rc, 0), rc, {});
        e.w32(s + 0x130, 0);
    }
    const u32 scene = e.r32(s + 0x170);
    e.w32(s + 0x130, 0);
    call_v(e, ::game::exe::fn::other::BSP_Node_RemoveMatchingScene, s, {scene, 1});                              // Node_RemoveMatchingScene
    call_v(e, ::game::exe::fn::scene::setLightCount, s + 0x164, {0});                             // PointLightPointers_ResizeCleared
    call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(s + 0x164)});                      // free (cdecl)
    const u32 blk = e.r32(s + 0x58);
    if (blk) {
        const u32 n = e.r32(s + 0x54) + 1;
        const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, n, {});                 // SizedStoragePool_GetSingleton (ECX junk)
        call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {blk, n, 1});                     // SizedStoragePool_ReturnBlock
    }
    e.w32(s, ::game::exe::vtable::CountedObject);
    call_v(e, ::game::exe::fn::counted::end, s, {});                                      // RefCounted_DestroyBase
}

// ------------------------------------------------------------------ 00B6F5A0 Node_Construct(name) (ret 4) -> this
template <class E>
u32 node_construct_b6f5a0(E& e, u32 s, u32 name) {
    e.w32(s, ::game::exe::vtable::EffectsCounted);
    e.w32(s + 4, 1);
    e.w32(s, ::game::exe::var::rdata::rdata_D62C88);
    for (u32 o : {0x30u, 0x34u, 0x38u, 0x3Cu, 0x40u, 0x48u}) e.w32(s + o, 0);
    e.w32(s + 0x50, e.r32(::game::exe::var::rdata::rdata_CE4970));                                // 1e10
    e.w32(s + 0x54, 0);
    e.w32(s + 0x58, 0);
    for (u32 o : {0xA0u, 0xA4u, 0xA8u, 0x130u, 0x164u, 0x168u, 0x16Cu, 0x170u}) e.w32(s + o, 0);
    const u32 str = s + 0x54;
    if (str != name) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, str, {e.r32(name), 1});                  // NativeString_Resize
        if (e.r32(name) != 0) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(str + 4), e.r32(name + 4), e.r32(str)});   // memcpy
    }
    const u32 one = e.r32(::game::exe::var::rdata::rdata_D7A24C);
    e.w32(s + 0x4C, one);
    e.w32(s + 0xAC, one);
    e.w32(s + 0x5C, 0);
    const u32 mark = e.local_mark();
    const u32 offs[3] = {0xB0, 0xF0, 0x60};
    for (u32 m = 0; m < 3; ++m) {
        const u32 id = e.local(64);
        for (u32 i = 0; i < 16; ++i) e.w32(id + 4 * i, (i % 5 == 0) ? one : 0u);
        call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + offs[m], {id});                      // Matrix_Copy4x4X87
    }
    e.local_release(mark);
    const u32 big = e.r32(::game::exe::var::rdata::rdata_CE4970), nbig = e.r32(::game::exe::var::rdata::rdata_CE4ADC);
    e.w32(s + 0x138, 0x40);
    for (u32 o : {0x13Cu, 0x140u, 0x144u}) e.w32(s + o, 0);
    e.w32(s + 0x148, big);
    for (u32 o : {0x14Cu, 0x150u, 0x154u}) e.w32(s + o, nbig);
    for (u32 o : {0x158u, 0x15Cu, 0x160u}) e.w32(s + o, big);
    e.w8(s + 0x44, 0);
    e.w8(s + 0x134, 1);
    e.w32(s + 0x48, 0xFFFFF);
    return s;
}

// ------------------------------------------------------------------ 00481090 EntityViewCheck_IsInViewWithFade (ret 0)
// fade +1C toward 0 (beyond 300/[[game+19FC]+1C4] of the camera entity) or toward 1, then Game_IsAabbInView of the
// entity box (half extents A4 / AC / A0 of [[ent+20]+538]).
template <class E>
u32 entity_view_fade_481090(E& e, u32 b) {
    u32 g = e.r32(kGame);
    const u32 cam = e.r32(g + 0x1ED4);
    if (!cam) return 0;
    if (!e.r8(cam + 0xC8)) { call_v(e, ::game::exe::fn::entity::refreshWorld, cam, {}); g = e.r32(kGame); }
    const u32 ent = e.r32(b + 0x20);
    if (!e.r8(ent + 0xC8)) { call_v(e, ::game::exe::fn::entity::refreshWorld, ent, {}); g = e.r32(kGame); }
    const float dx = st(rnd((double)e.rf(ent + 0xFC) - (double)e.rf(cam + 0xFC)));
    const float dy = st(rnd((double)e.rf(ent + 0x100) - (double)e.rf(cam + 0x100)));
    const float dz = st(rnd((double)e.rf(ent + 0x104) - (double)e.rf(cam + 0x104)));
#ifdef X64_PORT
    const float k = st(rnd(300.0 / (double)optics::atAddress(e.r32(g + 0x19FC)).angle));
#else
    const float k = st(rnd(300.0 / (double)e.rf(e.r32(g + 0x19FC) + 0x1C4)));
#endif
    const double xx = rnd((double)dx * dx), yy = rnd((double)dy * dy), zz = rnd((double)dz * dz);
    const float d2 = st(rnd(rnd(yy + xx) + zz));
    const float k2 = st(rnd((double)k * k));
    const double half = (double)e.rf(g + 0x21EC) * 0.5;
    if ((double)d2 > (double)k2) {
        const float v = st(rnd((double)e.rf(b + 0x1C) - rnd(half)));
        const float x = (0.0 > (double)v) ? 0.0f : v;
        e.wf(b + 0x1C, x);
        if (!(0.0f < x) && !(x != x)) {
            if (e.r8(b + 0x3C)) return 0;
            e.w32(b + 0x1C, ::game::exe::floatBits(0.0001f));                             // 1e-4 [CE3C68]
        }
    } else {
        const float v = st(rnd(rnd(half) + (double)e.rf(b + 0x1C)));
        e.wf(b + 0x1C, ((double)v > 1.0) ? 1.0f : v);
    }
    const u32 en = e.r32(b + 0x20);
    if (!e.r8(en + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, en, {});
    const u32 px = x87copy(e.r32(en + 0xFC)), py = x87copy(e.r32(en + 0x100)), pz = e.r32(en + 0x104);
    const u32 box = e.r32(e.r32(b + 0x20) + 0x538);
    const float hx = fbits(x87copy(e.r32(box + 0xA4))), hy = fbits(x87copy(e.r32(box + 0xAC)));
    const float hz = fbits(x87copy(e.r32(box + 0xA0)));
    const u32 mark = e.local_mark();
    const u32 bb = e.local(0x18);
    const float fx = fbits(px), fy = fbits(py), fz = fbits(pz);
    e.wf(bb + 0x0C, st(rnd((double)fx + hx)));
    e.wf(bb + 0x10, st(rnd((double)fy + hy)));
    e.wf(bb + 0x14, st(rnd((double)fz + hz)));
    e.wf(bb + 0x00, st(rnd((double)fx - hx)));
    e.wf(bb + 0x04, st(rnd((double)fy - hy)));
    e.wf(bb + 0x08, st(rnd((double)fz - hz)));
    const u32 r = call_i(e, ::game::exe::fn::scene::gameSees, e.r32(kGame), {bb});            // Game_IsAabbInView
    e.local_release(mark);
    return (r & 0xFF) ? 1u : 0u;
}

// ------------------------------------------------------------------ 004BBDD0 Game_ClipSegmentToWorldBounds (ret 0Ch)
// P = a0 start, Q = a1 end (clipped in place to X [711C, 7128] / Z [7130, 7124], 1 unit inside), OUT = a2 =
// Q + 3000 / max(min(|n.x|, |n.z|), 0.02) * n, n = normalize(Q - P) (y = 0). Returns al = clipped.
template <class E>
u32 game_clip_segment_4bbdd0(E& e, u32 g, u32 P, u32 Q, u32 OUT) {
    const u32 oqx = e.r32(Q), oqy = e.r32(Q + 4), oqz = e.r32(Q + 8);
    bool clip = false;
    const double qx = fbits(x87copy(oqx));
    const double minX = e.rf(g + 0x711C), maxX = e.rf(g + 0x7128);
    auto clip_z_by_t = [&](double t, double pz) {
        const float dz = st(rnd((double)e.rf(Q + 8) - pz));
        e.wf(Q + 8, st(rnd(pz + rnd(t * dz))));
    };
    if (minX > qx) {
        clip = true;
        const double px = fbits(x87copy(e.r32(P))), pz = fbits(x87copy(e.r32(P + 8)));
        const double t = rnd(rnd(px - minX) / rnd(px - qx));
        clip_z_by_t(t, pz);
        e.wf(Q, st(rnd(minX + 1.0)));
    } else if (qx > maxX) {
        clip = true;
        const double px = fbits(x87copy(e.r32(P))), pz = fbits(x87copy(e.r32(P + 8)));
        const double t = rnd(rnd(maxX - px) / rnd(qx - px));
        clip_z_by_t(t, pz);
        e.wf(Q, st(rnd(maxX - 1.0)));
    }
    const double qz = fbits(x87copy(e.r32(Q + 8)));
    const double A = e.rf(g + 0x7124), B = e.rf(g + 0x7130);
    auto clip_x_by_t = [&](double t, double px) {
        const float dx = st(rnd((double)e.rf(Q) - px));
        e.wf(Q, st(rnd(rnd(t * dx) + px)));
    };
    if (qz > A) {
        clip = true;
        const double pz = fbits(x87copy(e.r32(P + 8))), px = fbits(x87copy(e.r32(P)));
        const double t = rnd(rnd(A - pz) / rnd(qz - pz));
        clip_x_by_t(t, px);
        e.wf(Q + 8, st(rnd(A - 1.0)));
    } else if (B > qz) {
        clip = true;
        const double pz = fbits(x87copy(e.r32(P + 8))), px = fbits(x87copy(e.r32(P)));
        const double t = rnd(rnd(pz - B) / rnd(pz - qz));
        clip_x_by_t(t, px);
        e.wf(Q + 8, st(rnd(1.0 + B)));
    }
    if (!clip) return 0;
    const u32 mark = e.local_mark();
    const u32 d = e.local(0x0C), n = e.local(0x0C);
    float ddx = st(rnd((double)e.rf(Q) - (double)e.rf(P)));
    float ddz = st(rnd((double)e.rf(Q + 8) - (double)e.rf(P + 8)));
    const float ax = ((double)ddx > 0.0) ? ddx : neg0_sub(ddx);
    bool restore = 1.0f > ax;
    if (!restore) {
        const float az = (ddz > 0.0f) ? ddz : neg0_sub(ddz);
        restore = 1.0f > az;
    }
    if (restore) {
        e.w32(Q, oqx);
        e.w32(Q + 8, oqz);
        ddx = st(rnd((double)fbits(oqx) - (double)e.rf(P)));
        ddz = st(rnd((double)fbits(oqz) - (double)e.rf(P + 8)));
    }
    e.wf(d, ddx);
    e.w32(d + 4, 0);
    e.wf(d + 8, ddz);
    const u32 r = e.call(::game::exe::fn::other::BSP_Vector3f_Normalize, n, nullptr, 0, RET_EAX, d).eax;     // Vector3f_Normalize(ecx out, edx in) -> out
    const float nx = e.rf(r), ny = e.rf(r + 4), nz = e.rf(r + 8);
    const float anz = (nz > 0.0f) ? nz : neg0_sub(nz);
    const float anx = (nx > 0.0f) ? nx : neg0_sub(nx);
    float m = ((double)anz > (double)anx) ? anx : anz;
    if (0.019999999552965164 > (double)m) m = fbits(e.r32(::game::exe::var::rdata::rdata_CE746C));
    const double s = fbits(x87copy(bitsf(st(rnd(3000.0 / (double)m)))));
    const float ox = st(rnd((double)nx * s)), oy = st(rnd(s * (double)ny)), oz = st(rnd(s * (double)nz));
    const float rx = st(rnd((double)e.rf(Q) + ox));
    const float ry = st(rnd((double)fbits(oqy) + oy));
    const float rz = st(rnd((double)e.rf(Q + 8) + oz));
    e.w32(OUT, x87copy(bitsf(rx)));
    e.w32(OUT + 4, x87copy(bitsf(ry)));
    e.w32(OUT + 8, x87copy(bitsf(rz)));
    e.local_release(mark);
    return 1;
}

// ------------------------------------------------------------------ world border zones (4 std::list at this+7134h, 12 bytes
// each: +4 head, +8 size; record: +0 width, +4 id, +8 zone, +0C index, +10..+3C 4 corners (x, y, z), +40 offset)
inline double crt_sqrt(double v) { return std::sqrt(v); }   // 0xBF7030 _CIsqrt (ST0 in/out): correctly rounded, the
                                                             // FSTP dword after it makes x87/SSE2 paths identical
template <class E>
inline u32 border_list(E&, u32 s, u32 z) { return s + (z * 3u + 0x1C4Du) * 4u; }

// 004C71C0 World_LayoutBorderZoneRecords (ret 0, tail call Traffic_RefreshCurrentLayersIfSet 0x49F260)
template <class E>
void border_layout_4c71c0(E& e, u32 s) {
    const double D = 50.0, K = 1000.0;
    for (u32 z = 0; z < 4; ++z) {
        const u32 L = border_list(e, s, z);
        u32 it = e.r32(e.r32(L + 4));
        float acc = 0.0f;
        const u32 head = e.r32(L + 4);
        for (u32 k = 0;; ++k) {
            if (it == head) break;
            if (it == e.r32(L + 4)) invalid_param(e);
            const u32 rec = e.r32(it + 8);
            e.w32(rec + 8, z);
            e.w32(rec + 0x0C, k);
            e.wf(rec + 0x40, acc);
            if (k == e.r32(L + 8) - 1u) {
                const double span = call_d(e, ::game::exe::fn::scene::Game_GetMapBoxSpan, s, {z});      // Game_GetMapBoxSpan (ST0)
                e.wf(rec, st(rnd(span - (double)acc)));
            }
            if (z == 0 || z == 2) {
                const float zb = fbits(e.r32(s + (z == 0 ? 0x7124u : 0x7130u)));
                const double sg = z == 0 ? 1.0 : -1.0;
                e.wf(rec + 0x10, st(rnd(rnd((double)e.rf(s + 0x711C) + acc) + D)));
                e.wf(rec + 0x1C, st(rnd(rnd((double)e.rf(s + 0x711C) + acc) + D)));
                const double w = fbits(x87copy(e.r32(rec)));
                e.wf(rec + 0x28, st(rnd(rnd(rnd((double)e.rf(s + 0x711C) + acc) + w) - D)));
                e.wf(rec + 0x34, st(rnd(rnd(w + rnd((double)e.rf(s + 0x711C) + acc)) - D)));
                if (k == 0) e.wf(rec + 0x10, st(rnd((double)e.rf(rec + 0x10) - K)));
                if (k == e.r32(L + 8) - 1u) e.wf(rec + 0x34, st(rnd((double)e.rf(rec + 0x34) + K)));
                const float v1 = st(rnd(rnd(950.0 * sg) + zb));
                e.wf(rec + 0x18, v1);
                const float v2 = st(rnd((double)zb + rnd(sg * D)));
                e.wf(rec + 0x24, v2);
                e.wf(rec + 0x30, v2);
                e.wf(rec + 0x3C, v1);
            } else {
                const float xb = fbits(e.r32(s + (z == 1 ? 0x7128u : 0x711Cu)));
                const double sg = z == 1 ? 1.0 : -1.0;
                const float v1 = st(rnd(rnd(950.0 * sg) + xb));
                e.wf(rec + 0x10, v1);
                const float v2 = st(rnd((double)xb + rnd(sg * D)));
                e.wf(rec + 0x1C, v2);
                e.wf(rec + 0x28, v2);
                e.wf(rec + 0x34, v1);
                e.wf(rec + 0x18, st(rnd(rnd((double)e.rf(s + 0x7124) - acc) - D)));
                e.wf(rec + 0x24, st(rnd(rnd((double)e.rf(s + 0x7124) - acc) - D)));
                const double w = fbits(x87copy(e.r32(rec)));
                e.wf(rec + 0x30, st(rnd(rnd(rnd((double)e.rf(s + 0x7124) - acc) - w) + D)));
                e.wf(rec + 0x3C, st(rnd(rnd(rnd((double)e.rf(s + 0x7124) - acc) - w) + D)));
                if (k == 0) e.wf(rec + 0x18, st(rnd((double)e.rf(rec + 0x18) + K)));
                if (k == e.r32(L + 8) - 1u) e.wf(rec + 0x3C, st(rnd((double)e.rf(rec + 0x3C) - K)));
            }
            acc = st(rnd((double)acc + e.rf(rec)));
            if (it == e.r32(L + 4)) invalid_param(e);
            it = e.r32(it);
        }
    }
    const u32 t = e.r32(s + 0x21D0);
    if (t) call_v(e, ::game::exe::fn::scene::Traffic_RefreshCurrentLayersIfSet, t, {});
}

// 004C74C0 World_BorderZoneAtPoint(point, out iterator {list, node}) (ret 8). memreview: a point as far out to one side as to the other
// (the diagonal of a corner) belongs to the first of them; for a point inside the map the exe took the POINT POINTER for the number of
// the side: it gets the side it is nearest to.
template <class E>
void border_zone_at_4c74c0(E& e, u32 s, u32 p, u32 out) {
    const float pz = fbits(x87copy(e.r32(p + 8)));
    const float a = st(rnd((double)pz - e.rf(s + 0x7124)));
    const float b = st(rnd((double)e.rf(s + 0x7130) - pz));
    const float px = fbits(x87copy(e.r32(p)));
    const float c = st(rnd((double)px - e.rf(s + 0x7128)));
    const float d = st(rnd((double)e.rf(s + 0x711C) - px));
    u32 z;
    if (a > 0.0f && a > c && a > d) z = 0;
    else if (b > 0.0f && b > c && b > d) z = 2;
    else if (c > 0.0f && c > a && c > b) z = 1;
    else if (d > 0.0f && d > a && d > b) z = 3;
    else {
        const float most = std::max({a, b, c, d});
        z = a == most ? 0 : b == most ? 2 : c == most ? 1 : 3;
    }
    const u32 L = border_list(e, s, z);
    const u32 it = e.r32(e.r32(L + 4));
    e.w32(out, L);
    e.w32(out + 4, it);
    if (it == e.r32(L + 4)) invalid_param(e);
    u32 nx = e.r32(it);
    float T = (z == 0 || z == 2) ? st(rnd((double)e.rf(p) - e.rf(s + 0x711C)))
                                 : st(rnd((double)e.rf(s + 0x7124) - e.rf(p + 8)));
    for (;;) {
        if (e.r32(out) == 0) invalid_param(e);
        if (e.r32(out + 4) == e.r32(e.r32(out) + 4)) invalid_param(e);
        T = st(rnd((double)T - e.rf(e.r32(e.r32(out + 4) + 8))));
        if (0.0f > T) return;
        if (nx == e.r32(L + 4)) return;
        if (e.r32(out) == 0) invalid_param(e);
        if (e.r32(out + 4) == e.r32(e.r32(out) + 4)) invalid_param(e);
        e.w32(out + 4, e.r32(e.r32(out + 4)));
        if (nx == e.r32(L + 4)) invalid_param(e);
        nx = e.r32(nx);
    }
}

// 004C7730 World_FindClosestBorderZone(point, id filter, out pos, out dir) (ret 10h) -> record. Filter >= 0 and nothing
// found: retries with -1 unless the filter was 0 or 1 (the exe loops forever when there is no record at all).
template <class E>
u32 border_find_closest_4c7730(E& e, u32 s, u32 p, u32 filt, u32 opos, u32 odir) {
    i32 f = (i32)filt;
    for (;;) {
        float best = fbits(0x501502F9);                               // 1e10 [CE4970]
        u32 brec = 0;
        float bpx = 0, bpz = 0, bdx = 0, bdz = 0;
        for (u32 z = 0; z < 4; ++z) {
            const u32 L = border_list(e, s, z);
            u32 it = e.r32(e.r32(L + 4));
            for (;;) {
                if (it == e.r32(L + 4)) break;
                if (it == e.r32(L + 4)) invalid_param(e);
                const u32 rec = e.r32(it + 8);
                if (!(f >= 0 && e.r32(rec + 4) != (u32)f)) {
                    float cx, cz, dx, dz;
                    if (z == 1 || z == 3) {
                        const float r24 = fbits(x87copy(e.r32(rec + 0x24))), r30 = fbits(x87copy(e.r32(rec + 0x30)));
                        const float lo = (r30 > r24) ? r24 : r30, hi = (r24 > r30) ? r24 : r30;
                        const float q = fbits(x87copy(e.r32(p + 8)));
                        cx = fbits(e.r32(rec + 0x1C));
                        cz = (lo > q) ? lo : ((q > hi) ? hi : q);
                        dx = fbits(z == 3 ? ::game::exe::floatBits(-1.0f) : 0x3F800000u);
                        dz = 0.0f;
                    } else {
                        const float r1c = fbits(x87copy(e.r32(rec + 0x1C))), r28 = fbits(x87copy(e.r32(rec + 0x28)));
                        const float lo = (r28 > r1c) ? r1c : r28, hi = (r1c > r28) ? r1c : r28;
                        const float q = fbits(x87copy(e.r32(p)));
                        cx = (lo > q) ? lo : ((q > hi) ? hi : q);
                        cz = fbits(e.r32(rec + 0x24));
                        dx = 0.0f;
                        dz = fbits(z == 0 ? 0x3F800000u : ::game::exe::floatBits(-1.0f));
                    }
                    const double qx = fbits(x87copy(e.r32(p))), qz = fbits(x87copy(e.r32(p + 8)));
                    const float ddx = st(rnd(qx - cx)), ddz = st(rnd(qz - cz));
                    const float s2 = st(rnd(rnd((double)ddz * ddz) + rnd((double)ddx * ddx)));
                    const float dist = ((double)s2 > 1e-10) ? st(crt_sqrt(s2)) : 0.0f;
                    if (best > dist) {
                        best = dist;
                        bpx = cx; bpz = cz; bdx = dx; bdz = dz;
                        brec = rec;
                    }
                }
                if (it == e.r32(L + 4)) invalid_param(e);
                it = e.r32(it);
            }
        }
        if (!brec) {
            if (f == 0 || f == 1 || f == -1) return 0;                    // memreview: -1 = every side was searched: the map has no way out
            f = -1;
            continue;
        }
        if (opos) {
            e.w32(opos + 4, e.r32(p + 4));
            e.wf(opos, bpx);
            e.wf(opos + 8, bpz);
        }
        if (odir) {
            e.wf(odir, bdx);
            e.w32(odir + 4, 0);
            e.wf(odir + 8, bdz);
        }
        return brec;
    }
}

// 004C7AA0 World_GetBorderZoneApproach(out, point, scale, filter) (ret 10h) -> out:
// {record, dir(3), base = pos - scale * normalize(dir), normalize(2 * dir + normalize(center(record) - base) [y = 0])}
template <class E>
u32 border_approach_4c7aa0(E& e, u32 s, u32 out, u32 p, u32 scale, u32 filt) {
    const u32 mark = e.local_mark();
    const u32 pos = e.local(12), dir = e.local(12), tmp = e.local(12);
    const u32 rec = call_i(e, ::game::exe::fn::planes::nearestExit, s, {p, filt, pos, dir});    // World_FindClosestBorderZone
    if (!rec) {
        e.w32(out, 0);
        e.local_release(mark);
        return out;
    }
    const u32 n = e.call(::game::exe::fn::other::BSP_Vector3f_Normalize, tmp, nullptr, 0, RET_EAX, dir).eax;   // Vector3f_Normalize(ecx out, edx in)
    const double sc = fbits(scale);
    const float a0 = st(rnd((double)e.rf(n) * sc)), a1 = st(rnd((double)e.rf(n + 4) * sc));
    const float a2 = st(rnd(sc * (double)e.rf(n + 8)));
    const float bx = st(rnd((double)e.rf(pos) - a0)), by = st(rnd((double)e.rf(pos + 4) - a1));
    const float bz = st(rnd((double)e.rf(pos + 8) - a2));
    auto cp = [&](u32 off) { return (double)fbits(x87copy(e.r32(rec + off))); };
    float sx = st(rnd(cp(0x10) + 0.0)), sz = st(rnd(cp(0x18) + 0.0));
    sx = st(rnd(cp(0x1C) + sx)); sz = st(rnd(cp(0x24) + sz));
    sx = st(rnd(cp(0x28) + sx)); sz = st(rnd(cp(0x30) + sz));
    sx = st(rnd(cp(0x34) + sx)); sz = st(rnd(cp(0x3C) + sz));
    const float cx = st(rnd((double)sx * 0.25)), cz = st(rnd(0.25 * (double)sz));
    const float ux = st(rnd((double)cx - bx)), uz = st(rnd((double)cz - bz));
    const float T = st(rnd((double)ux * ux)), U = st(rnd((double)uz * uz));
    const float l2 = st(rnd(rnd((double)T + 0.0) + U));
    const float len = st(crt_sqrt(l2));
    const float inv = (len > 0.0f) ? st(rnd(1.0 / (double)len)) : 0.0f;
    const float vx = st(rnd((double)ux * inv)), vy = st(rnd(0.0 * (double)inv)), vz = st(rnd((double)inv * uz));
    const double dx = e.rf(dir), dy = e.rf(dir + 4), dz = e.rf(dir + 8);
    const float w0 = st(rnd(dx * 2.0)), w1 = st(rnd(dy * 2.0)), w2 = st(rnd(2.0 * dz));
    const float wx = st(rnd((double)w0 + vx)), wy = st(rnd((double)w1 + vy)), wz = st(rnd((double)w2 + vz));
    const float l2b = st(rnd(rnd((double)st(rnd((double)wy * wy)) + st(rnd((double)wx * wx))) + st(rnd((double)wz * wz))));
    const float lenb = st(crt_sqrt(l2b));
    const float invb = (lenb > 0.0f) ? st(rnd(1.0 / (double)lenb)) : 0.0f;
    const float rx = st(rnd((double)wx * invb)), ry = st(rnd((double)wy * invb)), rz = st(rnd((double)invb * wz));
    e.w32(out + 4, e.r32(dir));
    e.w32(out + 8, e.r32(dir + 4));
    e.w32(out + 0x0C, e.r32(dir + 8));
    e.wf(out + 0x10, bx);
    e.wf(out + 0x14, by);
    e.wf(out + 0x18, bz);
    e.wf(out + 0x1C, rx);
    e.w32(out, rec);
    e.wf(out + 0x20, ry);
    e.w32(out + 0x24, x87copy(bitsf(rz)));
    e.local_release(mark);
    return out;
}
// ------------------------------------------------------------------ NetEntityCreateMessage (bit stream, field layout +10..+10C)
// FLT_MAX [D7A248] is pushed as the range of every numeric float (FLD/FSTP of a finite constant: exact).
constexpr u32 kFltMax = 0x7F7FFFFF;

// 00765000 NetEntityCreateMessage_Write(BitCursor*) (ret 4)
template <class E>
void netcreate_write_765000(E& e, u32 m, u32 cur) {
    auto bb = [&](u32 v, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteByteBits, cur, {v, n}); };        // WriteByteBits
    auto wb = [&](u32 v, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteWordBits, cur, {v, n}); };        // WriteWordBits
    auto sw = [&](u32 v, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteSignedWordBits, cur, {v, n}); };        // WriteSignedWordBits
    auto ud = [&](u32 v, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, cur, {v, n}); };        // WriteUnsignedDwordBits
    auto sd = [&](u32 v, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, cur, {v, n}); };        // WriteSignedDwordBits
    auto bo = [&](u32 v) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteBoolean, cur, {v}); };                  // WriteBoolean
    auto fa = [&](u32 p) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, cur, {p, 3, 0, 1, kFltMax, 0x20}); };   // WriteNumericFloatArray
    auto nf = [&](u32 a) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, cur, {x87copy(e.r32(a)), 0, 1, kFltMax, 0x20}); };  // WriteNumericFloat
    bb(e.r8(m + 0x10), 8);
    wb(e.r16(m + 0x18), 0x0C);
    bo(e.r8(m + 0x1A));
    wb(e.r16(m + 0x1C), 0x0C);
    sw(e.r16(m + 0x1E), 0x0A);
    wb(e.r16(m + 0x20), 0x0D);
    fa(m + 0x24);
    fa(m + 0x30);
    bo(e.r8(m + 0x3C));
    ud(e.r32(m + 0x40), 0x10);
    bo(e.r8(m + 0x44));
    if (e.r8(m + 0x44)) {
        const u32 v = m + 0x48;
        const u32 beg = e.r32(m + 0x4C);
        sw(beg ? (u32)((i32)(e.r32(v + 8) - beg) >> 3) : 0u, 0x10);
        u32 it = e.r32(v + 4);
        if (it > e.r32(v + 8)) invalid_param(e);
        for (;;) {
            const u32 end = e.r32(m + 0x50);
            if (e.r32(m + 0x4C) > end) invalid_param(e);
            if (it == end) break;
            if (!(it < e.r32(v + 8))) invalid_param(e);
            nf(it);
            if (!(it < e.r32(v + 8))) invalid_param(e);
            nf(it + 4);
            if (!(it < e.r32(v + 8))) invalid_param(e);
            it += 8;
        }
    }
    ud(e.r32(m + 0x58), 2);
    ud(e.r32(m + 0x5C) + 1, 4);
    bo(e.r8(m + 0x60));
    if (e.r8(m + 0x60)) ud(e.r32(m + 0x64), 7);
    else for (u32 i = 0; i < 9; ++i) ud(e.r32(m + 0x64 + 4 * i), 7);
    bo(e.r8(m + 0x88));
    if (e.r8(m + 0x88)) for (u32 i = 0; i < 9; ++i) sd(e.r32(m + 0x8C + 4 * i), 7);
    ud(e.r32(m + 0xB0), 4);
    bo(e.r8(m + 0xB4));
    if (e.r8(m + 0xB4)) ud(e.r32(m + 0xB8), 3);
    bo(e.r8(m + 0xBC));
    if (e.r8(m + 0xBC)) call_v(e, ::game::exe::fn::other::BSP_BitCursor_WriteByteLengthString, cur, {e.r32(m + 0xC0)});       // WriteByteLengthString
    bb(e.r8(m + 0xC4), 4);
    bo(e.r8(m + 0xC5));
    if (e.r8(m + 0xC5)) {
        bb(e.r8(m + 0xCA), 8);
        bb(e.r8(m + 0xCB), 8);
        wb(e.r16(m + 0xC8), 0x0C);
        bo(e.r8(m + 0xC6));
        if (!e.r8(m + 0xC6)) {
            if (e.r8(m + 0xCA) == 0x18) {
                fa(m + 0xCC);
            } else {
                for (u32 i = 0; i < 4; ++i) {
                    nf(m + 0xD8 + 4 * i);
                    nf(m + 0xEC + 4 * i);
                }
            }
        }
    }
    bo(e.r8(m + 0x100));
    if (e.r8(m + 0x100)) nf(m + 0x104);
    nf(m + 0x108);
    ud(e.r32(m + 0x10C), 4);
}

// 00767E30 NetEntityCreateMessage_Read(stream) (ret 4): cursor = stream + 4
template <class E>
void netcreate_read_767e30(E& e, u32 m, u32 stream) {
    const u32 cur = stream + 4;
    auto ub = [&](u32 p, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, cur, {p, n}); };        // ReadUnsignedByte
    auto wb = [&](u32 p, u32 n) { call_v(e, ::game::exe::fn::reader::bits, cur, {p, n}); };        // ReadWordBits
    auto uw = [&](u32 p, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedWord, cur, {p, n}); };        // ReadUnsignedWord
    auto ud = [&](u32 p, u32 n) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, cur, {p, n}); };        // ReadUnsignedDword
    auto sd = [&](u32 p, u32 n) { call_v(e, ::game::exe::fn::reader::word, cur, {p, n}); };        // ReadSignedDword
    auto bo = [&](u32 p) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadBoolean, cur, {p}); };                  // ReadBoolean
    auto fa = [&](u32 p) { call_v(e, ::game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, cur, {p, 3, 0, 1, kFltMax, 0x20}); };   // ReadNumericFloatArray
    auto nf = [&](u32 p) { call_v(e, ::game::exe::fn::reader::float32, cur, {p, 0, 1, kFltMax, 0x20}); };      // ReadNumericFloat
    ub(m + 0x10, 8);
    wb(m + 0x18, 0x0C);
    bo(m + 0x1A);
    wb(m + 0x1C, 0x0C);
    uw(m + 0x1E, 0x0A);
    wb(m + 0x20, 0x0D);
    fa(m + 0x24);
    fa(m + 0x30);
    bo(m + 0x3C);
    ud(m + 0x40, 0x10);
    bo(m + 0x44);
    if (e.r8(m + 0x44)) {
        const u32 mark = e.local_mark();
        const u32 w = e.local(4);
        uw(w, 0x10);
        const u32 v = m + 0x48;
        call_v(e, ::game::exe::fn::network::function_766E30, v, {(u32)e.r16(w), 0, 0});                       // vector<float2>::resize
        e.local_release(mark);
        u32 it = e.r32(v + 4);
        if (it > e.r32(v + 8)) invalid_param(e);
        for (;;) {
            const u32 end = e.r32(v + 8);
            if (e.r32(v + 4) > end) invalid_param(e);
            if (it == end) break;
            if (!(it < e.r32(v + 8))) invalid_param(e);
            nf(it);
            if (!(it < e.r32(v + 8))) invalid_param(e);
            nf(it + 4);
            if (!(it < e.r32(v + 8))) invalid_param(e);
            it += 8;
        }
    }
    ud(m + 0x58, 2);
    ud(m + 0x5C, 4);
    e.w32(m + 0x5C, e.r32(m + 0x5C) - 1u);
    bo(m + 0x60);
    if (e.r8(m + 0x60)) {
        ud(m + 0x64, 7);
        for (u32 o = 0x68; o <= 0x84; o += 4) e.w32(m + o, e.r32(m + 0x64));
    } else {
        for (u32 i = 0; i < 9; ++i) ud(m + 0x64 + 4 * i, 7);
    }
    bo(m + 0x88);
    if (e.r8(m + 0x88)) for (u32 i = 0; i < 9; ++i) sd(m + 0x8C + 4 * i, 7);
    ud(m + 0xB0, 4);
    bo(m + 0xB4);
    if (e.r8(m + 0xB4)) ud(m + 0xB8, 3);
    bo(m + 0xBC);
    if (e.r8(m + 0xBC)) call_v(e, ::game::exe::fn::other::BSP_BitCursor_AllocateByteLengthString, cur, {m + 0xC0});               // AllocateByteLengthString
    ub(m + 0xC4, 4);
    bo(m + 0xC5);
    if (e.r8(m + 0xC5)) {
        ub(m + 0xCA, 8);
        ub(m + 0xCB, 8);
        wb(m + 0xC8, 0x0C);
        bo(m + 0xC6);
        if (!e.r8(m + 0xC6)) {
            if (e.r8(m + 0xCA) == 0x18) {
                fa(m + 0xCC);
            } else {
                for (u32 i = 0; i < 4; ++i) {
                    nf(m + 0xD8 + 4 * i);
                    nf(m + 0xEC + 4 * i);
                }
            }
        }
    }
    bo(m + 0x100);
    if (e.r8(m + 0x100)) nf(m + 0x104);
    nf(m + 0x108);
    ud(m + 0x10C, 4);
}
// ------------------------------------------------------------------ 004D8CD0 Game_RecordActionDeadlines (ret 0)
// For 16 input actions (InputManager+4 record at +off: +28 enabled, +24 value > 0, not (+20 and +1C > 0)):
// map<int,float> [E18A7C][id] = game+64C + 0.4 (double 0.40000000596046448).
template <class E>
void game_record_action_deadlines_4d8cd0(E& e, u32 s) {
    static const u32 kAct[16][2] = {{0xDE0, 0x4A}, {0xE10, 0x4B}, {0xEA0, 0x4E}, {0xED0, 0x4F}, {0xF00, 0x50},
                                    {0xF30, 0x51}, {0xF60, 0x52}, {0xF90, 0x53}, {0xFC0, 0x54}, {0xFF0, 0x55},
                                    {0xD20, 0x46}, {0xD50, 0x47}, {0xE40, 0x4C}, {0xE70, 0x4D}, {0x1050, 0x57},
                                    {0x1080, 0x58}};
    for (const auto& a : kAct) {
        const u32 r = e.r32(call_i(e, ::game::exe::fn::input::get, 0, {}) + 4) + a[0];    // InputManager_GetSingleton
        if (!e.r8(r + 0x28)) continue;
        if (!(e.rf(r + 0x24) > 0.0f)) continue;
        if (e.r8(r + 0x20) && e.rf(r + 0x1C) > 0.0f) continue;
        const float v = st(rnd((double)e.rf(s + 0x64C) + 0.40000000596046448));
        const u32 mark = e.local_mark();
        const u32 key = e.local(4);
        e.w32(key, a[1]);
        const u32 p = call_i(e, ::game::exe::fn::shared::fn_4D6900, ::game::exe::var::data::nextRepeatTimes, {key});           // map<int,float>::operator[]
        e.local_release(mark);
        e.wf(p, v);
    }
}
// ------------------------------------------------------------------ 004E4A40 Game_OnMove(dt) (ret 4)
// Main per-frame update of the game object (RunFrame 0x737A50 is the only caller). Children stay in the exe; ported
// children with a game_world site (4CA2F0, 4E4430, 4C6B20, 4D3ED0, 4D8CD0, 481640, 903670, 4C40F0) are reached through
// their exe address (their own hook runs when installed). The SEH frame of the exe (state = static-init string locals)
// is not rebuilt (no child throws in the game). dt: the exe passes the ADDRESS of its stack argument to
// Game_ScaleFrameDelta 0x4C6E30, which rewrites it; the port keeps it in a local with the same role.
template <class E>
void game_on_move_4e4a40(E& e, u32 s, u32 dt0) {
    const u32 mark = e.local_mark();
    const u32 dtp = e.local(4), it = e.local(8), out = e.local(8), str = e.local(8), key = e.local(4), flag = e.local(4);
    e.w32(dtp, dt0);
    auto DT = [&]() { return x87copy(e.r32(dtp)); };
    auto GUI = [&]() { return call_i(e, ::game::exe::fn::gui::managerOf, 0, {}); };                 // GuiManager_GetOrCreate
    auto UI = [&]() { return call_i(e, ::game::exe::fn::mission::promptScreen, 0, {}); };                  // MenuPromptScreen_GetSingleton
    auto IM = [&]() { return call_i(e, ::game::exe::fn::input::get, 0, {}); };                  // InputManager_GetSingleton
    auto PROF = [&]() { return call_i(e, ::game::exe::fn::other::BSP_Profiler_GetInstance, 0, {}); };                // Profiler_GetInstance
    auto static_name = [&](u32 bit, u32 text, u32 slot) {                    // function-static string (init once)
        if (e.r8(::game::exe::var::data::data_E18B58) & bit) return;
        e.w32(::game::exe::var::data::data_E18B58, e.r32(::game::exe::var::data::data_E18B58) | bit);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {text});                                     // NativeString_Assign
        const u32 data = e.r32(str + 4);
        e.w32(slot, 0);
        if (data) {
            const u32 n = e.r32(str) + 1;
            const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, data, {});                   // SizedStoragePool_GetSingleton
            call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {data, n, 1});                         // ReturnBlock
        }
    };
    auto retention = [&]() {                                                  // 1st frame: release render retention
        if (e.r32(s + 0x34) != 0) return true;
        const u32 rq = call_i(e, ::game::exe::fn::render::commandQueue, 0, {});
        if (call_i(e, ::game::exe::fn::render::BSP_RenderCommandQueue_GetRetentionControl, rq, {}) != 0) return false;
        const u32 c = e.r32(::game::exe::var::mission::renderer);
        call_v(e, vfn(e, c, 0x0C), c, {});
        e.w32(s + 0x34, 1);
        return true;
    };
    auto finish = [&]() { e.local_release(mark); };

    call_v(e, ::game::exe::fn::other::BSP_Game_RunConsoleCommandQueue, s, {});                                              // Game_RunConsoleCommandQueue
    call_v(e, ::game::exe::fn::input::update, IM(), {DT()});                                        // InputManager_Update
    call_v(e, ::game::exe::fn::other::BSP_Game_ProcessWindowCloseRequest, s, {});                                              // Game_ProcessWindowCloseRequest
    // audio listener handle, once
    if (e.r32(::game::exe::var::shipUnit::controlledUnit) == 0 && e.r32(::game::exe::var::playerObject) != 0) {
        u32 c = e.r32(::game::exe::var::playerObject), ed = 0;
        bool ok = true;
        if (call_i(e, vfn(e, c, 0x5C), c, {5}) & 0xFF) {
            ed = e.r32(::game::exe::var::playerObject);
        } else {
            c = e.r32(::game::exe::var::playerObject);
            if (call_i(e, vfn(e, c, 0x5C), c, {0x18}) & 0xFF) ed = e.r32(e.r32(::game::exe::var::playerObject) + 0x3D0);
            else ok = false;
        }
        if (ok && ed) {
            if ((call_i(e, vfn(e, ed, 0x5C), ed, {0x0F}) & 0xFF) || (call_i(e, vfn(e, ed, 0x5C), ed, {0x18}) & 0xFF)) {
                if (!e.r8(ed + 0x5D)) {
                    const u32 h = call_i(e, vfn(e, ed, 0x18), ed, {});
                    e.w32(::game::exe::var::shipUnit::controlledUnit, h);
                    call_v(e, ::game::exe::fn::mission::setListener, e.r32(::game::exe::var::ship::updateSubmarine), {h});              // RenderResources_SetListenerHandle
                }
            }
        }
    }
    if (e.r8(s + 0x634) && (i32)e.r32(s + 0x5D4) < 0x0A) call_v(e, ::game::exe::fn::session::setCinematic, s, {0, 0, 1});   // Game_SetCinematicMode
    {
        u32 c = e.r32(::game::exe::var::menu::destroyAttractValue);
        if (c) {
            call_v(e, ::game::exe::fn::menu::Game_UpdateBlockingScreen, c, {DT()});                                   // Game_UpdateBlockingScreen
            c = e.r32(::game::exe::var::menu::destroyAttractValue);
            if (e.r8(c + 0x3C) && (call_i(e, ::game::exe::fn::render::BSP_Game_TryBeginRenderFrame, s, {}) & 0xFF)) {    // Game_TryBeginRenderFrame
                call_v(e, ::game::exe::fn::hud::BSP_GuiManager_Update, GUI(), {DT(), 0});                        // GuiManager_Update
                call_v(e, ::game::exe::fn::render::BSP_Game_Render, s, {});                                  // Game_Render
                call_v(e, ::game::exe::fn::render::BSP_Game_FinishRenderFrame, s, {});                                  // Game_FinishRenderFrame
                return finish();
            }
        }
    }
    call_v(e, ::game::exe::fn::network::BSP_Game_PollPlatformSessionEvents, s, {});                                              // Game_PollPlatformSessionEvents
    u32 stt = e.r32(s + 0x5D4);
    if (stt == 1 || stt == 2 || stt == 4) {
        if (retention()) {
            stt = e.r32(s + 0x5D4);
            if (stt == 1) {
                call_v(e, ::game::exe::fn::mission::LogoSequence_PollSkip, e.r32(::game::exe::var::menu::logoMovieDoneValue), {});                   // LogoSequence_PollSkip
            } else if (stt == 2) {
                u32 c = e.r32(::game::exe::var::menu::title);
                if (!c) {
                    call_v(e, ::game::exe::fn::other::BSP_Game_ResetToTitle, s, {});                              // Game_ResetToTitle
                    c = e.r32(::game::exe::var::menu::title);
                }
                if (c) call_v(e, ::game::exe::fn::other::BSP_TitleScreen_Update, c, {DT()});                       // TitleScreen_Update
                if (e.r8(e.r32(::game::exe::var::users) + 0x3E8)) {
                    call_v(e, ::game::exe::fn::hud::BSP_GuiManager_SetPointerVisible, GUI(), {0});                         // GuiManager_SetPointerVisible
                    call_v(e, ::game::exe::fn::guiManager::setEnabled, GUI(), {0});                         // GuiManager_SetEnabled
                } else {
                    call_v(e, ::game::exe::fn::guiManager::setEnabled, GUI(), {1});
                    if (e.r8(UI() + 5)) {
                        if (e.r8(UI() + 4)) {
                            const u32 v = x87copy(e.r32(s + 0x21F0));
                            call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Update, UI(), {v});                  // FrontEndScreen_Update
                        } else {
                            call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Close, UI(), {});                   // FrontEndScreen_Close
                        }
                    }
                }
            }
            call_v(e, ::game::exe::fn::other::BSP_FrontEndScreens_Pump, 0, {DT()});                                  // FrontEndScreens_Pump
            call_v(e, ::game::exe::fn::hud::BSP_GuiManager_Update, GUI(), {DT(), 0});
            call_v(e, ::game::exe::fn::render::BSP_Game_Render, s, {});
            call_v(e, ::game::exe::fn::render::BSP_Game_FinishRenderFrame, s, {});
        }
        if (e.r32(e.r32(kGame) + 0x5E8) == 0) return finish();
    }
    retention();
    if (!e.r8(s + 0x5EC)) call_v(e, ::game::exe::fn::other::BSP_Game_DrainStateRequestQueue, s, {});                       // Game_DrainStateRequestQueue
    stt = e.r32(s + 0x5D4);
    if (stt == 1 || stt == 2 || stt == 4) return finish();
    const u32 dtOrig = e.r32(dtp);
    call_v(e, ::game::exe::fn::app::BSP_Game_ScaleFrameDelta, s, {dtp});                                           // Game_ScaleFrameDelta(&dt)
    oceansnap::AfterGameCall(2);                                             // [ocean] snap_early: game+64Ch is final
    {
        const float t = fbits(x87copy(e.r32(s + 0x21F0)));
        const u32 g = e.r32(::game::exe::var::timer);
        e.wf(g + 4, st(rnd((double)t + (double)e.rf(g + 4))));
    }
    call_v(e, ::game::exe::fn::other::BSP_Game_UpdateCutscenePlayback, s, {DT()});                                          // Game_UpdateCutscenePlayback
    if (e.r32(s + 0x5D4) == 0x0D) {
        const u32 c = e.r32(::game::exe::var::data::data_F88C20);
        call_v(e, vfn(e, c, 8), c, {x87copy(e.r32(s + 0x21F0))});
    }
    static_name(1, ::game::exe::var::text::GGame_OnMove, ::game::exe::var::data::data_E18B54);
    call_v(e, ::game::exe::fn::app::BSP_FrameStats_Accumulate, e.r32(s + 0x19C8), {});                             // FrameStats_Accumulate
    call_v(e, ::game::exe::fn::hud::BSP_Game_UpdatePresenceContext, s, {});                                              // Game_UpdatePresenceContext
    if (e.r32(s + 0x5D4) == 0x0D) {
        if (!e.r8(s + 0x1EE7)) {
            if ((call_i(e, ::game::exe::fn::script::BSP_NetworkSession_CountsMissionStart, s + 0x1EF0, {}) & 0xFF) && e.r32(s + 0x624) == 0)
                call_v(e, ::game::exe::fn::script::BSP_Game_AdjustMissionStartCounters, s, {1});                                 // Game_AdjustMissionStartCounters
            e.w8(s + 0x1EE7, 1);
        }
        if (!e.r8(s + 0x634)) {
            const u32 wm = e.r32(s + 0x21E0);
            if (wm) {
                const u32 v = e.r32(s + 0x21F0);
                if (fbits(v) > 0.0f) call_v(e, ::game::exe::fn::other::BSP_WarningManager_Update, wm, {x87copy(v)});  // WarningManager_Update
            }
            // reset the input actions of map<int,..> s+5B0 (key +0C)
            const u32 c1 = s + 0x5B0;
            e.w32(it, c1);
            e.w32(it + 4, e.r32(e.r32(s + 0x5B4)));
            for (;;) {
                const u32 cont = e.r32(it), node = e.r32(it + 4);
                const u32 head = e.r32(c1 + 4);
                if (cont == 0 || cont != c1) invalid_param(e);
                if (node == head) break;
                if (cont == 0) invalid_param(e);
                if (node == e.r32(cont + 4)) invalid_param(e);
                const u32 k = e.r32(node + 0x0C);
                call_v(e, ::game::exe::fn::camera::BSP_InputAction_Reset, k * 0x30 + e.r32(IM() + 4), {});      // InputAction_Reset
                call_v(e, ::game::exe::fn::other::STL_Tree_Inc_IntKey_N14_004b9f40, it, {});                                 // ++iterator
            }
            if (e.r32(s + 0x5C4) != 0) call_v(e, ::game::exe::fn::camera::BSP_InputAction_Reset, e.r32(IM() + 4) + 0x30, {});
            // forced actions map s+5BC (node +0C action, +10 value, +14 deadline, +18, +20 pressed)
            const u32 c2 = s + 0x5BC;
            e.w32(it, c2);
            e.w32(it + 4, e.r32(e.r32(s + 0x5C0)));
            for (;;) {
                const u32 cont = e.r32(it);
                const u32 head = e.r32(s + 0x5C0);
                if (cont == 0 || cont != c2) invalid_param(e);
                const u32 node = e.r32(it + 4);
                if (node == head) break;
                call_v(e, ::game::exe::fn::other::STL_Tree_Inc_IntKey_N28_004bf830, it, {});                                 // ++iterator
                if (cont == 0) invalid_param(e);
                if (node == e.r32(cont + 4)) invalid_param(e);
                const u32 act = e.r32(node + 0x0C);
                if (node == e.r32(cont + 4)) invalid_param(e);
                const u32 v = x87copy(e.r32(node + 0x10));
                if (!e.r8(node + 0x20)) {
                    call_v(e, ::game::exe::fn::camera_and_input::InputAction_ForcePressed, e.r32(IM() + 4) + act * 0x30, {v, node + 0x18});   // InputAction_ForcePressed
                    e.w8(node + 0x20, 1);
                } else {
                    call_v(e, ::game::exe::fn::camera_and_input::InputAction_ForceHeld, e.r32(IM() + 4) + act * 0x30, {v});              // InputAction_ForceHeld
                }
                if (!((double)e.rf(::game::exe::var::gameTime) < (double)e.rf(node + 0x14)) &&
                    !(e.rf(::game::exe::var::gameTime) != e.rf(::game::exe::var::gameTime) || e.rf(node + 0x14) != e.rf(node + 0x14)))
                    call_v(e, ::game::exe::fn::other::STL_Tree_EraseIter_IntKey_N28_004d11d0, c2, {out, cont, node});              // erase(node)
            }
        }
    }
    call_v(e, ::game::exe::fn::other::BSP_Game_RecordActionDeadlines, s, {});                                              // Game_RecordActionDeadlines
    e.w32(s + 0x648, e.r32(s + 0x648) + 1);
    if (!(e.r32(s + 0x5D4) == 0x0D && (i32)e.r32(::game::exe::var::stepNumber) > 0 && e.rf(s + 0x21F0) > 0.0f))
        call_v(e, ::game::exe::fn::network::Multiplayer_Tick, e.r32(kGame) + 0x1EF0, {x87copy(dtOrig)});    // Multiplayer_Tick
    if (e.r32(s + 0x5D4) == 0x0C) call_v(e, ::game::exe::fn::other::BSP_Game_UpdateDeviceWaitScreen, s, {});               // Game_UpdateDeviceWaitScreen
    if (e.r32(s + 0x5D4) == 0x11) {
        const bool busy = e.r8(s + 0x7184) != 0;
        e.w8(s + 0x5EC, 1);
        if (!busy) {
            const u32 n = e.r32(s + 0x5E8);
            e.w8(s + 0x5EC, 0);
            if (n == 0) {
                e.w32(key, 4);
                call_v(e, ::game::exe::fn::mission::addState, s + 0x5D8, {key});                       // Game_EnqueueStateRequest(4)
                e.w32(::game::exe::var::data::data_E198B0, e.r8(s + 0x1EE1) == 0 ? 1u : 0u);
            }
        }
    }
    call_v(e, ::game::exe::fn::other::BSP_Profiler_BeginCounter, PROF(), {e.r32(::game::exe::var::data::data_109DB08)});                        // Profiler_BeginCounter
    bool interfaceOnly = e.r8(s + 0x634) && !e.r8(s + 0x635);
    if (!interfaceOnly) {
        static_name(2, ::game::exe::var::text::GGame_OnMove_game, ::game::exe::var::data::data_E18B50);
        interfaceOnly = e.r32(s + 0x5D4) != 0x0D || e.r8(s + 0x7184) != 0;
    }
    if (interfaceOnly) {
        call_v(e, ::game::exe::fn::other::BSP_Game_UpdateInterfaceOnly, s, {});                                          // Game_UpdateInterfaceOnly
    } else {
        call_v(e, ::game::exe::fn::fx::updateInMission, s, {});                                          // Game_UpdateInMissionSubsystems
        oceansnap::AfterGameCall(1);                                         // [ocean] snap_early: [F876A4] final (0x875BB0 ran)
        if (e.r8(s + 0x1EE0)) {
            call_v(e, ::game::exe::fn::menu::Game_BeginEngineMovie, e.r32(kGame), {});                          // Game_BeginEngineMovie
            e.w8(s + 0x1EE0, 0);
        }
        bool skip = false;
        if (e.r32(s + 0x1FE4) != 0) {
            const u32 p = e.r32(s + e.r32(s + 0x18EC) * 4 + 0x18CC);
            if (p != 0 && (int16_t)e.r16(p + 0x10) <= 0) skip = true;
        }
        if (!skip) {
            bool to51dd;
            if (!(call_i(e, ::game::exe::fn::input::actionPressed, s, {0x4B}) & 0xFF) || e.r8(s + 0x634)) {
                to51dd = true;
            } else {
                bool ae = (i32)call_i(e, ::game::exe::fn::other::BSP_PriorityLists_GetTopPopulatedLevel, 0, {}) > 1;              // PriorityLists_GetTopPopulatedLevel
                if (!ae) ae = (call_i(e, ::game::exe::fn::other::BSP_InGameInterface_IsBaseScreenActive, e.r32(::game::exe::var::view), {}) & 0xFF) != 0;
                if (!ae) to51dd = true;
                else if (e.r8(e.r32(kGame) + 0x19C4) && !(call_i(e, ::game::exe::fn::shared::fn_6529E0, e.r32(e.r32(::game::exe::var::view) + 0xBC), {}) & 0xFF))
                    to51dd = true;
                else to51dd = (call_i(e, ::game::exe::fn::mission::Game_IsMultiplayerSpectatorActive, s, {}) & 0xFF) != 0;    // Game_IsMultiplayerSpectatorActive
            }
            if (to51dd && (call_i(e, ::game::exe::fn::input::actionPressed, s, {1}) & 0xFF) && !e.r8(UI() + 0x25C) && e.r32(UI() + 0x188) == 0 &&
                e.r32(UI() + 0x218) == 0) {
                if (e.r8(s + 0x634) && e.r8(e.r32(e.r32(::game::exe::var::view) + 0xA8) + 8)) {
                    // L 12/12: exe 0x4E522D: ecx = [[0xE198C4]+0xA8] (the hint object tested just above); was ecx 0
                    call_v(e, ::game::exe::fn::mission::nextTutorialStep, e.r32(e.r32(::game::exe::var::view) + 0xA8), {});   // TutorialHint_AdvanceBasicStep
                    call_v(e, ::game::exe::fn::hud::BSP_Game_TogglePauseMenu, s, {});                              // Game_TogglePauseMenu
                }
                call_v(e, ::game::exe::fn::hud::BSP_Game_TogglePauseMenu, s, {});
            } else {
                const u32 c = e.r32(::game::exe::var::view);
                if (c && e.r8(c + 0x3C)) call_v(e, ::game::exe::fn::other::BSP_InGameInterface_Update, c, {});         // InGameInterface_Update
                call_v(e, ::game::exe::fn::other::BSP_Game_UpdateInterfaceOnly, s, {});
            }
        }
        const u32 aw = ::game::exe::fn::hud::awards;                                             // AwardTracker_GetSingleton
        call_v(e, ::game::exe::fn::other::BSP_AwardTracker_TickCooldowns, call_i(e, aw, 0, {}), {DT()});
        for (u32 f : {::game::exe::fn::other::BSP_AwardTracker_DrainQueuedHint, ::game::exe::fn::other::BSP_AwardTracker_UpdateUnitClassHints, ::game::exe::fn::weapons::AwardTracker_UpdateWeaponHints, ::game::exe::fn::other::BSP_AwardTracker_UpdateEnvironmentHints, ::game::exe::fn::menu::AwardTracker_UpdateZoneFirstGetHints, ::game::exe::fn::other::BSP_AwardTracker_UpdateStrategicMapFirstGetHint}) call_v(e, f, call_i(e, aw, 0, {}), {});
        auto DTG = [&]() { return x87copy(e.r32(s + 0x21F0)); };
        call_v(e, ::game::exe::fn::ai::BotScheduler_Update, e.r32(s + 0x21A0), {DTG()});                    // BotScheduler_Update
        call_v(e, ::game::exe::fn::other::BSP_MarkerManager_Update, e.r32(s + 0x21D4), {DTG()});                    // MarkerManager_Update
        call_v(e, ::game::exe::fn::other::BSP_EntityManager_Update, e.r32(s + 0x21D0), {DTG()});                    // EntityManager_Update
        if (e.r32(s + 0x19E8)) {
            call_v(e, ::game::exe::fn::script::BSP_RainDescriptor_Update, call_i(e, ::game::exe::fn::script::BSP_RainDescriptor_GetSingleton, 0, {}), {});             // RainDescriptor_Update
            const u32 v = DTG();
            call_v(e, ::game::exe::fn::effects::Atmosphere_UpdateClouds, e.r32(s + 0x19E8), {e.r32(s + 0x19FC), v});  // Atmosphere_UpdateClouds
        }
        call_v(e, ::game::exe::fn::effects::DecalManager_Update, e.r32(::game::exe::var::ship::initModel), {DTG()});                      // DecalManager_Update
        call_v(e, ::game::exe::fn::other::BSP_SpawnManager_TickThunk, e.r32(::game::exe::var::units::spawnManager), {DTG()});                      // SpawnManager_TickThunk
        call_v(e, ::game::exe::fn::other::BSP_PowerUpManager_Update, e.r32(::game::exe::var::modifiers), {});                           // PowerUpManager_Update
        {
            const u32 v = DTG();
            const u32 w = e.r32(s + 0x19FC);
            call_v(e, ::game::exe::fn::effectManager::update, call_i(e, ::game::exe::fn::effects::allEffects, 0, {}), {v, w});        // EffectManager_Update
        }
        call_v(e, ::game::exe::fn::mission::applyActivations, e.r32(s + 0x19CC), {});                         // EntityWorld_FlushActivations
        call_v(e, ::game::exe::fn::script::BSP_Game_CheckMissionCompletion, s, {});                                          // Game_CheckMissionCompletion
        const float ms = st(rnd((double)e.rf(::game::exe::var::gameTime) * 1000.0));
        call_v(e, ::game::exe::fn::effects::BSP_ParticleClock_SetFrameTime, call_i(e, ::game::exe::fn::render::clock, 0, {}), {x87copy(bitsf(ms))});   // ParticleClock_SetFrameTime
    }
    if (e.r32(s + 0x5D4) == 0x0D) {
        call_v(e, ::game::exe::fn::render::BSP_FoliageGroups_SetShaderTime, e.r32(::game::exe::var::effects::particleWorld), {x87copy(e.r32(e.r32(s + 0x5FC) + 0x1054))});   // FoliageGroups_SetShaderTime
        const u32 x = e.r32(e.r32(s + 0x19F0) + 0xA8);
        const u32 v = e.r8(x + 0xCC) ? e.r32(x + 0xD0) : e.r32(x + 0xC8);
        call_v(e, ::game::exe::fn::ocean::BSP_FoliageGroups_BuildVisibleSet, e.r32(::game::exe::var::effects::particleWorld), {e.r32(s + 0x19FC), v});      // FoliageGroups_BuildVisibleSet
    }
    call_v(e, ::game::exe::fn::hud::BSP_Game_ApplyGuiVisibility, s, {});                                              // Game_ApplyGuiVisibility
    if (const u32 c = e.r32(::game::exe::var::menus::main)) call_v(e, ::game::exe::fn::files::BSP_InterfaceManager_UpdateMusicStreams, c, {DT()});      // InterfaceManager_UpdateMusicStreams
    call_v(e, ::game::exe::fn::mission::Game_UpdateMultiplayerInterface, s, {});                                              // Game_UpdateMultiplayerInterface
    e.w8(flag, 0);
    call_v(e, ::game::exe::fn::hud::BSP_MenuInterface_ServicePendingRequests, flag, {});                                           // MenuInterface_ServicePendingRequests
    for (;;) {
        const bool again = e.r8(flag) != 0;
        e.w8(::game::exe::var::screens::tableEnd, 0);
        if (!again) break;
        call_v(e, ::game::exe::fn::network::BSP_PeerManager_PumpMessageQueues, s + 0x1EF0, {});                                 // PeerManager_PumpMessageQueues
        call_v(e, ::game::exe::fn::other::BSP_Game_UpdateInterfaceOnly, s, {});
        e.w8(flag, 0);
        call_v(e, ::game::exe::fn::hud::BSP_MenuInterface_ServicePendingRequests, flag, {});
    }
    e.w8(flag, 0);
    call_v(e, ::game::exe::fn::sound::BSP_SoundRequestQueue_ApplyPending, call_i(e, ::game::exe::fn::sound::requests, 0, {}), {});                    // SoundRequestQueue_ApplyPending
    call_v(e, ::game::exe::fn::other::BSP_Frontend_UpdateActiveScreens, s, {});                                              // Frontend_UpdateActiveScreens
    call_v(e, ::game::exe::fn::other::BSP_Profiler_EndCounter, PROF(), {e.r32(::game::exe::var::data::data_109DB08)});                        // Profiler_EndCounter
    if (!e.r8(flag)) {
        call_v(e, ::game::exe::fn::other::BSP_Profiler_BeginCounter, PROF(), {e.r32(::game::exe::var::data::data_109DB14)});
        call_v(e, ::game::exe::fn::render::BSP_Game_Render, s, {});
        call_v(e, ::game::exe::fn::other::BSP_Profiler_EndCounter, PROF(), {e.r32(::game::exe::var::data::data_109DB14)});
    }
    call_v(e, ::game::exe::fn::render::BSP_Game_FinishRenderFrame, s, {});
    {
        const u32 c = e.r32(::game::exe::var::data::data_109CEFC);
        call_i(e, vfn(e, c, 4), c, {});                                      // result only feeds the SEH state
    }
    if (const u32 c = e.r32(::game::exe::var::data::data_E1AED4)) call_v(e, ::game::exe::fn::other::BSP_MetricsSystem_UploadTick, c, {DT()});      // MetricsSystem_UploadTick
    finish();
}
}  // namespace gw
