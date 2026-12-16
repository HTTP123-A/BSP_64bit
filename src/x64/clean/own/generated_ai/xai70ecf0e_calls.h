// xai70ecf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai70ecf0e_types.h"

namespace game::xai70ecf0e {

namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline EntityPose* GameSettings_GetSingleton(Word self) { return call<EntityPose*>(0x424C40, self); }
inline EntityPose* Geometry_NormalizeVectorWithFloor(Word self) { return call<EntityPose*>(0x42B260, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 UnitGroup_RefreshSpeedCeiling(Word self) { return callVia<s32>(k3_0070DA00, 0x70DA00, self); }
inline UnitGroup* UnitGroup_Construct(Word self) { return callVia<UnitGroup*>(k3_0070DAB0, 0x70DAB0, self); }
inline s32 UnitGroup_ReadSceneFields(Word self, Word a1) { return callVia<s32>(k3_0070E620, 0x70E620, self, {a1}); }
inline s32 UnitGroup_ProduceMemberSlots(Word self, Word a1) { return callVia<s32>(k3_0070ED30, 0x70ED30, self, {a1}); }
inline s32 Unit_DecomposeAgainstWake(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00811180, 0x811180, self, {a1, a2, a3}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, 0x875B30, self); }
}
}
