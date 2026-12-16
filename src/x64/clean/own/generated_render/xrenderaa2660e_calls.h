// xrenderaa2660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderaa2660e_types.h"

namespace game::xrenderaa2660e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_TerrainRenderObject = 0xD5D278;   // table of functions
constexpr u32 kTable_TerrainRenderObject_ = 0xD5D2A0;   // table of functions
constexpr u32 kText_Terrain_mshd = 0xD5D2B8;   // "Terrain.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(0xF8D394);
namespace exe {
inline Object_5* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<Object_5*>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline s32 GuiManager_SubmitLayerPass(Word ebx_, Word a1, Word a2) { return callWith<s32>(0xAA3E00, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, 0xAB2690, self, {a1, a2, a3}); }
inline s32 TerrainRenderObject_ConstructBase(Word self) { return call<s32>(0xAD9D00, self); }
inline s32 TerrainRenderObject_DestroyBase(Word self) { return call<s32>(0xAD9DA0, self); }
inline s32 TerrainRenderBlock_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00ADF6B0, 0xADF6B0, self, {a1, a2, a3}); }
inline s32 ShadowEntry_Return_AE0750() { return call<s32>(0xAE0750, 0); }
inline s32 ShadowEntry_Return() { return call<s32>(0xAE2CA0, 0); }
inline Object_4* TextureAtlas_FindItem(Word self, Word a1) { return call<Object_4*>(0xAEFB20, self, {a1}); }
inline s32 RenderCommandQueue_SetMode(Word self, Word a1) { return callVia<s32>(k3_00B1C460, 0xB1C460, self, {a1}); }
inline s32 RenderCommandQueue_StartWorker(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B1C4A0, 0xB1C4A0, 0, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
}
}
