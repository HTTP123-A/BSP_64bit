// xai902920y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai902920y_types.h"

namespace game::xai902920y {
inline Ref<Object_14>& g_E19998 = global<Ref<Object_14>>(game::exe::var::skills::bullet);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline float RandomThreads_NormalSample(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F90, game::exe::fn::random::bell, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_17* GameSettings_GetSingleton(Word self) { return callVia<Object_17*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline GunBot* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<GunBot*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline bool Unit_RoleIsAiHeld(Word self, Word a1) { return callVia<bool>(k3_00521E70, game::exe::fn::entity::computerHolds, self, {a1}); }
inline Unit* CommandTarget_ResolveObject(Word self) { return callVia<Unit*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, game::exe::fn::entity::areHostile, self, edx_); }
inline u8 TurningGun_SetTargetAngles(Word self, Word a1, Word a2) { return callVia<u8>(k3_0085ABA0, game::exe::fn::turningGun::orderAngles, self, {a1, a2}); }
inline s32 GunBot_IdleRestTimer(Word self, Word a1, Word a2) { return callVia<s32>(k3_008FBCE0, game::exe::fn::crew::rest, self, {a1, a2}); }
inline s32 GunBot_WorldDirectionToGunAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_008FDAF0, game::exe::fn::weapons::BSP_GunBot_WorldDirectionToGunAngles, self, edx_, {a1, a2}); }
inline s32 AAFlakBot_RollError(Word self) { return callVia<s32>(k3_008FDBE0, game::exe::fn::crew::newError, self); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00901C20, game::exe::fn::crew::leadTarget, self, edx_, {a1, a2, a3, a4}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
