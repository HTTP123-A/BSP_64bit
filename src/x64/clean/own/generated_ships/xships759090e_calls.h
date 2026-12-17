// xships759090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships759090e_types.h"

namespace game::xships759090e {
constexpr u32 kText_liftexitpoint = game::exe::var::text::liftexitpoint;   // "liftexitpoint"
constexpr u32 kText_runwaycenter = game::exe::var::text::runwaycenter;   // "runwaycenter"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_4* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_00718000, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Instantiate(Word self) { return callVia<s32>(k3_0081BFE0, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Instantiate, self); }
inline s32 ShipClass_BindModelData_Provisional(Word self) { return callVia<s32>(k3_0082FE30, game::exe::fn::models::BSP_ShipClass_BindModelData_Provisional, self); }
}
}
