// xai8fcd60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fcd60e_types.h"

namespace game::xai8fcd60e {
constexpr u32 kTable_GunShotCommand = game::exe::vtable::FlakOrder;   // table of functions
constexpr u32 kText_AngleChange = game::exe::var::text::AngleChange;   // "AngleChange"
constexpr u32 kText_AngleDiffErrorRatio = game::exe::var::text::AngleDiffErrorRatio;   // "AngleDiffErrorRatio"
constexpr u32 kText_AngleErrMax = game::exe::var::text::AngleErrMax;   // "AngleErrMax"
constexpr u32 kText_AngleErrMin = game::exe::var::text::AngleErrMin;   // "AngleErrMin"
constexpr u32 kText_AnyTargetAccuracy = game::exe::var::text::AnyTargetAccuracy;   // "AnyTargetAccuracy"
constexpr u32 kText_ApproachMulMax = game::exe::var::text::ApproachMulMax;   // "ApproachMulMax"
constexpr u32 kText_ApproachMulMin = game::exe::var::text::ApproachMulMin;   // "ApproachMulMin"
constexpr u32 kText_AttackDist = game::exe::var::text::AttackDist;   // "AttackDist"
constexpr u32 kText_BulletThrowMul = game::exe::var::text::BulletThrowMul;   // "BulletThrowMul"
constexpr u32 kText_ConstAngleError = game::exe::var::text::ConstAngleError;   // "ConstAngleError"
constexpr u32 kText_ContinuousFireTime = game::exe::var::text::ContinuousFireTime;   // "ContinuousFireTime"
constexpr u32 kText_DeviationMul = game::exe::var::text::DeviationMul;   // "DeviationMul"
constexpr u32 kText_Dist2AngleErrRatio = game::exe::var::text::Dist2AngleErrRatio;   // "Dist2AngleErrRatio"
constexpr u32 kText_ErrorDistIncFullTime = game::exe::var::text::ErrorDistIncFullTime;   // "ErrorDistIncFullTime"
constexpr u32 kText_ErrorDistIncStartTime = game::exe::var::text::ErrorDistIncStartTime;   // "ErrorDistIncStartTime"
constexpr u32 kText_ErrorRangeMul = game::exe::var::text::ErrorRangeMul;   // "ErrorRangeMul"
constexpr u32 kText_FireDelay = game::exe::var::text::FireDelay;   // "FireDelay"
constexpr u32 kText_FireTargetAccuracy = game::exe::var::text::FireTargetAccuracy;   // "FireTargetAccuracy"
constexpr u32 kText_MaxErrorRadius = game::exe::var::text::MaxErrorRadius;   // "MaxErrorRadius"
constexpr u32 kText_MinErrorMul = game::exe::var::text::MinErrorMul;   // "MinErrorMul"
inline Ref<Object_15>& g_E1999C = global<Ref<Object_15>>(game::exe::var::data::data_E1999C);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00521370, game::exe::fn::other::BSP_Direction_ToPitchYaw, self, edx_, {a1}); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, game::exe::fn::weapons::BSP_GunBot_ClearFireTarget, self); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
