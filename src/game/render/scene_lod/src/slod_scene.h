#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// slod_scene.h - scene graph / frustum / particle LOD part of the scene/LOD/visibility port (11/12/2026). CHUA THU.
// Read off bsp_vanilla.exe with capstone (tools/fdis.py -> work/dis/*.asm); the hybrid exe has the same bytes for every
// function here (fdis "hybrid exe differs: 0 bytes"). Each function cites the exe instruction it mirrors.
// x87 functions: template R (float = PC24 device thread, double = PC53 worker); *_pc() picks R from pc_mode().
#pragma once
#include "slod_env.h"
#include "n3_scene_cull.h"   // MOD\native64\modules\N3 (build.ps1 /I)

namespace slod {

// ---------------------------------------------------------------- children that stay in the exe (e.call)
constexpr u32 kTransformRefreshWorld = ::game::exe::fn::node::refreshWorld;   // BSP_Transform_RefreshWorldMatrix (thiscall, no arg)
constexpr u32 kCamGetViewProj = ::game::exe::fn::planes::viewOfCamera;          // BSP_Camera_GetViewProjectionMatrix (thiscall) -> eax
constexpr u32 kCamGetView = ::game::exe::fn::cameraInput::viewOfCamera;              // BSP_Camera_GetViewMatrix
constexpr u32 kSphereTransformAffine = ::game::exe::fn::planes::sphereInView;   // thiscall(sphere in) (out, mat) -> eax
constexpr u32 kTanX87 = ::game::exe::fn::other::BSP_Math_TangentX87Float;                  // BSP_Math_TangentX87Float stdcall(float) -> ST0 (fsincos, kept in exe)
constexpr u32 kClassifySphere = ::game::exe::fn::effects::isInView;          // BSP_NativeCamera_ClassifySphere thiscall(cam)(sphere*) -> eax
constexpr u32 kSphereOutside = 0xAAA;              // ClassifySphere "outside" code (0xAF3FC5, 0xAF0D0B)

// ---------------------------------------------------------------- SHARED with native64 (no second copy)
// 00419440 Vector3f_Length, 00B650B0 Plane_Normalize, 00B653F0 Frustum_Extract come from port_ocean_cull:
// MOD\native64\modules\N3\n3_scene_cull.h/.cpp (same file, byte for byte, as agents\claude3\port_ocean_cull\src).
namespace sc = n64::n3::scene_cull;
template <class R> constexpr sc::Precision prec() { return sizeof(R) == 8 ? sc::Precision::PC53 : sc::Precision::PC24; }

template <class R, class E>
float vec3_length_419440(E& e, u32 v) {
    return sc::Length3(fbits(e.r32(v)), fbits(e.r32(v + 4)), fbits(e.r32(v + 8)), prec<R>());
}

// 00B653F0: thiscall(out planes[6][4]) (const float m[16]) ret 4, eax = out.
template <class R, class E>
u32 frustum_extract_b653f0_t(E& e, u32 out, u32 m) {
    float vp[16];
    for (u32 i = 0; i < 16; ++i) vp[i] = fbits(e.r32(m + 4 * i));
    sc::Frustum f;
    sc::ExtractFrustum(vp, f, prec<R>());
    for (u32 k = 0; k < 6; ++k) {
        for (u32 j = 0; j < 3; ++j) e.wf(out + 0x10 * k + 4 * j, f.p[k].n[j]);
        e.wf(out + 0x10 * k + 0xC, f.p[k].d);
    }
    return out;
}
template <class E>
u32 frustum_extract_b653f0(E& e, u32 out, u32 m) {
    return pc_mode() == PC53 ? frustum_extract_b653f0_t<double>(e, out, m) : frustum_extract_b653f0_t<float>(e, out, m);
}

// ---------------------------------------------------------------- 00B658E0 BSP_PlaneSet_AssignSixFrustumPlanes
// thiscall(dst) (src planes[6][4], u32 tag) ret 8. Each plane: 4 floats by FLD/FSTP + tag dword, stride 0x14.
template <class E>
void planeset_assign_b658e0(E& e, u32 dst, u32 src, u32 tag) {
    for (u32 k = 0; k < 6; ++k) {
        for (u32 j = 0; j < 4; ++j) e.w32(dst + 0x14 * k + 4 * j, x87copy(e.r32(src + 0x10 * k + 4 * j)));
        e.w32(dst + 0x14 * k + 0x10, tag);
    }
}

// ---------------------------------------------------------------- 00B70710 BSP_Camera_GetFrustum
// thiscall(cam) -> eax = cam + 2F4h. Rebuilds the cached plane set when bit 4 of [cam+2F0h] is clear.
template <class E>
u32 camera_get_frustum_b70710(E& e, u32 cam) {
    const u32 flags = e.r32(cam + 0x2F0);
    if (!(flags & 4u)) {                                              // B7071C test al,4
        e.w32(cam + 0x2F0, flags | 4u);                               // B70723
        const u32 m = call_i(e, kCamGetViewProj, cam, {});            // B70729
        const u32 mark = e.local_mark();
        const u32 planes = e.local(0x60);                             // [esp+4] 60h bytes
        frustum_extract_b653f0(e, planes, m);                         // B70733
        planeset_assign_b658e0(e, cam + 0x2F4, planes, 7);            // B70745
        e.local_release(mark);
    }
    return cam + 0x2F4;
}

// ---------------------------------------------------------------- 00B6DA70 BSP_SceneNode_SetVisibilityFactor
// thiscall(node) (float f, u32 recurse) ret 8. [node+ACh] = f (movss); recurse (low byte) -> every child of the
// list at +34h (next at +3Ch) gets (FLD/FSTP copy of f, recurse dword).
template <class E>
void node_set_visibility_b6da70(E& e, u32 node, u32 fbits_, u32 recurse) {
    e.w32(node + 0xAC, fbits_);                                       // B6DA7D
    if (!(recurse & 0xFFu)) return;                                   // B6DA7B test bl,bl
    const u32 fc = x87copy(fbits_);                                   // B6DA90 fld [esp+0Ch] / B6DA98 fstp
    for (u32 c = e.r32(node + 0x34); c; c = e.r32(c + 0x3C)) node_set_visibility_b6da70(e, c, fc, recurse);
}

// ---------------------------------------------------------------- 00B72190 BSP_Scene_TraverseVisibleNodes
// thiscall(scene) (ctx) ret 4. For every node in the list at +0Ch (next +3Ch) whose mask [+48h] meets [[ctx+8]+19Ch]:
// node->vt[20h](ctx, [scene+18h] (FLD/FSTP copy), 1.0f, 0). Inclusive cost is the vcall (node draw, B748E0).
template <class E>
void scene_traverse_b72190(E& e, u32 scene, u32 ctx) {
    const u32 f18 = e.r32(scene + 0x18);                              // B72190 movss
    u32 n = e.r32(scene + 0x0C);                                      // B72197
    const u32 ebx = e.r32(ctx + 8);                                   // B721A1
    const u32 fa = x87copy(f18);                                      // B721CD fld [esp+1Ch] (the arg slot)
    for (; n; n = e.r32(n + 0x3C)) {
        if (!(e.r32(ebx + 0x19C) & e.r32(n + 0x48))) continue;        // B721B3 test [ebx+19Ch], eax
        const u32 a[4] = {ctx, fa, 0x3F800000u, 0u};                  // B721BB fld1 .. B721D4 push edi
        e.call(vfn(e, n, 0x20), n, a, 4, RET_VOID);
    }
}

// ---------------------------------------------------------------- 0084F000 BSP_owner_restore_visibility_0084f000
// thiscall(owner) (unused) ret 4: node [[owner+19Ch]+160h]+0Ch <- (1.0f, 0).
template <class E>
void owner_restore_visibility_84f000(E& e, u32 owner) {
    const u32 a = e.r32(owner + 0x19C);
    const u32 node = e.r32(e.r32(a + 0x160) + 0x0C);
    node_set_visibility_b6da70(e, node, 0x3F800000u, 0);
}

// ---------------------------------------------------------------- 004A7650 BSP_PlanePart_RefreshVisibility
// ---------------------------------------------------------------- 004AC0B0 BSP_ShipPart_RefreshVisibility (same bytes)
// thiscall(part): node = [[part+178h]+160h]+0Ch; node->vt[38h](part+74h); node' (re-read) <- ([part+18Ch], 1).
template <class E>
void part_refresh_visibility_4a7650(E& e, u32 part) {
    u32 node = e.r32(e.r32(e.r32(part + 0x178) + 0x160) + 0x0C);
    const u32 a1[1] = {part + 0x74};
    e.call(vfn(e, node, 0x38), node, a1, 1, RET_VOID);                // 4A766B
    const u32 f = x87copy(e.r32(part + 0x18C));                       // 4A766D fld / 4A7682 fstp
    node = e.r32(e.r32(e.r32(part + 0x178) + 0x160) + 0x0C);          // 4A7673..4A7685
    node_set_visibility_b6da70(e, node, f, 1);
}

// ---------------------------------------------------------------- 00484940 BSP_SceneEntity_RefreshVisibilityFactor
template <class E>
void entity_refresh_visibility_484940(E& e, u32 ent) {
    const u32 a = e.r32(ent + 0x178);
    if (!a) return;                                                   // 48494B
    const u32 node = e.r32(e.r32(a + 0x160) + 0x0C);
    if (!node) return;                                                // 484958
    const u32 a1[1] = {ent + 0x74};
    e.call(vfn(e, node, 0x38), node, a1, 1, RET_VOID);                // 484963
    const u32 owner = e.r32(ent + 0x174);
    u32 f;
    if (owner) {
        if (e.r8(ent + 0x184)) return;                                // 48496F
        f = x87copy(e.r32(owner + 0x1C));                             // 484978
    } else {
        f = 0x3F800000u;                                              // 48499D fld1
    }
    const u32 n2 = e.r32(e.r32(e.r32(ent + 0x178) + 0x160) + 0x0C);
    node_set_visibility_b6da70(e, n2, f, 1);
}

// ---------------------------------------------------------------- 00B3C550 BSP_CockpitHelper_IsNodeVisible
// returns the whole EAX the exe leaves: 0, or ([helper+8] & ~FFh) | ([[helper+8]+44h] == 0).
template <class E>
u32 cockpit_is_node_visible_b3c550(E& e, u32 h) {
    const u32 n = e.r32(h + 8);
    if (!n) return 0;
    return (n & 0xFFFFFF00u) | (e.r8(n + 0x44) == 0 ? 1u : 0u);
}

// ---------------------------------------------------------------- 00AF4130 BSP_ParticleSystem_ComputeLodFade
// thiscall(ps) (float cx, cy, cz, cam, float* out_lod) ret 14h -> ST0 (always a float value).
template <class R, class E>
float particle_lod_fade_af4130_t(E& e, u32 ps, u32 cx, u32 cy, u32 cz, u32 cam, u32 out) {
    const R s = (R)fbits(e.r32(ps + 0x8C)) + (R)fbits(e.r32(ps + 0x88));        // AF4138 / AF413E
    const u32 p68 = e.r32(ps + 0x68), p6c = e.r32(ps + 0x6C);                    // AF4133 / AF414A (movss)
    const u32 mark = e.local_mark();
    const u32 sph = e.local(16), tsph = e.local(16);                             // [esp+8], [esp+18h]
    e.w32(sph, cx); e.w32(sph + 4, cy); e.w32(sph + 8, cz);                       // AF415E.. (movss copies)
    e.wf(sph + 12, st<R>(s));                                                    // AF415A fstp [esp+14h]
    const u32 vp = call_i(e, kCamGetViewProj, cam, {});                          // AF4183
    const u32 r = call_i(e, kSphereTransformAffine, sph, {tsph, vp});            // AF4192 (args: out, matrix)
    const u32 r0 = e.r32(r), r1 = e.r32(r + 4), r2 = e.r32(r + 8), r3 = e.r32(r + 12);
    e.w32(sph, r0); e.w32(sph + 4, r1); e.w32(sph + 8, r2); e.w32(sph + 12, r3); // AF419D..AF41C6
    const float t1 = (float)e.call(kTanX87, 0, std::initializer_list<u32>{0x3EB2B8C0u}.begin(), 1, RET_ST0).st0;   // AF41CC tan([0xD5D954] = 0.349065781f)
    const float invt = st<R>((R)1.0f / (R)t1);                                   // AF41D1 fdivrp, AF41D9 fstp
#ifdef X64_PORT
    const float fov = fbits(x87copy(std::bit_cast<u32>(optics::atAddress(cam).angle)));                         // AF41DD / AF41E3
#else
    const float fov = fbits(x87copy(e.r32(cam + 0x1C4)));                         // AF41DD / AF41E3
#endif
    const float len = vec3_length_419440<R>(e, sph);                             // AF41E7
    const double d1 = (double)((R)len * (R)invt);                                // AF41EC fmul, AF41F1 fstp qword
    const float half = st<R>((R)fov * (R)0.5);                                   // AF41F9 fmul qword 0.5, fstp
    const u32 ha[1] = {bitsf(half)};
    const float t2 = (float)e.call(kTanX87, 0, ha, 1, RET_ST0).st0;              // AF420A
    const float q = st<R>((R)1.0f / (R)t2);                                      // AF4218 fdivrp, AF421C fstp
    const float lod = st<R>((R)d1 / (R)q);                                       // AF4224 fdivr qword, AF4228 fstp
    e.wf(out, lod);                                                              // AF4230 fst [ecx]
    e.local_release(mark);
    const float f6c = fbits(p6c), f68 = fbits(p68);
    if (!(lod < f6c || std::isnan(lod) || std::isnan(f6c))) return 0.0f;        // AF4237 fcomi / jb
    if (!(f68 < lod || std::isnan(lod) || std::isnan(f68))) return 1.0f;        // AF424D fcomi / jb
    const float ratio = st<R>(((R)lod - (R)f68) / ((R)f6c - (R)f68));            // AF4263 fsubp x2, fdivrp, fstp
    return st<R>((R)1.0f - (R)ratio);                                            // AF426D fsub, fstp
}
template <class E>
float particle_lod_fade_af4130(E& e, u32 ps, u32 cx, u32 cy, u32 cz, u32 cam, u32 out) {
    return pc_mode() == PC53 ? particle_lod_fade_af4130_t<double>(e, ps, cx, cy, cz, cam, out)
                             : particle_lod_fade_af4130_t<float>(e, ps, cx, cy, cz, cam, out);
}

// ---------------------------------------------------------------- 00AF6300 BSP_NativeParticleModel_ComputeLodFade
// thiscall(model) (cam) ret 4 -> ST0 = float. Refreshes the world matrix unless bit 2 of [model+5Ch].
template <class E>
float model_lod_fade_af6300(E& e, u32 model, u32 cam) {
    if (!(e.r8(model + 0x5C) & 2)) call_v(e, kTransformRefreshWorld, model, {});        // AF6313
    const u32 cx = x87copy(e.r32(model + 0x120));                                       // AF6322..AF6339
    const u32 cy = x87copy(e.r32(model + 0x124));
    const u32 cz = x87copy(e.r32(model + 0x128));
    const u32 ps = e.r32(model + 0x18C);                                                // AF633C
    return particle_lod_fade_af4130(e, ps, cx, cy, cz, cam, model + 0x1E0);             // AF6342, AF6347 fstp dword
}

// ---------------------------------------------------------------- 00AF6360 BSP_NativeParticleModel_UpdateVisibility
// thiscall(model) (cam) ret 4 -> eax 1 / 0. [model+1D8h] = fade * [model+1DCh]; visible when > 0.0035f.
template <class R, class E>
u32 model_update_visibility_af6360_t(E& e, u32 model, u32 cam) {
    const float f = model_lod_fade_af6300(e, model, cam);                               // AF6368
    const float v = st<R>((R)f * (R)fbits(e.r32(model + 0x1DC)));                       // AF636D fmul, AF6373 fstp
    e.wf(model + 0x1D8, v);                                                             // AF637B fst
    return v > (float)0.0035000001080334187 ? 1u : 0u;                                  // AF6382 fld qword (== 0.0035f), fcompi, jbe
}
template <class E>
u32 model_update_visibility_af6360(E& e, u32 model, u32 cam) {
    return pc_mode() == PC53 ? model_update_visibility_af6360_t<double>(e, model, cam)
                             : model_update_visibility_af6360_t<float>(e, model, cam);
}

// ---------------------------------------------------------------- 00AF3F80 BSP_ParticleSystem_IsSphereVisible
// thiscall(ps) (float cx, cy, cz, cam) ret 10h -> eax = (classify & ~FFh) | (classify != AAAh); ECX = the same bit.
template <class R, class E>
u32 particle_sphere_visible_af3f80_t(E& e, u32 ps, u32 cx, u32 cy, u32 cz, u32 cam) {
    const R s = (R)fbits(e.r32(ps + 0x8C)) + (R)fbits(e.r32(ps + 0x88));   // AF3F83 / AF3F8F
    const u32 mark = e.local_mark();
    const u32 sph = e.local(16);
    e.w32(sph, cx); e.w32(sph + 4, cy);
    e.wf(sph + 12, st<R>(s));                                               // AF3FA7
    e.w32(sph + 8, cz);
    const u32 c = call_i(e, kClassifySphere, cam, {sph});                   // AF3FBE
    e.local_release(mark);
    return (c & 0xFFFFFF00u) | (c != kSphereOutside ? 1u : 0u);
}
template <class E>
u32 particle_sphere_visible_af3f80(E& e, u32 ps, u32 cx, u32 cy, u32 cz, u32 cam) {
    return pc_mode() == PC53 ? particle_sphere_visible_af3f80_t<double>(e, ps, cx, cy, cz, cam)
                             : particle_sphere_visible_af3f80_t<float>(e, ps, cx, cy, cz, cam);
}

// ---------------------------------------------------------------- 00AF0C50 BSP_FoliageGroups_BuildVisibleSet
// thiscall(groups) (cam, cam2) ret 8. Three passes over the model pointer array [groups+4] (count [groups+8]).
constexpr u32 kPointersResize = ::game::exe::fn::effects::BSP_ParticleManagerPointers_Resize;      // BSP_ParticleManagerPointers_Resize thiscall(this+10h)(0)
constexpr u32 kDebugRenderFlags = ::game::exe::fn::hotScene::makeDebugOptions;    // BSP_DebugRenderFlags_GetSingleton -> eax
constexpr u32 kRendererObj = ::game::exe::var::mission::renderer;         // [renderer] (vtable slot C8h = debug sphere draw)
constexpr u32 kGetGeometry = ::game::exe::fn::effects::geometry;         // BSP_GeneratedModel_GetGeometry thiscall(lod), ret 4
constexpr u32 kMeshGetElement = ::game::exe::fn::effects::part;      // BSP_MeshObject_GetElement thiscall(index), ret 4 (L 13/12: the exe pushes both arguments before the first call)
constexpr u32 kFrameJobPool = ::game::exe::fn::app::BSP_FrameJobPool_GetSingleton;        // BSP_FrameJobPool_GetSingleton -> eax
constexpr u32 kGraphicsSingleton = ::game::exe::fn::app::BSP_GraphicsSingleton_00f8c278_Get;   // BSP_GraphicsSingleton_00f8c278_Get -> eax
constexpr u32 kBuildFrameGeometry = ::game::exe::fn::models::BSP_NativeParticleModel_BuildFrameGeometry;  // BSP_NativeParticleModel_BuildFrameGeometry thiscall(model)(cam)
template <class E>
void foliage_build_visible_af0c50(E& e, u32 g, u32 cam, u32 cam2) {
    e.w32(g + 0x20, e.r32(g + 0x20) + 1);                                    // AF0C5D
    e.w32(g + 0x1C, cam);                                                    // AF0C66
    call_v(e, kPointersResize, g + 0x10, {0});                               // AF0C69
    u32 cur = e.r32(g + 4);
    const u32 end = cur + e.r32(g + 8) * 4u;                                 // AF0C76
    u32 total = 0;
    for (; cur != end; cur += 4) {                                           // AF0C8B / AF0D7A
        const u32 m = e.r32(cur);
        if (e.r8(e.r32(m + 0x18C) + 0x70) == 1 && e.r32(cam + 0x198) == 0) continue;   // AF0C99 / AF0C9F
        if (!(model_update_visibility_af6360(e, m, cam) & 0xFFu)) continue;  // AF0CAF test al,al
        const u32 sph = call_i(e, vfn(e, m, 0x48), m, {});                   // AF0CC3
        const u32 cls = call_i(e, kClassifySphere, cam, {sph});              // AF0CC8
        const u32 dbg = call_i(e, kDebugRenderFlags, 0, {});                 // AF0CD1
        if (e.r8(dbg + 4)) {                                                 // AF0CD6
            const u32 rd = e.r32(kRendererObj);                              // AF0CE0
            const u32 rvt = e.r32(rd);                                       // AF0CEC
            const u32 sph2 = call_i(e, vfn(e, m, 0x48), m, {});              // AF0CFB (cam, cls already pushed)
            call_v(e, e.r32(rvt + 0xC8), rd, {sph2, cam, cls});              // AF0CFD mov edx,[ebp] / AF0D03
        }
        bool vis;
        if (cls != kSphereOutside) vis = true;                               // AF0D0B
        else if (e.r8(e.r32(m + 0x18C) + 0x7A) == 0) vis = false;            // AF0D1B
        else {
            const u32 sph3 = call_i(e, vfn(e, m, 0x48), m, {});              // AF0D27
            vis = call_i(e, kClassifySphere, cam2, {sph3}) != kSphereOutside;   // AF0D2E
        }
        node_set_visibility_b6da70(e, m, vis ? 0x3F800000u : 0u, 0);         // AF0D45 cvtsi2ss, AF0D51
        if (vis) total += e.r32(m + 0x1F8) * 4u;                             // AF0D62 lea ecx,[eax+edx*4]
    }
    bool made = false;                                                       // AF0D85 byte [esp+28h]
    if (total && e.r32(g + 0x24)) {                                          // AF0D80 / AF0D8F
        const u32 geo = call_i(e, kGetGeometry, e.r32(g + 0x24), {0});   
        const u32 el = call_i(e, kMeshGetElement, geo, {0});
        const u32 vb = e.r32(el + 0x3C);
        e.w32(g + 0x28, call_i(e, vfn(e, vb, 0x10), vb, {total, 0, 0}));    // AF0DB4 / AF0DB6
        made = true;
    }
    if (!(e.r8(cam + 0x5C) & 2)) call_v(e, kTransformRefreshWorld, cam, {}); // AF0DBE
    call_v(e, kCamGetView, cam, {});                                         // AF0DCD
    call_v(e, kCamGetViewProj, cam, {});                                     // AF0DD4
    {
        u32 p = e.r32(g + 4);
        const u32 pend = p + e.r32(g + 8) * 4u;                              // AF0DD9..AF0DE1
        for (; p != pend; p += 4) {
            const u32 m = e.r32(p);
            if (fbits(e.r32(m + 0xAC)) == 0.0f) continue;                    // AF0DFA ucomiss / jnp (NaN -> go on)
            if (e.r32(m + 0x1F8) != 0) continue;                             // AF0E07
            const u32 pool = call_i(e, kFrameJobPool, 0, {});                // AF0E10
            const u32 gs = call_i(e, kGraphicsSingleton, 0, {});             // AF0E18
            const u32 q = pool + 4;
            call_v(e, vfn(e, q, 4), q, {gs, m});                             // AF0E26
        }
    }
    {
        const u32 pool = call_i(e, kFrameJobPool, 0, {});                    // AF0E33
        const u32 q = pool + 4;
        call_v(e, vfn(e, q, 8), q, {1});                                     // AF0E43
    }
    u32 total2 = 0;
    {
        u32 p = e.r32(g + 4);
        const u32 pend = p + e.r32(g + 8) * 4u;                              // AF0E45..AF0E4D
        for (; p != pend; p += 4) {
            const u32 m = e.r32(p);
            if (fbits(e.r32(m + 0xAC)) == 0.0f) continue;                    // AF0E6A
            if (e.r32(m + 0x1F8) != 0) call_v(e, kBuildFrameGeometry, m, {cam});   // AF0E77 / AF0E87
            total2 += e.r32(m + 0x1F8);                                      // AF0E8C
        }
    }
    if (!e.r32(g + 0x24)) return;                                            // AF0EA0
    if (made) {
        const u32 geo = call_i(e, kGetGeometry, e.r32(g + 0x24), {0});   
        const u32 el = call_i(e, kMeshGetElement, geo, {0});
        const u32 vb = e.r32(el + 0x3C);
        call_v(e, vfn(e, vb, 0x14), vb, {});                                 // AF0EC3
        e.w32(g + 0x28, 0);                                                  // AF0EC5
    }
    {
        const u32 geo = call_i(e, kGetGeometry, e.r32(g + 0x24), {0});       // AF0EDE
        const u32 el = call_i(e, kMeshGetElement, geo, {0});
        e.w32(el + 0x10, total2 * 4u);                                       // AF0EEE
    }
    {
        const u32 geo = call_i(e, kGetGeometry, e.r32(g + 0x24), {0});       // AF0EFB
        const u32 el = call_i(e, kMeshGetElement, geo, {0});
        e.w32(el + 0x18, total2 * 2u);                                       // AF0F07
    }
}

}  // namespace slod
