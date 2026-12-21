#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// ue_l3_a.h - luot 3 worker a: DetachPart 934150 + parts/group/track (fn 115-129). CHUA THU trong game.
// Helpers: prefix l3a_ (no clash with other headers). Template<class E> (and R for x87 math), namespace ue.
// Translated from bsp_vanilla.exe (asm/lin/<VA>.asm, capstone).
#pragma once
#include "ue_env.h"

namespace ue {

constexpr u32 l3a_kNodeUnlinkAndRelease = ::game::exe::fn::effects::endNode;     // thiscall(node)
constexpr u32 l3a_kStopChildren = ::game::exe::fn::pointEffect::stopAllParts;             // thiscall(fx)
constexpr u32 l3a_kSetVis = ::game::exe::fn::node::setVisibility;                   // thiscall(node)(f, 0) ret 8
constexpr u32 l3a_kCopyLocalPos = ::game::exe::fn::planes::placeOfPart;             // thiscall(node)(out) ret 4 -> eax
constexpr u32 l3a_kFxCreateFromPos = ::game::exe::fn::effect::startAtPlace;          // ECX = holder, EDX = parent, (tmpl, vec*, 0, 0) ret 10h -> eax
constexpr u32 l3a_kGameSettings = ::game::exe::fn::settings::get;             // -> eax
constexpr u32 l3a_kNormalize = ::game::exe::fn::math::normalize;                // thiscall(vec3*)
constexpr u32 l3a_kRandom = ::game::exe::fn::random::between;                   // ECX = stream, (lo, hi) ret 8 -> st0
constexpr u32 l3a_kPropagateRoot = ::game::exe::fn::ship::initModel;            // thiscall(node)(x) ret 4
constexpr u32 l3a_kRefreshWorld = ::game::exe::fn::node::refreshWorld;             // thiscall(node)
constexpr u32 l3a_kStringAssign = ::game::exe::fn::other::BSP_CharacterString_AssignCounted;             // thiscall(str)(p, n) ret 8
constexpr u32 l3a_kDynListAdd = ::game::exe::fn::other::BSP_GameDynamicsList_Add;               // thiscall(list)(rec*, 1) ret 8
constexpr u32 l3a_kSprintf = ::game::exe::fn::other::sprintf, l3a_kFree = ::game::exe::fn::ship::deleteSlot;   // cdecl
constexpr u32 l3a_kTransformBox = ::game::exe::fn::scene::boxInWorld;             // thiscall(box)(out, m4x4) ret 8 -> eax
constexpr u32 l3a_kAabbInclude = ::game::exe::fn::other::BSP_Aabb3_IncludePoint;              // thiscall(aabb)(p) ret 4
constexpr u32 l3a_kKillInBox = ::game::exe::fn::scene::UnitTraffic_KillInBox;                // thiscall(traffic)(unit, aabb) ret 8
constexpr u32 l3a_kAabbOverlaps = ::game::exe::fn::other::BSP_Aabb_Overlaps;             // ECX = min, EDX = max, (min2, max2) ret 8 -> al
constexpr u32 l3a_kIatInc = ::game::exe::var::imports::interlockedIncrement, l3a_kIatDec = ::game::exe::var::imports::interlockedDecrement;
constexpr u32 l3a_kGame = ::game::exe::var::theGame;

template <class E> inline void l3a_release(E& e, u32 p) {
    if (!call_i(e, e.r32(l3a_kIatDec), 0, {p + 4})) call_v(e, vfn(e, p, 0), p, {});
}
template <class E> inline void l3a_refresh(E& e, u32 n) {
    if (!(e.r8(n + 0x5C) & 2)) call_v(e, l3a_kRefreshWorld, n, {});
}
// std::vector<T> at v (+0 begin, +4 end): element count (sar: signed shift)
template <class E> inline i32 l3a_cnt(E& e, u32 v, int sh) {
    const u32 b = e.r32(v);
    return b ? ((i32)(e.r32(v + 4) - b) >> sh) : 0;
}
// vector of 20-byte records: (end - begin) / 20 (imul 66666667h; sar 3; +sign = truncation)
template <class E> inline i32 l3a_cnt20(E& e, u32 v) {
    const u32 b = e.r32(v);
    return b ? (i32)(e.r32(v + 4) - b) / 20 : 0;
}
// checked index into a std::vector<group16> at vec (+0 begin, +4 end): _invalid_parameter_noinfo when out of range
template <class E> inline u32 l3a_grp(E& e, u32 vec, u32 g) {
    const u32 b = e.r32(vec);
    if (!b || g >= (u32)((i32)(e.r32(vec + 4) - b) >> 4)) invalid_param(e);
    return e.r32(vec) + 16 * g;
}

// ---------------------------------------------------------------- 00934150 BSP_UnitParts_DetachPart (parts)(idx, dir*) ret 8
// 1 release the part's scene nodes (+90h vec) and attached effects (+A0h vec of indices into unit+A14h), clear both.
// 2 group g = (char)[parts+34Ch+idx] (< 0: done): re-show the "broken stump" pieces (+340h) at their position - 1e5.
// 3 pieces of +320h: centroid / lowest sphere centre -> debris effect; each piece is cloned (piece vt10), the clone gets
//   the piece WORLD matrix (clone vt34 = Transform_SetWorldMatrix) and is added to GameDynamicsList with
//   velocity = body velocity + random kick, spin = random * normalize(v x up-ish).
// 4 hide the intact pieces (+330h, moved to +1e5) collecting their world AABB; kill traffic in the box; hide the
//   other part nodes (+8 vec) whose box overlaps; unit+1174h = 1.
// SEH frame of the exe (string temp of the dynamics record) not rebuilt: the string is freed on the normal path.
// Locals: one frame F mirrors the exe esp-relative layout (F + off == [esp + off] after the 4 pushes).
template <class R, class E> void l3a_detach_hide_up(E& e, u32 F, u32 g, u32 V) {
    const R big = (R)100000.0;
    for (u32 j = 0;; ++j) {                                             // 934380
        const u32 G = l3a_grp(e, V, g);
        if (!e.r32(G + 4) || j >= (u32)l3a_cnt20(e, G + 4)) break;      // 9343AC / 9343CA
        call_v(e, l3a_kSetVis, e.r32(e.r32(G + 4) + 0x14 * j), {0x3F800000u, 0});   // 93442F
        const u32 node = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j); // 93448A ebp
        const u32 nd2 = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        const u32 p = call_i(e, l3a_kCopyLocalPos, nd2, {F + 0xC8});    // 9344EE
        e.wf(F + 0x24, st<R>(ld<R>(e, p + 4) - big));                   // 9344FE fsub st(1), st
        e.wf(F + 0x18, st<R>(ld<R>(e, p + 8) - big));                   // 934509
        e.wf(F + 0x34, st<R>(ld<R>(e, p) - big));                       // 93450F fsubr [eax]
        e.w32(F + 0x38, x87copy(e.r32(F + 0x24)));
        e.w32(F + 0x3C, x87copy(e.r32(F + 0x18)));
        call_v(e, vfn(e, node, 0x2C), node, {F + 0x34});                // 934530 Node_SetLocalPosition
    }
}

