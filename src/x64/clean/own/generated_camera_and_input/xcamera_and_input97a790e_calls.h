// xcamera_and_input97a790e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input97a790e_types.h"

namespace game::xcamera_and_input97a790e {
constexpr u32 kFunction_NativeInputBackendClass_Construct = 0xA914C0;
constexpr u32 kFunction_NativeInputBackendClass_Destroy = 0xA90DC0;
constexpr u32 kTable_InputBackend = 0xD5B5F8;   // table of functions
constexpr u32 kTable_InputSubscription = 0xD1B6AC;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B674;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_10>& g_F8BBF0 = global<Ref<Object_10>>(0xF8BBF0);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
namespace exe {
inline s32 DirectionalShadowOwner_SubmitCascades(Word self) { return call<s32>(0xA8EA20, self); }
inline s32 NativeInputBackendBase_Construct(Word self) { return call<s32>(0xA908A0, self); }
inline s32 NativeInputBackendBase_Destroy(Word self) { return call<s32>(0xA90940, self); }
inline s32 function_A91430(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA91430, self, {a1, a2, a3, a4}); }
inline s32 FoliageSystem_RenderForCamera_Provisional(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xAD7A30, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegisters<s32>(0xB63B30, self, edx_); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline s32 Render_GetOverrideContextWord() { return call<s32>(0xB7AAE0, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, 0x42BE90, self); }
inline Object_4* function_96BA50() { return call<Object_4*>(0x96BA50, 0); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971910, self, {a1, a2, a3, a4, a5}); }
}
}
