// xeffects47c210e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects47c210e_types.h"

namespace game::xeffects47c210e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
namespace exe {
inline float Camera_GetFovAspectProduct(Word self) { return callFloat(0xB6FC30, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline PointEffect* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<PointEffect*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, 0x440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline Matrix* Matrix_MultiplyInto(Word self, Word a1) { return callVia<Matrix*>(k3_0047C210, 0x47C210, self, {a1}); }
inline s32 Matrix_BuildFromEulerYXZ(Word self, Word edx_) { return callRegisters<s32>(0x47C2A0, self, edx_); }
inline Record54* Record54_Copy(Word self, Word a1) { return callVia<Record54*>(k3_0047D250, 0x47D250, self, {a1}); }
inline s32 Record54_CopyAssign(Word self, Word a1) { return call<s32>(0x47F930, self, {a1}); }
inline s32 STL_Record54Range_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x483950, 0, {a1, a2, a3}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline PointEffect* EffectReference_AdoptWithoutRetain(Word self, Word a1) { return call<PointEffect*>(0x484620, self, {a1}); }
inline Object_16* SoldierGlobals_GetSingleton(Word self) { return call<Object_16*>(0x485520, self); }
inline s32 function_486C30(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00486C30, 0x486C30, self, edx_, {a1, a2, a3, a4}); }
inline bool PointEffect_IsFinished(Word self) { return call<bool>(0x865FE0, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
