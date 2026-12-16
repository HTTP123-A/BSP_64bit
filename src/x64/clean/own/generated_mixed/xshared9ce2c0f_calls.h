// xshared9ce2c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9ce2c0f_types.h"

namespace game::xshared9ce2c0f {
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_15* GameTuning_GetSingleton(Word self) { return call<Object_15*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline Object_13* AirOpsBlock_TrafficRunwayEndPoint(Word self, Word a1) { return callVia<Object_13*>(k3_006BC890, 0x6BC890, self, {a1}); }
inline Vec3* AirOpsHolder_TakeoffLocalPoint(Word self, Word a1, Word a2) { return call<Vec3*>(0x6BEFF0, self, {a1, a2}); }
inline s32 PilotPlan_SetDirectThrottle(Word self, Word a1) { return callVia<s32>(k3_007B4ED0, 0x7B4ED0, self, {a1}); }
inline bool Plane_ActuatorCAtOne(Word self) { return callVia<bool>(k3_007B8D10, 0x7B8D10, self); }
inline s32 Plane_ActuatorCExtend(Word self) { return callVia<s32>(k3_007B8DC0, 0x7B8DC0, self); }
inline s32 function_7B9000(Word self) { return callVia<s32>(k3_007B9000, 0x7B9000, self); }
inline s32 function_7B9010(Word self) { return callVia<s32>(k3_007B9010, 0x7B9010, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, 0x7B9140, self, {a1}); }
inline s32 Plane_FlightStateFiveToFour(Word self) { return callVia<s32>(k3_007C1680, 0x7C1680, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, 0x7C4810, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, 0x7C4830, self); }
inline s32 Unit_ClampPointToHullBox(Word self, Word a1, Word a2) { return callVia<s32>(k3_00816410, 0x816410, self, {a1, a2}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
