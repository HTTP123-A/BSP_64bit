// xai70ecf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai70ecf0e_types.h"

namespace game::xai70ecf0e {

namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline EntityPose* GameSettings_GetSingleton(Word self) { return callVia<EntityPose*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline EntityPose* Geometry_NormalizeVectorWithFloor(Word self) { return callVia<EntityPose*>(k3_0042B260, game::exe::fn::math::normalize, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 UnitGroup_RefreshSpeedCeiling(Word self) { return callVia<s32>(k3_0070DA00, game::exe::fn::other::BSP_UnitGroup_RefreshSpeedCeiling, self); }
inline UnitGroup* UnitGroup_Construct(Word self) { return callVia<UnitGroup*>(k3_0070DAB0, game::exe::fn::other::BSP_UnitGroup_Construct, self); }
inline s32 UnitGroup_ReadSceneFields(Word self, Word a1) { return callVia<s32>(k3_0070E620, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields, self, {a1}); }
inline s32 UnitGroup_ProduceMemberSlots(Word self, Word a1) { return callVia<s32>(k3_0070ED30, game::exe::fn::other::BSP_UnitGroup_ProduceMemberSlots, self, {a1}); }
inline s32 Unit_DecomposeAgainstWake(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00811180, game::exe::fn::ocean::BSP_Unit_DecomposeAgainstWake, self, {a1, a2, a3}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
}
}
