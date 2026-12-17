// xships70d5d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships70d5d0e_types.h"

namespace game::xships70d5d0e {
constexpr u32 kTable_UnitPartCollisionShape = game::exe::var::rdata::rdata_CE89DC;   // table of functions
constexpr u32 kTable_UnitPartCollisionShape_ = game::exe::var::rdata::rdata_CFD768;   // table of functions
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, game::exe::fn::other::BSP_SpatialIndex_DetachNode, self, {a1}); }
inline s32 SpatialIndex_AttachNode(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0098BA10, game::exe::fn::physics::putInTree, self, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_GetInverseWorldMatrix(Word self) { return callVia<s32>(k3_00B6E0D0, game::exe::fn::physics::matrixToPart, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 UnitPartInstance_FindSpatialParent(Word self) { return callVia<s32>(k3_0070F7D0, game::exe::fn::other::BSP_UnitPartInstance_FindSpatialParent, self); }
inline bool GeomMesh_CollectSphereHits(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_00723F80, game::exe::fn::models::BSP_GeomMesh_CollectSphereHits, self, {a1, a2, a3, a4, a5}); }
}
}
