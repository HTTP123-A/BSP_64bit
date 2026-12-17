// xships723840e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships723840e_types.h"

namespace game::xships723840e {

namespace exe {
inline s32 UnitPartCollision_SegmentWalk(Word self, Word a1, Word a2) { return callVia<s32>(k3_00722CA0, game::exe::fn::other::BSP_UnitPartCollision_SegmentWalk, self, {a1, a2}); }
inline bool GeomMesh_TraceSegmentIntoHitRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_00723E90, game::exe::fn::models::BSP_GeomMesh_TraceSegmentIntoHitRecord, self, {a1, a2, a3, a4, a5}); }
}
}
