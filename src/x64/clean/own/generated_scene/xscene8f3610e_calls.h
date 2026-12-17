// xscene8f3610e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f3610e_types.h"

namespace game::xscene8f3610e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_ScenePropertyBag = game::exe::var::rdata::rdata_D16504;   // table of functions
constexpr u32 kTable_ScenePropertyBag_ = game::exe::vtable::ScenePropertyBag;   // table of functions
constexpr u32 kText__0gN = game::exe::var::text::n0gN;   // "0gN"
inline s32& g_E1759C = global<s32>(game::exe::var::data::data_E1759C);
inline Ref<Ref<Object_13>>& g_E175A0 = global<Ref<Ref<Object_13>>>(game::exe::var::data::data_E175A0);
inline u32& g_E175AC = global<u32>(game::exe::var::data::data_E175AC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline bool ScenePropertyBag_IteratorNext(Word self) { return callVia<bool>(k3_0047E480, game::exe::fn::other::BSP_ScenePropertyBag_IteratorNext, self); }
inline s32 ScenePropertyBag_IteratorBegin(Word self) { return callVia<s32>(k3_00480690, game::exe::fn::other::BSP_ScenePropertyBag_IteratorBegin, self); }
inline s32 EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_EnumSymbol_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_3* SceneProperty_ConstructType11RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_008EF460, game::exe::fn::other::BSP_SceneProperty_ConstructType11RawStorage, self, {a1, a2, a3}); }
inline s32 ScenePropertyBag_Insert(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_ScenePropertyBag_Insert, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatArrayProperty(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008F3510, game::exe::fn::other::BSP_ScenePropertyBag_AddFloatArrayProperty, self, {a1, a2, a3, a4}); }
inline Object_3* SceneProperty_Clone(Word self) { return callVia<Object_3*>(k3_008F4F60, game::exe::fn::other::BSP_SceneProperty_Clone, self); }
}
}
