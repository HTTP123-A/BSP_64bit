// xrenderb32920f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb32920f_types.h"

namespace game::xrenderb32920f {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kTable_D3D9Renderer = game::exe::var::rdata::rdata_D5F0A8;   // table of functions
constexpr u32 kTable_D3D9Renderer_ = game::exe::var::rdata::rdata_D5F0A4;   // table of functions
constexpr u32 kTable_DeclarationRegistryBase = game::exe::var::rdata::rdata_D5F024;   // table of functions
constexpr u32 kTable_MaterialEffectCacheBase = game::exe::var::rdata::rdata_D5F04C;   // table of functions
constexpr u32 kTable_RendererBase = game::exe::var::rdata::rdata_D5E628;   // table of functions
constexpr u32 kTable_RendererBase_ = game::exe::var::rdata::rdata_D5E76C;   // table of functions
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline Ref<Object_29>& g_F8D434 = global<Ref<Object_29>>(game::exe::var::data::data_F8D434);
inline Ref<Object_27>& g_108FE90 = global<Ref<Object_27>>(game::exe::var::data::data_108FE90);
inline Ref<Object_28>& g_108FE94 = global<Ref<Object_28>>(game::exe::var::data::data_108FE94);
namespace exe {
inline s32 RendererRecords16_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B228B0, game::exe::fn::render::BSP_RendererRecords16_Reserve, self, {a1}); }
inline s32 RendererRecords20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22940, game::exe::fn::render::BSP_RendererRecords20_Reserve, self, {a1}); }
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B229D0, game::exe::fn::render::BSP_RendererRecords24_Reserve, self, {a1}); }
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, game::exe::fn::render::BSP_RendererRecords40_Reserve, self, {a1}); }
inline s32 D3D9Renderer_ClearBindingCache(Word self) { return callVia<s32>(k3_00B241C0, game::exe::fn::render::BSP_D3D9Renderer_ClearBindingCache, self); }
inline s32 D3D9Renderer_ResetBindingsBeforeRecreation(Word self) { return callVia<s32>(k3_00B24BF0, game::exe::fn::render::BSP_D3D9Renderer_ResetBindingsBeforeRecreation, self); }
inline s32 RendererSingletonSubobject_Destroy(Word self) { return callVia<s32>(k3_00B25FE0, game::exe::fn::render::BSP_RendererSingletonSubobject_Destroy, self); }
inline s32 RendererCapabilityHeaders_Resize(Word self, Word a1) { return callVia<s32>(k3_00B2AE20, game::exe::fn::render::BSP_RendererCapabilityHeaders_Resize, self, {a1}); }
inline s32 NativeDeclarationRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00B30270, game::exe::fn::other::BSP_NativeDeclarationRecordArray_Resize, self, {a1}); }
inline s32 NativeEffectRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00B30410, game::exe::fn::other::BSP_NativeEffectRecordArray_Resize, self, {a1}); }
inline s32 NativeDeclarationRegistry_Flush(Word self) { return callVia<s32>(k3_00B31630, game::exe::fn::other::BSP_NativeDeclarationRegistry_Flush, self); }
inline s32 NativeRenderResourceCache_Clear(Word self) { return callVia<s32>(k3_00B316C0, game::exe::fn::render::BSP_NativeRenderResourceCache_Clear, self); }
inline s32 MaterialEffectCache_Clear(Word self) { return callVia<s32>(k3_00B31750, game::exe::fn::render::BSP_MaterialEffectCache_Clear, self); }
inline s32 NativeTextureResourceCache_Destroy(Word self) { return callVia<s32>(k3_00B32370, game::exe::fn::render::BSP_NativeTextureResourceCache_Destroy, self); }
inline s32 RendererPrimaryBase_Destroy(Word self) { return callVia<s32>(k3_00B33D90, game::exe::fn::render::BSP_RendererPrimaryBase_Destroy, self); }
inline s32 RendererWorkerRecord_Destroy(Word self) { return callVia<s32>(k3_00B5E2F0, game::exe::fn::render::BSP_RendererWorkerRecord_Destroy, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline Object_34* operator_new(Word a1) { return call<Object_34*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
