// xnetwork992f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork992f60e_types.h"

namespace game::xnetwork992f60e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 function_992C90(Word self) { return call<s32>(0x992C90, self); }
inline s32 function_992FC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00992FC0, 0x992FC0, 0, {a1, a2, a3}); }
inline u32 function_993540(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00993540, 0x993540, 0, {a1, a2, a3}); }
inline s32 function_993850() { return callVia<s32>(k3_00993850, 0x993850, 0); }
inline s32 function_9938F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x9938F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline bool ScoreTable_IsBadgeEarned(Word a1, Word a2) { return call<bool>(0x90C000, 0, {a1, a2}); }
}
}
