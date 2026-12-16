// xscene420250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene420250e_types.h"

namespace game::xscene420250e {
constexpr u32 kFunction_EntityRegistry_DestroyIdPair = 0xCDF500;
constexpr u32 kFunction_EntityRegistry_DestroyPendingInitOwner = 0xCDF4C0;
constexpr u32 kImport_WriteFile = 0xCE2290;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_PhysicalStream = 0xD691B0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_F899D0 = global<s32>(0xF899D0);
inline s32& g_F899D4 = global<s32>(0xF899D4);
inline Ref<s32>& g_108D534 = global<Ref<s32>>(0x108D534);
inline s32& g_108D538 = global<s32>(0x108D538);
namespace exe {
inline s32 HardwareLayoutTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB2F3A0, self, {a1, a2, a3, a4, a5}); }
inline s32 PhysicalStream_Open(Word self, Word a1, Word a2) { return call<s32>(0xBF52A0, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_list_BuySentinelNode() { return call<s32>(0x924A50, 0); }
inline s32 EntityIdTable_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00951660, 0x951660, self, {a1, a2}); }
}
}
