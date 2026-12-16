// xships8433c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8433c0e_types.h"

namespace game::xships8433c0e {
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Stock_d = 0xCE56DC;   // "Stock %d"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_clearorders = 0xCF8AF4;   // "clearorders"
constexpr u32 kText_cleartarget = 0xCF8B00;   // "cleartarget"
constexpr u32 kText_settarget = 0xCF8B0C;   // "settarget"
inline Ref<SceneEntity>& g_E18680 = global<Ref<SceneEntity>>(0xE18680);
namespace exe {
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, 0x467310, 0, {Word(a)...}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, 0x46BE90, self, {a1}); }
inline bool Entity_MayFollowTarget(Word self, Word a1, Word a2) { return call<bool>(0x779D50, self, {a1, a2}); }
inline Object_2* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_2*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, 0x95BA60, self, edx_); }
}
}
