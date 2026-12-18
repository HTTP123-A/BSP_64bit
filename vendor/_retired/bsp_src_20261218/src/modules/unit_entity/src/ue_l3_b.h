// ue_l3_b.h - luot 3 worker b: BreakInTwo 935D30 + UnitController/tickable/impulse (fn 130-149). CHUA THU trong game.
// Helpers: prefix l3b_ (no clash with other headers). Template<class E> (and R for x87 math), namespace ue.
// Translated from bsp_vanilla.exe (asm/lin/<VA>.asm, capstone); comments give the exe address followed.
#pragma once
#include "ue_env.h"

namespace ue {

constexpr u32 kL3bCollectChildrenByPrefix = ::game::exe::fn::other::BSP_Node_CollectChildrenByNamePrefix;   // thiscall(node)(vec*, prefix) ret 8
constexpr u32 kL3bNodeCopyLocalPosition = ::game::exe::fn::planes::placeOfPart;     // thiscall(node)(out) ret 4 -> eax
constexpr u32 kL3bNodeAssignName = ::game::exe::fn::node::assignName;            // thiscall(node)(str*) ret 4
constexpr u32 kL3bPoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;                   // -> eax (stack args ignored)
constexpr u32 kL3bPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;                // thiscall(pool)(p, n, 1) ret 0Ch
constexpr u32 kL3bGunApplyWreckVisibility = ::game::exe::fn::gun::showState;   // thiscall(gun)
constexpr u32 kL3bGroupGetCurrentType = ::game::exe::fn::scene::typeGroup;       // -> eax (reads a global, ECX ignored)
constexpr u32 kL3bGroupEnableAutoSphere = ::game::exe::fn::other::BSP_Group_EnableAutomaticWorldSphere;     // thiscall(grp)
constexpr u32 kL3bTickableConstruct = ::game::exe::fn::other::BSP_TickableGameEntity_Construct;         // thiscall(p) -> eax
constexpr u32 kL3bSetWorldPoseMatrix = ::game::exe::fn::entity::setWorldPoseMatrix;        // thiscall(ent)(m4x4*) ret 4
constexpr u32 kL3bInstallCollision = ::game::exe::fn::planes::BSP_TickableGameEntity_InstallCollision;          // thiscall(ent)(rec*) ret 4
constexpr u32 kL3bNodeFindChildByName = ::game::exe::fn::scene::findChild;       // thiscall(node)(str*, 1) ret 8 -> eax
constexpr u32 kL3bAttachFires = ::game::exe::fn::other::BSP_TickableEntityAttachFires;               // thiscall(ent)(node) ret 4
constexpr u32 kL3bNodeGetInverseWorld = ::game::exe::fn::physics::matrixToPart;       // thiscall(node) -> eax (m4x4*)
constexpr u32 kL3bNodeSetParent = ::game::exe::fn::node::putBelow;             // thiscall(node)(parent) ret 4
constexpr u32 kL3bMissionEntityKill = ::game::exe::fn::entity::remove;         // thiscall(ent)(1) ret 4
constexpr u32 kL3bBodyFirst = ::game::exe::fn::hullBody::firstShape;                 // thiscall(phys) -> eax ([ecx+70h])
constexpr u32 kL3bBodySet30 = ::game::exe::fn::ship::clearShape, kL3bBodySet2C = ::game::exe::fn::shape::setFlag;   // thiscall(body)(v) ret 4
constexpr u32 kL3bPointEffectFromPos = ::game::exe::fn::effect::startAtPlace;        // ECX = out holder, EDX = mgr, (ref, pos*, 0, 0) ret 10h -> eax
constexpr u32 kL3bNameStern = ::game::exe::var::text::HATULLYA, kL3bNameBow = ::game::exe::var::text::ELELLYE;   // 8- and 7-character part names

// NativeString {len, buf} built from a constant / C string (936A4E .. 936A7F pattern).
template <class E> inline void l3b_str_make(E& e, u32 s, u32 src, u32 n) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, kNativeStringResize, s, {n, 1});
    const u32 buf = e.r32(s + 4);
    if (buf) call_v(e, kMemcpy, 0, {buf, src, e.r32(s) + 1});
}
template <class E> inline void l3b_str_free(E& e, u32 s) {
    const u32 buf = e.r32(s + 4);
    if (!buf) return;
    const u32 n = e.r32(s) + 1;
    const u32 pool = call_i(e, kL3bPoolGet, 0, {});
    call_v(e, kL3bPoolReturn, pool, {buf, n, 1});
}
// Group check of 9361E4 / 936C06: vt0C(GetCurrentType()) -> EnableAutomaticWorldSphere.
template <class E> inline void l3b_group_sphere(E& e, u32 n) {
    const u32 slot = e.r32(n) + 0xC;
    const u32 t = call_i(e, kL3bGroupGetCurrentType, 0, {});
    if (call_i(e, e.r32(slot), n, {t}) & 0xFF) call_v(e, kL3bGroupEnableAutoSphere, n, {});
}
// sign of a float as written by 936331..936357 (fcomi 0 > r -> -1, comiss r > 0 -> 1, else 0; NaN -> 0)
inline i32 l3b_sign(float r) { return (0.0f > r) ? -1 : ((r > 0.0f) ? 1 : 0); }
// new 398h + memset + TickableGameEntity_Construct, then vt98(0, [game+19CCh], identity at f+78h) (936208 / 936589)
template <class E> u32 l3b_new_half(E& e, u32 f) {
    const u32 p = call_i(e, kOperatorNew, 0, {0x398});
    call_v(e, kMemset, 0, {p, 0, 0x398});
    const u32 h = p ? call_i(e, kL3bTickableConstruct, p, {}) : 0;
    ident16(e, f + 0x78);
    const u32 g = e.r32(kGame);
    call_v(e, vfn(e, h, 0x98), h, {0, e.r32(g + 0x19CC), f + 0x78});
    return h;
}
template <class R> inline float l3b_mul(float a, float b) { return st<R>((R)a * (R)b); }
template <class R> inline float l3b_add(float a, float b) { return st<R>((R)a + (R)b); }
template <class R> inline float l3b_sub(float a, float b) { return st<R>((R)a - (R)b); }

