// xplanes6bc270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6bc270e_types.h"

namespace game::xplanes6bc270e {
constexpr u32 kText_Pl = game::exe::var::text::Pl;   // " Pl"
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_3>& g_F89A54 = global<Ref<Object_3>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_3>& g_F89AA8 = global<Ref<Object_3>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<s32>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline s32 STL_List_BuyHeadNode() { return callVia<s32>(k3_006BFA20, game::exe::fn::other::STL_List_BuyHeadNode_006bfa20, 0); }
inline s32 AirOps_FillSlot(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0F00, game::exe::fn::planes::fillSlot, self, {a1, a2, a3}); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_006C1430, game::exe::fn::other::STL_List_Clear_006c1430, self); }
}
}
