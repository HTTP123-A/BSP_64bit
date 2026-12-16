// xscene9fe080e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene9fe080e_types.h"

namespace game::xscene9fe080e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32* const table_E12EF0 = &global<s32>(0xE12EF0);
namespace exe {
inline DialogChannelRecord* DialogChannelRecord_Copy(Word self, Word a1) { return callVia<DialogChannelRecord*>(k3_00A77EF0, 0xA77EF0, self, {a1}); }
inline s32 DialogChannelRecords_Resize(Word self, Word a1) { return call<s32>(0xA78EC0, self, {a1}); }
inline float Node_HierarchyFactor(Word self) { return callFloatVia(k3_00A9ABD0, 0xA9ABD0, self); }
inline Object_14* StringMapNodePool_InitBlock(Word self, Word a1) { return call<Object_14*>(0xA9E970, self, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(0xBF55BE, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline bool PlaneSquadron_LeaderIsUncommittedKamikaze(Word self) { return callVia<bool>(k3_007EDA90, 0x7EDA90, self); }
}
}
