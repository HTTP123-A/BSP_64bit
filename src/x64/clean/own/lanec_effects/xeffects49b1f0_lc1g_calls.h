// xeffects49b1f0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects49b1f0_lc1g_types.h"

namespace game::xeffects49b1f0_lc1g {
inline s32& g_E186E8 = global<s32>(game::exe::var::data::data_E186E8);
inline s32& g_E186F4 = global<s32>(game::exe::var::data::data_E186F4);
inline s32& g_E186F8 = global<s32>(game::exe::var::data::data_E186F8);
inline float& g_E18744 = global<float>(game::exe::var::data::data_E18744);
inline float& g_E18748 = global<float>(game::exe::var::data::data_E18748);
inline Ref<Ref<Object_12>>& g_E18760 = global<Ref<Ref<Object_12>>>(game::exe::var::data::data_E18760);
inline s32& g_E18764 = global<s32>(game::exe::var::data::data_E18764);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Vec3* Vector3f_SetRandomUnitDirection(Word self) { return callVia<Vec3*>(k3_00439950, game::exe::fn::planes::randomDirection, self); }
inline bool SurfaceProbe_Kind6AboveWater(Word self) { return callVia<bool>(k3_0043B9C0, game::exe::fn::render::BSP_SurfaceProbe_Kind6AboveWater, self); }
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return callVia<bool>(k3_0047B880, game::exe::fn::planes::turnsWell, self); }
inline Object_13* function_47BE80(Word self, Word a1) { return callVia<Object_13*>(k3_0047BE80, game::exe::fn::effects::fn_47BE80, self, {a1}); }
inline Matrix* Matrix_BuildFromEulerYXZ(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_0047C2A0, game::exe::fn::other::BSP_Matrix_BuildFromEulerYXZ, self, edx_); }
inline s32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00480A90, game::exe::fn::other::BSP_WeightedIndex_PickBySeed, self, edx_); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<s32>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline s32 function_495D40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22) { return callVia<s32>(k3_00495D40, game::exe::fn::effects::fn_495D40, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline Ref<Object_18>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_18>*>(k3_008685E0, game::exe::fn::effect::startAtPlace, self, edx_, {a1, a2, a3, a4}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
