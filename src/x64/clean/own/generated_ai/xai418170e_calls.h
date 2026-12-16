// xai418170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai418170e_types.h"

namespace game::xai418170e {
constexpr u32 kFunction_A32FF0 = 0xA32FF0;
constexpr u32 kFunction_A33470 = 0xA33470;
constexpr u32 kTable_CameraMover = 0xCE3B28;   // table of functions
constexpr u32 kTable_CameraMover_ = 0xCE3B0C;   // table of functions
constexpr u32 kTable_CameraMover__ = 0xCE3B04;   // table of functions
constexpr u32 kTable_CameraMover___ = 0xCE3AEC;   // table of functions
constexpr u32 kTable_Unknown = 0xD232C4;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_F8AAFC = global<s32>(0xF8AAFC);
inline s32& g_F8AB0C = global<s32>(0xF8AB0C);
inline s32& g_F8AB18 = global<s32>(0xF8AB18);
inline s32& g_F8AB24 = global<s32>(0xF8AB24);
inline s32& g_F8AB30 = global<s32>(0xF8AB30);
inline s32& g_F8AB3C = global<s32>(0xF8AB3C);
inline s32& g_F8AB48 = global<s32>(0xF8AB48);
inline s32& g_F8AB54 = global<s32>(0xF8AB54);
inline s32& g_F8AB60 = global<s32>(0xF8AB60);
namespace exe {
inline s32 function_9FE800(Word self) { return call<s32>(0x9FE800, self); }
inline s32 Ai_EffectiveGameModeIndex() { return callVia<s32>(k3_009FFC80, 0x9FFC80, 0); }
inline s32 function_A319D0(Word self) { return call<s32>(0xA319D0, self); }
inline s32 function_A32310(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA32310, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A32900(Word a1, Word a2, Word a3) { return call<s32>(0xA32900, 0, {a1, a2, a3}); }
inline s32 function_A32CF0(Word a1, Word a2, Word a3) { return call<s32>(0xA32CF0, 0, {a1, a2, a3}); }
inline s32 function_A32D70(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA32D70, self, {a1, a2, a3}); }
inline s32 function_A32FC0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA32FC0, self, {a1, a2, a3}); }
inline s32 function_A330F0() { return callVia<s32>(k3_00A330F0, 0xA330F0, 0); }
inline s32 Ai_LoadHighLevelGlobals(Word self) { return call<s32>(0xA335D0, self); }
inline RandomState* RandomThreads_GetState(Word self) { return call<RandomState*>(0xBD2ED0, self); }
inline float RandomState_NormalFloat(Word self, Word a1, Word a2) { return callFloat(0xBF0DF0, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline Ai* GameSingleton_00f8aafc_GetOrCreate(Word self) { return call<Ai*>(0x4C1C50, self); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
inline s32 Entity_DestructBase(Word self) { return call<s32>(0x925780, self); }
}
}
