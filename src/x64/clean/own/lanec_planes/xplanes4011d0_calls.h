// xplanes4011d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4011d0_types.h"

namespace game::xplanes4011d0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<Object_39>& g_E188A8 = global<Ref<Object_39>>(0xE188A8);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline s32 ShipAi_ClearPathPlan(Word self) { return call<s32>(0x9DA4E0, self); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(0xBF56D4, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<s32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, 0x521EA0, self); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline float ActuatorChannel_AnimTime(Word self) { return callFloat(0x7DE7E0, self); }
inline float ShipClass_ComputeRudderCurveDenominator(Word a1) { return callFloat(0x82E890, 0, {a1}); }
inline s32* STL_PowerupList36_AllocateHead() { return call<s32*>(0x8E5960, 0); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
inline s32 function_8EC300(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x8EC300, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x901C20, self, edx_, {a1, a2, a3, a4}); }
inline u8 Entity_IsSurfaceTargetThunk(Word self) { return callVia<u8>(k3_00922DC0, 0x922DC0, self); }
}
}
