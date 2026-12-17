// xcamera_and_input793730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input793730e_types.h"

namespace game::xcamera_and_input793730e {
constexpr u32 kTable_CameraRef = game::exe::var::rdata::movCamVtable;   // table of functions
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
namespace exe {
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline Vector3f* Vector3f_ScaleToLength(Word self, Word edx_, Word a1) { return callRegistersVia<Vector3f*>(k3_00793730, game::exe::fn::other::BSP_Vector3f_ScaleToLength, self, edx_, {a1}); }
inline Vector2f* Vector2f_ScaleToLength(Word self, Word edx_, Word a1) { return callRegistersVia<Vector2f*>(k3_00793800, game::exe::fn::other::BSP_Vector2f_ScaleToLength, self, edx_, {a1}); }
inline s32 CameraPosition_AimAtTargetOffset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00794130, game::exe::fn::ai::BSP_CameraPosition_AimAtTargetOffset, self, {a1, a2}); }
inline s32 CameraPosition_AimDeltaToTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00794910, game::exe::fn::ai::BSP_CameraPosition_AimDeltaToTarget, self, {a1, a2, a3}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
}
}
