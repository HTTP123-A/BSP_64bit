// by hand: fix_scene, 15.12.2026; the judge: proven
#include "ha8fa30_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha8fa30 {
namespace {
// A8FA30
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A8FA30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_DirectionalShadowOwner_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg1;
    word5C = ebx;
    word60 = ebp;
    word64 = esi;
    word68 = edi;
    esi = ecx;
    word6C = eax;
    word58 = esi;
    enter(c, entry - 0x6C, game::exe::fn::render::BSP_DirectionalShadowBase_Construct, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x2C);  // DirectionalShadowBase_Construct
    ecx = entry - 0x54;
    ebx = 0;
    word6C = ecx;
    ecx = memory<u32>(esi + 0x10);
    word4 = ebx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D5B5D8;
    word54 = ebx;
    word50 = ebx;
    enter(c, entry - 0x6C, game::exe::fn::scene::viewportSetOrigin, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x4D);  // Viewport_SetOrigin
    eax = memory<u32>(esi + 0x38C);
    edx = memory<u32>(esi + 0x388);
    ecx = memory<u32>(esi + 0x10);
    eax = eax >> 1;
    word50 = eax;
    eax = entry - 0x54;
    edx = edx >> 1;
    word6C = eax;
    word54 = edx;
    enter(c, entry - 0x6C, game::exe::fn::render::viewportSize, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x72);  // Viewport_SetDimensions
    ecx = memory<u32>(esi + 0x10);
    word6C = ecx;
    edx = entry - 0x4C;
    word70 = edx;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x82);  // ShadowOwner_BuildViewportMatrix
    word6C = eax;
    ecx = esi + 0x244;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x8E);  // Matrix_Copy4x4X87
    eax = memory<u32>(esi + 0x388);
    ecx = entry - 0x54;
    eax = eax >> 1;
    word6C = ecx;
    ecx = memory<u32>(esi + 0x14);
    word54 = eax;
    word50 = ebx;
    enter(c, entry - 0x6C, game::exe::fn::scene::viewportSetOrigin, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0xAB);  // Viewport_SetOrigin
    eax = memory<u32>(esi + 0x38C);
    edx = memory<u32>(esi + 0x388);
    ecx = memory<u32>(esi + 0x14);
    eax = eax >> 1;
    word50 = eax;
    eax = entry - 0x54;
    edx = edx >> 1;
    word6C = eax;
    word54 = edx;
    enter(c, entry - 0x6C, game::exe::fn::render::viewportSize, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0xD0);  // Viewport_SetDimensions
    ecx = memory<u32>(esi + 0x14);
    word6C = ecx;
    edx = entry - 0x4C;
    word70 = edx;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0xE0);  // ShadowOwner_BuildViewportMatrix
    word6C = eax;
    ecx = esi + 0x284;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0xEC);  // Matrix_Copy4x4X87
    eax = memory<u32>(esi + 0x38C);
    ecx = memory<u32>(esi + 0x18);
    eax = eax >> 1;
    word50 = eax;
    eax = entry - 0x54;
    word6C = eax;
    word54 = ebx;
    enter(c, entry - 0x6C, game::exe::fn::scene::viewportSetOrigin, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x109);  // Viewport_SetOrigin
    eax = memory<u32>(esi + 0x38C);
    ecx = memory<u32>(esi + 0x388);
    eax = eax >> 1;
    ecx = ecx >> 1;
    edx = entry - 0x54;
    word54 = ecx;
    word50 = eax;
    word6C = edx;
    ecx = memory<u32>(esi + 0x18);
    enter(c, entry - 0x6C, game::exe::fn::render::viewportSize, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x12E);  // Viewport_SetDimensions
    eax = memory<u32>(esi + 0x18);
    word6C = eax;
    ecx = entry - 0x4C;
    word70 = ecx;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x13E);  // ShadowOwner_BuildViewportMatrix
    word6C = eax;
    ecx = esi + 0x2C4;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x14A);  // Matrix_Copy4x4X87
    eax = memory<u32>(esi + 0x38C);
    edx = memory<u32>(esi + 0x388);
    ecx = memory<u32>(esi + 0x1C);
    eax = eax >> 1;
    word50 = eax;
    eax = entry - 0x54;
    edx = edx >> 1;
    word6C = eax;
    word54 = edx;
    enter(c, entry - 0x6C, game::exe::fn::scene::viewportSetOrigin, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x16F);  // Viewport_SetOrigin
    ecx = memory<u32>(esi + 0x388);
    eax = memory<u32>(esi + 0x38C);
    ecx = ecx >> 1;
    edx = entry - 0x54;
    eax = eax >> 1;
    word54 = ecx;
    ecx = memory<u32>(esi + 0x1C);
    word6C = edx;
    word50 = eax;
    enter(c, entry - 0x6C, game::exe::fn::render::viewportSize, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x194);  // Viewport_SetDimensions
    eax = memory<u32>(esi + 0x1C);
    word6C = eax;
    ecx = entry - 0x4C;
    word70 = ecx;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x1A4);  // ShadowOwner_BuildViewportMatrix
    word6C = eax;
    ecx = esi + 0x304;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x1B0);  // Matrix_Copy4x4X87
    ecx = memory<u32>(game::exe::var::data::waterRenderer);
    enter(c, entry - 0x68, game::exe::fn::render::BSP_ShadowTarget_GetField14, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x1BB);  // ShadowTarget_GetField14
    ebp = eax;
    edi = esi + 0x4F0;
    arg1 = 4;
    goto atA8FC00;