template <class R, class E> void l3a_detach_debris(E& e, u32 s, u32 F, u32 g, u32 idx, u32 dir) {
    const u32 V = s + 0x320;
    {   // 934547
        const u32 G = l3a_grp(e, V, g);
        if (!e.r32(G + 4) || l3a_cnt20(e, G + 4) == 0) return;          // 934573 / 93458F
    }
    e.w32(F + 0x10, 0x7F7FFFFFu);                                       // 934595 FLT_MAX (lowest y)
    e.w32(F + 0x28, 0); e.w32(F + 0x2C, 0); e.w32(F + 0x30, 0);
    for (u32 j = 0;; ++j) {                                             // 9345C0
        const u32 G = l3a_grp(e, V, g);
        if (!e.r32(G + 4) || j >= (u32)l3a_cnt20(e, G + 4)) break;
        u32 nd = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        u32 p = call_i(e, vfn(e, nd, 0x48), nd, {});                    // 934671 GetWorldSphere -> centre
        e.wf(F + 0x28, st<R>(ld<R>(e, F + 0x28) + ld<R>(e, p)));
        e.wf(F + 0x2C, st<R>(ld<R>(e, p + 4) + ld<R>(e, F + 0x2C)));
        e.wf(F + 0x30, st<R>(ld<R>(e, p + 8) + ld<R>(e, F + 0x30)));
        nd = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        p = call_i(e, vfn(e, nd, 0x48), nd, {});                        // 9346EE
        if (e.rf(F + 0x10) > e.rf(p + 4)) {                             // 9346F7 fcompi; jbe
            nd = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
            p = call_i(e, vfn(e, nd, 0x48), nd, {});                    // 934758
            e.w32(F + 0x10, e.r32(p + 4));                              // movss
        }
    }
    {   // 934770 centroid = sum / count (count as unsigned -> float)
        const i32 n = l3a_cnt20(e, l3a_grp(e, V, g) + 4);
        const float cnt = (float)((double)n + (n < 0 ? 4294967296.0 : 0.0));   // 9347C0 fild (+2^32), fstp
        e.wf(F + 0x18, cnt);
        e.wf(F + 0x28, st<R>(ld<R>(e, F + 0x28) / (R)cnt));
        e.wf(F + 0x2C, st<R>(ld<R>(e, F + 0x2C) / (R)cnt));
        e.wf(F + 0x30, st<R>(ld<R>(e, F + 0x30) / (R)cnt));
    }
    u32 fx;
    {   // 9347F7 debris effect at the centroid: class template list [cls+7E8h] else GameSettings+3A8h
        const u32 cls = e.r32(e.r32(s + 0x1C) + 0x538);
        const u32 b = e.r32(cls + 0x7E8);
        u32 parent, tmpl;
        if (b && ((i32)(e.r32(cls + 0x7EC) - b) >> 2) != 0) {
            const u32 c2 = e.r32(e.r32(s + 0x1C) + 0x538);
            parent = e.r32(e.r32(l3a_kGame) + 0x19EC);
            const u32 b2 = e.r32(c2 + 0x7E8);
            if (!b2 || ((i32)(e.r32(c2 + 0x7EC) - b2) >> 2) == 0) invalid_param(e);
            tmpl = e.r32(e.r32(c2 + 0x7E8));
        } else {
            parent = e.r32(e.r32(l3a_kGame) + 0x19EC);
            const u32 gs = call_i(e, l3a_kGameSettings, 0, {});         // 9348BC
            tmpl = e.r32(gs + 0x3A8);
        }
        if (tmpl) call_i(e, e.r32(l3a_kIatInc), 0, {tmpl + 4});         // 93486E smart pointer copy into the arg slot
        const u32 a[4] = {tmpl, F + 0x28, 0, 0};
        const u32 h = e.call(l3a_kFxCreateFromPos, F + 0x18, a, 4, RET_EAX, parent).eax;   // 93487A
        fx = e.r32(h);
        const u32 t = e.r32(F + 0x18);
        if (t) l3a_release(e, t);                                       // 934893
    }
    e.wf(F + 0x2C, st<R>(ld<R>(e, F + 0x10) - (R)2.0));                 // 934913 lowest - 2
    e.w8(fx + 9, 1);
    {   // 934930 C31F40 (ported leaf): body velocity -> l34
        u32 v[3];
        body_vel_c31f40(e, e.r32(s + 0x2C), v);
        e.w32(F + 0xC8, v[0]); e.w32(F + 0xCC, v[1]); e.w32(F + 0xD0, v[2]);
        e.w32(F + 0x34, v[0]); e.w32(F + 0x38, v[1]); e.w32(F + 0x3C, v[2]);
    }
    u32 off = 0;
    for (u32 j = 0;; ++j, off += 0x14) {                                // 934968
        {
            const u32 G = l3a_grp(e, V, g);
            if (!e.r32(G + 4) || j >= (u32)l3a_cnt20(e, G + 4)) break;
        }
        // kick: normalize(dir.x, 0, dir.z) * rnd(4, 5)
        e.w32(F + 0x40, x87copy(e.r32(dir)));                           // 9349C2 fld / fstp
        e.w32(F + 0x48, e.r32(dir + 8));                                // movss
        e.w32(F + 0x44, 0);
        call_v(e, l3a_kNormalize, F + 0x40, {});                        // 9349DD
        const float r1 = (float)(R)call_d(e, l3a_kRandom, 1, {::game::exe::floatBits(4.0f), ::game::exe::floatBits(5.0f)});   // 9349FD (4, 5)
        e.wf(F + 0x18, r1);
        e.wf(F + 0x40, st<R>(ld<R>(e, F + 0x40) * (R)r1));
        e.wf(F + 0x44, st<R>((R)r1 * ld<R>(e, F + 0x44)));
        e.wf(F + 0x48, st<R>((R)r1 * ld<R>(e, F + 0x48)));
        // outward: normalize(sphere centre - centroid) * rnd(25, 26)
        const u32 nd = e.r32(e.r32(l3a_grp(e, V, g) + 4) + off);
        const u32 p = call_i(e, vfn(e, nd, 0x48), nd, {});              // 934A89
        e.wf(F + 0x18, st<R>(ld<R>(e, p) - ld<R>(e, F + 0x28)));
        e.wf(F + 0x24, st<R>(ld<R>(e, p + 4) - ld<R>(e, F + 0x2C)));
        e.wf(F + 0x14, st<R>(ld<R>(e, p + 8) - ld<R>(e, F + 0x30)));
        e.w32(F + 0xE0, x87copy(e.r32(F + 0x18)));
        e.w32(F + 0xE4, x87copy(e.r32(F + 0x24)));
        e.w32(F + 0xE8, x87copy(e.r32(F + 0x14)));
        call_v(e, l3a_kNormalize, F + 0xE0, {});                        // 934AD3
        const float r2 = (float)(R)call_d(e, l3a_kRandom, 1, {::game::exe::floatBits(25.0f), ::game::exe::floatBits(26.0f)});   // 934AF3 (25, 26)
        e.wf(F + 0x14, r2);
        for (u32 o : {0x5Cu, 0x60u, 0x64u, 0x68u, 0x6Cu, 0x70u, 0x74u, 0x7Cu, 0x80u, 0x84u}) e.w32(F + o, 0);
        e.wf(F + 0x14, st<R>(ld<R>(e, F + 0xE0) * (R)r2));              // 934B1E fmulp st(2)
        e.wf(F + 0x18, st<R>(ld<R>(e, F + 0xE4) * (R)r2));
        e.w32(F + 0x88, ::game::exe::floatBits(-5e+01f));                                   // -50
        e.wf(F + 0x24, st<R>((R)r2 * ld<R>(e, F + 0xE8)));
        e.w32(F + 0xA8, 0xF);                                           // std::string at F+90h: cap 15, size 0, ""
        e.w32(F + 0xA4, 0);
        e.w8(F + 0x94, 0);
        e.w32(F + 0x58, 0);
        e.w32(F + 0x78, 0);
        e.w32(F + 0xAC, 0x7F7FFFFFu);
        e.wf(F + 0x40, st<R>(ld<R>(e, F + 0x14) + ld<R>(e, F + 0x40)));
        e.wf(F + 0x44, st<R>(ld<R>(e, F + 0x18) + ld<R>(e, F + 0x44)));
        e.wf(F + 0x48, st<R>(ld<R>(e, F + 0x48) + ld<R>(e, F + 0x24)));
        e.w32(F + 0x8C, e.r32(s + 0x1C));
        // clone the piece (934C3E): piece vt10(unit vt190(), 0), register, world matrix of the piece, visible
        const u32 piece = e.r32(e.r32(l3a_grp(e, V, g) + 4) + off);
        const u32 unit = e.r32(s + 0x1C);
        const u32 scn = call_i(e, vfn(e, unit, 0x190), unit, {});        // 934C54 (the push 0 before it is vt10's 2nd arg)
        const u32 clone = call_i(e, vfn(e, piece, 0x10), piece, {scn, 0});   // 934C5B Model_CloneCurrent
        e.w32(F + 0x58, clone);
        call_v(e, l3a_kPropagateRoot, clone, {e.r32(e.r32(l3a_kGame) + 0x19EC)});   // 934C70
        const u32 pn = e.r32(e.r32(l3a_grp(e, V, g) + 4) + off);
        l3a_refresh(e, pn);                                             // 934CD8
        {
            const u32 c = e.r32(F + 0x58);
            call_v(e, vfn(e, c, 0x34), c, {pn + 0xF0});                 // 934CED Transform_SetWorldMatrix(piece world)
        }
        call_v(e, l3a_kSetVis, e.r32(F + 0x58), {0x3F800000u, 0});      // 934CFB
        // velocity = kick + body velocity; spin axis = (c - b*0, a*0 - c*0, b*0 - a)
        const float a = st<R>(ld<R>(e, F + 0x40) + ld<R>(e, F + 0x34));
        const float b = st<R>(ld<R>(e, F + 0x38) + ld<R>(e, F + 0x44));
        const float c = st<R>(ld<R>(e, F + 0x48) + ld<R>(e, F + 0x3C));
        e.wf(F + 0x60, a); e.wf(F + 0x64, b); e.wf(F + 0x68, c);
        const R z = (R)0.0;
        const R b0 = (R)b * z;                                          // 934D42 fmul st(2), st
        const float n0 = st<R>((R)c - b0);
        const float n1 = st<R>((R)a * z - z * (R)c);                    // 934D4E / 934D52 / 934D54
        const float n2 = st<R>(b0 - (R)a);                              // 934D5A fsubrp
        e.wf(F + 0x14, n0); e.wf(F + 0x18, n1); e.wf(F + 0x24, n2);
        e.wf(F + 0x6C, n0); e.wf(F + 0x70, n1); e.wf(F + 0x74, n2);
        call_v(e, l3a_kNormalize, F + 0x6C, {});                        // 934D78
        const float r3 = (float)(R)call_d(e, l3a_kRandom, 1, {0x3F800000u, ::game::exe::floatBits(3.0f)});   // 934D94 (1, 3)
        e.wf(F + 0x14, r3);
        e.wf(F + 0x6C, st<R>(ld<R>(e, F + 0x6C) * (R)r3));
        e.w32(F + 0x5C, ::game::exe::floatBits(15.0f));                                   // 15
        e.wf(F + 0x70, st<R>((R)r3 * ld<R>(e, F + 0x70)));
        e.wf(F + 0x74, st<R>((R)r3 * ld<R>(e, F + 0x74)));
        {   // 934E1F record fields +8..+10 (box half extents) and +4
            const u32 rec = e.r32(l3a_grp(e, V, g) + 4) + off;
            e.w32(F + 0x7C, e.r32(rec + 8));
            e.w32(F + 0x80, e.r32(rec + 0xC));
            e.w32(F + 0x84, e.r32(rec + 0x10));
            for (u32 o : {0x104u, 0x138u, 0x134u, 0x130u, 0x128u, 0x124u, 0x120u, 0x148u, 0x144u, 0x140u}) e.w32(F + o, 0);
            e.w32(F + 0x114, 4);
            e.w32(F + 0x10C, 0); e.w32(F + 0x110, 0); e.w32(F + 0x118, 0);
            e.w32(F + 0x13C, 0x3F800000u); e.w32(F + 0x12C, 0x3F800000u); e.w32(F + 0x11C, 0x3F800000u);
            e.w32(F + 0x108, ::game::exe::floatBits(0.1f));                              // 0.1
            const u32 rec2 = e.r32(l3a_grp(e, V, g) + 4) + off;
            e.w32(F + 0x118, e.r32(rec2 + 4));                          // 934F5A
        }
        e.w32(F + 0x78, F + 0x104);
        call_v(e, l3a_kSprintf, 0, {F + 0x170, ::game::exe::var::text::fizika_d_d_db, idx, j + 1});  // 934F7C "fizika_%d, %d. db"
        u32 len = 0;
        while (e.r8(F + 0x170 + len)) ++len;                            // 934F90 inline strlen
        call_v(e, l3a_kStringAssign, F + 0x90, {F + 0x170, len});       // 934FAB
        e.w32(F + 0xAC, ::game::exe::floatBits(3.0f));                                   // 3
        call_v(e, l3a_kDynListAdd, e.r32(e.r32(l3a_kGame) + 0x30), {F + 0x58, 1});   // 934FD1
        if (e.r32(F + 0xA8) >= 0x10) call_v(e, l3a_kFree, 0, {e.r32(F + 0x94)});      // 934FF3
    }
}

