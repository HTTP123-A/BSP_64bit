// xships70d5d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships70d5d0e_types.h"

namespace game::xships70d5d0e {
constexpr u32 kTable_UnitPartCollisionShape = 0xCE89DC;   // table of functions
constexpr u32 kTable_UnitPartCollisionShape_ = 0xCFD768;   // table of functions
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, 0x98A500, self, {a1}); }
inline s32 SpatialIndex_AttachNode(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0098BA10, 0x98BA10, self, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_GetInverseWorldMatrix(Word self) { return call<s32>(0xB6E0D0, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline s32 UnitPartInstance_FindSpatialParent(Word self) { return call<s32>(0x70F7D0, self); }
inline bool GeomMesh_CollectSphereHits(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x723F80, self, {a1, a2, a3, a4, a5}); }
}
}
