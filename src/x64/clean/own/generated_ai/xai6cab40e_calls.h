// xai6cab40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai6cab40e_types.h"

namespace game::xai6cab40e {
constexpr u32 kText_Error = game::exe::var::text::Error;   // "Error"
constexpr u32 kText_ErrorOffset = game::exe::var::text::ErrorOffset;   // "ErrorOffset"
constexpr u32 kText_bot = game::exe::var::text::bot;   // "_bot"
constexpr u32 kText_calcErrTick = game::exe::var::text::calcErrTick;   // "calcErrTick"
constexpr u32 kText_delayedFire = game::exe::var::text::delayedFire;   // "delayedFire"
constexpr u32 kText_fireDelayTime = game::exe::var::text::fireDelayTime;   // "fireDelayTime"
inline Ref<Object_23>& g_E19990 = global<Ref<Object_23>>(game::exe::var::data::data_E19990);
inline Ref<Object_12>& g_E19994 = global<Ref<Object_12>>(game::exe::var::skills::aimErrors);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 OptionalVector3_GetOrDefault(Word self, Word a1) { return callVia<s32>(k3_0059BD20, game::exe::fn::other::BSP_OptionalVector3_GetOrDefault, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline Object_4* function_6CA1D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_4*>(k3_006CA1D0, game::exe::fn::other::fn_6CA1D0, self, {a1, a2, a3, a4}); }
inline bool GunBot_AngleWithinTolerance(Word a1, Word a2, Word a3) { return callVia<bool>(k3_006DEE40, game::exe::fn::weapons::BSP_GunBot_AngleWithinTolerance, 0, {a1, a2, a3}); }
inline s32 GunBot_RerollAimErrorEnvelope(Word self) { return callVia<s32>(k3_006DEFF0, game::exe::fn::weapons::BSP_GunBot_RerollAimErrorEnvelope, self); }
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, game::exe::fn::weapons::BSP_GunBot_SetFireTarget, self, {a1}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, game::exe::fn::gun::selectMode, self, {a1, a2}); }
inline s32 CommandRegistry_FindByIdByte(Word self) { return callVia<s32>(k3_0077A020, game::exe::fn::other::BSP_CommandRegistry_FindByIdByte, self); }
inline s32 EntityOrderMessage_CommandFromOrdinal(Word self) { return callVia<s32>(k3_0077A050, game::exe::fn::planes::orderOfMessage, self); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, game::exe::fn::weaponDirector::setFireTarget, self, {a1, a2}); }
inline bool TurningGun_CanReachAngles(Word self, Word ebx_, Word a1, Word a2) { return callWith<bool>(game::exe::fn::weapons::BSP_TurningGun_CanReachAngles, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 TurningGun_SetTargetAngles(Word self, Word a1, Word a2) { return callVia<u8>(k3_0085ABA0, game::exe::fn::turningGun::orderAngles, self, {a1, a2}); }
inline bool Entity_IsLiveOtherParty(Word self, Word edx_) { return callRegistersVia<bool>(k3_008FB890, game::exe::fn::other::BSP_Entity_IsLiveOtherParty, self, edx_); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
inline s32 GunBot_IdleRestTimer(Word self, Word a1, Word a2) { return callVia<s32>(k3_008FBCE0, game::exe::fn::crew::rest, self, {a1, a2}); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, game::exe::fn::weapons::BSP_GunBot_ReadBaseProperties, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, game::exe::fn::weapons::BSP_GunBot_WriteBaseProperties, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
inline u8 Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u8>(k3_00955630, game::exe::fn::weapons::BSP_Gun_SolveGravityArc, self, edx_, {a1, a2, a3, a4}); }
}
}
