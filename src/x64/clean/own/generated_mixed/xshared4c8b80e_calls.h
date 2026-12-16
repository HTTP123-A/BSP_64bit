// xshared4c8b80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4c8b80e_types.h"

namespace game::xshared4c8b80e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CG = 0xCE7514;   // table of functions
inline s32& g_E1760C = global<s32>(0xE1760C);
inline Ref<Ref<Object_13>>& g_E17610 = global<Ref<Ref<Object_13>>>(0xE17610);
inline u32& g_E1761C = global<u32>(0xE1761C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, 0x426520, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return call<s32>(0x4BF370, self, {a1}); }
inline s32 GamePointerBlocks_DestroyActualStorage(Word self) { return callVia<s32>(k3_004C4A50, 0x4C4A50, self); }
inline LocalisedEntry* LocalisedEntry_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<LocalisedEntry*>(k3_004C95D0, 0x4C95D0, self, {a1, a2, a3, a4, a5}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, 0x4CC760, self, edx_, {a1, a2}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 EnumTable_ClearCEnums(Word self) { return callVia<s32>(k3_004D0760, 0x4D0760, self); }
}
}
