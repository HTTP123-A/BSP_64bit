// scd_port4_bq.h - scene_data port, 0093DE10 BSP_MapScene_BuildQuad (port_scene_data_1211, 11/12/2026). CHUA THU trong game.
// Included at the end of scd_port.h. Translation of asm\0093de10_BSP_MapScene_BuildQuad.asm (vanilla == hybrid bytes).
// thiscall, ret 2Ch (11 stack args), returns the GeneratedModel (EAX).
//   a0 = map quad type (15: cBaseSize, 0: cSmoothMapZoomLevel, 13: cZoomLerp + cAspectRatio, 12: cShadowFade +
//        cStaticShot_Size_OffsetX, 14 / other: no parameter), a1..a4 = diffuse colour (4 dwords),
//   a5/a6 = effect name NativeString {len, data} BY VALUE (its address goes to Material_CreateForEffectName, released
//        at the end), a7 = y offset (float), a8 = width, a9 = height (floats), a10 = alpha ref (< 100h -> SetAlphaRef).
// No SEH frame (exe has one: state byte at [esp+3Ch]). x87: template R = float (PC24) / double (PC53), one rounded op
// per x87 instruction in exe order (fld/fstp copies = x87copy). Locals laid out like the exe frame where a child gets
// an address: STR {len, data} at esp+1Ch, header string esp+24h, int string esp+2Ch (one 18h block); the centre vector
// for vt[30h] lives in the exe in the a1..a3 argument slots (local VEC here); the effect name string = local copy NAME.
// [esp+1Ch] (STR.len) receives the FSTP of -h*0.5 (exe reuses the slot) before NativeString_Assign reads STR: kept.
// Children: AllocateCanonicalSlot B74EB0 / MeshObject_AllocationContextEntry B73B60 get ECX = size (ignored, they load
// their pool in ECX); NativeString_ConstructPrefixedHeader 43C130 takes the prefix "MeshQuad" in EDX.
// Null model / null mesh: the exe dereferences them later ([esi] vt30, InterlockedDecrement(mesh+4)) -> crash in the
// game; the port does the same accesses (not testable in the harness).
#pragma once

