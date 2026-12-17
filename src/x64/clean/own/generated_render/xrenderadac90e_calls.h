// xrenderadac90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderadac90e_types.h"

namespace game::xrenderadac90e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_TerrainRenderBlock = game::exe::var::rdata::rdata_D5D418;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline Ref<TerrainRenderObject>& g_F8C210 = global<Ref<TerrainRenderObject>>(game::exe::var::hotScene::detailOptions);
inline Ref<Object_12>& g_F8D394 = global<Ref<Object_12>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 TerrainRenderObject_SetField3C_Provisional(Word self, Word a1) { return callVia<s32>(k3_00AD56C0, game::exe::fn::render::BSP_TerrainRenderObject_SetField3C_Provisional, self, {a1}); }
inline s32 FoliageSystem_LoadLandscapeFoliage(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::ocean::BSP_FoliageSystem_LoadLandscapeFoliage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 RenderFrameCounters_ClearBank(Word self) { return callVia<s32>(k3_00B0CC10, game::exe::fn::render::BSP_RenderFrameCounters_ClearBank, self); }
inline s32 D3D9Surface_SetSampleCount(Word self, Word a1) { return callVia<s32>(k3_00B3CE20, game::exe::fn::render::BSP_D3D9Surface_SetSampleCount, self, {a1}); }
inline s32 ShadowTextureHolder_GetTexture(Word self) { return callVia<s32>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline ShadowTextureHolder* NativeShadowMap_GetTextureHolder(Word self) { return callVia<ShadowTextureHolder*>(k3_00B4D170, game::exe::fn::render::BSP_NativeShadowMap_GetTextureHolder, self); }
inline s32 PostEffectCapture_SetSurfaceIndex(Word self, Word a1) { return callVia<s32>(k3_00B4D270, game::exe::fn::render::BSP_PostEffectCapture_SetSurfaceIndex, self, {a1}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return callVia<s32>(k3_00B73C10, game::exe::fn::mesh::forgetSections, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
}
}