template <class R, class E> void l3a_detach_hide(E& e, u32 s, u32 F, u32 g) {
    const u32 V = s + 0x330;
    e.w32(F + 0xB0, 0x501502F9u); e.w32(F + 0xB4, 0x501502F9u); e.w32(F + 0xB8, 0x501502F9u);   // 93500B 1e10
    e.w32(F + 0xBC, 0xD01502F9u); e.w32(F + 0xC0, 0xD01502F9u); e.w32(F + 0xC4, 0xD01502F9u);   // -1e10
    const R big = (R)100000.0;
    for (u32 j = 0;; ++j) {                                             // 935060
        {
            const u32 G = l3a_grp(e, V, g);
            if (!e.r32(G + 4) || j >= (u32)l3a_cnt20(e, G + 4)) break;
        }
        const u32 nd = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        const u32 n2 = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        l3a_refresh(e, n2);
        const u32 box = call_i(e, vfn(e, nd, 0x4C), nd, {F + 0x40});    // 935192 Node_GetLocalBounds
        const u32 wb = call_i(e, l3a_kTransformBox, box, {F + 0xE0, n2 + 0xF0});   // 935196
        call_v(e, l3a_kAabbInclude, F + 0xB0, {wb});
        call_v(e, l3a_kAabbInclude, F + 0xB0, {wb + 0xC});
        call_v(e, l3a_kSetVis, e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j), {0, 0});   // 93521F
        const u32 nb = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        const u32 n3 = e.r32(e.r32(l3a_grp(e, V, g) + 4) + 0x14 * j);
        const u32 p = call_i(e, l3a_kCopyLocalPos, n3, {F + 0x34});     // 9352DB
        e.wf(F + 0x14, st<R>(ld<R>(e, p + 4) + big));
        e.wf(F + 0x18, st<R>(ld<R>(e, p + 8) + big));
        e.wf(F + 0xC8, st<R>(big + ld<R>(e, p)));
        e.w32(F + 0xCC, x87copy(e.r32(F + 0x14)));
        e.w32(F + 0xD0, x87copy(e.r32(F + 0x18)));
        call_v(e, vfn(e, nb, 0x2C), nb, {F + 0xC8});                    // 935329
    }
    {   // 935338
        const u32 unit = e.r32(s + 0x1C);
        call_v(e, l3a_kKillInBox, e.r32(e.r32(l3a_kGame) + 0x21D0), {unit, F + 0xB0});
    }
    for (u32 i = 0;; ++i) {                                             // 935360 other part nodes (+8)
        if (!e.r32(s + 8) || i >= (u32)l3a_cnt(e, s + 8, 2)) break;
        const u32 node = e.r32(e.r32(s + 8) + 4 * i);
        if (!(e.rf(node + 0xAC) > 0.0f)) continue;                      // 93539E comiss; jbe
        const u32 nd = e.r32(e.r32(s + 8) + 4 * i);
        e.w32(F + 0x14, nd);
        const u32 n2 = e.r32(e.r32(s + 8) + 4 * i);
        l3a_refresh(e, n2);
        const u32 box = call_i(e, vfn(e, nd, 0x4C), nd, {F + 0xC8});    // 93541D
        call_i(e, l3a_kTransformBox, box, {F + 0x14C, n2 + 0xF0});      // 935421
        const u32 a[2] = {F + 0xB0, F + 0xBC};
        const u32 ov = e.call(l3a_kAabbOverlaps, F + 0x14C, a, 2, RET_EAX, F + 0x158).eax;   // 935444
        if (!(ov & 0xFF)) continue;
        call_v(e, l3a_kSetVis, e.r32(e.r32(s + 8) + 4 * i), {0, 0});    // 935477
        const u32 nb = e.r32(e.r32(s + 8) + 4 * i);
        const u32 p = call_i(e, l3a_kCopyLocalPos, e.r32(e.r32(s + 8) + 4 * i), {F + 0x164});   // 9354BF
        e.wf(F + 0x14, st<R>(ld<R>(e, p + 4) + big));
        e.wf(F + 0x18, st<R>(ld<R>(e, p + 8) + big));
        e.wf(F + 0xF8, st<R>(big + ld<R>(e, p)));
        e.w32(F + 0xFC, x87copy(e.r32(F + 0x14)));
        e.w32(F + 0x100, x87copy(e.r32(F + 0x18)));
        call_v(e, vfn(e, nb, 0x2C), nb, {F + 0xF8});                    // 93550C
    }
    e.w8(e.r32(s + 0x1C) + 0x1174, 1);                                  // 935519
}

