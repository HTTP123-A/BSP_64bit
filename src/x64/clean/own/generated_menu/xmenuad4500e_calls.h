// xmenuad4500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuad4500e_types.h"

namespace game::xmenuad4500e {
constexpr u32 kText_bmp = game::exe::var::text::bmp;   // ".bmp"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline SizedStoragePool& g_F8C2C8 = global<SizedStoragePool>(game::exe::var::data::lineBuffer);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 function_AD40D0(Word self) { return callVia<s32>(k3_00AD40D0, game::exe::fn::other::fn_AD40D0, self); }
inline s32 function_AD41F0(Word self, Word a1) { return callVia<s32>(k3_00AD41F0, game::exe::fn::other::fn_AD41F0, self, {a1}); }
inline Object_10* STL_Tree_BuyHeadNode() { return callVia<Object_10*>(k3_00AD42C0, game::exe::fn::other::STL_Tree_BuyHeadNode_00ad42c0, 0); }
inline Object_2* STL_Tree_LboundU16(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_00AD4370, game::exe::fn::other::STL_Tree_LboundU16_00ad4370, self, {a1, a2}); }
inline s32 Font_LoadGlyphDataAndTextures(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AD4C30, game::exe::fn::render::BSP_Font_LoadGlyphDataAndTextures, self, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* NativePooledText_Construct(Word self, Word a1) { return callVia<SizedStoragePool*>(k3_00AF5660, game::exe::fn::hud::BSP_NativePooledText_Construct, self, {a1}); }
inline Ref<SizedStoragePool>* NativePooledText_Assign(Word self, Word a1) { return callVia<Ref<SizedStoragePool>*>(k3_00AF56C0, game::exe::fn::hud::BSP_NativePooledText_Assign, self, {a1}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B1F4D0, game::exe::fn::render::submitScene, self, {a1, a2, a3, a4, a5}); }
inline Object_22* Viewport_GetSize(Word self) { return callVia<Object_22*>(k3_00B1F740, game::exe::fn::render::BSP_Viewport_GetSize, self); }
inline s32 D3D9Surface_ConstructDefault(Word self) { return callVia<s32>(k3_00B3F450, game::exe::fn::render::BSP_D3D9Surface_ConstructDefault, self); }
inline s32 NativeSurfaceOwner_Destroy(Word self) { return callVia<s32>(k3_00B3F4E0, game::exe::fn::render::BSP_NativeSurfaceOwner_Destroy, self); }
inline Viewport* Camera_GetViewport(Word self) { return callVia<Viewport*>(k3_00B6FDE0, game::exe::fn::render::viewport, self); }
inline SizedStoragePool* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<SizedStoragePool*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
}
}
