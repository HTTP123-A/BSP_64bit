// xscene9fe080e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene9fe080e_types.h"

namespace game::xscene9fe080e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32* const table_E12EF0 = &global<s32>(game::exe::var::data::data_E12EF0);
namespace exe {
inline DialogChannelRecord* DialogChannelRecord_Copy(Word self, Word a1) { return callVia<DialogChannelRecord*>(k3_00A77EF0, game::exe::fn::other::BSP_DialogChannelRecord_Copy, self, {a1}); }
inline s32 DialogChannelRecords_Resize(Word self, Word a1) { return callVia<s32>(k3_00A78EC0, game::exe::fn::other::BSP_DialogChannelRecords_Resize, self, {a1}); }
inline float Node_HierarchyFactor(Word self) { return callFloatVia(k3_00A9ABD0, game::exe::fn::menu::visibilityOfNode, self); }
inline Object_14* StringMapNodePool_InitBlock(Word self, Word a1) { return callVia<Object_14*>(k3_00A9E970, game::exe::fn::app::BSP_StringMapNodePool_InitBlock, self, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline bool PlaneSquadron_LeaderIsUncommittedKamikaze(Word self) { return callVia<bool>(k3_007EDA90, game::exe::fn::planeSquadron::leaderIsUncommittedKamikaze, self); }
}
}
