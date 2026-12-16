// xcamera_and_input872520_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input872520_types.h"

namespace game::xcamera_and_input872520 {
constexpr u32 kTable_CG = 0xD0C88C;   // table of functions
constexpr u32 kTable_CG_ = 0xD0C888;   // table of functions
constexpr u32 kTable_GamepadForce = 0xD0DB64;   // table of functions
constexpr u32 kTable_MissionLuaPendingResults = 0xD0E6F0;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 LuaMachine_Pop(Word self, Word a1) { return call<s32>(0x6B85F0, self, {a1}); }
inline DamageableClass* copy_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return call<DamageableClass*>(0x879330, 0, {a1, a2, a3}); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, 0x87AB30, self, edx_, {a1, a2}); }
inline s32 UnitTickableEntity_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x87AC60, self, {a1}); }
inline s32 MissionLua_CollectStackResults(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887220, 0x887220, self, {a1, a2}); }
inline s32 scored_push_heap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x8898C0, self, edx_, {a1, a2, a3}); }
inline s32 scored_med3(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x88A0C0, self, edx_, {a1}); }
inline s32 scored_adjust_heap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x88A130, self, edx_, {a1, a2, a3}); }
}
}
