// xrenderb2f910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb2f910e_types.h"

namespace game::xrenderb2f910e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_RendererPrimaryBase = game::exe::var::rdata::rdata_D5F1EC;   // table of functions
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline u8& g_108D6DD = global<u8>(game::exe::var::data::data_108D6DD);
inline s32& g_108D6E0 = global<s32>(game::exe::var::data::data_108D6E0);
namespace exe {
inline s32 NativeDeclarationRecord_Destroy(Word self) { return callVia<s32>(k3_00B2F910, game::exe::fn::other::BSP_NativeDeclarationRecord_Destroy, self); }
inline s32 RenderResourceRecord_DestroyStorage(Word self) { return callVia<s32>(k3_00B2F990, game::exe::fn::render::BSP_RenderResourceRecord_DestroyStorage, self); }
inline String* NativeDeclarationRecord_CopyConstruct(Word self, Word a1) { return callVia<String*>(k3_00B2FBB0, game::exe::fn::other::BSP_NativeDeclarationRecord_CopyConstruct, self, {a1}); }
inline String* NativeRenderResourceRecord_CopyConstruct(Word self, Word a1) { return callVia<String*>(k3_00B2FC60, game::exe::fn::render::BSP_NativeRenderResourceRecord_CopyConstruct, self, {a1}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return callVia<s32>(k3_00B339F0, game::exe::fn::other::CG_scalar_deleting_dtor_00b339f0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
}
}
