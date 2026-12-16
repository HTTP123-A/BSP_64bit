// xcamera_and_input481750_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input481750_types.h"

namespace game::xcamera_and_input481750 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline s32 function_98A620(Word self) { return call<s32>(0x98A620, self); }
inline HitRecord* function_98BBE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<HitRecord*>(0x98BBE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_98BDE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x98BDE0, self, edx_, {a1, a2, a3, a4}); }
inline HitRecord* function_98BFC0(Word self, Word a1, Word a2, Word a3) { return call<HitRecord*>(0x98BFC0, self, {a1, a2, a3}); }
inline s32 function_98C000(Word a1, Word a2, Word a3) { return call<s32>(0x98C000, 0, {a1, a2, a3}); }
inline HitRecord* function_98C080(Word self, Word a1, Word a2, Word a3) { return call<HitRecord*>(0x98C080, self, {a1, a2, a3}); }
inline s32 function_98C0B0(Word a1, Word a2, Word a3) { return call<s32>(0x98C0B0, 0, {a1, a2, a3}); }
inline s32 function_98C0E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x98C0E0, self, {a1, a2, a3, a4}); }
inline Object_39* operator_new(Word a1) { return call<Object_39*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return call<s32>(0x468050, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline float HitRecord_HullDamage(Word self, Word a1) { return callFloatVia(k3_00470510, 0x470510, self, {a1}); }
inline float HitRecord_PartDamage(Word self, Word a1, Word a2) { return callFloat(0x4705C0, self, {a1, a2}); }
inline HitRecord* function_84AF00(Word self) { return call<HitRecord*>(0x84AF00, self); }
inline s32 STL_DestroyRangeHitRecords(Word a1, Word a2) { return call<s32>(0x84B970, 0, {a1, a2}); }
inline s32 function_84BA00() { return call<s32>(0x84BA00, 0); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
inline Object_34* function_90E0D0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_34*>(0x90E0D0, self, {a1, a2, a3, a4}); }
inline s32 ThinkRecordCopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00923ED0, 0x923ED0, self, {a1}); }
inline s32 HitRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00925050, 0x925050, self, {a1}); }
inline s32 ThinkRecordPlacementCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_009253A0, 0x9253A0, self, edx_); }
}
}
