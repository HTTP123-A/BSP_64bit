// xcamera_and_input7af150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input7af150e_types.h"

namespace game::xcamera_and_input7af150e {
constexpr u32 kText_PathPointType = 0xD056C0;   // "PathPointType"
constexpr u32 kText_PathPoints = 0xD05674;   // "PathPoints"
constexpr u32 kText_Point_002i = 0xD05668;   // "Point%002i"
constexpr u32 kText_RotRefEntity = 0xD052C4;   // "RotRefEntity"
constexpr u32 kText_RotRefPos = 0xD056B4;   // "RotRefPos"
constexpr u32 kText_RotRefRot = 0xD056A8;   // "RotRefRot"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
constexpr u32 kText_SustainAfter = 0xD05688;   // "SustainAfter"
constexpr u32 kText_SustainBefore = 0xD05698;   // "SustainBefore"
constexpr u32 kText_x = 0xD0540C;   // " ){"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline Object_10* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_10*>(0xB62D10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_415870(Word self) { return callVia<s32>(k3_00415870, 0x415870, self); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
template <class... A> s32 FormatString128(A... a) { return call<s32>(0x4F9A80, 0, {Word(a)...}); }
inline Vec3* Vector3f_LerpStaged(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_007AE200, 0x7AE200, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Vec3* Vector3_ComponentMin(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x7AE330, self, edx_, {a1}); }
inline Vec3* Vector3_ComponentMax(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x7AE3E0, self, edx_, {a1}); }
inline Object_10* CameraPath_SampleLocalLinear(Word self, Word a1, Word a2, Word a3) { return call<Object_10*>(0x7AFAC0, self, {a1, a2, a3}); }
inline Object_10* CameraPath_SampleLocalCubic(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_10*>(0x7AFE80, self, {a1, a2, a3, a4}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, 0x7B34F0, self, {a1}); }
inline s32 CameraPath_LoadPathPoints(Word self, Word a1) { return callVia<s32>(k3_007B3730, 0x7B3730, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, 0x925A90, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, 0x9277E0, self); }
}
}
