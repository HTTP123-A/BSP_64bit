// xships651370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships651370e_types.h"

namespace game::xships651370e {
constexpr u32 kTable_SubmarineCamera = game::exe::var::rdata::rdata_CF6250;   // table of functions
constexpr u32 kTable_SubmarineCamera_ = game::exe::var::rdata::rdata_CF6238;   // table of functions
constexpr u32 kTable_SubmarineCamera__ = game::exe::var::rdata::rdata_CF6230;   // table of functions
constexpr u32 kTable_SubmarineCamera___ = game::exe::var::rdata::rdata_CF6218;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline ShipCamera* operator_new(Word a1) { return call<ShipCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return callVia<Object_5*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 SubmarineCamera_Setup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042F6C0, game::exe::fn::ships::BSP_SubmarineCamera_Setup, self, {a1, a2, a3}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, game::exe::fn::ships::BSP_ShipCamera_ConstructBase, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
