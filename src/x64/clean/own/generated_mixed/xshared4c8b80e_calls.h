// xshared4c8b80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4c8b80e_types.h"

namespace game::xshared4c8b80e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CE7514;   // table of functions
inline s32& g_E1760C = global<s32>(game::exe::var::data::data_E1760C);
inline Ref<Ref<Object_13>>& g_E17610 = global<Ref<Ref<Object_13>>>(game::exe::var::data::data_E17610);
inline u32& g_E1761C = global<u32>(game::exe::var::data::data_E1761C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, game::exe::fn::stringArray::reserve, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_004BF370, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, self, {a1}); }
inline s32 GamePointerBlocks_DestroyActualStorage(Word self) { return callVia<s32>(k3_004C4A50, game::exe::fn::other::BSP_GamePointerBlocks_DestroyActualStorage, self); }
inline LocalisedEntry* LocalisedEntry_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<LocalisedEntry*>(k3_004C95D0, game::exe::fn::other::BSP_LocalisedEntry_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 EnumTable_ClearCEnums(Word self) { return callVia<s32>(k3_004D0760, game::exe::fn::other::BSP_EnumTable_ClearCEnums, self); }
}
}