// ---------------------------------------------------------------- 00935D30 BSP_UnitController_BreakInTwo (ctrl)
// Frame f mirrors the exe locals ([esp+X] after the 4 register pushes = f+X): f+14h NativeString / scratch, f+4Ch
// collision record {unit, node, pos[3], side}, f+64h wreck node, f+68h vector<node*>, f+78h 4x4 scratch, f+B8h stern
// world 4x4, f+F8h bow world 4x4, f+13Ch transformed point. SEH frame of the exe not rebuilt (HOOK_NOTES).
template <class R, class E> void ctrl_break_in_two_935d30(E& e, u32 s) {
    const u32 mark = e.local_mark();
    const u32 f = e.local(0x150);
    const u32 vec = f + 0x68;
    {
        const u32 r = e.r32(e.r32(s + 0x1C) + 0x360);                    // 935D54
        const u32 root = r ? e.r32(r + 0x160) : 0;
        call_v(e, kL3bCollectChildrenByPrefix, root, {vec, ::game::exe::var::text::hajobelso});   // 935D80
    }
    for (u32 i = 0;; ++i) {                                              // 935D90
        u32 b = e.r32(vec + 4);
        if (!b || i >= (u32)((i32)(e.r32(vec + 8) - b) >> 2)) break;
        call_v(e, kSceneNodeSetVisibilityFactor, e.r32(b + 4 * i), {0x3F800000u, 0});   // 935DB7
        b = e.r32(vec + 4);
        if (!b || i >= (u32)((i32)(e.r32(vec + 8) - b) >> 2)) { invalid_param(e); b = e.r32(vec + 4); }
        const u32 node = e.r32(b + 4 * i);                               // 935DE2
        if (!b || i >= (u32)((i32)(e.r32(vec + 8) - b) >> 2)) { invalid_param(e); b = e.r32(vec + 4); }
        const u32 p = call_i(e, kL3bNodeCopyLocalPosition, e.r32(b + 4 * i), {f + 0x13C});   // 935E04
        const R k = (R)100000.0;                                         // [CF81F0] double 1e5 (exact in float)
        const float y = st<R>(ld<R>(e, p + 4) - k);                      // 935E16
        const float z = st<R>(ld<R>(e, p + 8) - k);                      // 935E24
        const float x = st<R>(ld<R>(e, p) - k);                          // 935E2A fsubr
        e.wf(f + 0x10, y);
        e.wf(f + 0x34, z);
        e.wf(f + 0x14, x);
        e.wf(f + 0x18, y);
        e.wf(f + 0x1C, z);
        call_v(e, vfn(e, node, 0x2C), node, {f + 0x14});                // 935E45
    }
    for (u32 k = 0; k < 2; ++k) {                                        // 935E4F / 935F69: world 4x4 copies (movss)
        const u32 n = e.r32(s + (k ? 0x374 : 0x370));
        refresh_node(e, n);
        const u32 dst = f + (k ? 0xB8 : 0xF8);
        for (u32 j = 0; j < 16; ++j) e.w32(dst + 4 * j, e.r32(n + 0xF0 + 4 * j));
    }
    l3b_str_make(e, f + 0x14, kL3bNameStern, 8);                         // 9360A5
    call_v(e, kL3bNodeAssignName, e.r32(s + 0x374), {f + 0x14});         // 9360DB
    l3b_str_free(e, f + 0x14);
    l3b_str_make(e, f + 0x14, kL3bNameBow, 7);                           // 936117
    call_v(e, kL3bNodeAssignName, e.r32(s + 0x370), {f + 0x14});         // 93614D
    l3b_str_free(e, f + 0x14);
    for (u32 g = e.r32(e.r32(s + 0x1C) + 0x48); g; g = e.r32(g + 0x44)) {   // 936179 guns: wreck visibility
        if ((call_i(e, vfn(e, g, 0x5C), g, {0x20}) & 0xFF) && e.r32(g + 0x3C0)) call_v(e, kL3bGunApplyWreckVisibility, g, {});
    }
    u32 wreck;
    {
        const u32 u = e.r32(s + 0x1C);                                   // 9361AB
        const u32 slot = e.r32(e.r32(u + 0x4A4)) + 0x10;
        const u32 a = call_i(e, vfn(e, u, 0x190), u, {});                // 9361C2 (returns 6; the push 0 before it is vt10's 2nd arg, L 13/12)
        const u32 o = e.r32(e.r32(s + 0x1C) + 0x4A4);
        wreck = call_i(e, e.r32(slot), o, {a, 0});                        // 9361D0
        e.w32(f + 0x64, wreck);
        call_v(e, kSceneNodeSetVisibilityFactor, wreck, {0x3F800000u, 0});   // 9361DF
        l3b_group_sphere(e, wreck);                                      // 9361E4
    }
    const u32 kLo = ::game::exe::floatBits(-1.0f), kHi = 0x3F800000u;                      // [D7A260] -1, fld1
    // ---- bow half (node +370h, 4x4 A at f+F8h): pos = ((T + r6*A.row2) + m2*A.row0) + m1*A.row1
    const u32 h1 = l3b_new_half(e, f);                                   // 936208
    call_v(e, kL3bSetWorldPoseMatrix, h1, {f + 0xF8});                   // 93630A
    {
        const u32 A = f + 0xF8;
        const float r1 = (float)call_d(e, kRandomUniform, 1, {kLo, kHi});   // 936328 fstp
        e.wf(f + 0x10, r1);
        const i32 side = l3b_sign(r1);
        e.w32(f + 0x4C, e.r32(s + 0x1C));                                // 93636B
        e.w32(f + 0x50, e.r32(s + 0x370));                               // 936384
        e.wf(f + 0x14, (float)side);                                     // 93637E cvtsi2ss
        const float r2 = (float)call_d(e, kRandomUniform, 1, {kLo, kHi});   // 936388
        e.wf(f + 0x10, r2);
        const float r3 = (float)call_d(e, kRandomUniform, 1, {kLo, kHi});   // 9363A5
        e.wf(f + 0x20, r3);
        const i32 sg2 = l3b_sign(r2);                                    // 9363B4
        e.w32(f + 0x10, (u32)sg2);
        const double q1 = call_d(e, kRandomUniform, 1, {0, 0x3FC00000u});      // 9363ED (0, 1.5)
        const float m1 = st<R>((R)q1 * (R)sg2);                          // 9363F2 fimul
        e.wf(f + 0x34, m1);
        e.wf(f + 0x3C, l3b_mul<R>(e.rf(A + 0x10), m1));                 // 936413
        e.wf(f + 0x2C, l3b_mul<R>(e.rf(A + 0x14), m1));                 // 936422
        e.wf(f + 0x24, l3b_mul<R>(m1, e.rf(A + 0x18)));                 // 936428
        const i32 sg3 = l3b_sign(r3);                                    // 9363FF comiss
        e.w32(f + 0x10, (u32)sg3);
        const double q2 = call_d(e, kRandomUniform, 1, {0, 0x3FC00000u});      // 936460
        const float m2 = st<R>((R)q2 * (R)sg3);                          // 936465 fimul
        e.wf(f + 0x20, m2);
        e.wf(f + 0x38, l3b_mul<R>(m2, e.rf(A)));                        // 936478
        e.wf(f + 0x40, l3b_mul<R>(e.rf(A + 4), m2));                    // 93648A
        e.wf(f + 0x44, l3b_mul<R>(m2, e.rf(A + 8)));                    // 936490
        const float r6 = (float)call_d(e, kRandomUniform, 1, {::game::exe::floatBits(1e+01f), ::game::exe::floatBits(2e+01f)});   // 9364AE (10, 20)
        e.wf(f + 0x20, r6);
        e.w32(f + 0x60, e.r32(f + 0x14));                                // 9364D3 movss (side)
        e.wf(f + 0x20, l3b_mul<R>(e.rf(A + 0x20), r6));                 // 9364D1
        e.wf(f + 0x34, l3b_mul<R>(e.rf(A + 0x24), r6));                 // 9364E6
        e.wf(f + 0x10, l3b_mul<R>(r6, e.rf(A + 0x28)));                 // 9364EC
        e.wf(f + 0x20, l3b_add<R>(e.rf(A + 0x30), e.rf(f + 0x20)));     // 9364FE T + v3
        e.wf(f + 0x34, l3b_add<R>(e.rf(A + 0x34), e.rf(f + 0x34)));
        e.wf(f + 0x10, l3b_add<R>(e.rf(A + 0x38), e.rf(f + 0x10)));
        e.wf(f + 0x38, l3b_add<R>(e.rf(f + 0x20), e.rf(f + 0x38)));     // 936528 + v2
        e.wf(f + 0x40, l3b_add<R>(e.rf(f + 0x34), e.rf(f + 0x40)));
        e.wf(f + 0x44, l3b_add<R>(e.rf(f + 0x10), e.rf(f + 0x44)));
        e.wf(f + 0x3C, l3b_add<R>(e.rf(f + 0x38), e.rf(f + 0x3C)));     // 93654C + v1
        e.wf(f + 0x2C, l3b_add<R>(e.rf(f + 0x40), e.rf(f + 0x2C)));
        e.wf(f + 0x24, l3b_add<R>(e.rf(f + 0x44), e.rf(f + 0x24)));
        e.w32(f + 0x54, e.r32(f + 0x3C));                                // 93656C fld/fstp of sums (quiet: plain copy)
        e.w32(f + 0x58, e.r32(f + 0x2C));
        e.w32(f + 0x5C, e.r32(f + 0x24));
        call_v(e, kL3bInstallCollision, h1, {f + 0x4C});                 // 936584
    }
    // ---- stern half (node +374h, 4x4 B at f+B8h): pos = ((T - n3*B.row2) + n2*B.row0) + n1*B.row1, side kept
    const u32 h2 = l3b_new_half(e, f);                                   // 936589
    call_v(e, kL3bSetWorldPoseMatrix, h2, {f + 0xB8});                   // 93668C
    {
        const u32 B = f + 0xB8;
        e.w32(f + 0x50, e.r32(s + 0x374));                               // 9366A0
        const float t1 = (float)call_d(e, kRandomUniform, 1, {kLo, kHi});   // 9366B2
        e.wf(f + 0x10, t1);
        const float t2 = (float)call_d(e, kRandomUniform, 1, {kLo, kHi});   // 9366D2
        e.wf(f + 0x24, t2);
        const i32 sa = l3b_sign(t1);                                     // 9366E1
        e.w32(f + 0x10, (u32)sa);
        const double q1 = call_d(e, kRandomUniform, 1, {0, 0x3FC00000u});      // 936721
        const float n1 = st<R>((R)q1 * (R)sa);                           // 936726 fimul
        e.wf(f + 0x14, n1);
        e.wf(f + 0x38, l3b_mul<R>(e.rf(B + 0x10), n1));                 // 936745
        e.wf(f + 0x20, l3b_mul<R>(e.rf(B + 0x14), n1));
        e.wf(f + 0x34, l3b_mul<R>(n1, e.rf(B + 0x18)));
        const i32 sb = l3b_sign(t2);                                     // 936733 comiss
        e.w32(f + 0x10, (u32)sb);
        const double q2 = call_d(e, kRandomUniform, 1, {0, 0x3FC00000u});      // 936797
        const float n2 = st<R>((R)q2 * (R)sb);                           // 93679C fimul
        e.wf(f + 0x14, n2);
        e.wf(f + 0x3C, l3b_mul<R>(n2, e.rf(B)));                        // 9367B2
        e.wf(f + 0x44, l3b_mul<R>(e.rf(B + 4), n2));
        e.wf(f + 0x40, l3b_mul<R>(n2, e.rf(B + 8)));
        const float n3 = (float)call_d(e, kRandomUniform, 1, {::game::exe::floatBits(1e+01f), ::game::exe::floatBits(2e+01f)});   // 9367E8 (10, 20)
        e.wf(f + 0x14, l3b_mul<R>(e.rf(B + 0x20), n3));                 // 936805
        e.wf(f + 0x24, l3b_mul<R>(e.rf(B + 0x24), n3));
        e.wf(f + 0x2C, l3b_mul<R>(n3, e.rf(B + 0x28)));
        e.wf(f + 0x14, l3b_sub<R>(e.rf(B + 0x30), e.rf(f + 0x14)));     // 93682C T - w3
        e.wf(f + 0x24, l3b_sub<R>(e.rf(B + 0x34), e.rf(f + 0x24)));
        e.wf(f + 0x2C, l3b_sub<R>(e.rf(B + 0x38), e.rf(f + 0x2C)));
        e.wf(f + 0x14, l3b_add<R>(e.rf(f + 0x14), e.rf(f + 0x3C)));     // 936856 + w2
        e.wf(f + 0x24, l3b_add<R>(e.rf(f + 0x24), e.rf(f + 0x44)));
        e.wf(f + 0x2C, l3b_add<R>(e.rf(f + 0x2C), e.rf(f + 0x40)));
        e.wf(f + 0x14, l3b_add<R>(e.rf(f + 0x14), e.rf(f + 0x38)));     // 93687A + w1
        e.wf(f + 0x24, l3b_add<R>(e.rf(f + 0x24), e.rf(f + 0x20)));
        e.wf(f + 0x2C, l3b_add<R>(e.rf(f + 0x2C), e.rf(f + 0x34)));
        e.w32(f + 0x54, e.r32(f + 0x14));                                // 93689A
        e.w32(f + 0x58, e.r32(f + 0x24));
        e.w32(f + 0x5C, e.r32(f + 0x2C));
        call_v(e, kL3bInstallCollision, h2, {f + 0x4C});                 // 9368B2 (f+4Ch unit, f+60h side of the bow half)
    }
    // ---- fires on both halves
    const u32 wk = e.r32(f + 0x64);
    l3b_str_make(e, f + 0x14, kL3bNameBow, 7);                           // 9368C7
    call_v(e, kL3bAttachFires, h1, {call_i(e, kL3bNodeFindChildByName, wk, {f + 0x14, 1})});   // 9368FD / 936905
    l3b_str_free(e, f + 0x14);
    l3b_str_make(e, f + 0x14, kL3bNameStern, 8);                         // 936941
    call_v(e, kL3bAttachFires, h2, {call_i(e, kL3bNodeFindChildByName, wk, {f + 0x14, 1})});   // 936977 / 93697F
    l3b_str_free(e, f + 0x14);
    e.w32(h1 + 0x33C, h2);                                               // 9369AF
    e.w32(h2 + 0x33C, h1);
    // ---- re-parent the wreck node of every gun to the half its point (root-local z vs class +580h) falls in
    for (u32 g = e.r32(e.r32(s + 0x1C) + 0x48); g; g = e.r32(g + 0x44)) {   // 9369BE
        if (!(call_i(e, vfn(e, g, 0x5C), g, {0x20}) & 0xFF)) continue;
        const u32 r = e.r32(e.r32(s + 0x1C) + 0x360);                    // 9369E7
        const u32 root = r ? e.r32(r + 0x160) : 0;
        const u32 inv = call_i(e, kL3bNodeGetInverseWorld, e.r32(root + 0xC), {});   // 936A01
        for (u32 j = 0; j < 16; ++j) e.w32(f + 0x78 + 4 * j, e.r32(inv + 4 * j));    // 936A19 rep movsd
        const u32 gr = e.r32(g + 0x360);                                 // 936A08
        if (!gr) continue;
        const u32 gn = e.r32(gr + 0x160);
        if (!gn || !e.r32(gn + 0xC)) continue;
        const u32 name = call_i(e, vfn(e, g, 0x10), g, {});              // 936A40
        u32 len = 0;
        while (e.r8(name + len)) ++len;                                  // 936A51 inline strlen
        l3b_str_make(e, f + 0x14, name, len);                            // 936A63
        const u32 part = call_i(e, kL3bNodeFindChildByName, e.r32(f + 0x64), {f + 0x14, 1});   // 936A95
        l3b_str_free(e, f + 0x14);
        refresh_node(e, part);                                           // 936AC3
        for (u32 j = 0; j < 16; ++j) e.w32(f + 0xB8 + 4 * j, e.r32(part + 0xF0 + 4 * j));   // 936AE2 rep movsd
        call_i(e, kVector3fTransformAffinePoint, f + 0xE8, {f + 0x13C, f + 0x78});   // 936AF8 (world T row)
        const u32 cls = e.r32(e.r32(s + 0x1C) + 0x538);                  // 936B04
        const bool bow = e.rf(f + 0x144) > e.rf(cls + 0x580);           // 936B19 fcompi; jbe (NaN -> stern)
        const u32 str = f + (bow ? 0x24 : 0x2C);
        l3b_str_make(e, str, bow ? kL3bNameBow : kL3bNameStern, bow ? 7 : 8);   // 936B2F / 936B9C
        call_v(e, kL3bNodeSetParent, part, {call_i(e, kL3bNodeFindChildByName, e.r32(f + 0x64), {str, 1})});   // 936B6D / 936BDA
        l3b_str_free(e, str);
        l3b_group_sphere(e, part);                                       // 936C06
    }
    // ---- kill the unit, wake the bodies, splash effect
    {
        const u32 u0 = e.r32(s + 0x1C);                                  // 936C32
        e.w32(s + 0x374, 0);
        e.w32(s + 0x370, 0);
        call_v(e, kL3bMissionEntityKill, u0, {1});                       // 936C45
    }
    const u32 phys = e.r32(s + 0x2C);
    if (phys) {
        for (u32 b = call_i(e, kL3bBodyFirst, phys, {}); b; b = e.r32(b + 0x208)) {   // 936C51
            call_v(e, kL3bBodySet30, b, {0});
            call_v(e, kL3bBodySet2C, b, {0});
        }
    }
    const u32 u = e.r32(s + 0x1C);                                       // 936C7A
    if (e.r8(u + 0xC8) == 0) {                                           // inline Entity world pose refresh
        if (e.r32(u + 0x3C)) call_v(e, kEntityPoseRefreshWorld, e.r32(u + 0x3C), {});   // 936C9A
        const u32 par = e.r32(u + 0x3C);
        const u32 src = par ? call_i(e, kMatrixMultiply4x4, u + 0x74, {f + 0x78, par + 0xCC}) : u + 0x74;   // 936CB7
        for (u32 j = 0; j < 16; ++j) e.w32(u + 0xCC + 4 * j, x87copy(e.r32(src + 4 * j)));   // 936CC1 fld/fstp
        e.w8(u + 0xC8, 1);
        e.w8(u + 0x10C, 0);
    }
    {
        const u32 mgr = e.r32(e.r32(kGame) + 0x19EC);                    // 936D39
        const u32 cfg = call_i(e, kGameSettingsGet, 0, {});              // 936D43
        const u32 ref = e.r32(cfg + 0x3A8);
        if (ref) ref_add(e, ref);                                        // 936D61
        const u32 a[4] = {ref, u + 0xFC, 0, 0};
        const u32 ret = e.call(kL3bPointEffectFromPos, f + 0x14, a, 4, RET_EAX, mgr).eax;   // 936D6D
        const u32 fx = e.r32(ret);
        const u32 h = e.r32(f + 0x14);
        if (h) ref_release(e, h);                                        // 936D7C
        e.w8(fx + 9, 1);                                                 // 936D94
    }
    const u32 vb = e.r32(vec + 4);
    if (vb) call_v(e, kFree, 0, {vb});                                   // 936DA1
    e.local_release(mark);
}

