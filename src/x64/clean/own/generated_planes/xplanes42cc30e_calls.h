// xplanes42cc30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes42cc30e_types.h"

namespace game::xplanes42cc30e {
constexpr u32 kTable_ScopedByteOverride = game::exe::var::rdata::rdata_CE42C0;   // table of functions
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(game::exe::var::theGame);
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_2* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegistersVia<Object_2*>(k3_00B64780, game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline float Camera_GetFovAspectProduct(Word self) { return callFloatVia(k3_00B6FC30, game::exe::fn::scene::cameraAngle, self); }
inline Object_2* Matrix_Copy4x4X87(Word self, Word a1) { return callVia<Object_2*>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Object_2* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return callVia<s32>(k3_0042B260, game::exe::fn::math::normalize, self); }
inline s32 Matrix_PremultiplyYawThenPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042B6E0, game::exe::fn::other::BSP_Matrix_PremultiplyYawThenPitch, self, {a1, a2}); }
inline s32 RandomWander_Evaluate(Word self) { return callVia<s32>(k3_0042C090, game::exe::fn::script::BSP_RandomWander_Evaluate, self); }
inline s32 RandomWander_Retarget(Word self) { return callVia<s32>(k3_0042C1B0, game::exe::fn::randomWander::retarget, self); }
inline s32 PlaneChaseCamera_CopyStateIfSameTarget(Word self, Word a1) { return callVia<s32>(k3_0042CD50, game::exe::fn::planes::BSP_PlaneChaseCamera_CopyStateIfSameTarget, self, {a1}); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline s32 GameTuning_GetSingleton(Word self) { return callVia<s32>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline Object_2* PlaneChaseCamera_UpdateOffsets(Word self, Word a1) { return callVia<Object_2*>(k3_0042F800, game::exe::fn::planes::BSP_PlaneChaseCamera_UpdateOffsets, self, {a1}); }
inline bool Camera_UnprojectScreenRay(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<bool>(k3_00439F50, game::exe::fn::camera::BSP_Camera_UnprojectScreenRay, self, edx_, {a1, a2, a3}); }
inline s32 function_4887A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004887A0, game::exe::fn::scene::fn_4887A0, self, {a1, a2, a3}); }
inline Object_4* function_798D70(Word self) { return callVia<Object_4*>(k3_00798D70, game::exe::fn::ships::fn_798D70, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
}
}
