// xeffects933bb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects933bb0e_types.h"

namespace game::xeffects933bb0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, 0xC31F90, self, {a1, a2}); }
inline Object_7* Object_FieldAt8Accessor(Word self) { return call<Object_7*>(0xC32000, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return call<Object_5*>(0x424C40, self); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, 0x440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return call<s32>(0x484620, self, {a1}); }
inline s32 PointEffect_SetWorldMatrix(Word self, Word a1) { return call<s32>(0x53D9C0, self, {a1}); }
inline RetainedReference* function_80E620(Word self, Word a1) { return call<RetainedReference*>(0x80E620, self, {a1}); }
inline bool PointEffect_IsFinished(Word self) { return call<bool>(0x865FE0, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_9>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Object_9>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline Ref<Object_9>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_9>*>(k3_008689C0, 0x8689C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline Ref<Object_14>* UnitTickableEntity_FindDamageSection(Word self, Word a1, Word a2) { return callVia<Ref<Object_14>*>(k3_008782A0, 0x8782A0, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 copy_44(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00952DF0, 0x952DF0, 0, {a1, a2, a3}); }
inline s32 copy_backward_44(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00952F30, 0x952F30, 0, {a1, a2, a3}); }
inline s32 function_955FA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00955FA0, 0x955FA0, self, edx_, {a1, a2, a3, a4}); }
}
}