template <class R, class E> void unit_parts_detach_part_934150(E& e, u32 s, u32 idx, u32 dir) {
    const u32 mark = e.local_mark();
    const u32 F = e.local(0x200);
    const u32 P = s + (idx << 5);                                       // 934176 edi
    // 1a nodes of the part (+90h): Node_UnlinkAndRelease
    for (u32 k = 0;; ++k) {
        if (!e.r32(P + 0x90) || k >= (u32)l3a_cnt(e, P + 0x90, 2)) break;
        const u32 slot = e.r32(P + 0x90) + 4 * k;
        if (e.r32(slot)) {
            call_v(e, l3a_kNodeUnlinkAndRelease, e.r32(slot), {});      // 9341C1
            e.w32(slot, 0);
        }
    }
    // 1b effects of the part (+A0h: indices into unit+A14h): stop, release
    for (u32 k = 0;; ++k) {
        if (!e.r32(P + 0xA0) || k >= (u32)l3a_cnt(e, P + 0xA0, 2)) break;
        const u32 id4 = e.r32(e.r32(P + 0xA0) + 4 * k) << 2;
        const u32 fx = e.r32(e.r32(e.r32(s + 0x1C) + 0xA14) + id4);
        if (fx) {                                                       // 93423C neg/sbb/test
            call_v(e, l3a_kStopChildren, fx, {});
            e.w8(fx + 9, 1);
        }
        const u32 slot = e.r32(e.r32(s + 0x1C) + 0xA14) + id4;
        const u32 q = e.r32(slot);
        if (q) {
            l3a_release(e, q);                                          // 934267
            e.w32(slot, 0);
        }
        e.w32(slot, 0);
    }
    // 1c erase(begin, end) of both vectors (tail = 0 elements: memmove never called)
    for (u32 v : {P + 0x90, P + 0xA0}) {
        const u32 end = e.r32(v + 4);
        if (e.r32(v) > end) invalid_param(e);
        const u32 b = e.r32(v);
        if (b > e.r32(v + 4)) invalid_param(e);
        if (b != end) e.w32(v + 4, b + 4 * (u32)((i32)(e.r32(v + 4) - end) >> 2));
    }
    const i32 g = (i32)(int8_t)e.r8(idx + s + 0x34C);                   // 934356 movsx
    if (g >= 0) {
        l3a_detach_hide_up<R>(e, F, (u32)g, s + 0x340);
        l3a_detach_debris<R>(e, s, F, (u32)g, idx, dir);
        l3a_detach_hide<R>(e, s, F, (u32)g);
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 009040D0 BSP_entity_visit_tree (v)(node, a, b, skip) ret 10h -> al
// node->vtE4(a, b) for node and (recursively, through this port) every child [+48h] / sibling [+44h]; OR of the results.
// Skips node == skip or [node+B8h] == 0 (returns 0).
template <class E> u32 entity_visit_tree_9040d0(E& e, u32 s, u32 node, u32 a, u32 b, u32 skip) {
    if (skip == node || e.r32(node + 0xB8) == 0) return 0;              // 9040E1 / 9040EA
    u32 bl = 0;
    if (call_i(e, vfn(e, node, 0xE4), node, {a, b}) & 0xFF) bl = 1;     // 904102
    for (u32 c = e.r32(node + 0x48); c; c = e.r32(c + 0x44))            // 90410A / 904122
        bl |= entity_visit_tree_9040d0(e, s, c, a, b, skip) & 0xFF;     // 90411D (self call -> port)
    return bl;
}

// ---------------------------------------------------------------- 007135C0 BSP_UnitPartInstance_Construct (p)(node, cls) ret 8 -> p
// SEH frame (string temp) not rebuilt: the temp is returned to the pool on the normal path as in the exe.
template <class E> u32 unit_part_instance_construct_7135c0(E& e, u32 s, u32 node, u32 cls) {
    constexpr u32 kInitFields = ::game::exe::fn::app::BSP_CollisionNode_InitFields, kPartListSentinel = ::game::exe::fn::other::STL_UnitPartList_BuySentinel_007103a0, kShapeListSentinel = ::game::exe::fn::other::STL_UnitPartShapeList_BuySentinel_007103c0;
    constexpr u32 kBuildDamageGroups = ::game::exe::fn::ships::UnitPartInstance_BuildDamageGroups, kStrAssign = ::game::exe::fn::other::BSP_NativeString_Assign, kNodeAssignName = ::game::exe::fn::node::assignName;
    constexpr u32 kPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, kBuildShapes = ::game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes, kAttachSpatial = ::game::exe::fn::other::BSP_UnitPartInstance_AttachSpatialNode;
    constexpr u32 kBuildPartEntries = ::game::exe::fn::other::BSP_UnitPartInstance_BuildPartEntries;
    e.w32(s, ::game::exe::vtable::Node);
    call_v(e, kInitFields, s, {});                                      // 7135E8
    e.w32(s + 0x4C, node);
    e.w32(s, ::game::exe::var::text::eN_CFD7B8);
    e.w32(s + 0x160, cls);
    e.w32(s + 0x164, node);
    e.w32(s + 0x16C, 0); e.w32(s + 0x170, 0); e.w32(s + 0x174, 0);
    e.w32(s + 0x17C, call_i(e, kPartListSentinel, s + 0x178, {}));      // 71362F
    e.w32(s + 0x180, 0);
    e.w8(s + 0x184, 0);
    e.w32(s + 0x18C, call_i(e, kShapeListSentinel, s + 0x188, {}));     // 71364D
    e.w32(s + 0x190, 0);
    e.w32(s + 0x198, call_i(e, kShapeListSentinel, s + 0x194, {}));     // 713665
    e.w32(s + 0x19C, 0);
    e.w32(s + 0x1A0, 0); e.w32(s + 0x1A4, 0); e.w32(s + 0x1A8, 0);
    call_v(e, kBuildDamageGroups, s, {});                               // 713689
    if (node) {
        const u32 mark = e.local_mark();
        const u32 str = e.local(8);                                     // [esp+14h] len, [esp+18h] ptr
        const u32 nm = call_i(e, vfn(e, node, 0x10), node, {});         // 713699
        call_v(e, kStrAssign, str, {nm});                               // 7136A0
        call_v(e, kNodeAssignName, e.r32(e.r32(s + 0x160) + 0xC), {str});   // 7136BA
        const u32 p = e.r32(str + 4);
        if (p) {
            const u32 n1 = e.r32(str) + 1;
            const u32 pool = call_i(e, kPoolGet, 0, {});                // 7136D7 (args already pushed for ReturnBlock)
            call_v(e, kPoolReturn, pool, {p, n1, 1});                   // 7136DE
        }
        e.local_release(mark);
    }
    e.w32(s + 0x4C, e.r32(s + 0x164));                                  // 7136EB
    if (node) {
        call_v(e, kBuildShapes, s, {});                                 // 7136F2
        if (e.r32(s + 0x190)) call_v(e, kAttachSpatial, s, {});         // 713701
    }
    call_v(e, kBuildPartEntries, s, {});                                // 713708 (via exe)
    return s;
}

// ---------------------------------------------------------------- 0070D290 BSP_UnitGroup_StationPointFor (g)(unit, out, f, f) ret 10h
// Member (record in the group, not the leader): out+14h = rec.f[10h+4i]*a, out+18h = rec.f[20h+4i]*b (i = [g+500h]);
// leader WakePointAtDistance(out+18h) -> point P, dir D: out = (P.x - D.z*o14, P.z + D.x*o14, D.x, D.z).
// Leader / not a member: out = (pos.x, pos.z, cos(t), sin(t), 0, 0, 0), t = pi/2 - heading wrapped to [0, 2pi).
// 0070D080 FindMemberRecord (leaf, keeps ECX) runs inline (exe side runs the real code).
inline float l3a_fsin(float t) {
    const double x = t;
    if (x > 9223372036854775808.0 || x < -9223372036854775808.0) return t;
    return (float)std::sin(x);
}
inline float l3a_fcos(float t) {
    const double x = t;
    if (x > 9223372036854775808.0 || x < -9223372036854775808.0) return t;
    return (float)std::cos(x);
}
template <class E> u32 l3a_find_member_70d080(E& e, u32 g, u32 unit) {
    const i32 n = (i32)e.r32(g + 0x4F8);
    for (i32 i = 0; i < n; ++i)
        if (e.r32(g + 0x18 + 0x34 * (u32)i) == unit) return g + 0x18 + 0x34 * (u32)i;
    return 0;
}
template <class R, class E> void unit_group_station_point_70d290(E& e, u32 s, u32 unit, u32 out, u32 fa, u32 fb) {
    constexpr u32 kWakePoint = ::game::exe::fn::ocean::BSP_Unit_WakePointAtDistance, kPoseRefresh = ::game::exe::fn::entity::refreshWorld;
    if (!unit) return;                                                  // 70D29A
    const u32 rec = l3a_find_member_70d080(e, s, unit);                 // 70D2A1
    if (unit != e.r32(s + 0x14) && rec) {
        const u32 i = e.r32(s + 0x500);
        const float o14 = st<R>(ld<R>(e, rec + 0x10 + 4 * i) * (R)fbits(fa));   // 70D2C5
        e.wf(out + 0x14, o14);
        const float t = st<R>(ld<R>(e, rec + 0x20 + 4 * i) * (R)fbits(fb));     // 70D2D3
        e.wf(out + 0x18, t);
        const u32 mark = e.local_mark();
        const u32 L = e.local(0x30);
        call_v(e, kWakePoint, e.r32(s + 0x14), {bitsf(t), L + 0x20, L + 0x14, out + 0x10});   // 70D2F4
        const u32 dz = x87copy(e.r32(L + 0x1C)) ^ 0x80000000u;          // 70D2F9 fld; fchs
        const u32 dx = e.r32(L + 0x14);
        const float o = fbits(x87copy(e.r32(out + 0x14)));              // 70D309 fld / fstp / fld
        const float l04 = st<R>((R)o * (R)fbits(dz));
        const float l08 = st<R>((R)o * ld<R>(e, L + 0x14));
        const float x = st<R>((R)l04 + ld<R>(e, L + 0x20));
        const float z = st<R>(ld<R>(e, L + 0x28) + (R)l08);
        e.wf(out, x);
        e.wf(out + 4, z);
        e.w32(out + 8, dx);
        e.w32(out + 0xC, e.r32(L + 0x1C));
        e.local_release(mark);
        return;
    }
    if (e.r8(unit + 0xC8) == 0) call_v(e, kPoseRefresh, unit, {});     // 70D36D
    e.w32(out, e.r32(unit + 0xFC));
    e.w32(out + 4, e.r32(unit + 0x104));
    const R h = (R)call_d(e, vfn(e, unit, 0x50), unit, {});             // 70D397
    float a = st<R>((R)1.5707963705062866 - h);                         // 70D399 fsubr qword
    if ((R)0.0 > (R)a) a = st<R>((R)a + (R)6.2831854820251465);         // 70D3A9 fcompi; jbe / fadd qword
    e.wf(out + 8, l3a_fcos(a));                                         // 70D3BF fcos
    e.wf(out + 0xC, l3a_fsin(a));                                       // 70D3CF fsin
    e.w32(out + 0x10, 0); e.w32(out + 0x18, 0); e.w32(out + 0x14, 0);
}

// ---------------------------------------------------------------- 00480C60 BSP_unit_path_in_view (o) -> al
// o+14Ch = unit, game+1ED4h = viewer. Fade o+1Ch in (unit inside the 300/[cam+1C4h] radius and not broken
// [unit+1174h]) or out (else) by game+21ECh * 0.5, clamped to [0, 1]; 0 when the fade is 0 or the unit AABB (class
// half sizes A4h/ACh/A0h) is not in view; else 1 when one of 4 points (o+150h + 0Ch*i, w = 1, projected by the unit
// matrix +74h) lies within the radius of the viewer.
// 0080E3D0 (al = [ecx+1174h], leaf) runs inline (exe side runs the real code).
template <class R, class E> u32 unit_path_in_view_480c60(E& e, u32 s) {
    constexpr u32 kPoseRefresh = ::game::exe::fn::entity::refreshWorld, kAabbInView = ::game::exe::fn::scene::gameSees, kVec4Transform = ::game::exe::fn::other::BSP_Vector4f_Transform;
    const u32 viewer = e.r32(e.r32(l3a_kGame) + 0x1ED4);
    if (!viewer) return 0;                                              // 480C7B
    if (e.r8(viewer + 0xC8) == 0) call_v(e, kPoseRefresh, viewer, {});
    const u32 mark = e.local_mark();
    const u32 B = e.local(0x90);                                        // B + x == [esp + x] after sub esp, 94h
    bool fade_out = e.r8(e.r32(s + 0x14C) + 0x1174) != 0;               // 480C9F call 80E3D0
    if (!fade_out) {
        const u32 u = e.r32(s + 0x14C);
        if (e.r8(u + 0xC8) == 0) call_v(e, kPoseRefresh, u, {});        // 480CBC
        const float dx = st<R>(ld<R>(e, u + 0xFC) - ld<R>(e, viewer + 0xFC));
        const float dy = st<R>(ld<R>(e, u + 0x100) - ld<R>(e, viewer + 0x100));
        const float dz = st<R>(ld<R>(e, u + 0x104) - ld<R>(e, viewer + 0x104));
        const u32 cam = e.r32(e.r32(l3a_kGame) + 0x19FC);
#ifdef X64_PORT
        const float r = st<R>((R)300.0 / static_cast<R>(optics::atAddress(cam).angle));        // 480D03 fdivr qword
#else
        const float r = st<R>((R)300.0 / ld<R>(e, cam + 0x1C4));        // 480D03 fdivr qword
#endif
        const R sum = ((R)dx * (R)dx + (R)dy * (R)dy) + (R)dz * (R)dz;  // 480D1D..480D2B (kept in st)
        const float sf = st<R>(sum);
        const float r2 = st<R>((R)r * (R)r);
        if (sf > r2) {                                                  // 480D47 fcompi; ja
            fade_out = true;
        } else {
            const u32 g = e.r32(l3a_kGame);
            const float v = st<R>(ld<R>(e, g + 0x21EC) * (R)0.5 + ld<R>(e, s + 0x1C));   // 480D4D
            e.w32(s + 0x1C, v > 1.0f ? 0x3F800000u : bitsf(v));         // 480D66 fcompi; jbe
        }
    }
    if (fade_out) {                                                     // 480D88 / 480D8E
        const u32 g = e.r32(l3a_kGame);
        const float v = st<R>(ld<R>(e, s + 0x1C) - ld<R>(e, g + 0x21EC) * (R)0.5);
        const float w = (0.0f > v) ? 0.0f : v;                          // 480DAC fcompi; jbe
        e.wf(s + 0x1C, w);
        if (0.0f >= w) { e.local_release(mark); return 0; }             // 480DBD comiss; jae
    }
    // 480DCB AABB of the unit
    {
        const u32 u = e.r32(s + 0x14C);
        if (e.r8(u + 0xC8) == 0) call_v(e, kPoseRefresh, u, {});
        const u32 px = x87copy(e.r32(u + 0xFC)), py = x87copy(e.r32(u + 0x100)), pz = e.r32(u + 0x104);
        const u32 cls = e.r32(e.r32(s + 0x14C) + 0x538);
        const u32 e0 = x87copy(e.r32(cls + 0xA4)), e1 = x87copy(e.r32(cls + 0xAC)), e2 = x87copy(e.r32(cls + 0xA0));
        const u32 bx = B + 0x3C;
        e.wf(bx + 0x0C, st<R>((R)fbits(e0) + (R)fbits(px)));            // max: 480E44 / 480E64 / 480E84
        e.wf(bx + 0x10, st<R>((R)fbits(e1) + (R)fbits(py)));
        e.wf(bx + 0x14, st<R>((R)fbits(e2) + (R)fbits(x87copy(pz))));
        e.wf(bx + 0x00, st<R>((R)fbits(px) - (R)fbits(e0)));            // min: fsubrp
        e.wf(bx + 0x04, st<R>((R)fbits(py) - (R)fbits(e1)));
        e.wf(bx + 0x08, st<R>((R)fbits(x87copy(pz)) - (R)fbits(e2)));
        if (!(call_i(e, kAabbInView, e.r32(l3a_kGame), {bx}) & 0xFF)) { e.local_release(mark); return 0; }   // 480EC6
    }
    // 480EDB 4 points through the unit matrix
    const u32 v4 = B + 0x24, o4 = B + 0x54, pts = B + 0x64;
    for (u32 i = 0; i < 4; ++i) {
        const u32 src = s + 0x150 + 0xC * i;
        e.w32(v4, e.r32(src)); e.w32(v4 + 4, e.r32(src + 4)); e.w32(v4 + 8, e.r32(src + 8));
        e.w32(v4 + 0xC, 0x3F800000u);
        const u32 q = call_i(e, kVec4Transform, v4, {o4, e.r32(s + 0x14C) + 0x74});   // 480F31
        const u32 x = x87copy(e.r32(q)), y = x87copy(e.r32(q + 4)), z = x87copy(e.r32(q + 8));
        const u32 w = x87copy(e.r32(q + 0xC));
        const float inv = st<R>((R)1.0 / (R)fbits(w));                  // 480F60 fdivrp
        e.wf(pts + 0xC * i, st<R>((R)fbits(x) * (R)inv));
        e.wf(pts + 0xC * i + 4, st<R>((R)fbits(y) * (R)inv));
        e.wf(pts + 0xC * i + 8, st<R>((R)inv * (R)fbits(z)));
    }
    // 480FA5 viewer distance test
    const float cx = e.rf(viewer + 0xFC), cy = e.rf(viewer + 0x100), cz = e.rf(viewer + 0x104);
    const u32 cam = e.r32(e.r32(l3a_kGame) + 0x19FC);
#ifdef X64_PORT
    const float r = st<R>((R)300.0 / static_cast<R>(optics::atAddress(cam).angle));
#else
    const float r = st<R>((R)300.0 / ld<R>(e, cam + 0x1C4));
#endif
    const float r2 = st<R>((R)r * (R)r);
    u32 res = 0;
    for (u32 i = 0; i < 4; ++i) {
        const float dx = st<R>(ld<R>(e, pts + 0xC * i) - (R)cx);        // 48100F fsub st(4)
        const float dy = st<R>(ld<R>(e, pts + 0xC * i + 4) - (R)cy);
        const float dz = st<R>(ld<R>(e, pts + 0xC * i + 8) - (R)cz);
        const float sum = st<R>(((R)dx * (R)dx + (R)dy * (R)dy) + (R)dz * (R)dz);
        if (r2 > sum) { res = 1; break; }                               // 48104F fcomi; ja
    }
    e.local_release(mark);
    return res;
}

// ---------------------------------------------------------------- 00711C60 BSP_UnitPartInstance_BuildPartEntries (p)
// For every (record*, value) pair of cls+7Ch (cls = [p+160h]; begin +80h, end +84h): name = record legacy name up to
// the first char of the set CE7890h; when that prefix has 4 chars and equals "<CFD7B0h>" (4 chars), a new 16-byte entry
// {value, 0, 0, 0} is appended to the pointer vector p+1A0h (+1A4h count, +1A8h capacity; grows x2, min 1).
// Locals: frame B mirrors [esp + x] after sub esp, 5Ch (strings: name B+24h, temp B+40h, prefix B+8).
// SEH frame not rebuilt (string temps freed on the normal path as in the exe).
template <class E> void unit_part_build_entries_711c60(E& e, u32 s) {
    constexpr u32 kCopyLegacyName = ::game::exe::fn::other::BSP_PartNamedRecord_CopyLegacyName, kAssignSub = ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, kFindFirstOf = ::game::exe::fn::other::STL_LegacySboString_FindFirstOf_0070f900;
    constexpr u32 kConstructSub = ::game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, kCompareSub = ::game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, kOperatorNew = ::game::exe::fn::crt::newMemory, kReserve = ::game::exe::fn::other::BSP_UnitPartEntryPointers_Reserve;
    const u32 cls = e.r32(s + 0x160);
    if (!cls) return;                                                   // 711C8A
    const u32 mark = e.local_mark();
    const u32 B = e.local(0x70);
    const u32 cont = cls + 0x7C;
    e.w32(B + 4, s);
    e.w32(B + 0, cont);
    if (e.r32(cont + 4) > e.r32(cont + 8)) invalid_param(e);            // 711C9E
    u32 it = e.r32(cont + 4);
    for (;;) {                                                          // 711CB0
        const u32 c = e.r32(s + 0x160);
        const u32 end = e.r32(c + 0x84);
        if (e.r32(c + 0x80) > end) invalid_param(e);
        if (e.r32(B) != c + 0x7C) invalid_param(e);
        if (it == end) break;                                           // 711CD9
        e.w32(B + 0x3C, 0xF); e.w32(B + 0x38, 0); e.w8(B + 0x28, 0);    // name = ""
        if (it >= e.r32(e.r32(B) + 8)) invalid_param(e);
        if (it >= e.r32(e.r32(B) + 8)) invalid_param(e);
        u32 val = e.r32(it + 4);
        const u32 tmp = call_i(e, kCopyLegacyName, e.r32(it), {B + 0x40});   // 711D1A
        call_v(e, kAssignSub, B + 0x24, {tmp, 0, 0xFFFFFFFFu});         // 711D2F
        if (e.r32(B + 0x58) >= 0x10) call_v(e, l3a_kFree, 0, {e.r32(B + 0x44)});   // 711D44
        const u32 pos = call_i(e, kFindFirstOf, B + 0x24, {::game::exe::var::rdata::rdata_CE7890, 0, 1});        // 711D58
        call_v(e, kConstructSub, B + 0x24, {B + 8, 0, pos});            // 711D6A
        if (pos == 4 && call_i(e, kCompareSub, B + 8, {0, e.r32(B + 0x1C), ::game::exe::var::text::part, 4}) == 0) {   // 711D89
            const u32 p = call_i(e, kOperatorNew, 0, {0x10});           // 711D94
            if (p) {
                e.w32(p + 4, 0); e.w32(p + 8, 0); e.w32(p + 0xC, 0);
                e.w32(p, val);
                val = p;
            } else {
                val = 0;
            }
            const u32 v = e.r32(B + 4) + 0x1A0;
            const u32 cap = e.r32(v + 8);
            if (e.r32(v + 4) == cap) {
                i32 n = (i32)(cap + cap);
                if (n <= 1) n = 1;                                      // 711DC8 cmp; jg
                call_v(e, kReserve, v, {(u32)n});                       // 711DD5
            }
            const u32 slot = e.r32(v) + 4 * e.r32(v + 4);
            if (slot) e.w32(slot, val);
            e.w32(v + 4, e.r32(v + 4) + 1);
        }
        if (e.r32(B + 0x20) >= 0x10) call_v(e, l3a_kFree, 0, {e.r32(B + 0xC)});    // 711DFC
        const bool big = e.r32(B + 0x3C) >= 0x10;                       // 711E04
        e.w32(B + 0x20, 0xF); e.w32(B + 0x1C, 0); e.w8(B + 0xC, 0);
        if (big) call_v(e, l3a_kFree, 0, {e.r32(B + 0x28)});            // 711E27
        if (it >= e.r32(e.r32(B) + 8)) invalid_param(e);                // 711E33
        it += 8;
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0070DB60 BSP_UnitGroup_SwapSlotsByDistance (g)
// Skipped for formation 18h or when the player unit is a member. For every pair of member slots i < j (slot = g+18h
// + 34h*k: unit, ..., targets f[10h+4t] / f[20h+4t] with t = [g+500h], +30h float) with the same class: decompose both
// unit positions against the leader wake (811180 -> along, across), and swap the slots (unit and +30h) when
// |i - target_i| + |j - target_j| > |i - target_j| + |j - target_i| (2D distances, sqrt only above 1e-10).
// The EntityPose_RefreshWorld inline copies (70DC15 ...) are ported inline; _CIsqrt 0xBF7030 computed natively.
template <class E> void l3a_pose_inline(E& e, u32 x, u32 tmp) {
    constexpr u32 kPoseRefresh = ::game::exe::fn::entity::refreshWorld, kMul4x4 = ::game::exe::fn::ship::multiplied;
    if (e.r8(x + 0xC8)) return;
    if (e.r32(x + 0x3C)) call_v(e, kPoseRefresh, e.r32(x + 0x3C), {});
    const u32 par = e.r32(x + 0x3C);
    const u32 m = par ? call_i(e, kMul4x4, x + 0x74, {tmp, par + 0xCC}) : x + 0x74;
    for (u32 k = 0; k < 16; ++k) e.w32(x + 0xCC + 4 * k, x87copy(e.r32(m + 4 * k)));
    e.w8(x + 0xC8, 1);
    e.w8(x + 0x10C, 0);
}
template <class R, class E> inline float l3a_dist2d(E& e, u32 F, u32 a, u32 ta, u32 b, u32 tb, u32 oa, u32 ob, bool b_first) {
    e.wf(F + oa, st<R>(ld<R>(e, F + a) - ld<R>(e, F + ta)));
    e.wf(F + ob, st<R>(ld<R>(e, F + b) - ld<R>(e, F + tb)));
    const R x = ld<R>(e, F + oa), y = ld<R>(e, F + ob);
    const float s2 = b_first ? st<R>(y * y + x * x) : st<R>(x * x + y * y);
    e.wf(F + 0x10, s2);
    if ((double)s2 > 1e-10) {                                           // fcomi qword 1e-10; jbe
        const float d = (float)std::sqrt((double)s2);                   // _CIsqrt; fstp dword
        e.wf(F + 0x10, d);
        return d;
    }
    return 0.0f;
}
template <class R, class E> void unit_group_swap_slots_70db60(E& e, u32 g) {
    constexpr u32 kDecompose = ::game::exe::fn::ocean::BSP_Unit_DecomposeAgainstWake;                                // thiscall(leader)(pos*, along*, across*) ret 0Ch
    if (e.r32(g + 0x4FC) == 0x18) return;                               // 70DB70
    const i32 n0 = (i32)e.r32(g + 0x4F8);
    if (n0 <= 0) return;
    for (i32 k = 0; k < n0; ++k)
        if (e.r32(g + 0x18 + 0x34 * (u32)k) == e.r32(::game::exe::var::playerObject)) return; // 70DB90 player unit in the group
    const u32 mark = e.local_mark();
    const u32 F = e.local(0x1C0);                                       // F + x == [esp + x] inside the loops
    for (u32 i = 0;; ++i) {
        const u32 si = g + 0x18 + 0x34 * i;
        if (e.r32(si) && (i32)(i + 1) < (i32)e.r32(g + 0x4F8)) {        // 70DBC4 / 70DBCD
            for (u32 j = i + 1;; ++j) {
                const u32 sj = g + 0x18 + 0x34 * j;
                const u32 uj = e.r32(sj);
                const u32 ui = e.r32(si);
                if (uj && e.r32(ui + 0x538) == e.r32(uj + 0x538)) {     // 70DBF6 / 70DC0C
                    l3a_pose_inline(e, e.r32(g + 0x14), F + 0xBC);      // 70DC15
                    l3a_pose_inline(e, ui, F + 0x7C);                   // 70DCED
                    l3a_pose_inline(e, e.r32(g + 0x14), F + 0x13C);     // 70DDC8
                    l3a_pose_inline(e, uj, F + 0x7C);                   // 70DEA0
                    const u32 lead = e.r32(g + 0x14);
                    l3a_pose_inline(e, ui, F + 0xFC);                   // 70DF78
                    call_v(e, kDecompose, lead, {ui + 0xFC, F + 0x54, F + 0x34});   // 70E066
                    l3a_pose_inline(e, uj, F + 0x17C);                  // 70E06B
                    call_v(e, kDecompose, lead, {uj + 0xFC, F + 0x50, F + 0x58});   // 70E156
                    const u32 t = e.r32(g + 0x500);
                    e.w32(F + 0x48, x87copy(e.r32(si + 0x10 + 4 * t)));  // 70E167
                    e.w32(F + 0x30, x87copy(e.r32(si + 0x20 + 4 * t)));
                    e.w32(F + 0x38, e.r32(sj + 0x10 + 4 * t));           // movss
                    e.w32(F + 0x4C, e.r32(sj + 0x20 + 4 * t));
                    const float d1 = l3a_dist2d<R>(e, F, 0x54, 0x48, 0x34, 0x30, 0x5C, 0x60, true);
                    e.wf(F + 0x40, d1);
                    const float d2 = l3a_dist2d<R>(e, F, 0x54, 0x38, 0x34, 0x4C, 0x74, 0x78, true);
                    e.wf(F + 0x24, d2);
                    const float d3 = l3a_dist2d<R>(e, F, 0x50, 0x48, 0x58, 0x30, 0x64, 0x68, false);
                    e.wf(F + 0x44, d3);
                    const float d4 = l3a_dist2d<R>(e, F, 0x50, 0x38, 0x58, 0x4C, 0x6C, 0x70, false);
                    e.wf(F + 0x3C, d4);
                    const float sw = st<R>((R)d3 + (R)d2);              // 70E2FD
                    const float cur = st<R>((R)d4 + (R)d1);             // 70E30D
                    if (cur > sw) {                                     // 70E31D fcompi; jbe
                        const u32 a = e.r32(sj), b = e.r32(si);
                        e.w32(si, a);
                        e.w32(sj, b);
                        const u32 fj = x87copy(e.r32(sj + 0x30)), fi = e.r32(si + 0x30);
                        e.w32(si + 0x30, fj);
                        e.w32(sj + 0x30, fi);
                    }
                }
                if (!((i32)(j + 1) < (i32)e.r32(g + 0x4F8))) break;     // 70E358
            }
        }
        if (!((i32)(i + 1) < (i32)e.r32(g + 0x4F8))) break;             // 70E380
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 007ADD70 BSP_EntityCommand_PathCursorFollowStep
// (c)(pos2*, r, n, heading, k, wrap) ret 18h -> eax 0/1. c+4 = point list (vtC count), c+8 index, c+0Ch mode,
// c+10h direction byte. Looks ahead from the index (step +-1, wraps) over up to N points (mode 1/2: to the end,
// 3: count-2, else n; (u8)n == 0 caps at 1) while the point (vt4) is within r of pos; with 0 < k < 1 a point also
// needs |pos-point| < (k + (1-k)|sin(wrap(heading - (pi/2 - atan2(dz, dx))))|) * r. Then advances the cursor
// (vt8(NextIndex)) past the reached points and returns 1 when the path end is reached.
// CRT _CIatan2 0xBF701A computed natively (atan2(dz, dx), FSTP dword).
template <class R, class E> u32 l3a_cursor_end(E& e, u32 s) {
    const u32 lst = e.r32(s + 4);
    if (!lst) return 1;                                                 // 7AE011
    if ((i32)call_i(e, vfn(e, lst, 0xC), lst, {}) <= 0) return 1;       // 7AE01C
    if (e.r32(s + 0xC) != 1) return 0;
    if (e.r8(s + 0x10)) {
        const u32 l2 = e.r32(s + 4);
        if (call_i(e, vfn(e, l2, 0xC), l2, {}) - 1 == e.r32(s + 8)) return 1;   // 7AE03A
        if (e.r8(s + 0x10)) return 0;
    }
    return e.r32(s + 8) == 0 ? 1 : 0;                                   // 7AE042
}
template <class R, class E> u32 path_cursor_follow_step_7add70(E& e, u32 s, u32 pos, u32 rb, u32 n, u32 hd, u32 kb, u32 wrap) {
    constexpr u32 kSubWrapped = ::game::exe::fn::math::turnBetween, kNextIndex = ::game::exe::fn::scene::EntityCommand_PathCursorNextIndex;
    u32 idx = e.r32(s + 8);
    const u32 l0 = e.r32(s + 4);
    const i32 cnt = (i32)call_i(e, vfn(e, l0, 0xC), l0, {});           // 7ADD84
    const u32 mode = e.r32(s + 0xC);
    i32 step;
    i32 lim;
    if (mode == 1 || mode == 2) {
        if (e.r8(s + 0x10)) { step = 1; lim = cnt - (i32)idx; } else { step = -1; lim = (i32)idx; }
    } else if (mode == 3) {
        lim = cnt - 2;
        step = e.r8(s + 0x10) ? 1 : -1;
    } else {
        lim = (i32)n;
    }
    if (mode != 1 && mode != 2 && mode != 3) step = 0;                  // (exe: [esp+10h] left unset; see note)
    const float r = fbits(rb);
    const float r2 = st<R>((R)r * (R)r);                                // 7ADDDE
    if ((u8)n == 0 && lim > 1) lim = 1;                                 // 7ADDD9
    u32 bl = 0;
    i32 k = 0;
    bool to_end = false;
    if (lim <= 0) {
        to_end = true;                                                  // 7ADDFA -> 7AE002
    } else {
        const u32 mark = e.local_mark();
        const u32 out = e.local(16);
        bool hit = false;
        for (;;) {                                                      // 7ADE00
            const u32 p = call_i(e, vfn(e, s, 4), s, {out, idx});
            const u32 px = x87copy(e.r32(p)), pz = x87copy(e.r32(p + 8));
            const float dx = st<R>((R)fbits(px) - ld<R>(e, pos));
            const float dz = st<R>((R)fbits(pz) - ld<R>(e, pos + 4));
            const float d2 = st<R>((R)dz * (R)dz + (R)dx * (R)dx);
            bl = r2 > d2 ? 1 : 0;                                       // 7ADE61 fcompi; jbe
            idx += (u32)step;
            if ((i32)idx >= cnt) idx = 0;
            else if ((i32)idx < 0) idx += (u32)cnt;
            if (bl) {
                const float kf = fbits(kb);
                if (!(kf > 0.0f) || !(1.0f > kf)) { hit = true; break; }  // 7ADE91 / 7ADEA6 -> 7ADF67
                const float at = (float)std::atan2((double)dz, (double)dx);    // 7ADEB1 _CIatan2
                float a = st<R>((R)1.5707963705062866 - (R)at);
                if ((R)0.0 > (R)a) a = st<R>((R)a + (R)6.2831854820251465);
                const float w = (float)(R)call_d(e, kSubWrapped, 0, {hd, bitsf(a)});   // 7ADEEE
                const float sn = l3a_fsin(w);                           // 7ADEFB fsin
                const float as = fbits(bitsf(sn) & 0x7FFFFFFFu);
                const float q = st<R>(((R)kf + ((R)1.0 - (R)kf) * (R)as) * (R)r);   // 7ADF13..7ADF2A
                if ((R)q * (R)q > (R)d2) { bl = 1; hit = true; break; } // 7ADF40 fcompi; ja
                bl = 0;
            }
            ++k;                                                        // 7ADF4E
            if (!(k < lim)) break;
        }
        e.local_release(mark);
        i32 adv;
        if (hit) {
            adv = k + 1;                                                // 7ADF6B
            if (adv == 0) hit = false;                                  // (never)
        }
        if (!hit) {                                                     // 7ADF74
            if (bl) return l3a_cursor_end<R>(e, s);
            if ((u8)wrap == 0) return 0;
            adv = 1;
            bl = 1;
        }
        if (adv <= 0) {                                                 // 7ADF8D
            if (!bl) return 0;
            return l3a_cursor_end<R>(e, s);
        }
        for (;;) {                                                      // 7ADF90
            const u32 lst = e.r32(s + 4);
            if (!lst || (i32)call_i(e, vfn(e, lst, 0xC), lst, {}) <= 0) break;
            if (e.r32(s + 0xC) == 1) {
                bool stop = false;
                if (e.r8(s + 0x10)) {
                    const u32 l2 = e.r32(s + 4);
                    if (call_i(e, vfn(e, l2, 0xC), l2, {}) - 1 == e.r32(s + 8)) stop = true;
                    else if (!e.r8(s + 0x10) && e.r32(s + 8) == 0) stop = true;
                } else if (e.r32(s + 8) == 0) {
                    stop = true;
                }
                if (stop) break;
            }
            bl = 0;
            const u32 ni = call_i(e, kNextIndex, s, {});                // 7ADFDF
            call_v(e, vfn(e, s, 8), s, {ni});                           // 7ADFE9
            if (--adv <= 0) return 0;                                   // 7ADFEB
        }
        if (!bl) return 0;                                              // 7ADFFE
        return l3a_cursor_end<R>(e, s);
    }
    (void)to_end;
    return l3a_cursor_end<R>(e, s);
}

}  // namespace ue
