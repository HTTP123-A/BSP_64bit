// xplanes4011d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4011d0_types.h"

namespace game::xplanes4011d0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<Object_39>& g_E188A8 = global<Ref<Object_39>>(game::exe::var::theGame);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline s32 ShipAi_ClearPathPlan(Word self) { return callVia<s32>(k3_009DA4E0, game::exe::fn::ships::BSP_ShipAi_ClearPathPlan, self); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(game::exe::fn::other::fn_BF56D4, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline float ActuatorChannel_AnimTime(Word self) { return callFloatVia(k3_007DE7E0, game::exe::fn::models::BSP_ActuatorChannel_AnimTime, self); }
inline float ShipClass_ComputeRudderCurveDenominator(Word a1) { return callFloatVia(k3_0082E890, game::exe::fn::ships::BSP_ShipClass_ComputeRudderCurveDenominator, 0, {a1}); }
inline s32* STL_PowerupList36_AllocateHead() { return callVia<s32*>(k3_008E5960, game::exe::fn::other::STL_PowerupList36_AllocateHead, 0); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
inline s32 function_8EC300(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_008EC300, game::exe::fn::other::fn_8EC300, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00901C20, game::exe::fn::crew::leadTarget, self, edx_, {a1, a2, a3, a4}); }
inline u8 Entity_IsSurfaceTargetThunk(Word self) { return callVia<u8>(k3_00922DC0, game::exe::fn::entity::isSurfaceTargetThunk, self); }
}
}
