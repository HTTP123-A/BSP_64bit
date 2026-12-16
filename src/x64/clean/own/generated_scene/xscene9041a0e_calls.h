// xscene9041a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene9041a0e_types.h"

namespace game::xscene9041a0e {
constexpr u32 kTable_BSP = 0xD03D94;   // table of functions
constexpr u32 kText_luaMultiQuit = 0xD18BD4;   // "luaMultiQuit"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(0xF8A2FC);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_23* GameSettings_GetSingleton(Word self) { return call<Object_23*>(0x424C40, self); }
inline Object_21* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Object_21*>(0x427EB0, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32* function_625900(Word self, Word a1) { return callVia<s32*>(k3_00625900, 0x625900, self, {a1}); }
inline s32 LuaOptionTables_ApplyDefaultStrings() { return call<s32>(0x626C50, 0); }
inline s32 MissionObjectives_RebuildLists() { return call<s32>(0x627960, 0); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline s32 MMultiPlayer_ServerSendSceneScoring(Word self) { return call<s32>(0x76D1B0, self); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, 0x884A00, self, {a1}); }
inline s32 variant_construct_bool(Word self, Word a1) { return callVia<s32>(k3_00884A30, 0x884A30, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<bool>(0x8DDF90, self, {a1}); }
inline s32 ScenePropertyBag_Clone(Word self) { return call<s32>(0x8F41F0, self); }
inline s32 EntityChain_DestroyAll(Word self) { return call<s32>(0x9041A0, self); }
inline s32 MissionResult_CallNamedScript(Word self) { return callVia<s32>(k3_00906430, 0x906430, self); }
inline s32 function_911890(Word self, Word a1) { return callVia<s32>(k3_00911890, 0x911890, self, {a1}); }
inline s32 MissionScoreRecord_EvaluateAchievementCounters(Word self) { return call<s32>(0x912A60, self); }
inline s32 MissionScoreRecord_RecomputeCategoryTotals(Word self) { return call<s32>(0x914390, self); }
inline s32 MissionScoreRecord_EvaluateCampaignAwards(Word self) { return call<s32>(0x91D780, self); }
inline bool Target_FakedTypeFamily(Word self, Word edx_) { return callRegistersVia<bool>(k3_00922990, 0x922990, self, edx_); }
inline EntityPose* Entity_CastToSubmarine(Word self) { return call<EntityPose*>(0x922B70, self); }
inline Object_19* Entity_CastToLandFort(Word self) { return call<Object_19*>(0x922B90, self); }
inline bool Entity_IsSurfaceTarget(Word self, Word edx_) { return callRegisters<bool>(0x922C80, self, edx_); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, 0x922F30, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, 0x922F80, self, {a1}); }
}
}
