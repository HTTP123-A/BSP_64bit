// xmixed864fe0r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmixed864fe0r_types.h"

namespace game::xmixed864fe0r {
constexpr u32 kFunction_TMPL_Pair8_ConstructZero = game::exe::fn::other::TMPL_Pair8_ConstructZero_00861920;
inline s32* const table_E19BF8 = &global<s32>(game::exe::var::targetRanks);
namespace exe {
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, game::exe::fn::shared::vector_constructor_iterator, 0, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 function_42EDD0(Word self, Word a1) { return callVia<s32>(k3_0042EDD0, game::exe::fn::AI::fn_42EDD0, self, {a1}); }
inline s32 function_42EE00(Word self, Word a1) { return callVia<s32>(k3_0042EE00, game::exe::fn::AI::fn_42EE00, self, {a1}); }
inline Object_7* GlobalConfig_GetSingleton(Word self) { return callVia<Object_7*>(k3_00432650, game::exe::fn::score::settings, self); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline bool Gun_IsTorpedoClassLauncher(Word self) { return callVia<bool>(k3_005459E0, game::exe::fn::weapons::BSP_Gun_IsTorpedoClassLauncher, self); }
inline s32 function_63BCD0(Word self) { return callVia<s32>(k3_0063BCD0, game::exe::fn::AI::fn_63BCD0, self); }
inline CommandTarget* WeaponDirector_NewestCommandTarget(Word self) { return callVia<CommandTarget*>(k3_0071EBF0, game::exe::fn::weapons::BSP_WeaponDirector_NewestCommandTarget, self); }
inline s32 Gun_SetBotFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00727F10, game::exe::fn::weapons::BSP_Gun_SetBotFireTarget, self, {a1, a2}); }
inline s32 Gun_ClearBotFireTarget(Word self) { return callVia<s32>(k3_00728000, game::exe::fn::gun::forgetTarget, self); }
inline float Gun_MinimumAirEngagementRange(Word self) { return callFloatVia(k3_00729B90, game::exe::fn::weapons::BSP_Gun_MinimumAirEngagementRange, self); }
inline bool Gun_BotSlotAcceptsTarget(Word self, Word a1) { return callVia<bool>(k3_00729BC0, game::exe::fn::weapons::BSP_Gun_BotSlotAcceptsTarget, self, {a1}); }
inline Object_11* Recon_EnsureSlot(Word self) { return callVia<Object_11*>(k3_008053C0, game::exe::fn::entity::knowledgeOf, self); }
inline s32 function_862110(Word self) { return callVia<s32>(k3_00862110, game::exe::fn::other::fn_862110, self); }
inline bool Entity_UnitAiSuppressesGunnery(Word self) { return callVia<bool>(k3_00862440, game::exe::fn::weapons::BSP_Entity_UnitAiSuppressesGunnery, self); }
inline s32 UnitGunneryDirectorBridge_Apply(Word self, Word a1) { return callVia<s32>(k3_008624C0, game::exe::fn::weapons::BSP_UnitGunneryDirectorBridge_Apply, self, {a1}); }
inline s32 UnitGunneryVisibility_Age(Word self, Word a1) { return callVia<s32>(k3_00862C30, game::exe::fn::weapons::BSP_UnitGunneryVisibility_Age, self, {a1}); }
inline s32 GunneryTargetRecord_Update(Word self) { return callVia<s32>(k3_00862CD0, game::exe::fn::weapons::BSP_GunneryTargetRecord_Update, self); }
inline u8 UnitGunneryAi_ScoreCandidate(Word self, Word a1, Word a2, Word a3) { return callVia<u8>(k3_00863990, game::exe::fn::weapons::BSP_UnitGunneryAi_ScoreCandidate, self, {a1, a2, a3}); }
inline s32 STL_Tree_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00863BF0, game::exe::fn::other::STL_Tree_Erase_00863bf0, self, {a1, a2, a3}); }
inline s32 UnitGunneryAi_AddGunToTargetRecord(Word self, Word a1, Word a2) { return callVia<s32>(k3_00864CA0, game::exe::fn::weapons::BSP_UnitGunneryAi_AddGunToTargetRecord, self, {a1, a2}); }
inline u8 UnitGunneryVisibility_Test(Word self, Word a1) { return callVia<u8>(k3_00864D90, game::exe::fn::weapons::BSP_UnitGunneryVisibility_Test, self, {a1}); }
}
}
