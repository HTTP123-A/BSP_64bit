// xrenderaa2660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderaa2660e_types.h"

namespace game::xrenderaa2660e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_TerrainRenderObject = game::exe::var::rdata::rdata_D5D278;   // table of functions
constexpr u32 kTable_TerrainRenderObject_ = game::exe::var::rdata::rdata_D5D2A0;   // table of functions
constexpr u32 kText_Terrain_mshd = game::exe::var::text::Terrain_mshd;   // "Terrain.mshd"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_5* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline s32 GuiManager_SubmitLayerPass(Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::guiManager::submitLayerPass, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, self, {a1, a2, a3}); }
inline s32 TerrainRenderObject_ConstructBase(Word self) { return callVia<s32>(k3_00AD9D00, game::exe::fn::render::BSP_TerrainRenderObject_ConstructBase, self); }
inline s32 TerrainRenderObject_DestroyBase(Word self) { return callVia<s32>(k3_00AD9DA0, game::exe::fn::render::BSP_TerrainRenderObject_DestroyBase, self); }
inline s32 TerrainRenderBlock_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00ADF6B0, game::exe::fn::render::BSP_TerrainRenderBlock_Construct, self, {a1, a2, a3}); }
inline s32 ShadowEntry_Return_AE0750() { return callVia<s32>(k3_00AE0750, game::exe::fn::render::BSP_ShadowEntry_Return_00ae0750, 0); }
inline s32 ShadowEntry_Return() { return callVia<s32>(k3_00AE2CA0, game::exe::fn::render::BSP_ShadowEntry_Return_00ae2ca0, 0); }
inline Object_4* TextureAtlas_FindItem(Word self, Word a1) { return callVia<Object_4*>(k3_00AEFB20, game::exe::fn::effects::findPicture, self, {a1}); }
inline s32 RenderCommandQueue_SetMode(Word self, Word a1) { return callVia<s32>(k3_00B1C460, game::exe::fn::render::BSP_RenderCommandQueue_SetMode, self, {a1}); }
inline s32 RenderCommandQueue_StartWorker(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B1C4A0, game::exe::fn::render::BSP_RenderCommandQueue_StartWorker, 0, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