// ---------------------------------------------------------------- 009377E0 BSP_UnitController_OnCollisionContact (ctrl)(contact)
// contact: +0 / +4 shape A / B, +8 point, +38h normal. Leaf getters run inline (2-insn exe leaves, no hook):
// C32450 [x+2Ch], C32490 [x+4], C31EA0 [x+6Ch], C35300 x+2Ch, C31F20 / C31F40 copy [[b+4]+0Ch..] / [[b+4]+0..].
constexpr u32 kL3bClearShapeCollisionBits = ::game::exe::fn::hullBody::breakPeriscope;   // thiscall(ctrl)
constexpr u32 kL3bContactAgeSeconds = ::game::exe::fn::unit::contactAgeSeconds;         // thiscall(unit) -> st0
constexpr u32 kL3bContactIsRecent = ::game::exe::fn::other::BSP_UnitContactIsRecent;           // thiscall(unit) -> al
constexpr u32 kL3bVec3Length = ::game::exe::fn::math::length;                // thiscall(v3) -> st0
constexpr u32 kL3bKamikazeDetonate = ::game::exe::fn::ships::BSP_ShipUnit_OnCollisionKamikazeDetonate;          // thiscall(unit)(pt*, f, other, 0) ret 10h
template <class E> inline void l3b_copy3(E& e, u32 dst, u32 src) {
    for (u32 j = 0; j < 3; ++j) e.w32(dst + 4 * j, e.r32(src + 4 * j));
}
// point velocity of body b at p: v + w x (p - com) (937922..9379D4); writes r (f+r), w copy (f+wo), v copy (f+vo)
template <class R, class E> void l3b_point_vel(E& e, u32 b, u32 p, u32 wo, u32 vo, float out[3]) {
    const u32 com = b + 0x2C;
    const float rx = st<R>(ld<R>(e, p) - ld<R>(e, com));
    const float ry = st<R>(ld<R>(e, p + 4) - ld<R>(e, com + 4));
    const float rz = st<R>(ld<R>(e, p + 8) - ld<R>(e, com + 8));
    l3b_copy3(e, wo, e.r32(b + 4) + 0xC);                               // C31F20
    const R wx = ld<R>(e, wo), wy = ld<R>(e, wo + 4), wz = ld<R>(e, wo + 8);
    const float cx = st<R>(wy * (R)rz - wz * (R)ry);                     // 93796F fsubrp
    const float cy = st<R>(wz * (R)rx - wx * (R)rz);                     // 93799F
    const float cz = st<R>(wx * (R)ry - wy * (R)rx);                     // 9379AB
    l3b_copy3(e, vo, e.r32(b + 4));                                      // C31F40
    out[0] = l3b_add<R>(e.rf(vo), cx);
    out[1] = l3b_add<R>(e.rf(vo + 4), cy);
    out[2] = l3b_add<R>(e.rf(vo + 8), cz);
}
template <class R, class E> void ctrl_on_collision_contact_9377e0(E& e, u32 s, u32 c) {
    const u32 t1 = e.r32(e.r32(c + 4) + 0x2C);                           // 9377F4
    const u32 t0 = e.r32(e.r32(c) + 0x2C);                               // 9377FF
    const u32 U = e.r32(e.r32(s + 8) + 0x1C);                            // 93780B
    const u32 b0 = e.r32(e.r32(c) + 4);                                  // 937814
    const u32 b1 = e.r32(e.r32(c + 4) + 4);                              // 93781E
    u32 oth = e.r32(b1 + 0x6C);                                          // 937827
    if (!(oth && (call_i(e, vfn(e, oth, 0x5C), oth, {6}) & 0xFF))) oth = 0;   // 93783B
    if ((t0 & 2) && oth) call_v(e, kL3bClearShapeCollisionBits, e.r32(s + 8), {});   // 937865
    if (t1 == 8) {                                                       // 93786A
        e.w8(U + 0x1010, 1);
        return;
    }
    bool flag = oth != 0;                                                // 937886
    const u32 cls = e.r32(U + 0x538);
    bool go = e.rf(cls + 0x510) > 0.0f || e.rf(cls + 0x514) > 0.0f;      // 9378A9 comiss
    if (!go && oth) {
        const u32 c2 = e.r32(oth + 0x538);
        go = e.rf(c2 + 0x510) > 0.0f || e.rf(c2 + 0x514) > 0.0f;
    }
    if (go) flag = true;                                                 // 9378DF
    if (flag) {                                                          // 9378ED
        bool clr = false;
        if ((i32)e.r32(U + 0x6B8) >= 0) clr = 3.0 > call_d(e, kL3bContactAgeSeconds, U, {});   // 937901 fcompi; ja
        if (!clr && oth) clr = (call_i(e, kL3bContactIsRecent, oth, {}) & 0xFF) != 0;   // 93790D
        if (clr) flag = false;
    }
    const u32 mark = e.local_mark();
    const u32 f = e.local(0x60);
    const u32 p = c + 8;
    float va[3], vb[3];
    l3b_point_vel<R>(e, b0, p, f + 0x50, f + 0x44, va);                  // 93791B..9379D4
    for (u32 j = 0; j < 3; ++j) e.wf(f + 0x50 + 4 * j, va[j]);          // 9379D8
    l3b_point_vel<R>(e, b1, p, f + 0x44, f + 0x5C, vb);                  // 9379F0..937AA4
    for (u32 j = 0; j < 3; ++j) e.wf(f + 0x44 + 4 * j, vb[j]);          // 937AAC fst
    const float dx = l3b_sub<R>(va[0], vb[0]);                           // 937AC4 fsubrp
    const float dy = l3b_sub<R>(va[1], vb[1]);
    const float dz = l3b_sub<R>(va[2], vb[2]);
    const float dot = st<R>(((R)e.rf(c + 0x3C) * (R)dy + (R)e.rf(c + 0x38) * (R)dx) + (R)e.rf(c + 0x40) * (R)dz);   // 937ADC
    e.wf(f + 0x38, l3b_mul<R>(e.rf(c + 0x38), dot));                    // 937B06
    e.w32(f + 0x3C, 0);                                                  // 937AE3 movss 0
    e.wf(f + 0x40, l3b_mul<R>(dot, e.rf(c + 0x40)));                    // 937B10
    const float lb = (float)call_d(e, kL3bVec3Length, f + 0x44, {});     // 937B1B fstp
    const double la = call_d(e, kL3bVec3Length, f + 0x50, {});           // 937B28
    const bool faster = (double)lb > la;                                 // 937B31 fcompi; jbe
    if (flag && !faster) {                                               // 937B3D
        const float n = (float)call_d(e, kL3bVec3Length, f + 0x38, {});  // 937B53
        call_v(e, kL3bKamikazeDetonate, U, {p, bitsf(n), oth, 0});      // 937B61
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00931530 BSP_UnitController_DebrisNodeEntryVector_Resize
// (vec)(n, elem by value: 5 dwords) ret 18h. vector<20-byte entry> {+4 begin, +8 end}. Grow -> 930A30 insert(n - size,
// &elem) at end; shrink -> 92FE70 erase(out, {vec, begin + n}, {vec, end}). The elem copy lives in a local (exe: its
// stack argument; the exe also reuses that slot for the erase result).
constexpr u32 kL3bDebrisVecInsertN = ::game::exe::fn::effects::function_930A30;   // thiscall(vec)(vec, where, n, const T*) ret 10h
constexpr u32 kL3bDebrisVecErase = ::game::exe::fn::scene::function_92FE70;     // thiscall(vec)(out, vec, first, vec, last) ret 14h
template <class E> inline u32 l3b_cnt20(E& e, u32 b, u32 end) { return b ? (u32)((i32)(end - b) / 20) : 0u; }
template <class E> void debris_vec_resize_931530(E& e, u32 s, u32 n, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 b = e.r32(s + 4);                                          // 931535
    if (l3b_cnt20(e, b, b ? e.r32(s + 8) : 0) < n) {                     // 931557 jae
        const u32 cur = l3b_cnt20(e, b, b ? e.r32(s + 8) : 0);
        const u32 end = e.r32(s + 8);                                    // 93157D
        if (b > end) invalid_param(e);
        const u32 mark = e.local_mark();
        const u32 el = e.local(20);
        const u32 v[5] = {a0, a1, a2, a3, a4};
        for (u32 j = 0; j < 5; ++j) e.w32(el + 4 * j, v[j]);
        call_v(e, kL3bDebrisVecInsertN, s, {s, end, n - cur, el});       // 931595
        e.local_release(mark);
        return;
    }
    if (!b) return;                                                      // 9315A1
    const u32 end = e.r32(s + 8);
    if (n >= l3b_cnt20(e, b, end)) return;                               // 9315BD
    if (b > end) invalid_param(e);                                       // 9315C1
    const u32 b2 = e.r32(s + 4);
    if (b2 > e.r32(s + 8)) invalid_param(e);                             // 9315CD
    const u32 first = b2 + n * 20;                                       // 9315DA
    if (first > e.r32(s + 8) || first < e.r32(s + 4)) invalid_param(e); // 9315DE
    const u32 mark = e.local_mark();
    const u32 out = e.local(8);
    e.w32(out + 4, b2);                                                  // 9315E1 [esp+1Ch]
    call_v(e, kL3bDebrisVecErase, s, {out, s, first, s, end});           // 9315FC
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00939E50 BSP_UnitController_ConstructVariantB (ctrl)(unit) -> eax
// SEH frame not rebuilt. C31DC0 ([x+70h]) / C32450 ([x+2Ch]) leaves inline.
constexpr u32 kL3bUnitControllerConstruct = ::game::exe::fn::unitLife::shipBody;   // thiscall(ctrl)(unit) ret 4
constexpr u32 kL3bModelFindNoteNode = ::game::exe::fn::node::find;         // thiscall(model)(name) ret 4 -> eax
template <class E> u32 ctrl_construct_variant_b_939e50(E& e, u32 s, u32 a) {
    call_v(e, kL3bUnitControllerConstruct, s, {a});                      // 939E72
    e.w32(s, ::game::exe::var::rdata::slotDive);
    e.w32(s + 0x398, 0);
    e.w32(s + 0x394, 0);
    const u32 r = e.r32(e.r32(s + 0x1C) + 0x360);                        // 939E95
    const u32 m = r ? e.r32(r + 0x160) : 0;
    if (!call_i(e, kL3bModelFindNoteNode, m, {::game::exe::var::text::periszkop})) return s;      // 939EB8
    for (u32 b = e.r32(e.r32(s + 0x2C) + 0x70); b; b = e.r32(b + 0x208)) {   // 939EC5 C31DC0
        if (e.r32(b + 0x2C) & 2) {                                       // 939ED2 C32450
            e.w32(s + 0x394, b);
            break;
        }
    }
    return s;
}

// ---------------------------------------------------------------- 0092D300 BSP_UnitController_ApproachAxialSpeed (ctrl)(target, dt) ret 8
// h = horizontal body axis (ax, 0, az)/|..|, dot = v.h, q = v - dot*h; tgt = (1 - |ay|)*target; rate from the unit
// (825EC0) or the class (+504h, x2 near standstill); new = dot -> tgt by rate*dt; v' = new*h + q (C37E50).
// C31F40 / C32000 leaves inline; LIBCRT_sqrt (BF7030: fst qword + sqrt) = sqrt in double, FSTP float.
constexpr u32 kL3bGetForwardAccel = ::game::exe::fn::other::BSP_UnitInstance_GetForwardAcceleration;   // thiscall(unit) -> st0
constexpr u32 kL3bBodySetLinearVelocity = ::game::exe::fn::physics::setSpeed;   // thiscall(body)(v3*) ret 4
template <class R, class E> void ctrl_approach_axial_speed_92d300(E& e, u32 s, u32 target, u32 dt) {
    const u32 mark = e.local_mark();
    const u32 f = e.local(0x50);
    const u32 body = e.r32(s + 0x2C);
    l3b_copy3(e, f + 0x30, e.r32(body + 4));                             // 92D30E C31F40
    const u32 m = body + 8;                                              // 92D316 C32000
    const float ax = e.rf(m + 0x18), ay = e.rf(m + 0x1C), az = e.rf(m + 0x20);
    const float l2 = st<R>(((R)ax * (R)ax + (R)0) + (R)az * (R)az);      // 92D33B..92D35B
    const float n = (float)std::sqrt((double)l2);                        // 92D363 LIBCRT_sqrt, fstp
    const float hx = st<R>((R)ax / (R)n);                                // 92D37E fdivp
    const float hy = st<R>((R)0 / (R)n);                                 // 92D38A fdivrp
    const float hz = st<R>((R)az / (R)n);                                // 92D390 fdivr
    const R vx = ld<R>(e, f + 0x30), vy = ld<R>(e, f + 0x34), vz = ld<R>(e, f + 0x38);
    const float dot = st<R>((vy * (R)hy + vx * (R)hx) + (R)hz * vz);     // 92D3A4..92D3C6
    const float px = l3b_mul<R>(hx, dot), py = l3b_mul<R>(hy, dot), pz = l3b_mul<R>(dot, hz);   // 92D3D0..92D3E8
    const float qx = st<R>(vx - (R)px), qy = st<R>(vy - (R)py), qz = st<R>(vz - (R)pz);       // 92D3EC..92D411
    const float a8 = ay > 0.0f ? ay : -0.0f - ay;                        // 92D402 comiss / subss
    const float tgt = st<R>(((R)1 - (R)a8) * (R)fbits(target));          // 92D438 fsubrp; fmul arg
    float rate = (float)call_d(e, kL3bGetForwardAccel, e.r32(s + 0x1C), {});   // 92D444 fstp [arg0]
    const u32 cls = e.r32(e.r32(s + 0x1C) + 0x538);
    if (dot > tgt) {                                                     // 92D455 fcomi; jbe
        const float ad = dot > 0.0f ? dot : -0.0f - dot;
        if (3.0f > ad) rate = st<R>(ld<R>(e, cls + 0x504) + ld<R>(e, cls + 0x504));   // 92D494 fadd st0, st0
        else if (!(dot > 0.0f)) rate = e.rf(cls + 0x504);                // 92D4A9
    } else if (!(0.0f > dot)) {                                          // 92D4BF comiss 0, dot
        rate = e.rf(cls + 0x504);
    }
    const float step = st<R>((R)rate * (R)fbits(dt));                    // 92D4E9
    const float d = st<R>((R)dot - (R)tgt);                              // 92D4F3
    const float ad = fbits(bitsf(d) & 0x7FFFFFFFu);                      // 92D4FD and 7FFFFFFFh
    float nv;
    if (step > ad) nv = tgt;                                             // 92D50E fcomi; jbe
    else if (tgt > dot) nv = l3b_add<R>(dot, step);                      // 92D52A fcompi; faddp
    else nv = l3b_sub<R>(dot, step);                                     // 92D532 fsubrp
    e.wf(f + 0x3C, l3b_add<R>(l3b_mul<R>(hx, nv), qx));                 // 92D545..92D584
    e.wf(f + 0x40, l3b_add<R>(l3b_mul<R>(nv, hy), qy));
    e.wf(f + 0x44, l3b_add<R>(l3b_mul<R>(nv, hz), qz));
    call_v(e, kL3bBodySetLinearVelocity, body, {f + 0x3C});              // 92D588
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0092D770 BSP_UnitController_SetAxialSpeed (ctrl)(speed) ret 4
// v' = (v - (v.a)a) + speed*a, a = body axis [body+8+18h..20h] (not normalised).
template <class R, class E> void ctrl_set_axial_speed_92d770(E& e, u32 s, u32 spd) {
    const u32 mark = e.local_mark();
    const u32 f = e.local(0x50);
    const u32 body = e.r32(s + 0x2C);
    l3b_copy3(e, f + 0xC, e.r32(body + 4));                              // 92D77F C31F40
    const u32 a = body + 8 + 0x18;                                       // C32000 + 18h
    const R vx = ld<R>(e, f + 0xC), vy = ld<R>(e, f + 0x10), vz = ld<R>(e, f + 0x14);
    const float dot = st<R>((ld<R>(e, a + 4) * vy + ld<R>(e, a) * vx) + ld<R>(e, a + 8) * vz);   // 92D796..92D7B4
    const float px = l3b_mul<R>(e.rf(a), dot), py = l3b_mul<R>(e.rf(a + 4), dot), pz = l3b_mul<R>(dot, e.rf(a + 8));
    const float sp = fbits(spd);
    const float sx = l3b_mul<R>(sp, e.rf(a)), sy = l3b_mul<R>(e.rf(a + 4), sp), sz = l3b_mul<R>(sp, e.rf(a + 8));   // 92D7EB..92D7FE
    e.wf(f + 0x3C, l3b_add<R>(st<R>(vx - (R)px), sx));                  // 92D805..92D849
    e.wf(f + 0x40, l3b_add<R>(st<R>(vy - (R)py), sy));
    e.wf(f + 0x44, l3b_add<R>(st<R>(vz - (R)pz), sz));
    call_v(e, kL3bBodySetLinearVelocity, body, {f + 0x3C});              // 92D84D
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0092D1F0 BSP_UnitParts_ApplyPartDamage (parts)(idx, unused, dmg) ret 0Ch
// hp vector<float> at +30Ch {+4 begin, +8 end}; part alive while hp > -10000. Destroyed (hp <= 0): hp = -10000,
// PartDestroyed message (92CED0, local) routed through the unit (77C2A0, kind 7). SEH frame not rebuilt.
constexpr u32 kL3bFloatVecAt = ::game::exe::fn::script::function_43F880;          // thiscall(vec)(i) ret 4 -> eax (&v[i])
constexpr u32 kL3bPartDestroyedMsg = ::game::exe::fn::ships::UnitMessage_PartDestroyed_Construct;    // thiscall(msg)(i) ret 4 -> eax
constexpr u32 kL3bSessionRouteMessage = ::game::exe::fn::message::sendToHost; // thiscall(unit)(msg, 7, 0) ret 0Ch
template <class E> inline void l3b_chk4(E& e, u32 v, u32 i) {
    const u32 b = e.r32(v + 4);
    if (!b || i >= (u32)((i32)(e.r32(v + 8) - b) >> 2)) invalid_param(e);
}
template <class R, class E> void parts_apply_damage_92d1f0(E& e, u32 s, u32 idx, u32, u32 dmg) {
    if ((i32)(int8_t)e.r8(s + idx + 0x34C) < 0) return;                  // 92D210 jl
    const u32 v = s + 0x30C;
    l3b_chk4(e, v, idx);
    if (!(e.rf(e.r32(v + 4) + 4 * idx) > -10000.0f)) return;             // 92D248 comiss; jbe
    l3b_chk4(e, v, idx);
    const u32 p = e.r32(v + 4) + 4 * idx;
    e.wf(p, st<R>(ld<R>(e, p) - (R)fbits(dmg)));                         // 92D26F
    l3b_chk4(e, v, idx);
    if (e.rf(e.r32(v + 4) + 4 * idx) > 0.0f) return;                     // 92D29B ja
    const u32 q = call_i(e, kL3bFloatVecAt, v, {idx});                   // 92D2A7
    e.w32(q, ::game::exe::floatBits(-1e+04f));                                               // -10000.0f
    const u32 mark = e.local_mark();
    const u32 msg = e.local(0x24);
    const u32 m = call_i(e, kL3bPartDestroyedMsg, msg, {idx});           // 92D2BD
    call_v(e, kL3bSessionRouteMessage, e.r32(s + 0x1C), {m, 7, 0});      // 92D2D2
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0092B350 BSP_TickableGameEntity_TickAdvance (ent)(dt) ret 4
// Wreck piece (TickableGameEntity, base = this - 170h) on a dyn body [+1E4h]: sinking load +20Ch grows with
// mass*dt*cfg+10h, the centre +200h drifts to +1F4h, weight -[+20Ch] applied at the world point; then cfg+1Ch sample
// points on a (beam +1E8h) x (length +1F0h) grid: under water (y - draft/2 < 0) -> buoyancy 4*frac*mass*10/N and a
// drag -(|frac|^cfg14 * mass) * (cfgC * v_n + cfg8 * v_t) at the point (C37F60 = apply force at point).
// x87 pow (fyl2x/frndint/f2xm1/fscale) is emulated step by step (one rounding per op).
constexpr u32 kL3bBodyGetMass = ::game::exe::fn::other::Dyn_Body_GetMass;             // thiscall(body) -> st0
constexpr u32 kL3bNormalizeWithFloor = ::game::exe::fn::math::normalize;      // thiscall(v3)
constexpr u32 kL3bBodyApplyForceAt = ::game::exe::fn::scene::function_C37F60;        // thiscall(body)(force*, point*) ret 8
template <class R> inline float l3b_x87_pow(float x, float y) {
    // fld y; fld x; fyl2x; fld st0; frndint; fsub st1, st0; fxch; f2xm1; fld1; faddp; fscale; fstp st1.
    // Precision control rounds only fsub / faddp; fyl2x, frndint, f2xm1, fscale keep extended precision (double here).
    const double t = (double)y * std::log2((double)x);
    const double n = std::nearbyint(t);
    const R fr = (R)(t - n);
    if (fr != fr) return st<R>(fr);
    const double ym1 = std::expm1((double)fr * 0.69314718055994530942);
    const R z = (R)(ym1 + 1.0);
    const double nn = n < -4000.0 ? -4000.0 : (n > 4000.0 ? 4000.0 : n);
    return (float)std::ldexp((double)z, (int)nn);                       // fscale exact, FSTP float
}
template <class R, class E> void tickable_tick_advance_92b350(E& e, u32 s, u32 dtb) {
    if (!e.r32(s + 0x1E4)) return;                                       // 92B359
    const float dt = fbits(dtb);
    const u32 mark = e.local_mark();
    const u32 f = e.local(0xD0);
    const u32 cfg = call_i(e, kGameSettingsGet, 0, {});                  // 92B369
    const float mass = (float)call_d(e, kL3bBodyGetMass, e.r32(s + 0x1E4), {});   // 92B376 fstp
    e.wf(s + 0x20C, st<R>((R)mass * (R)dt * ld<R>(e, cfg + 0x10) + ld<R>(e, s + 0x20C)));   // 92B37F..92B39D
    const u32 c = s + 0x200;
    e.wf(f + 0x28, st<R>(ld<R>(e, s + 0x1F4) - ld<R>(e, c)));            // 92B3A3
    e.wf(f + 0x2C, st<R>(ld<R>(e, s + 0x1F8) - ld<R>(e, c + 4)));
    e.wf(f + 0x30, st<R>(ld<R>(e, s + 0x1FC) - ld<R>(e, c + 8)));
    call_v(e, kL3bNormalizeWithFloor, f + 0x28, {});                     // 92B3C9
    const float k0 = st<R>(ld<R>(e, e.r32(s + 0x1D8) + 0xA0) / (R)300.0);   // 92B3E0 fdiv qword 300
    const float k = l3b_mul<R>(k0, dt);                                  // 92B3EE
    const float mx = l3b_mul<R>(e.rf(f + 0x28), k), my = l3b_mul<R>(e.rf(f + 0x2C), k), mz = l3b_mul<R>(k, e.rf(f + 0x30));
    e.wf(c, l3b_add<R>(e.rf(c), mx));                                    // 92B41D
    e.wf(c + 4, l3b_add<R>(my, e.rf(c + 4)));
    e.wf(c + 8, l3b_add<R>(mz, e.rf(c + 8)));
    const u32 own = s - 0x170;                                           // 92B3DA
    refresh_pose(e, own);                                                // 92B439
    call_i(e, kVector3fTransformAffinePoint, c, {f + 0x40, own + 0xCC}); // 92B457
    const u32 body = e.r32(s + 0x1E4);                                   // 92B472
    l3b_copy3(e, f + 0x50, f + 0x40);                                    // 92B478 movss
    e.w32(f + 0x40, 0);
    e.wf(f + 0x44, -0.0f - e.rf(s + 0x20C));                            // 92B46A subss
    e.w32(f + 0x48, 0);
    call_v(e, kL3bBodyApplyForceAt, body, {f + 0x40, f + 0x50});         // 92B4B5
    const i32 N = (i32)e.r32(cfg + 0x1C);                                // 92B4BA
    e.w32(f + 0x74, e.r32(cfg + 0x14));
    e.w32(f + 0x68, e.r32(cfg + 8));
    e.w32(f + 0x78, e.r32(cfg + 0xC));
    const i32 half = N / 2;                                              // 92B4CF cdq; sub; sar
    e.w32(f + 0x70, (u32)N);
    e.w32(f + 0x64, e.r32(s + 0x1F0));
    l3b_copy3(e, f + 0x88, e.r32(e.r32(s + 0x1E4) + 4));                // 92B507 C31F40
    l3b_copy3(e, f + 0x94, e.r32(e.r32(s + 0x1E4) + 4) + 0xC);          // 92B51A C31F20
    if (N <= 0) { e.local_release(mark); return; }                       // 92B523
    const float halfF = (float)half;                                     // 92B53A cvtsi2ss
    const R L0 = ld<R>(e, f + 0x64);
    const R base = L0 / (R)(double)(half + half) - L0 * (R)0.5;          // 92B536 fidiv; fmul 0.5; fsubp (qword)
    for (i32 i = 0; i < N; ++i) {
        const R L = ld<R>(e, f + 0x64);
        const float lat = st<R>((R)(double)(2 * (i & 1) - 1) * (ld<R>(e, s + 0x1E8) * (R)0.25));   // 92B568..92B588
        const float lon = st<R>((L * (R)(double)((u32)i >> 1)) / (R)halfF + base);   // 92B58F..92B59E
        const u32 m = e.r32(s + 0x1E4) + 8;                              // 92B5A5 C32000
        const R z0 = (R)0;
        const float wy = st<R>(((ld<R>(e, m + 4) * (R)lat + ld<R>(e, m + 0x10) * z0) + ld<R>(e, m + 0x1C) * (R)lon) + ld<R>(e, m + 0x28));
        const float wz = st<R>(((ld<R>(e, m + 8) * (R)lat + ld<R>(e, m + 0x14) * z0) + ld<R>(e, m + 0x20) * (R)lon) + ld<R>(e, m + 0x2C));
        const float wx = st<R>((((R)lat * ld<R>(e, m) + ld<R>(e, m + 0xC) * z0) + (R)lon * ld<R>(e, m + 0x18)) + ld<R>(e, m + 0x24));
        e.wf(f + 0x28, wx);                                              // 92B611..92B61F
        e.wf(f + 0x2C, wy);
        e.wf(f + 0x30, wz);
        const float h = fbits(x87copy(e.r32(s + 0x1EC)));                // 92B623 fld/fstp
        float dep = st<R>(((R)wy - (R)0.5 * (R)h) - z0);                 // 92B635..92B645
        if (dep >= 0.0f) continue;                                       // 92B64F fcomi; jae
        const float nh = st<R>(-(R)h);                                   // 92B65B fchs
        if (nh > dep) dep = nh;                                          // 92B665 fcompi; jbe
        const float frac = st<R>(-(R)dep / (R)h);                        // 92B67B fchs; fdivrp
        e.w32(f + 0x40, 0);
        e.w32(f + 0x48, 0);
        e.wf(f + 0x44, st<R>((((R)frac * (R)4.0) * (R)mass * (R)10.0) / (R)(double)N));   // 92B6A2..92B6BA
        call_v(e, kL3bBodyApplyForceAt, e.r32(s + 0x1E4), {f + 0x40, f + 0x28});     // 92B6BE
        const float rx = st<R>((R)wx - ld<R>(e, m + 0x24));              // 92B6C3
        const float ry = st<R>((R)wy - ld<R>(e, m + 0x28));
        const float rz = st<R>((R)wz - ld<R>(e, m + 0x2C));
        const R ax = ld<R>(e, f + 0x94), ay = ld<R>(e, f + 0x98), az = ld<R>(e, f + 0x9C);
        const float cx = st<R>(ay * (R)rz - az * (R)ry);                 // 92B714
        const float cy = st<R>(az * (R)rx - ax * (R)rz);                 // 92B732
        const float cz = st<R>(ax * (R)ry - ay * (R)rx);                 // 92B741
        const float pvx = l3b_add<R>(cx, e.rf(f + 0x88));                // 92B74A
        const float pvy = l3b_add<R>(e.rf(f + 0x8C), cy);
        const float pvz = l3b_add<R>(e.rf(f + 0x90), cz);
        e.wf(f + 0x50, pvx);
        e.wf(f + 0x54, pvy);
        e.wf(f + 0x58, pvz);
        const float vn = st<R>((ld<R>(e, m + 0x1C) * (R)pvy + ld<R>(e, m + 0x18) * (R)pvx) + ld<R>(e, m + 0x20) * (R)pvz);   // 92B780..92B7A9
        const float nx = l3b_mul<R>(e.rf(m + 0x18), vn), ny = l3b_mul<R>(e.rf(m + 0x1C), vn), nz = l3b_mul<R>(vn, e.rf(m + 0x20));
        const float tx = l3b_sub<R>(pvx, nx), ty = l3b_sub<R>(pvy, ny), tz = l3b_sub<R>(pvz, nz);   // 92B7E8..92B7FC
        float pw;
        if (frac == 0.0f) pw = 0.0f;                                     // 92B7C1 ucomiss; lahf; jp
        else pw = l3b_x87_pow<R>(0.0f > frac ? -0.0f - frac : frac, e.rf(f + 0x74));   // 92B80A..92B83D
        const float q = l3b_mul<R>(pw, mass);                            // 92B84D
        const float nq = st<R>(-(R)q);                                   // 92B870 fchs
        const float kn = l3b_mul<R>(nq, e.rf(f + 0x78));                 // 92B87C
        const float kt = l3b_mul<R>(nq, e.rf(f + 0x68));                 // 92B8A7
        e.wf(f + 0xAC, l3b_add<R>(l3b_mul<R>(kt, tx), l3b_mul<R>(kn, nx)));   // 92B8CF
        e.wf(f + 0xB0, l3b_add<R>(l3b_mul<R>(ty, kt), l3b_mul<R>(ny, kn)));
        e.wf(f + 0xB4, l3b_add<R>(l3b_mul<R>(kt, tz), l3b_mul<R>(kn, nz)));
        call_v(e, kL3bBodyApplyForceAt, e.r32(s + 0x1E4), {f + 0xAC, f + 0x28});     // 92B8FC
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0092A240 BSP_TickableEntityAttachFires (ent)(node) ret 4
// cls = [+348h]; fire template [cls+55Ch] (ref-counted), effect manager [game+19FCh]. n = trunc(clamp(cls.A0*0.2/10,
// 1, 2)) fires at node world pos +120h + (0, cls.A8*0.6, rand(-r, r)): positions appended to the 12-byte vector
// +324h/+328h/+32Ch, effects (8687C0, local 4x4 = I + T(0, b, z)) appended to the ref vector +330h/+334h/+338h.
// SEH frame not rebuilt. qword constants 0.2 / 0.6: product taken in double then rounded to R (x87 fmul qword).
constexpr u32 kL3bPointEffectCreateWithParent = ::game::exe::fn::effect::startOnNode;   // ECX = out holder, EDX = node, (ref, m4x4*, 1, 0, 0) ret 14h
template <class R> inline float l3b_mulq(float a, double k) { return st<R>((R)((double)a * k)); }
template <class R, class E> void tickable_attach_fires_92a240(E& e, u32 s, u32 node) {
    const u32 cls = e.r32(s + 0x348);
    e.w32(s + 0x350, node);                                              // 92A26D
    if (!e.r32(cls + 0x55C)) return;                                     // 92A279 neg/sbb/test
    if (!e.r32(e.r32(kGame) + 0x19FC)) return;                           // 92A294
    const float a = l3b_mulq<R>(e.rf(cls + 0xA0), 0.2);                  // 92A2A7 fmul qword 0.2
    const float b = l3b_mulq<R>(e.rf(cls + 0xA8), 0.6);                  // 92A2B7 fmul qword 0.6
    float c = st<R>((R)a / (R)10.0);                                     // 92A2C5
    if (1.0f > c) c = 1.0f;                                              // 92A2D5 fcompi; jbe
    else if (c > 2.0f) c = 2.0f;                                         // 92A6B6 comiss
    u32 n = (c != c) ? 0u : (u32)(int64_t)c;                             // 92A2F1 fistp qword (chop), low dword
    if (!n) return;                                                      // 92A30F jbe
    const float na = -0.0f - a;                                          // 92A31B subss
    const u32 mark = e.local_mark();
    const u32 f = e.local(0xA0);
    for (; n; --n) {                                                     // 92A333 .. 92A687
        const float r = (float)call_d(e, kRandomUniform, 1, {bitsf(na), bitsf(a)});   // 92A34A
        const u32 nd = e.r32(s + 0x350);
        refresh_node(e, nd);                                             // 92A359
        const float px = fbits(x87copy(e.r32(nd + 0x120)));              // 92A366 fld/fstp
        const float py = fbits(x87copy(e.r32(nd + 0x124)));
        const float pz = fbits(x87copy(e.r32(nd + 0x128)));
        const float qx = st<R>((R)px + (R)0.0);                          // 92A394 fadd qword 0
        const float qy = l3b_add<R>(py, b);
        const float qz = l3b_add<R>(pz, r);
        // positions vector (12-byte entries)
        if (e.r32(s + 0x328) == e.r32(s + 0x32C)) {                      // 92A372 / 92A3B6
            const u32 cap = e.r32(s + 0x32C) * 2 + 2;
            e.w32(s + 0x32C, cap);
            const u32 nb = call_i(e, kOperatorNew, 0, {cap * 12});       // 92A3CA
            for (u32 i = 0; i < e.r32(s + 0x328); ++i) {                 // 92A3E2
                const u32 dst = nb + 12 * i;
                if (!dst) continue;
                const u32 src = e.r32(s + 0x324) + 12 * i;
                for (u32 j = 0; j < 3; ++j) e.w32(dst + 4 * j, x87copy(e.r32(src + 4 * j)));
            }
            const u32 old = e.r32(s + 0x324);
            if (old) call_v(e, kFree2, 0, {old});                        // 92A41B
            e.w32(s + 0x324, nb);
        }
        {
            const u32 dst = e.r32(s + 0x324) + 12 * e.r32(s + 0x328);    // 92A429
            if (dst) {
                e.wf(dst, qx);
                e.wf(dst + 4, qy);
                e.wf(dst + 8, qz);
            }
            e.w32(s + 0x328, e.r32(s + 0x328) + 1);                      // 92A462
        }
        // effect at I + T(0, b, r) relative to the node
        const u32 M = f + 0x58;
        ident16(e, M);
        e.wf(M + 0x34, b);                                               // 92A4D4 [esp+0A0h]
        e.wf(M + 0x38, r);                                               // 92A506 [esp+0A4h]
        const u32 tmpl = e.r32(cls + 0x55C);                             // 92A515
        if (tmpl) ref_add(e, tmpl);
        const u32 hold = f + 0x2C;
        const u32 ca[5] = {tmpl, M, 1, 0, 0};
        const u32 h = e.call(kL3bPointEffectCreateWithParent, hold, ca, 5, RET_EAX, e.r32(s + 0x350)).eax;   // 92A535
        e.w32(f + 0x38, h);
        if (e.r32(s + 0x334) == e.r32(s + 0x338)) {                      // 92A544
            const u32 cap = e.r32(s + 0x338) * 2 + 2;
            e.w32(s + 0x338, cap);
            const u32 nb = call_i(e, kOperatorNew, 0, {cap * 4});        // 92A56D
            for (u32 i = 0; i < e.r32(s + 0x334); ++i) {                 // 92A585
                const u32 dst = nb + 4 * i;
                if (dst) {
                    e.w32(dst, 0);
                    const u32 v = e.r32(e.r32(s + 0x330) + 4 * i);
                    if (v) {
                        e.w32(dst, v);
                        ref_add(e, v);
                    }
                }
                const u32 slot = e.r32(s + 0x330) + 4 * i;               // 92A5AA
                const u32 o = e.r32(slot);
                if (o) {
                    ref_release(e, o);
                    e.w32(slot, 0);
                }
            }
            const u32 old = e.r32(s + 0x330);
            if (old) call_v(e, kFree2, 0, {old});                        // 92A608
            e.w32(s + 0x330, nb);
        }
        {
            const u32 dst = e.r32(s + 0x330) + 4 * e.r32(s + 0x334);     // 92A616
            if (dst) {
                e.w32(dst, 0);
                const u32 v = e.r32(h);
                if (v) {
                    e.w32(dst, v);
                    ref_add(e, v);
                }
            }
        }
        e.w32(s + 0x334, e.r32(s + 0x334) + 1);                          // 92A64E
        const u32 hv = e.r32(hold);                                      // 92A645
        if (hv) {
            ref_release(e, hv);
            e.w32(hold, 0);
        }
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0092A040 BSP_TickableGameEntityDestruct (ent)
// SEH frame not rebuilt. Stops + releases the fire effects (+330h/+334h), unlinks from the global wreck list
// [F89AD8h] (+340h next / +344h prev), frees +330h, +324h, +2C0h, then UnitTickElement (+170h) and Entity bases.
constexpr u32 kL3bPointEffectStopChildren = ::game::exe::fn::pointEffect::stopAllParts;   // thiscall(fx)
constexpr u32 kL3bUnitTickElementDestruct = ::game::exe::fn::other::BSP_UnitTickElement_Destruct;   // thiscall(el)
constexpr u32 kL3bEntityDestructBase = ::game::exe::fn::ship::destructProp;        // thiscall(ent)
constexpr u32 kL3bWreckListHead = ::game::exe::var::data::data_F89AD8;
template <class E> void tickable_destruct_92a040(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D19500);
    e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D194E4);
    e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D194DC);
    e.w32(s + 0x170, ::game::exe::var::rdata::rdata_D194C4);
    e.w32(s + 0x1A4, ::game::exe::var::rdata::rdata_D194B8);
    e.w32(s + 0x1C4, ::game::exe::var::text::eN_D194A8);
    for (u32 i = 0; i < e.r32(s + 0x334); ++i) {                         // 92A0B0
        const u32 p = e.r32(e.r32(s + 0x330) + 4 * i);
        if (!p) continue;                                                // 92A0B9 neg/sbb/test
        call_v(e, kL3bPointEffectStopChildren, p, {});                   // 92A0CA
        e.w8(p + 9, 1);
        const u32 arr = e.r32(s + 0x330);
        const u32 o = e.r32(arr + 4 * i);
        if (o) ref_release(e, o);                                        // 92A0E0
        e.w32(arr + 4 * i, 0);
    }
    if (e.r32(kL3bWreckListHead) == s) e.w32(kL3bWreckListHead, e.r32(s + 0x340));   // 92A110
    if (e.r32(s + 0x340)) e.w32(e.r32(s + 0x340) + 0x344, e.r32(s + 0x344));
    if (e.r32(s + 0x344)) e.w32(e.r32(s + 0x344) + 0x340, e.r32(s + 0x340));
    if (e.r32(s + 0x330)) {                                              // 92A14F
        for (u32 i = 0; i < e.r32(s + 0x334); ++i) {
            const u32 slot = e.r32(s + 0x330) + 4 * i;
            const u32 o = e.r32(slot);
            if (o) {
                ref_release(e, o);
                e.w32(slot, 0);
            }
        }
        call_v(e, kFree2, 0, {e.r32(s + 0x330)});                        // 92A1AF
    }
    if (e.r32(s + 0x324)) call_v(e, kFree2, 0, {e.r32(s + 0x324)});      // 92A1C2
    e.w32(s + 0x1C4, ::game::exe::vtable::Node);
    if (e.r32(s + 0x2C0)) call_v(e, kFree2, 0, {e.r32(s + 0x2C0)});      // 92A1E4
    call_v(e, kL3bUnitTickElementDestruct, s + 0x170, {});               // 92A1F7
    call_v(e, kL3bEntityDestructBase, s, {});                            // 92A206
}

// ---------------------------------------------------------------- 00925780 BSP_Entity_DestructBase (ent)
// SEH frame not rebuilt. Releases the life ref, deletes children (+48h list, count +50h; each child's deleting dtor
// unlinks it), unlinks from the update / sibling chains, frees the two pooled name strings, then the base parts.
constexpr u32 kL3bEntityLifeRefRelease = ::game::exe::fn::other::BSP_EntityLifeRef_Release; // thiscall(owner)(ref) ret 4
constexpr u32 kL3bWorldUnlinkUpdate = ::game::exe::fn::other::BSP_World_UnlinkFromUpdateChain;     // thiscall(chain)(ent) ret 4
constexpr u32 kL3bUnlinkSibling = ::game::exe::fn::scene::Entity_UnlinkFromSiblingChain;         // thiscall(list)(ent) ret 4
constexpr u32 kL3bUnitListRemove = ::game::exe::fn::other::BSP_UnitList_Remove;        // thiscall(list)(ent) ret 4
constexpr u32 kL3bWeakOwnerDestroy = ::game::exe::fn::render::endLinked, kL3bCallbackOwnerDestroy = ::game::exe::fn::observer::end, kL3bObserverEndpointDestruct = ::game::exe::fn::observerEndpoint::destruct;
template <class E> void entity_destruct_base_925780(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D19120);
    e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D19104);
    e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D190FC);
    call_v(e, kL3bEntityLifeRefRelease, e.r32(::game::exe::var::ship::initModel), {e.r32(s + 0x168)});   // 9257CF
    while (e.r32(s + 0x50)) {                                            // 9257D4
        const u32 c = e.r32(s + 0x48);
        if (c) call_v(e, vfn(e, c, 0), c, {1});
    }
    call_v(e, kL3bWorldUnlinkUpdate, e.r32(e.r32(s + 0x30) + 4), {s});   // 9257FC
    const u32 par = e.r32(s + 0x3C);
    if (par) {
        call_v(e, kL3bUnlinkSibling, par + 0x48, {s});                   // 92580C
        e.w32(s + 0x3C, 0);
    } else {
        call_v(e, kL3bUnlinkSibling, e.r32(e.r32(s + 0x30) + 8), {s});   // 925820
        if (e.r32(s + 0xB8)) call_v(e, kL3bUnitListRemove, e.r32(s + 0x30) + 0xC, {s});   // 925835
    }
    l3b_str_free(e, s + 0x15C);                                          // 92583A {len +15Ch, buf +160h}
    l3b_str_free(e, s + 0x154);                                          // 925862
    call_v(e, kL3bWeakOwnerDestroy, s + 0x24, {});                       // 925891
    call_v(e, kL3bCallbackOwnerDestroy, s + 0x10, {});                   // 92589D
    call_v(e, kL3bObserverEndpointDestruct, s, {});                      // 9258AC
}

// ---------------------------------------------------------------- 00928100 SEntity_MirrorIdentityToThisTable (ent)
// Lua: <global CE7494h>[name or F89AC8h] = {id = (float)[+58h], side = (float)[+54h], name = vt10() if +154h,
// kind = [E0CD80h + 4*[+0C4h]]}; pop 2. cvtsi2ss = (float)(i32).
constexpr u32 kL3bLuaGetGlobal = ::game::exe::fn::script::BSP_LuaMachine_GetGlobal, kL3bLuaPushString = ::game::exe::fn::script::BSP_LuaMachine_PushString, kL3bLuaGetTable = ::game::exe::fn::script::BSP_LuaMachine_GetTable;   // ret 4
constexpr u32 kL3bLuaSetStringNumber = ::game::exe::fn::script::LuaTable_SetStringNumber, kL3bLuaSetStringString = ::game::exe::fn::script::LuaTable_SetStringString;                    // ret 8
constexpr u32 kL3bLuaPop = ::game::exe::fn::script::BSP_LuaMachine_Pop;                                                                    // ret 4
template <class E> void sentity_mirror_identity_928100(E& e, u32 s) {
    if (!e.r32(s + 0x178)) return;                                       // 928103
    const u32 L = e.r32(e.r32(e.r32(kGame) + 0x1A08) + 4);               // 92811C
    call_v(e, kL3bLuaGetGlobal, L, {::game::exe::var::text::thisTable});
    const u32 nm = e.r32(s + 0x17C);
    call_v(e, kL3bLuaPushString, L, {nm ? nm : ::game::exe::var::data::data_F89AC8});               // 92813D
    call_v(e, kL3bLuaGetTable, L, {uint32_t(-2)});
    call_v(e, kL3bLuaSetStringNumber, L, {::game::exe::var::planes::nameRace, bitsf((float)(i32)e.r32(s + 0x58))});   // 92815D
    call_v(e, kL3bLuaSetStringNumber, L, {::game::exe::var::planes::nameParty, bitsf((float)(i32)e.r32(s + 0x54))});   // 928174
    if (e.r32(s + 0x154)) call_v(e, kL3bLuaSetStringString, L, {::game::exe::var::text::Name, call_i(e, vfn(e, s, 0x10), s, {})});   // 928193
    call_v(e, kL3bLuaSetStringString, L, {::game::exe::var::planes::nameType, e.r32(::game::exe::var::data::data_E0CD80 + 4 * e.r32(s + 0xC4))});   // 9281AD
    call_v(e, kL3bLuaPop, L, {2});                                       // 9281B6
}

// ---------------------------------------------------------------- 009239A0 BSP_Entity_DispatchQueuedHit (ent)(hit, a2) ret 8
// hit: +0 target part, +4 attacker, +8..+10h point. Attacker 29h / 2Ah -> owner (+174h / +314h) gets vt24(slot +0CCh,
// &point, a2) when the part is kind 44h; then vtECh(hit) up the parent chain (+3Ch) until handled; the handler climbs
// to the top non-0Fh / non-44h-parent entity and records the attribution (77CE60) if kind 2.
constexpr u32 kL3bUnitRecordDamageAttribution = ::game::exe::fn::other::BSP_Unit_RecordDamageAttribution;   // thiscall(unit)(hit) ret 4
template <class E> void entity_dispatch_queued_hit_9239a0(E& e, u32 s, u32 hit, u32 a2) {
    if (e.r8(s + 0x5E) || e.r8(s + 0x5F)) return;                        // 9239A6
    u32 a = e.r32(hit + 4);                                              // 9239C0
    auto is = [&](u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; };
    if (a && (is(a, 0x29) || is(a, 0x2A))) {
        if (is(a, 0x29)) a = e.r32(a + 0x174);                           // 9239FC
        else if (is(a, 0x2A)) a = e.r32(a + 0x314);                      // 923A13
        else a = hit;                                                    // 923A1B [esp+1Ch]
        if (a) {
            const u32 part = e.r32(hit);
            if (is(part, 0x44)) {                                        // 923A2C
                const i32 k = (i32)e.r32(a + 0xCC);
                if (k > -1) {                                            // 923A3B jle
                    const u32 mark = e.local_mark();
                    const u32 v = e.local(12);
                    for (u32 j = 0; j < 3; ++j) e.w32(v + 4 * j, e.r32(hit + 8 + 4 * j));   // movss
                    call_v(e, vfn(e, s, 0x24), s, {(u32)k, v, a2});      // 923A70
                    e.local_release(mark);
                }
            }
        }
    }
    u32 o = s;
    for (;;) {                                                           // 923A72
        if (call_i(e, vfn(e, o, 0xEC), o, {hit}) & 0xFF) break;
        o = e.r32(o + 0x3C);
        if (!o) return;
    }
    while (e.r32(o + 0x3C)) {                                            // 923A93
        if (is(o, 0x0F)) break;
        const u32 p = e.r32(o + 0x3C);
        if (is(p, 0x44)) break;
        o = e.r32(o + 0x3C);
    }
    if (is(o, 2)) call_v(e, kL3bUnitRecordDamageAttribution, o, {hit}); // 923ADA
}

// ---------------------------------------------------------------- 00952150 entity_decay_impulse (ent)(amount) ret 4
// timer +4DCh -= amount; > 0: +4B4h = +4CCh*t (or the rest vector [F87574h] when +4CCh equals it), +4A8h = +4C0h*t;
// else reset everything to the rest vector, timer 0.
constexpr u32 kL3bRestVec = ::game::exe::var::nowhere;
template <class R, class E> void entity_decay_impulse_952150(E& e, u32 s, u32 amt) {
    const float t = st<R>(ld<R>(e, s + 0x4DC) - (R)fbits(amt));         // 952153
    e.wf(s + 0x4DC, t);                                                  // 952165 fst
    if (t > 0.0f) {                                                      // 95216F fcomi; jbe
        const bool same = e.rf(s + 0x4CC) == e.rf(kL3bRestVec) && e.rf(s + 0x4D0) == e.rf(kL3bRestVec + 4) &&
                          e.rf(s + 0x4D4) == e.rf(kL3bRestVec + 8);       // 952185 fucompi; lahf; jp
        if (same) {
            for (u32 j = 0; j < 3; ++j) e.w32(s + 0x4B4 + 4 * j, e.r32(kL3bRestVec + 4 * j));   // movss
        } else {
            e.wf(s + 0x4B4, l3b_mul<R>(e.rf(s + 0x4CC), t));            // 9521FF
            e.wf(s + 0x4B8, l3b_mul<R>(e.rf(s + 0x4D0), t));
            e.wf(s + 0x4BC, l3b_mul<R>(t, e.rf(s + 0x4D4)));
        }
        const float t2 = fbits(x87copy(e.r32(s + 0x4DC)));              // 952239
        e.wf(s + 0x4A8, l3b_mul<R>(e.rf(s + 0x4C0), t2));               // 95224F
        e.wf(s + 0x4AC, l3b_mul<R>(e.rf(s + 0x4C4), t2));
        e.wf(s + 0x4B0, l3b_mul<R>(t2, e.rf(s + 0x4C8)));
        return;
    }
    for (u32 j = 0; j < 3; ++j) e.w32(s + 0x4C0 + 4 * j, e.r32(kL3bRestVec + 4 * j));   // 95228F movss
    for (u32 j = 0; j < 3; ++j) e.w32(s + 0x4CC + 4 * j, x87copy(e.r32(s + 0x4C0 + 4 * j)));   // fld/fstp
    for (u32 j = 0; j < 3; ++j) e.w32(s + 0x4A8 + 4 * j, x87copy(e.r32(s + 0x4CC + 4 * j)));
    for (u32 j = 0; j < 3; ++j) e.w32(s + 0x4B4 + 4 * j, x87copy(e.r32(s + 0x4A8 + 4 * j)));
    e.w32(s + 0x4DC, 0);                                                 // 952330
}

// ---------------------------------------------------------------- 009583C0 BSP_UnitInstance_SetWorldPosition (unit)(pos*) ret 4
// Host (game+1FE4h == 1, not +218Ch) relocates non-6 / non-0Fh units over the session (ENTITY_RELOCATE message, local),
// then vt114, pos -> +0A4h and +6A4h (fld/fstp), pose dirty, subtree invalidated, [+310h].vtC, vtD8. SEH not rebuilt.
constexpr u32 kL3bMsgRelocateConstruct = ::game::exe::fn::message::constructPlace;   // thiscall(msg)(pos*, 0) ret 8 -> eax
constexpr u32 kL3bSessionBroadcast = ::game::exe::fn::unit::sendToOthers;       // thiscall(unit)(msg, 0) ret 8
template <class E> void unit_set_world_position_9583c0(E& e, u32 s, u32 pos) {
    if (!(call_i(e, vfn(e, s, 0x5C), s, {6}) & 0xFF) && !(call_i(e, vfn(e, s, 0x5C), s, {0xF}) & 0xFF)) {   // 9583E3 / 9583F6
        const u32 g = e.r32(kGame);
        if (e.r32(g + 0x1FE4) == 1 && e.r8(g + 0x218C) == 0) {           // 958401 / 95840A
            const u32 mark = e.local_mark();
            const u32 msg = e.local(0x38);
            const u32 m = call_i(e, kL3bMsgRelocateConstruct, msg, {pos, 0});   // 95841A
            call_v(e, kL3bSessionBroadcast, s, {m, 0});                  // 95842C
            e.local_release(mark);
        }
    }
    call_v(e, vfn(e, s, 0x114), s, {});                                  // 958443
    for (u32 j = 0; j < 3; ++j) e.w32(s + 0xA4 + 4 * j, x87copy(e.r32(pos + 4 * j)));    // 958445
    for (u32 j = 0; j < 3; ++j) e.w32(s + 0x6A4 + 4 * j, x87copy(e.r32(pos + 4 * j)));   // 95845F
    e.w8(s + 0xC8, 0);
    e.w8(s + 0x10C, 0);
    for (u32 c = e.r32(s + 0x48); c; c = e.r32(c + 0x44)) call_v(e, kSceneNodeInvalidateSubtreePose, c, {});   // 958492
    call_v(e, vfn(e, s + 0x310, 0xC), s + 0x310, {});                    // 9584AD
    call_v(e, vfn(e, s, 0xD8), s, {});                                   // 9584B9
}

// ---------------------------------------------------------------- 009580E0 entity_apply_impulse_pose (ent)
// Saves the pose (+74h -> +4E0h), flag +4D8h. Offset +4A8h / rotation +4B4h (Euler deltas) against the rest vector
// [F87574h]: both at rest -> flag 0; rotation at rest -> 957170(world pos + offset); else world angles (42D2E0)
// + deltas (438AA0 wrap), rebuilt 4x4 (467050) at world pos + offset -> 741E90.
constexpr u32 kL3bEntitySetWorldPosition = ::game::exe::fn::other::entity_set_world_position_00957170;   // thiscall(ent)(v3*) ret 4
constexpr u32 kL3bAddWrappedAngle = ::game::exe::fn::math::addWrappedAngle;          // stdcall(a, b) ret 8 -> st0
template <class R, class E> void entity_apply_impulse_pose_9580e0(E& e, u32 s) {
    e.w8(s + 0x4D8, 1);
    call_v(e, kMatrixCopy4x4X87, s + 0x4E0, {s + 0x74});                 // 9580F7
    auto eq = [&](u32 a, u32 j) { return e.rf(a) == e.rf(kL3bRestVec + 4 * j); };   // fucompi; lahf; jp
    const bool rot0 = eq(s + 0x4B4, 0) && eq(s + 0x4B8, 1) && eq(s + 0x4BC, 2);
    if (eq(s + 0x4A8, 0) && eq(s + 0x4AC, 1) && eq(s + 0x4B0, 2) && rot0) {   // 95810C..958184
        e.w8(s + 0x4D8, 0);
        return;
    }
    const u32 mark = e.local_mark();
    const u32 f = e.local(0x60);
    if (rot0) {                                                          // 958198..9581CA
        refresh_pose(e, s);
        for (u32 j = 0; j < 3; ++j) e.w32(f + 0x10 + 4 * j, x87copy(e.r32(s + 0xFC + 4 * j)));
        for (u32 j = 0; j < 3; ++j) e.wf(f + 0x10 + 4 * j, l3b_add<R>(e.rf(s + 0x4A8 + 4 * j), e.rf(f + 0x10 + 4 * j)));
        call_v(e, kL3bEntitySetWorldPosition, s, {f + 0x10});            // 95822B
        e.local_release(mark);
        return;
    }
    refresh_pose(e, s);                                                  // 958239
    const bool again = e.r8(s + 0xC8) == 0;                              // 95824A
    const u32 M = s + 0xCC;
    for (u32 j = 0; j < 3; ++j) e.w32(f + 0x10 + 4 * j, x87copy(e.r32(M + 0x30 + 4 * j)));
    for (u32 j = 0; j < 3; ++j) e.wf(f + 0x10 + 4 * j, l3b_add<R>(e.rf(s + 0x4A8 + 4 * j), e.rf(f + 0x10 + 4 * j)));
    if (again) call_v(e, kEntityPoseRefreshWorld, s, {});                // 95829C
    {
        const u32 a[2] = {f + 8, f + 0xC};
        e.call(kExtractBasisAngles, M, a, 2, RET_VOID, f + 4);           // 9582B1 EDX = f+4
    }
    for (u32 j = 0; j < 3; ++j) {                                        // 9582CA / 9582E7 / 958304
        const double r = call_d(e, kL3bAddWrappedAngle, 0, {x87copy(e.r32(f + 4 + 4 * j)), x87copy(e.r32(s + 0x4B4 + 4 * j))});
        e.wf(f + 4 + 4 * j, (float)r);
    }
    ident16(e, f + 0x1C);                                                // 95832B.. (translation row written below)
    call_v(e, kMatrixSetRotationFromEuler, f + 0x1C,
           {x87copy(e.r32(f + 4)), x87copy(e.r32(f + 8)), x87copy(e.r32(f + 0xC))});   // 958384
    for (u32 j = 0; j < 3; ++j) e.w32(f + 0x4C + 4 * j, e.r32(f + 0x10 + 4 * j));        // 958389 movss
    call_v(e, kL3bSetWorldPoseMatrix, s, {f + 0x1C});                    // 9583B4
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00958A30 BSP_UnitInstance_ReactToHealthChange (unit)
// No damage model (+71Ch): health <= 0 -> vt70(1). Otherwise: dies (h <= 0, not yet dead +720h) -> vt194("<CF0B74h>")
// + damage state + sink timer +728h from the model class (+190h, +18Ch for kinds 46h / 45h); already dead with the
// timer run out -> same state refresh; dead and healed (h >= max +36Ch) -> vt19C(revive) and timer reset.
// SEH frame not rebuilt (strings are pooled NativeStrings, released inline like the exe).
constexpr u32 kL3bNativeStringAssign = ::game::exe::fn::other::BSP_NativeString_Assign;      // thiscall(str)(cstr) ret 4
constexpr u32 kL3bLastDamageStateIndex = ::game::exe::fn::ship::lastDamageLook;    // thiscall(unit) -> eax
template <class E> void l3b_damage_state_timer(E& e, u32 s) {   // 958ACA..958B86 / 958C01..958CB7
    const u32 idx = call_i(e, kL3bLastDamageStateIndex, s, {});
    call_v(e, vfn(e, s, 0x1B4), s, {idx});
    auto cls = [&]() { return e.r32(e.r32(s + 0x71C) + 0x538); };
    e.w32(s + 0x728, x87copy(e.r32(cls() + 0x190)));
    auto is = [&](u32 k) { return (call_i(e, vfn(e, s, 0x5C), s, {k}) & 0xFF) != 0; };
    auto has = [&](u32 k) { return (call_i(e, vfn(e, s, 0x204), s, {k}) & 0xFF) != 0; };
    for (u32 k : {0x46u, 0x45u})
        if (is(k) || (is(0x1B) && has(k))) e.w32(s + 0x728, x87copy(e.r32(cls() + 0x18C)));
}
template <class E> void unit_react_to_health_change_958a30(E& e, u32 s) {
    if (!e.r32(s + 0x71C)) {                                             // 958A4B
        if (!(0.0f < e.rf(s + 0x370)) && e.rf(s + 0x370) == e.rf(s + 0x370)) call_v(e, vfn(e, s, 0x70), s, {1});   // 958DAA jb
        return;
    }
    const float h = e.rf(s + 0x370);
    const bool pos = 0.0f < h || h != h;                                 // comiss 0, h; jb (CF: less or unordered)
    const u32 mark = e.local_mark();
    const u32 str = e.local(8);
    if (!pos && !e.r8(s + 0x720)) {                                      // 958A63 / 958A6D: dies now
        call_v(e, kL3bNativeStringAssign, str, {::game::exe::var::text::InferiorFailure});              // 958A83
        call_v(e, vfn(e, s, 0x194), s, {str, 0});                        // 958AA1
        l3b_str_free(e, str);
        l3b_damage_state_timer(e, s);
        if ((call_i(e, vfn(e, s, 0x5C), s, {0x1B}) & 0xFF) && e.r8(e.r32(s + 0x538) + 0x174)) {   // 958B8F / 958B9B
            const u32 o = e.r32(s + 0x71C);
            call_v(e, vfn(e, o, 0x1AC), o, {x87copy(e.r32(e.r32(o + 0x538) + 0x194))});   // 958BC2
        }
        e.local_release(mark);
        return;
    }
    if (!pos) {                                                          // 958BD5 (already dead)
        if (!e.r8(s + 0x720)) { e.local_release(mark); return; }
        const float t = e.rf(s + 0x728);
        if (!e.r32(s + 0x358) && !(0.0f < t || t != t)) {                // 958BE7 / 958BF4
            l3b_damage_state_timer(e, s);
            e.local_release(mark);
            return;
        }
    }
    if (!e.r8(s + 0x720)) { e.local_release(mark); return; }             // 958CD4
    {
        const float t = e.rf(s + 0x728);
        if (!(0.0f < t || t != t)) call_v(e, vfn(e, s, 0x1B4), s, {0});  // 958CE1 / 958CF4
    }
    const float hp = fbits(x87copy(e.r32(s + 0x370)));                   // 958CF6 fld/fstp
    const float mx = fbits(x87copy(e.r32(s + 0x36C)));
    if (!(hp >= mx)) { e.local_release(mark); return; }                  // 958D12 fcompi; jb
    call_v(e, kL3bNativeStringAssign, str, {::game::exe::var::text::InferiorFailure});                  // 958D25
    call_v(e, vfn(e, s, 0x19C), s, {str, 0});                            // 958D43
    l3b_str_free(e, str);
    if (e.rf(s + 0x728) > 0.0f) {                                        // 958D77 comiss; jbe
        e.w32(s + 0x728, 0);
        call_v(e, vfn(e, s, 0x1B4), s, {0});                             // 958D94
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00959230 BSP_Unit_BuildDisplayNameKey (ECX = out NativeString, EDX = key)
// key {+0 int, +4 -> class path}: no key / key 0 -> "<CF36F8h>" (12 chars); key 1 -> device class name; else
// ("<CE3A70h>" + key) + "<D1A64Ch>" + name (all string work stays in the exe; temporaries in a mirrored frame:
// A +1Ch, B +14h, C +3Ch, D +34h, E +2Ch, F +24h, released F..A). eax = out. SEH frame not rebuilt.
constexpr u32 kL3bDeviceClassResolve = ::game::exe::fn::gun::loadedClass;      // ECX = path, EDX (dl = 0) -> eax
constexpr u32 kL3bNativeStringAssignCStr = ::game::exe::fn::other::BSP_NativeString_AssignCString;  // thiscall(str)(cstr) ret 4
constexpr u32 kL3bNativeStringConcatInt = ::game::exe::fn::other::BSP_NativeString_ConcatInt;   // thiscall(a)(out, int) ret 8 -> eax
constexpr u32 kL3bNativeStringConcat = ::game::exe::fn::other::BSP_NativeString_Concat;      // thiscall(a)(out, b*) ret 8 -> eax
constexpr u32 kL3bNativeStringAssignHeader = ::game::exe::fn::other::BSP_NativeString_AssignHeader;   // thiscall(str)(src*) ret 4
template <class E> u32 unit_build_display_name_key_959230(E& e, u32 out, u32 key) {
    e.w32(out, 0);
    e.w32(out + 4, 0);
    if (!key || !e.r32(key)) {                                           // 95925E / 959272
        call_v(e, kNativeStringResize, out, {0xC, 0});                   // 95941E
        const u32 buf = e.r32(out + 4);
        if (buf) call_v(e, kMemcpy, 0, {buf, ::game::exe::var::text::globals_none, e.r32(out)});     // 959433 (n = len, no +1)
        return out;
    }
    const u32 path = e.r32(e.r32(e.r32(key + 4) + 8) + 4);               // 95927A
    const u32 dc = e.call(kL3bDeviceClassResolve, path, nullptr, 0, RET_EAX, key & 0xFFFFFF00u).eax;   // 959285 xor dl, dl
    const u32 name = e.r32(dc + 0x54);
    if (e.r32(key) == 1) {                                               // 95928A
        call_v(e, kL3bNativeStringAssignCStr, out, {name});              // 959295
        return out;
    }
    const u32 mark = e.local_mark();
    const u32 f = e.local(0x48);
    call_i(e, kL3bNativeStringAssign, f + 0x1C, {name});                 // 9592B2 A
    call_i(e, kL3bNativeStringAssign, f + 0x14, {::game::exe::var::rdata::rdata_D1A64C});             // 9592C8 B
    const u32 c = call_i(e, kL3bNativeStringAssign, f + 0x3C, {::game::exe::var::strings::dot});   // 9592DB C
    const u32 d = call_i(e, kL3bNativeStringConcatInt, c, {f + 0x34, e.r32(key)});   // 9592EF D = C + key
    const u32 g = call_i(e, kL3bNativeStringConcat, d, {f + 0x2C, f + 0x14});        // 959305 E = D + B
    const u32 h = call_i(e, kL3bNativeStringConcat, g, {f + 0x24, f + 0x1C});        // 95931C F = E + A
    call_v(e, kL3bNativeStringAssignHeader, out, {h});                   // 959329
    for (u32 o : {0x24u, 0x2Cu, 0x34u, 0x3Cu, 0x14u, 0x1Cu}) l3b_str_free(e, f + o);   // 95932E..959400
    e.local_release(mark);
    return out;
}

}  // namespace ue
