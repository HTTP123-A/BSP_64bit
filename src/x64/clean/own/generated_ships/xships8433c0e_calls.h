// xships8433c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8433c0e_types.h"

namespace game::xships8433c0e {
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Stock_d = game::exe::var::text::Stock_d;   // "Stock %d"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_clearorders = game::exe::var::text::clearorders;   // "clearorders"
constexpr u32 kText_cleartarget = game::exe::var::text::cleartarget;   // "cleartarget"
constexpr u32 kText_settarget = game::exe::var::text::settarget;   // "settarget"
inline Ref<SceneEntity>& g_E18680 = global<Ref<SceneEntity>>(game::exe::var::mission::unitStock);
namespace exe {
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, game::exe::fn::other::BSP_FormatToBuffer32, 0, {Word(a)...}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, game::exe::fn::mission::addToStock, self, {a1}); }
inline bool Entity_MayFollowTarget(Word self, Word a1, Word a2) { return callVia<bool>(k3_00779D50, game::exe::fn::planes::mayFollow, self, {a1, a2}); }
inline Object_2* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_2*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, game::exe::fn::mission::needUnitClass, self, edx_); }
}
}
