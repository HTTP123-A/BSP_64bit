// xships747170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships747170e_types.h"

namespace game::xships747170e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 UnitInstance_LastDamageStateIndex(Word self) { return callVia<s32>(k3_0072AB10, game::exe::fn::ship::lastDamageLook, self); }
inline s32 LandFort_StartDeathFire(Word self) { return callVia<s32>(k3_007465E0, game::exe::fn::other::BSP_LandFort_StartDeathFire, self); }
inline s32 PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 Unit_OnDestroyed(Word self) { return callVia<s32>(k3_00959450, game::exe::fn::planes::unitLost, self); }
}
}