atA8FC00:
    word6C = 0x40u;
    enter(c, entry - 0x6C, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x1D7);  // operator_new_00bf681b
    word54 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto atA8FC20;
    ecx = eax;
    enter(c, entry - 0x68, game::exe::fn::render::startTargets, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x1EE);  // FrameTargets_Construct
    goto atA8FC22;
atA8FC20:
    eax = 0;
atA8FC22:
    word6C = ebp;
    word70 = ebx;
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(edi) = eax;
    enter(c, entry - 0x70, game::exe::fn::render::colourTarget, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x201);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(game::exe::var::data::waterRenderer);
    enter(c, entry - 0x68, game::exe::fn::render::BSP_ShadowTarget_GetField1C, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x20C);  // ShadowTarget_GetField1C
    ecx = memory<u32>(edi);
    word6C = eax;
    enter(c, entry - 0x6C, game::exe::fn::render::depthTarget, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x214);  // FrameTargets_SetDepthSurface
    edi += 4;
    { const u32 left = arg1, right = 1, result = u32(left - right); arg1 = result; zero = result == 0; }
    if (!zero) goto atA8FC00;
    word6C = 0x40u;
    enter(c, entry - 0x6C, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x225);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA8FC6E;
    ecx = eax;
    enter(c, entry - 0x68, game::exe::fn::render::startTargets, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x23C);  // FrameTargets_Construct
    goto atA8FC70;
atA8FC6E:
    eax = 0;
atA8FC70:
    word6C = ebp;
    word70 = ebx;
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x500) = eax;
    enter(c, entry - 0x70, game::exe::fn::render::colourTarget, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x253);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(game::exe::var::data::waterRenderer);
    enter(c, entry - 0x68, game::exe::fn::render::BSP_ShadowTarget_GetField1C, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x25E);  // ShadowTarget_GetField1C
    ecx = memory<u32>(esi + 0x500);
    word6C = eax;
    enter(c, entry - 0x6C, game::exe::fn::render::depthTarget, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct + 0x26A);  // FrameTargets_SetDepthSurface
    ecx = wordC;
    edi = word68;
    eax = esi;
    esi = word64;
    ebp = word60;
    ebx = word5C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_Construct), "auto_render", "DirectionalShadowOwner_Construct", enter_A8FA30},
};
extern "C" const x32::Fn k3a_00A8FA30 = enter_A8FA30; extern "C" void k3_00A8FA30(x32::Cpu& c) { k3a_00A8FA30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
