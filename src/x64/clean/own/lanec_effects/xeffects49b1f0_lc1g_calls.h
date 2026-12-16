// xeffects49b1f0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects49b1f0_lc1g_types.h"

namespace game::xeffects49b1f0_lc1g {
inline s32& g_E186E8 = global<s32>(0xE186E8);
inline s32& g_E186F4 = global<s32>(0xE186F4);
inline s32& g_E186F8 = global<s32>(0xE186F8);
inline float& g_E18744 = global<float>(0xE18744);
inline float& g_E18748 = global<float>(0xE18748);
inline Ref<Ref<Object_12>>& g_E18760 = global<Ref<Ref<Object_12>>>(0xE18760);
inline s32& g_E18764 = global<s32>(0xE18764);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Vec3* Vector3f_SetRandomUnitDirection(Word self) { return callVia<Vec3*>(k3_00439950, 0x439950, self); }
inline bool SurfaceProbe_Kind6AboveWater(Word self) { return callVia<bool>(k3_0043B9C0, 0x43B9C0, self); }
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return call<bool>(0x47B880, self); }
inline Object_13* function_47BE80(Word self, Word a1) { return callVia<Object_13*>(k3_0047BE80, 0x47BE80, self, {a1}); }
inline Matrix* Matrix_BuildFromEulerYXZ(Word self, Word edx_) { return callRegisters<Matrix*>(0x47C2A0, self, edx_); }
inline s32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegisters<s32>(0x480A90, self, edx_); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return call<s32>(0x4842C0, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline s32 function_495D40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22) { return callVia<s32>(k3_00495D40, 0x495D40, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline Ref<Object_18>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_18>*>(k3_008685E0, 0x8685E0, self, edx_, {a1, a2, a3, a4}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
