// xplanes42cc30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes42cc30e_types.h"

namespace game::xplanes42cc30e {
constexpr u32 kTable_ScopedByteOverride = 0xCE42C0;   // table of functions
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(0xE188A8);
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(0xF8D394);
namespace exe {
inline Object_2* Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<Object_2*>(0xB64780, self, edx_); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline float Camera_GetFovAspectProduct(Word self) { return callFloat(0xB6FC30, self); }
inline Object_2* Matrix_Copy4x4X87(Word self, Word a1) { return call<Object_2*>(0x4134F0, self, {a1}); }
inline Object_2* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Object_2*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(0x42B260, self); }
inline s32 Matrix_PremultiplyYawThenPitch(Word self, Word a1, Word a2) { return call<s32>(0x42B6E0, self, {a1, a2}); }
inline s32 RandomWander_Evaluate(Word self) { return callVia<s32>(k3_0042C090, 0x42C090, self); }
inline s32 RandomWander_Retarget(Word self) { return callVia<s32>(k3_0042C1B0, 0x42C1B0, self); }
inline s32 PlaneChaseCamera_CopyStateIfSameTarget(Word self, Word a1) { return callVia<s32>(k3_0042CD50, 0x42CD50, self, {a1}); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline s32 GameTuning_GetSingleton(Word self) { return call<s32>(0x42E740, self); }
inline Object_2* PlaneChaseCamera_UpdateOffsets(Word self, Word a1) { return call<Object_2*>(0x42F800, self, {a1}); }
inline bool Camera_UnprojectScreenRay(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<bool>(0x439F50, self, edx_, {a1, a2, a3}); }
inline s32 function_4887A0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4887A0, self, {a1, a2, a3}); }
inline Object_4* function_798D70(Word self) { return callVia<Object_4*>(k3_00798D70, 0x798D70, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, 0x923840, self); }
}
}
