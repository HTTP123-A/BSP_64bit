// xscene7ada60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7ada60e_types.h"

namespace game::xscene7ada60e {
constexpr u32 kText_pathBaseEntity = game::exe::var::text::pathBaseEntity;   // "_pathBaseEntity"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline Object_18* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_415870(Word self) { return callVia<s32>(k3_00415870, game::exe::fn::script::pathPointCountCall, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Geometry_PointLineDistance(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_0046F440, game::exe::fn::other::BSP_Geometry_PointLineDistance, self, edx_, {a1}); }
inline float Geometry_ClosestPointsBetweenLines(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatRegistersVia(k3_0046F940, game::exe::fn::other::BSP_Geometry_ClosestPointsBetweenLines, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline bool Geometry_PointProjectsOntoSegment(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00470150, game::exe::fn::other::BSP_Geometry_PointProjectsOntoSegment, self, edx_, {a1}); }
inline s32 Point3PtrArray_NearestPointIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_007AED10, game::exe::fn::other::BSP_Point3PtrArray_NearestPointIndex, self, {a1, a2}); }
inline s32 Point3PtrArray_SaveToArchive(Word self, Word a1) { return callVia<s32>(k3_007AF090, game::exe::fn::files::BSP_Point3PtrArray_SaveToArchive, self, {a1}); }
inline s32 GameEntity_SaveThinkTimingRoles(Word self, Word a1) { return callVia<s32>(k3_00928450, game::exe::fn::other::BSP_GameEntity_SaveThinkTimingRoles, self, {a1}); }
}
}
