// xships4ac990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4ac990e_types.h"

namespace game::xships4ac990e {
constexpr u32 kTable_ShipPartClass = game::exe::var::rdata::rdata_CE6F34;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_5>& g_E187DC = global<Ref<Object_5>>(game::exe::var::data::data_E187DC);
inline Ref<Object_5>& g_E187E0 = global<Ref<Object_5>>(game::exe::var::data::data_E187E0);
namespace exe {
inline ShipPart* operator_new(Word a1) { return call<ShipPart*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, game::exe::fn::other::NamedClassBase_Destroy_00489E80, self); }
inline s32 ShipPart_Construct(Word self, Word a1) { return callVia<s32>(k3_004AC870, game::exe::fn::ships::BSP_ShipPart_Construct, self, {a1}); }
}
}
