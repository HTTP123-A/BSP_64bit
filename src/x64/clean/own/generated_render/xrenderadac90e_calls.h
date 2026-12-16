// xrenderadac90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderadac90e_types.h"

namespace game::xrenderadac90e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_TerrainRenderBlock = 0xD5D418;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline Ref<TerrainRenderObject>& g_F8C210 = global<Ref<TerrainRenderObject>>(0xF8C210);
inline Ref<Object_12>& g_F8D394 = global<Ref<Object_12>>(0xF8D394);
namespace exe {
inline s32 TerrainRenderObject_SetField3C_Provisional(Word self, Word a1) { return call<s32>(0xAD56C0, self, {a1}); }
inline s32 FoliageSystem_LoadLandscapeFoliage(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAD92C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 RenderFrameCounters_ClearBank(Word self) { return call<s32>(0xB0CC10, self); }
inline s32 D3D9Surface_SetSampleCount(Word self, Word a1) { return call<s32>(0xB3CE20, self, {a1}); }
inline s32 ShadowTextureHolder_GetTexture(Word self) { return call<s32>(0xB4CB10, self); }
inline ShadowTextureHolder* NativeShadowMap_GetTextureHolder(Word self) { return call<ShadowTextureHolder*>(0xB4D170, self); }
inline s32 PostEffectCapture_SetSurfaceIndex(Word self, Word a1) { return callVia<s32>(k3_00B4D270, 0xB4D270, self, {a1}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return call<s32>(0xB73C10, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
}
}
