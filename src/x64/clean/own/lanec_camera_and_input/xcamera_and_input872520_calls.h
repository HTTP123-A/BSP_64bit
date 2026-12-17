// xcamera_and_input872520_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input872520_types.h"

namespace game::xcamera_and_input872520 {
constexpr u32 kTable_CG = game::exe::vtable::EffectsPart;   // table of functions
constexpr u32 kTable_CG_ = game::exe::vtable::PartEvent;   // table of functions
constexpr u32 kTable_GamepadForce = game::exe::var::rdata::rdata_D0DB64;   // table of functions
constexpr u32 kTable_MissionLuaPendingResults = game::exe::var::rdata::rdata_D0E6F0;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 LuaMachine_Pop(Word self, Word a1) { return callVia<s32>(k3_006B85F0, game::exe::fn::script::BSP_LuaMachine_Pop, self, {a1}); }
inline DamageableClass* copy_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<DamageableClass*>(k3_00879330, game::exe::fn::other::copy_native_damageable_fake_effect_rows_00879330, 0, {a1, a2, a3}); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, game::exe::fn::other::BSP_DamageableClass_ReleaseOwnerRows, self, edx_, {a1, a2}); }
inline s32 UnitTickableEntity_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_0087AC60, game::exe::fn::other::BSP_UnitTickableEntity_ScalarDeletingDtor, self, {a1}); }
inline s32 MissionLua_CollectStackResults(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887220, game::exe::fn::script::BSP_MissionLua_CollectStackResults, self, {a1, a2}); }
inline s32 scored_push_heap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_008898C0, game::exe::fn::other::scored_push_heap_008898c0, self, edx_, {a1, a2, a3}); }
inline s32 scored_med3(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0088A0C0, game::exe::fn::other::scored_med3_0088a0c0, self, edx_, {a1}); }
inline s32 scored_adjust_heap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_0088A130, game::exe::fn::other::scored_adjust_heap_0088a130, self, edx_, {a1, a2, a3}); }
}
}
