// xships651370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships651370e_types.h"

namespace game::xships651370e {
constexpr u32 kTable_SubmarineCamera = 0xCF6250;   // table of functions
constexpr u32 kTable_SubmarineCamera_ = 0xCF6238;   // table of functions
constexpr u32 kTable_SubmarineCamera__ = 0xCF6230;   // table of functions
constexpr u32 kTable_SubmarineCamera___ = 0xCF6218;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline ShipCamera* operator_new(Word a1) { return call<ShipCamera*>(0xBF55BE, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return call<Object_5*>(0x424C40, self); }
inline s32 SubmarineCamera_Setup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042F6C0, 0x42F6C0, self, {a1, a2, a3}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, 0x519290, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
