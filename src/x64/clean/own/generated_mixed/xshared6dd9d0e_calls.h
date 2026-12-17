// xshared6dd9d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6dd9d0e_types.h"

namespace game::xshared6dd9d0e {
constexpr u32 kTable_MarkerManager = game::exe::var::rdata::rdata_CF8FF8;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF9324;   // table of functions
namespace exe {
inline Battleship* operator_new(Word a1) { return call<Battleship*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 function_6DA090(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006DA090, game::exe::fn::other::fn_6DA090, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6DB970(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006DB970, game::exe::fn::other::fn_6DB970, self, {a1, a2, a3, a4, a5}); }
inline s32 MarkerManager_RemoveGuiHighlight(Word self, Word a1) { return callVia<s32>(k3_006DC5A0, game::exe::fn::markerManager::removeGuiHighlight, self, {a1}); }
inline s32 function_6DD9D0(Word self, Word a1) { return callVia<s32>(k3_006DD9D0, game::exe::fn::shared::fn_6DD9D0, self, {a1}); }
inline s32 function_6DDF00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006DDF00, game::exe::fn::other::fn_6DDF00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6DE300(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006DE300, game::exe::fn::other::fn_6DE300, self, {a1, a2, a3, a4, a5}); }
inline Unit* Battleship_Construct(Word self, Word a1) { return callVia<Unit*>(k3_006DFC90, game::exe::fn::ships::BSP_Battleship_Construct, self, {a1}); }
inline s32 Gun_Destruct(Word self) { return callVia<s32>(k3_0072D950, game::exe::fn::weapons::BSP_Gun_Destruct, self); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 UnitVehicleBase_Destruct(Word self) { return callVia<s32>(k3_0081F3A0, game::exe::fn::unitLife::destructShip, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
}
}
