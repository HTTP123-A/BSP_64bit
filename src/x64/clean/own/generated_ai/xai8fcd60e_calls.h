// xai8fcd60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fcd60e_types.h"

namespace game::xai8fcd60e {
constexpr u32 kTable_GunShotCommand = 0xCFE4F8;   // table of functions
constexpr u32 kText_AngleChange = 0xD17F5C;   // "AngleChange"
constexpr u32 kText_AngleDiffErrorRatio = 0xD17F0C;   // "AngleDiffErrorRatio"
constexpr u32 kText_AngleErrMax = 0xD1802C;   // "AngleErrMax"
constexpr u32 kText_AngleErrMin = 0xD17E38;   // "AngleErrMin"
constexpr u32 kText_AnyTargetAccuracy = 0xD18004;   // "AnyTargetAccuracy"
constexpr u32 kText_ApproachMulMax = 0xD17F78;   // "ApproachMulMax"
constexpr u32 kText_ApproachMulMin = 0xD17F88;   // "ApproachMulMin"
constexpr u32 kText_AttackDist = 0xD06EDC;   // "AttackDist"
constexpr u32 kText_BulletThrowMul = 0xD17DF8;   // "BulletThrowMul"
constexpr u32 kText_ConstAngleError = 0xD17EE8;   // "ConstAngleError"
constexpr u32 kText_ContinuousFireTime = 0xD18050;   // "ContinuousFireTime"
constexpr u32 kText_DeviationMul = 0xD17F68;   // "DeviationMul"
constexpr u32 kText_Dist2AngleErrRatio = 0xD17EF8;   // "Dist2AngleErrRatio"
constexpr u32 kText_ErrorDistIncFullTime = 0xD17F2C;   // "ErrorDistIncFullTime"
constexpr u32 kText_ErrorDistIncStartTime = 0xD17F44;   // "ErrorDistIncStartTime"
constexpr u32 kText_ErrorRangeMul = 0xD17FA4;   // "ErrorRangeMul"
constexpr u32 kText_FireDelay = 0xD18044;   // "FireDelay"
constexpr u32 kText_FireTargetAccuracy = 0xD18018;   // "FireTargetAccuracy"
constexpr u32 kText_MaxErrorRadius = 0xD17FB4;   // "MaxErrorRadius"
constexpr u32 kText_MinErrorMul = 0xD17F98;   // "MinErrorMul"
inline Ref<Object_15>& g_E1999C = global<Ref<Object_15>>(0xE1999C);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x521370, self, edx_, {a1}); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, 0x72BD50, self); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
