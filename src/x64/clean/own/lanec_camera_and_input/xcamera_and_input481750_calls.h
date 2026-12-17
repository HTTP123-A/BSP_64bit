// xcamera_and_input481750_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input481750_types.h"

namespace game::xcamera_and_input481750 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline s32 function_98A620(Word self) { return callVia<s32>(k3_0098A620, game::exe::fn::other::fn_98A620, self); }
inline HitRecord* function_98BBE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<HitRecord*>(k3_0098BBE0, game::exe::fn::other::fn_98BBE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_98BDE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0098BDE0, game::exe::fn::other::fn_98BDE0, self, edx_, {a1, a2, a3, a4}); }
inline HitRecord* function_98BFC0(Word self, Word a1, Word a2, Word a3) { return callVia<HitRecord*>(k3_0098BFC0, game::exe::fn::physics::fn_98BFC0, self, {a1, a2, a3}); }
inline s32 function_98C000(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0098C000, game::exe::fn::physics::fn_98C000, 0, {a1, a2, a3}); }
inline HitRecord* function_98C080(Word self, Word a1, Word a2, Word a3) { return callVia<HitRecord*>(k3_0098C080, game::exe::fn::other::fn_98C080, self, {a1, a2, a3}); }
inline s32 function_98C0B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0098C0B0, game::exe::fn::other::fn_98C0B0, 0, {a1, a2, a3}); }
inline s32 function_98C0E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0098C0E0, game::exe::fn::physics::fn_98C0E0, self, {a1, a2, a3, a4}); }
inline Object_39* operator_new(Word a1) { return call<Object_39*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00468050, game::exe::fn::other::BSP_PodPointerArray_Resize, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline float HitRecord_HullDamage(Word self, Word a1) { return callFloatVia(k3_00470510, game::exe::fn::ship::rollFromTorpedo, self, {a1}); }
inline float HitRecord_PartDamage(Word self, Word a1, Word a2) { return callFloatVia(k3_004705C0, game::exe::fn::ship::hitParts, self, {a1, a2}); }
inline HitRecord* function_84AF00(Word self) { return callVia<HitRecord*>(k3_0084AF00, game::exe::fn::physics::fn_84AF00, self); }
inline s32 STL_DestroyRangeHitRecords(Word a1, Word a2) { return callVia<s32>(k3_0084B970, game::exe::fn::other::STL_DestroyRangeHitRecords_0084B970, 0, {a1, a2}); }
inline s32 function_84BA00() { return callVia<s32>(k3_0084BA00, game::exe::fn::physics::fn_84BA00, 0); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
inline Object_34* function_90E0D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_34*>(k3_0090E0D0, game::exe::fn::other::fn_90E0D0, self, {a1, a2, a3, a4}); }
inline s32 ThinkRecordCopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00923ED0, game::exe::fn::other::BSP_ThinkRecordCopyConstruct, self, {a1}); }
inline s32 HitRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00925050, game::exe::fn::other::BSP_HitRecord_Assign, self, {a1}); }
inline s32 ThinkRecordPlacementCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_009253A0, game::exe::fn::other::BSP_ThinkRecordPlacementCopy, self, edx_); }
}
}
