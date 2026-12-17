// xcamera_and_input7af150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7af150e_types.h"

namespace game::xcamera_and_input7af150e {
constexpr u32 kText_PathPointType = game::exe::var::text::PathPointType;   // "PathPointType"
constexpr u32 kText_PathPoints = game::exe::var::text::PathPoints;   // "PathPoints"
constexpr u32 kText_Point_002i = game::exe::var::text::Point_002i;   // "Point%002i"
constexpr u32 kText_RotRefEntity = game::exe::var::text::RotRefEntity;   // "RotRefEntity"
constexpr u32 kText_RotRefPos = game::exe::var::text::RotRefPos;   // "RotRefPos"
constexpr u32 kText_RotRefRot = game::exe::var::text::RotRefRot;   // "RotRefRot"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_SustainAfter = game::exe::var::text::SustainAfter;   // "SustainAfter"
constexpr u32 kText_SustainBefore = game::exe::var::text::SustainBefore;   // "SustainBefore"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D0540C;   // " ){"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline Object_10* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_415870(Word self) { return callVia<s32>(k3_00415870, game::exe::fn::script::pathPointCountCall, self); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
template <class... A> s32 FormatString128(A... a) { return callVia<s32>(k3_004F9A80, game::exe::fn::other::BSP_FormatString128, 0, {Word(a)...}); }
inline Vec3* Vector3f_LerpStaged(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_007AE200, game::exe::fn::other::BSP_Vector3f_LerpStaged, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Vec3* Vector3_ComponentMin(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_007AE330, game::exe::fn::other::BSP_Vector3_ComponentMin_007ae330, self, edx_, {a1}); }
inline Vec3* Vector3_ComponentMax(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_007AE3E0, game::exe::fn::other::BSP_Vector3_ComponentMax_007ae3e0, self, edx_, {a1}); }
inline Object_10* CameraPath_SampleLocalLinear(Word self, Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_007AFAC0, game::exe::fn::camera::BSP_CameraPath_SampleLocalLinear, self, {a1, a2, a3}); }
inline Object_10* CameraPath_SampleLocalCubic(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_007AFE80, game::exe::fn::camera::BSP_CameraPath_SampleLocalCubic, self, {a1, a2, a3, a4}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, game::exe::fn::other::BSP_ScenePath_LoadSourceHolder, self, {a1}); }
inline s32 CameraPath_LoadPathPoints(Word self, Word a1) { return callVia<s32>(k3_007B3730, game::exe::fn::camera::BSP_CameraPath_LoadPathPoints, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, game::exe::fn::units::activateEntity, self); }
}
}
