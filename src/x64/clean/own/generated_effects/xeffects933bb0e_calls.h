// xeffects933bb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects933bb0e_types.h"

namespace game::xeffects933bb0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, game::exe::fn::ship::sprayAbove, self, {a1, a2}); }
inline Object_7* Object_FieldAt8Accessor(Word self) { return callVia<Object_7*>(k3_00C32000, game::exe::fn::object::fieldAt8Accessor, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return callVia<Object_5*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return callVia<s32>(k3_00484620, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, self, {a1}); }
inline s32 PointEffect_SetWorldMatrix(Word self, Word a1) { return callVia<s32>(k3_0053D9C0, game::exe::fn::shot::splash, self, {a1}); }
inline RetainedReference* function_80E620(Word self, Word a1) { return callVia<RetainedReference*>(k3_0080E620, game::exe::fn::effects::fn_80E620, self, {a1}); }
inline bool PointEffect_IsFinished(Word self) { return callVia<bool>(k3_00865FE0, game::exe::fn::other::BSP_PointEffect_IsFinished, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_9>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_9>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline Ref<Object_9>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_9>*>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
inline Ref<Object_14>* UnitTickableEntity_FindDamageSection(Word self, Word a1, Word a2) { return callVia<Ref<Object_14>*>(k3_008782A0, game::exe::fn::failure::explosionNode, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 copy_44(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00952DF0, game::exe::fn::other::copy_44_00952df0, 0, {a1, a2, a3}); }
inline s32 copy_backward_44(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00952F30, game::exe::fn::other::copy_backward_44_00952f30, 0, {a1, a2, a3}); }
inline s32 function_955FA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00955FA0, game::exe::fn::scene::fn_955FA0, self, edx_, {a1, a2, a3, a4}); }
}
}
