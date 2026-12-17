// xscene7b0ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b0ba0e_types.h"

namespace game::xscene7b0ba0e {
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_pathBaseEntity = game::exe::var::text::pathBaseEntity;   // "_pathBaseEntity"
constexpr u32 kText_pathID = game::exe::var::text::pathID;   // "pathID"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
namespace exe {
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, game::exe::fn::other::BSP_NetEntity_WriteReplicationState, self, {a1}); }
inline s32 Point3PtrArray_SaveToArchive(Word self, Word a1) { return callVia<s32>(k3_007AF090, game::exe::fn::files::BSP_Point3PtrArray_SaveToArchive, self, {a1}); }
inline s32 ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return callVia<s32>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {a1, a2}); }
inline s32 ScenePath_NearestPointIndexWorld(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B0900, game::exe::fn::other::BSP_ScenePath_NearestPointIndexWorld, self, {a1, a2}); }
}
}
