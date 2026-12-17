// xscene9041a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene9041a0e_types.h"

namespace game::xscene9041a0e {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D03D94;   // table of functions
constexpr u32 kText_luaMultiQuit = game::exe::var::text::luaMultiQuit;   // "luaMultiQuit"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(game::exe::var::networkSession);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_23* GameSettings_GetSingleton(Word self) { return callVia<Object_23*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline Object_21* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Object_21*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32* function_625900(Word self, Word a1) { return callVia<s32*>(k3_00625900, game::exe::fn::ai::counterOfCall, self, {a1}); }
inline s32 LuaOptionTables_ApplyDefaultStrings() { return callVia<s32>(k3_00626C50, game::exe::fn::luaOptionTables::applyDefaultStrings, 0); }
inline s32 MissionObjectives_RebuildLists() { return callVia<s32>(k3_00627960, game::exe::fn::missionObjectives::rebuildLists, 0); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 MMultiPlayer_ServerSendSceneScoring(Word self) { return callVia<s32>(k3_0076D1B0, game::exe::fn::network::BSP_MMultiPlayer_ServerSendSceneScoring, self); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, game::exe::fn::other::variant_construct_int_00884a00, self, {a1}); }
inline s32 variant_construct_bool(Word self, Word a1) { return callVia<s32>(k3_00884A30, game::exe::fn::other::variant_construct_bool_00884a30, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<bool>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
inline s32 ScenePropertyBag_Clone(Word self) { return callVia<s32>(k3_008F41F0, game::exe::fn::scenePropertyBag::clone, self); }
inline s32 EntityChain_DestroyAll(Word self) { return callVia<s32>(k3_009041A0, game::exe::fn::other::BSP_EntityChain_DestroyAll, self); }
inline s32 MissionResult_CallNamedScript(Word self) { return callVia<s32>(k3_00906430, game::exe::fn::script::BSP_MissionResult_CallNamedScript, self); }
inline s32 function_911890(Word self, Word a1) { return callVia<s32>(k3_00911890, game::exe::fn::shared::fn_911890, self, {a1}); }
inline s32 MissionScoreRecord_EvaluateAchievementCounters(Word self) { return callVia<s32>(k3_00912A60, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateAchievementCounte, self); }
inline s32 MissionScoreRecord_RecomputeCategoryTotals(Word self) { return callVia<s32>(k3_00914390, game::exe::fn::script::BSP_MissionScoreRecord_RecomputeCategoryTotals, self); }
inline s32 MissionScoreRecord_EvaluateCampaignAwards(Word self) { return callVia<s32>(k3_0091D780, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateCampaignAwards, self); }
inline bool Target_FakedTypeFamily(Word self, Word edx_) { return callRegistersVia<bool>(k3_00922990, game::exe::fn::ai::BSP_Target_FakedTypeFamily, self, edx_); }
inline EntityPose* Entity_CastToSubmarine(Word self) { return callVia<EntityPose*>(k3_00922B70, game::exe::fn::ships::BSP_Entity_CastToSubmarine, self); }
inline Object_19* Entity_CastToLandFort(Word self) { return callVia<Object_19*>(k3_00922B90, game::exe::fn::other::BSP_Entity_CastToLandFort, self); }
inline bool Entity_IsSurfaceTarget(Word self, Word edx_) { return callRegistersVia<bool>(k3_00922C80, game::exe::fn::render::BSP_Entity_IsSurfaceTarget, self, edx_); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, game::exe::fn::planes::enableNode, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, game::exe::fn::planes::disableNode, self, {a1}); }
}
}
