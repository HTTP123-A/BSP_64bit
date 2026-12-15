// xcamera_and_input7a4590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xcamera_and_input7a4590e_types.h"

namespace game::xcamera_and_input7a4590e {
constexpr u32 kTable_CameraRef = 0xD04660;   // table of functions
constexpr u32 kTable_MovCam = 0xD043D8;   // table of functions
constexpr u32 kText_moveSpeed = 0xD04610;   // "moveSpeed"
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline u32 operator_new(Word a1) { return call<u32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return call<s32>(0x42A910, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return call<bool>(0x443D00, 0, {a1, a2}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return call<s32>(0x468050, self, {a1}); }
inline s32 Path_Construct(Word self, Word a1) { return call<s32>(0x47B660, self, {a1}); }
inline s32 MovCam_SetLinearSpeedLimit(Word self, Word a1) { return call<s32>(0x5CB9F0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return call<s32>(0x6B88E0, self, {a1}); }
inline s32 MovCamInterpolator_Init(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x7900B0, self, {a1, a2, a3, a4, a5}); }
inline Vec3* Vector3f_ScaleToLength(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x793730, self, edx_, {a1}); }
inline Vec3* CameraRef_TransformToWorld(Word self, Word a1, Word a2) { return call<Vec3*>(0x793F10, self, {a1, a2}); }
inline s32 MovCam_SeedFromMover(Word self) { return call<s32>(0x794360, self); }
inline s32 function_7968C0(Word self, Word a1) { return call<s32>(0x7968C0, self, {a1}); }
inline Object_26* function_796930(Word a1, Word a2, Word a3) { return call<Object_26*>(0x796930, 0, {a1, a2, a3}); }
inline s32 MovCam_SetLookTarget(Word self, Word a1, Word a2) { return call<s32>(0x797070, self, {a1, a2}); }
inline s32 STL_StringArrayPair_Destruct(Word self, Word ebx_) { return callWith<s32>(0x79D220, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_StringArrayPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x79DD50, self, {a1, a2}); }
inline s32 function_79DE40(Word self, Word a1) { return call<s32>(0x79DE40, self, {a1}); }
inline s32 function_79EE20(Word self, Word a1) { return call<s32>(0x79EE20, self, {a1}); }
inline s32* function_7A0AC0(Word self, Word a1) { return call<s32*>(0x7A0AC0, self, {a1}); }
inline Object_3* function_7A2E60(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_3*>(0x7A2E60, self, {a1, a2, a3, a4}); }
inline Object_8* function_7A4C50(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_8*>(0x7A4C50, self, {a1, a2, a3, a4}); }
inline s32 MovCam_EnterMode(Word self, Word a1) { return call<s32>(0x7A5110, self, {a1}); }
inline s32 MovCam_SetTarget(Word self, Word a1) { return call<s32>(0x7A6910, self, {a1}); }
inline Object_22* PathObject_GetEntity(Word self) { return call<Object_22*>(0x7ACA30, self); }
inline s32 PathPoints_AddPointLocal(Word self, Word a1) { return call<s32>(0x7AD330, self, {a1}); }
inline s32 CameraPath_DeriveKnots(Word self) { return call<s32>(0x7AF150, self); }
inline float function_7B05E0(Word self, Word a1) { return callFloat(0x7B05E0, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
}
}