namespace scd {

template <class E, class R>
u32 mapscene_build_quad_body(E& e, u32 s, u32 type, u32 c0, u32 c1, u32 c2, u32 c3, u32 nlen, u32 ndata, u32 yoff,
                             u32 wb, u32 hb, u32 aref) {
    const u32 STR = e.local(0x18), HDR = STR + 8, INTS = STR + 0x10;
    const u32 VEC = e.local(0x10), NAME = e.local(8);
    e.w32(NAME, nlen);
    e.w32(NAME + 4, ndata);
    static volatile double kZero = 0.0;      // fldz + fadd (keep -0 + 0 = +0, no folding)

    // model = GeneratedModel(NativeString("MeshQuad" + int(type)))
    u32 model = 0;
    const u32 slot = call_i(e, ::game::exe::fn::menu::allocateNode, 0x184, {});                     // NativeModelPool_AllocateCanonicalSlot
    if (slot != 0) {
        const u32 si = call_i(e, ::game::exe::fn::other::BSP_NativeString_FromInt, INTS, {type});                // NativeString_FromInt
        const u32 sh = e.call(::game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, HDR, &si, 1, RET_EAX, ::game::exe::var::text::MeshQuad).eax;   // ConstructPrefixedHeader(EDX "MeshQuad")
        model = call_i(e, ::game::exe::fn::effects::generatedModel, slot, {sh});                         // GeneratedModel_Construct
        pool_release(e, e.r32(HDR + 4), e.r32(HDR));
        pool_release(e, e.r32(INTS + 4), e.r32(INTS));
    }
    // mesh
    u32 mesh = 0;
    const u32 ms = call_i(e, ::game::exe::fn::menu::allocateMesh, 0xBC, {});                       // MeshObject_AllocationContextEntry
    if (ms != 0) mesh = call_i(e, ::game::exe::fn::menu::constructMesh, ms, {});                     // MeshObject_Construct
    // STR = "pf43uf42.mvfm" (Resize 0Dh + memcpy len+1)
    e.w32(STR, 0);
    e.w32(STR + 4, 0);
    call_v(e, kStringResize, STR, {0xD, 1});
    if (e.r32(STR + 4) != 0) call_v(e, kMemcpy, 0, {e.r32(STR + 4), ::game::exe::var::text::pf43uf42_mvfm, e.r32(STR) + 1});
    u32 dev = e.r32(::game::exe::var::mission::renderer);
    const u32 vf = call_i(e, vfn(e, dev, 0x38), dev, {STR});             // device vt[38h](&name) -> vertex format
    pool_release(e, e.r32(STR + 4), e.r32(STR));
    dev = e.r32(::game::exe::var::mission::renderer);
    const u32 vb = call_i(e, vfn(e, dev, 0x5C), dev, {4, 1, vf});        // device vt[5Ch](4, 1, fmt) -> vertex buffer
    if (e.xdec(vf + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, vf, 0), vf, {});
    call_v(e, ::game::exe::fn::menu::setCorners, mesh, {0, vb});                                  // Geometry_SetVertexStream
    if (e.xdec(vb + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, vb, 0), vb, {});
    const u32 v = call_i(e, vfn(e, vb, 0x10), vb, {0, 0, 0});            // vb vt[10h] lock -> vertex data

    // quad: 4 vertices {x, y, z, u, v}
    const R half = (R)0.5;
    const R w = (R)fbits(wb), h = (R)fbits(hb);
    const float nx = st<R>(-w * half);                                   // fld, fchs, fmul st(1), st
    const float hy = st<R>(h * half);
    const float px = st<R>(w * half);
    const float ny = st<R>(half * -h);                                   // fchs, fmulp
    const u32 one = 0x3F800000u;
    e.wf(v + 0x00, nx);
    e.w32(v + 0x04, 0);
    e.wf(v + 0x08, hy);
    e.w32(v + 0x0C, 0);
    e.w32(v + 0x10, 0);
    e.wf(v + 0x14, px);
    e.w32(v + 0x18, 0);
    e.wf(v + 0x1C, hy);
    e.w32(v + 0x20, one);
    e.w32(v + 0x24, 0);
    e.wf(v + 0x28, nx);
    e.w32(v + 0x2C, 0);
    e.wf(v + 0x30, ny);
    e.w32(v + 0x34, 0);
    e.w32(v + 0x38, one);
    e.wf(v + 0x3C, px);
    e.w32(v + 0x40, 0);
    e.wf(v + 0x44, ny);
    e.w32(v + 0x48, one);
    e.w32(v + 0x4C, one);
    e.wf(STR, ny);                                                       // fstp [esp+1Ch] (STR.len slot)

    const u32 ds = call_i(e, ::game::exe::fn::menu::createSection, 0, {});                           // DrawSection_Create (ECX unused)
    const u32 mat = call_i(e, ::game::exe::fn::menu::createMaterial, NAME, {});                       // Material_CreateForEffectName(&name)
    if (type == 0xF) {
        e.wf(s + 0x30, px);                                              // movss (bit copies)
        e.wf(s + 0x34, hy);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {::game::exe::var::text::cBaseSize});                            // "cBaseSize"
        call_v(e, ::game::exe::fn::effects::numberOfMaterial, mat, {STR, s + 0x30});                       // Material_RegisterFloatParameter
        pool_release(e, e.r32(STR + 4), e.r32(STR));
    } else if (type == 0) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {::game::exe::var::text::cSmoothMapZoomLevel});                            // "cSmoothMapZoomLevel"
        call_v(e, ::game::exe::fn::effects::numberOfMaterial, mat, {STR, s + 0x14});
        pool_release(e, e.r32(STR + 4), e.r32(STR));
    } else if (type == 0xD) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {::game::exe::var::text::cZoomLerp});                            // "cZoomLerp"
        call_v(e, ::game::exe::fn::effects::numberOfMaterial, mat, {STR, s + 0x14});
        pool_release(e, e.r32(STR + 4), e.r32(STR));
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {::game::exe::var::text::cAspectRatio});                            // "cAspectRatio"
        call_v(e, ::game::exe::fn::effects::numberOfMaterial, mat, {STR, ::game::exe::var::rdata::rdata_D19720});                       // global float 0.75
        pool_release(e, e.r32(STR + 4), e.r32(STR));
    } else if (type == 0xC) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {::game::exe::var::text::cShadowFade});                            // "cShadowFade"
        call_v(e, ::game::exe::fn::effects::numberOfMaterial, mat, {STR, s + 0x18});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, STR, {});                                    // NativeString_DestroyStorage
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {::game::exe::var::text::cStaticShot_Size_OffsetX_OffsetY});                            // "cStaticShot_Size_OffsetX"
        call_v(e, ::game::exe::fn::effects::vectorOfMaterial, mat, {STR, ::game::exe::var::ocean::shadowLook});                       // Material_RegisterFloat3Parameter
        call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, STR, {});
    }
    // 93E132
    e.w32(ds + 8, 5);
    e.w32(ds + 0x10, 4);
    e.w32(ds + 0x18, 2);
    call_v(e, vfn(e, vb, 0x14), vb, {});                                 // vb vt[14h] unlock
    const u32 col = call_i(e, ::game::exe::fn::menu::materialColour, mat, {0});                       // Material_GetDiffuseColor
    e.w32(col, c0);
    e.w32(col + 4, c1);
    e.w32(col + 8, c2);
    e.w32(col + 0xC, c3);
    if (aref < 0x100u) call_v(e, ::game::exe::fn::render::BSP_Material_SetAlphaRef, mat, {aref});                // Material_SetAlphaRef
    call_v(e, ::game::exe::fn::section::setMaterial, ds, {mat});                                      // DrawSection_SetMaterial
    if (e.xdec(mat + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, mat, 0), mat, {});
    call_v(e, ::game::exe::fn::menu::rebuildLayout, ds, {mesh});                                     // DrawSection_RebuildVertexLayout
    call_v(e, ::game::exe::fn::menu::appendSection, mesh, {ds});                                     // Geometry_AppendDrawSection
    if (e.xdec(ds + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, ds, 0), ds, {});
    {
        const u32 g = x87copy(::game::exe::floatBits(-1.0f));                              // fld [D7A260] (-1.0), fst, fstp
        call_v(e, ::game::exe::fn::menu::setMesh, model, {0, mesh, g, g});                     // GeneratedModel_SetGeometry
    }
    if (e.xdec(mesh + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, mesh, 0), mesh, {});

    // centre of the map bounds (game +711Ch min, +7128h max), y + a7
    const u32 gm = e.r32(::game::exe::var::theGame);
    const u32 f30 = vfn(e, model, 0x30);
    const float sx = st<R>((R)e.rf(gm + 0x711C) + (R)e.rf(gm + 0x7128));
    const float sy = st<R>((R)e.rf(gm + 0x712C) + (R)e.rf(gm + 0x7120));
    const float sz = st<R>((R)e.rf(gm + 0x7130) + (R)e.rf(gm + 0x7124));
    const float hx = st<R>((R)sx * half);
    const float hy2 = st<R>((R)sy * half);
    const float hz = st<R>(half * (R)sz);
    const R z0 = (R)kZero;
    const float cx = st<R>((R)hx + z0);
    const float cy = st<R>((R)hy2 + (R)fbits(yoff));
    const float cz = st<R>(z0 + (R)hz);
    e.w32(VEC, x87copy(bitsf(cx)));
    e.w32(VEC + 4, x87copy(bitsf(cy)));
    e.w32(VEC + 8, x87copy(bitsf(cz)));
    call_v(e, f30, model, {VEC});                                        // model vt[30h](&centre)
    call_v(e, ::game::exe::fn::ship::initModel, model, {e.r32(s + 4)});                          // Node_PropagateRootRegistration
    pool_release(e, e.r32(NAME + 4), e.r32(NAME));                       // by-value effect name destroyed
    return model;
}

// 0093DE10 BSP_MapScene_BuildQuad (ret 2Ch)
template <class E>
u32 mapscene_build_quad_93de10(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                               u32 a9, u32 a10) {
    if (pc_mode() == PC53) return mapscene_build_quad_body<E, double>(e, s, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
    return mapscene_build_quad_body<E, float>(e, s, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

}  // namespace scd
