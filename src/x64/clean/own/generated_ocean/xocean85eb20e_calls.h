// xocean85eb20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean85eb20e_types.h"

namespace game::xocean85eb20e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline Object_6* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_6*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_23* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_23*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline bool BombProjectile_HandleMessage(Word self, Word a1) { return call<bool>(0x6E09F0, self, {a1}); }
inline s32 BombProjectile_PlaceStepPose(Word self, Word a1) { return call<s32>(0x6E1060, self, {a1}); }
inline s32 MDestroyer_ReleaseSubObjects(Word self) { return callVia<s32>(k3_006E1860, 0x6E1860, self); }
inline s32 BombFamily_DetachFromWorldLists(Word self) { return callVia<s32>(k3_006E29C0, 0x6E29C0, self); }
inline s32 BombProjectile_Activate(Word self) { return call<s32>(0x6E2E10, self); }
inline s32 ProjectileShot_SetWaterMode(Word self, Word a1) { return callVia<s32>(k3_006E6450, 0x6E6450, self, {a1}); }
inline Object_15* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<Object_15*>(0x7135C0, self, {a1, a2}); }
inline s32 SessionMessage_WATERMINE_ARM_Construct(Word self) { return callVia<s32>(k3_007648B0, 0x7648B0, self); }
inline Object_6* Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<Object_6*>(0x77C2A0, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline s32 WaterMine_Arm(Word self) { return callVia<s32>(k3_0085F1E0, 0x85F1E0, self); }
inline Ref<Object_28>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Object_28>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline Object_6* MissionEntity_Kill(Word self, Word a1) { return callVia<Object_6*>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
}
}
