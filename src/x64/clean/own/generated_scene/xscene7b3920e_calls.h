// xscene7b3920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b3920e_types.h"

namespace game::xscene7b3920e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9010, game::exe::fn::other::fn_BF9010, 0, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00505D50, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, self, {a1, a2, a3, a4}); }
inline s32 Model_FindNoteNode(Word self, Word a1) { return callVia<s32>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 Node_CollectChildrenByNamePrefix(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071BA20, game::exe::fn::other::BSP_Node_CollectChildrenByNamePrefix, self, {a1, a2}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, game::exe::fn::other::BSP_ScenePath_LoadSourceHolder, self, {a1}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B7CC0, game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, self, {a1, a2}); }
inline s32 function_7F78C0(Word self) { return callVia<s32>(k3_007F78C0, game::exe::fn::other::fn_7F78C0, self); }
inline bool Profile_IsUnlockSatisfied(Word self, Word a1) { return callVia<bool>(k3_007FC4C0, game::exe::fn::profile::isUnlockSatisfied, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
