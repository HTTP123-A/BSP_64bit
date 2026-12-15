// wgeo_l5_sysc.h - world_geo luot 5, group SYSC (claude3, 11/12/2026). CHUA THU trong game.
//
// fn 98  00B5BF70 BSP_SystemConstants_ConstructRegistry: thiscall(self), no stack args, `ret` (pop 0), eax = self.
// 2739 insns = prologue + 52 IDENTICAL blocks + epilogue. The block parameters are a GENERATED table
// (tools/gen_sysc_table.py: symbolic simulation of the exe bytes, every block checked against the canonical pattern,
// fails on any deviation). Re-run the generator instead of editing the table by hand.
#pragma once
#include "wgeo_l4.h"
namespace wgeo {

struct SyscRow {
    u32 len;    // NativeString_Resize length (= strlen of the literal for all 52 rows)
    u32 str;    // literal in .rdata (memcpy source, len + 1 bytes incl. NUL)
    u32 a1;     // ConstructRecord arg 2 -> record +1C
    u32 rows;   //                 arg 3 -> record +8
    u32 cols;   //                 arg 4 -> record +C  (+4 = rows * cols)
    u32 a4;     //                 arg 5 -> record +10
};

// clang-format off
static const SyscRow kSyscTable[52] = {
// GEN-BEGIN sysc_table
    {0x13, 0xD62A28, 7, 4, 4, 1},   //  0 "cScreenToTextureMat"
    {0x0F, 0xD62A18, 8, 1, 4, 2},   //  1 "cCloudShadowMat"
    {0x11, 0xD62A04, 9, 1, 3, 1},   //  2 "cWorldSpaceEyePos"
    {0x08, 0xD629F8, 2, 4, 4, 1},   //  3 "cViewMat"
    {0x0B, 0xD629EC, 3, 4, 4, 1},   //  4 "cInvViewMat"
    {0x0C, 0xD629DC, 5, 4, 4, 1},   //  5 "cViewProjMat"
    {0x0F, 0xD629CC, 4, 4, 4, 1},   //  6 "cInvViewProjMat"
    {0x08, 0xD629C0, 6, 4, 4, 1},   //  7 "cProjMat"
    {0x0A, 0xD629B4, 48, 1, 4, 1},   //  8 "cSysParam0"
    {0x0A, 0xD629A8, 49, 1, 4, 1},   //  9 "cSysParam1"
    {0x0A, 0xD6299C, 50, 1, 4, 1},   // 10 "cSysParam2"
    {0x0A, 0xD62990, 51, 1, 4, 1},   // 11 "cSysParam3"
    {0x13, 0xD6297C, 52, 1, 3, 1},   // 12 "cWorldSpaceCamXaxis"
    {0x13, 0xD62968, 53, 1, 3, 1},   // 13 "cWorldSpaceCamYaxis"
    {0x05, 0xD62960, 38, 1, 4, 1},   // 14 "cTime"
    {0x0C, 0xD62950, 39, 1, 4, 1},   // 15 "cElapsedTime"
    {0x0A, 0xD62944, 20, 1, 3, 1},   // 16 "cFogParams"
    {0x10, 0xD62930, 21, 1, 3, 1},   // 17 "cFogHeightParams"
    {0x09, 0xD62924, 18, 1, 4, 1},   // 18 "cFogColor"
    {0x0D, 0xD62914, 19, 1, 4, 4},   // 19 "cFogDirColor4"
    {0x0E, 0xD62904, 14, 1, 1, 1},   // 20 "cSpecularPower"
    {0x0D, 0xD628F4, 15, 1, 4, 1},   // 21 "cAmbientColor"
    {0x15, 0xD628DC, 12, 1, 4, 1},   // 22 "cDirLightDiffuseColor"
    {0x16, 0xD628C4, 13, 1, 4, 1},   // 23 "cDirLightSpecularColor"
    {0x0C, 0xD628B4, 16, 1, 4, 6},   // 24 "cAmbientCube"
    {0x16, 0xD6289C, 10, 1, 3, 1},   // 25 "cDirLightWorldSpaceDir"
    {0x0E, 0xD6288C, 26, 4, 4, 1},   // 26 "cShadowMapMat0"
    {0x0E, 0xD6287C, 27, 4, 4, 1},   // 27 "cShadowMapMat1"
    {0x0E, 0xD6286C, 28, 4, 4, 1},   // 28 "cShadowMapMat2"
    {0x0E, 0xD6285C, 29, 4, 4, 1},   // 29 "cShadowMapMat3"
    {0x0F, 0xD6284C, 30, 1, 3, 1},   // 30 "cShadowLightDir"
    {0x0D, 0xD6283C, 31, 1, 4, 1},   // 31 "cShadowLimits"
    {0x11, 0xD62828, 32, 1, 4, 1},   // 32 "cShadowDepthScale"
    {0x0C, 0xD62818, 33, 1, 2, 1},   // 33 "cFogUWParams"
    {0x12, 0xD62804, 34, 1, 3, 1},   // 34 "cFogUWHeightParams"
    {0x0B, 0xD627F8, 35, 1, 4, 1},   // 35 "cFogUWColor"
    {0x0B, 0xD627EC, 36, 1, 2, 1},   // 36 "cIsOverWave"
    {0x12, 0xD627D8, 37, 1, 4, 1},   // 37 "cShadowMapSizeData"
    {0x0E, 0xD627C8, 22, 1, 2, 1},   // 38 "cCausticsScale"
    {0x0E, 0xD627B8, 23, 1, 4, 1},   // 39 "cCausticsColor"
    {0x09, 0xD627AC, 0, 4, 4, 1},   // 40 "cWorldMat"
    {0x0C, 0xD6279C, 1, 4, 4, 1},   // 41 "cInvWorldMat"
    {0x0D, 0xD6278C, 24, 1, 4, 8},   // 42 "cVtxElemScale"
    {0x0E, 0xD6277C, 25, 1, 4, 8},   // 43 "cVtxElemOffset"
    {0x0D, 0xD6276C, 40, 3, 4, 24},   // 44 "cBoneMatrices"
    {0x11, 0xD62758, 41, 3, 4, 24},   // 45 "cPrevBoneMatrices"
    {0x0D, 0xD62748, 42, 3, 4, 24},   // 46 "cSkinMatrices"
    {0x0B, 0xD6273C, 43, 1, 1, 1},   // 47 "cVisibility"
    {0x09, 0xD62730, 44, 1, 1, 1},   // 48 "cLODValue"
    {0x10, 0xD6271C, 45, 1, 1, 1},   // 49 "cPointLightCount"
    {0x10, 0xD62708, 46, 2, 4, 4},   // 50 "cPointLightsData"
    {0x0D, 0xD626F8, 47, 1, 4, 1},   // 51 "cMatDiffColor"
    // GEN-END sysc_table
};
// clang-format on

// 00B5BF70. Per block (exe order, esi = 0, ebx = 1):
//   S = {len 0, ptr 0} (exe stack [esp+18]); 0x41DD40 NativeString_Resize(ecx &S; len, 1);
//   p = S.ptr read ONCE right after Resize (edi); p != 0 -> memcpy(p, str, S.len + 1);
//   r = 0xB5BBC0 ConstructRecord(ecx &R [esp+20]; &S, a1, rows, cols, a4)  (ported fn 65 -> C++);
//   0xB5BED0 AppendRecord(ecx self+4; r);
//   R.ptr != 0 -> 0x419CC0 GetSingleton() (cdecl, 0 args) -> 0xBD1510 ReturnBlock(ecx pool; R.ptr, R.len + 1, 1);
//   p != 0     -> GetSingleton() -> ReturnBlock(pool; p, S.len + 1, 1)   (S.len re-read here, p NOT re-read).
// Before the blocks: 0xB5B9E0 ConstructBase(ecx self) (exe), [self] = 0xD62A3C (vtable), self+4/+8/+C = 0.
// The exe's SEH frame (state byte [esp+4C], unwind funclets free S/R on an exception) is not rebuilt (HOOK_NOTES:
// SEH functions); only matters if a child throws (out of memory) during init.
template <class E> u32 sysc_registry_b5bf70(E& e, u32 self) {
    call_i(e, 0xB5B9E0, self, {});
    e.w32(self, 0xD62A3C);
    const u32 v = self + 4;
    e.w32(v, 0);
    e.w32(v + 4, 0);
    e.w32(v + 8, 0);
    const u32 m = e.local_mark();
    const u32 S = e.local(8);
    const u32 R = e.local(0x20);
    for (const SyscRow& t : kSyscTable) {
        e.w32(S, 0);
        e.w32(S + 4, 0);
        call_v(e, 0x41DD40, S, {t.len, 1});
        const u32 p = e.r32(S + 4);
        if (p != 0) call_v(e, kMemcpy, 0, {p, t.str, e.r32(S) + 1});
        const u32 r = sysconst_record_b5bbc0(e, R, S, t.a1, t.rows, t.cols, t.a4);
        call_v(e, 0xB5BED0, v, {r});
        const u32 rp = e.r32(R + 0x18);
        if (rp != 0) {
            const u32 pool = call_i(e, 0x419CC0, 0, {});
            call_v(e, 0xBD1510, pool, {rp, e.r32(R + 0x14) + 1, 1});
        }
        if (p != 0) {
            const u32 pool = call_i(e, 0x419CC0, 0, {});
            call_v(e, 0xBD1510, pool, {p, e.r32(S) + 1, 1});
        }
    }
    e.local_release(m);
    return self;
}

}  // namespace wgeo
