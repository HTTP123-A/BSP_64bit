// xscene7b0ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b0ba0e_types.h"

namespace game::xscene7b0ba0e {
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_pathBaseEntity = 0xD05308;   // "_pathBaseEntity"
constexpr u32 kText_pathID = 0xD05378;   // "pathID"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
namespace exe {
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, 0x77C160, self, {a1}); }
inline s32 Point3PtrArray_SaveToArchive(Word self, Word a1) { return call<s32>(0x7AF090, self, {a1}); }
inline s32 ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return call<s32>(0x7AF800, self, {a1, a2}); }
inline s32 ScenePath_NearestPointIndexWorld(Word self, Word a1, Word a2) { return call<s32>(0x7B0900, self, {a1, a2}); }
}
}
