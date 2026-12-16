// xrenderb32920f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb32920f_types.h"

namespace game::xrenderb32920f {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kTable_D3D9Renderer = 0xD5F0A8;   // table of functions
constexpr u32 kTable_D3D9Renderer_ = 0xD5F0A4;   // table of functions
constexpr u32 kTable_DeclarationRegistryBase = 0xD5F024;   // table of functions
constexpr u32 kTable_MaterialEffectCacheBase = 0xD5F04C;   // table of functions
constexpr u32 kTable_RendererBase = 0xD5E628;   // table of functions
constexpr u32 kTable_RendererBase_ = 0xD5E76C;   // table of functions
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline Ref<Object_29>& g_F8D434 = global<Ref<Object_29>>(0xF8D434);
inline Ref<Object_27>& g_108FE90 = global<Ref<Object_27>>(0x108FE90);
inline Ref<Object_28>& g_108FE94 = global<Ref<Object_28>>(0x108FE94);
namespace exe {
inline s32 RendererRecords16_Reserve(Word self, Word a1) { return call<s32>(0xB228B0, self, {a1}); }
inline s32 RendererRecords20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22940, 0xB22940, self, {a1}); }
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return call<s32>(0xB229D0, self, {a1}); }
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, 0xB22A70, self, {a1}); }
inline s32 D3D9Renderer_ClearBindingCache(Word self) { return call<s32>(0xB241C0, self); }
inline s32 D3D9Renderer_ResetBindingsBeforeRecreation(Word self) { return callVia<s32>(k3_00B24BF0, 0xB24BF0, self); }
inline s32 RendererSingletonSubobject_Destroy(Word self) { return call<s32>(0xB25FE0, self); }
inline s32 RendererCapabilityHeaders_Resize(Word self, Word a1) { return callVia<s32>(k3_00B2AE20, 0xB2AE20, self, {a1}); }
inline s32 NativeDeclarationRecordArray_Resize(Word self, Word a1) { return call<s32>(0xB30270, self, {a1}); }
inline s32 NativeEffectRecordArray_Resize(Word self, Word a1) { return call<s32>(0xB30410, self, {a1}); }
inline s32 NativeDeclarationRegistry_Flush(Word self) { return call<s32>(0xB31630, self); }
inline s32 NativeRenderResourceCache_Clear(Word self) { return call<s32>(0xB316C0, self); }
inline s32 MaterialEffectCache_Clear(Word self) { return call<s32>(0xB31750, self); }
inline s32 NativeTextureResourceCache_Destroy(Word self) { return call<s32>(0xB32370, self); }
inline s32 RendererPrimaryBase_Destroy(Word self) { return callVia<s32>(k3_00B33D90, 0xB33D90, self); }
inline s32 RendererWorkerRecord_Destroy(Word self) { return callVia<s32>(k3_00B5E2F0, 0xB5E2F0, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline Object_34* operator_new(Word a1) { return call<Object_34*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
