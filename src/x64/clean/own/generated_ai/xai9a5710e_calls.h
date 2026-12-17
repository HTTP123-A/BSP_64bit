// xai9a5710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a5710e_types.h"

namespace game::xai9a5710e {
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
constexpr u32 kText_targetLock = game::exe::var::text::targetLock;   // "_targetLock"
inline float& g_F8A330 = global<float>(game::exe::var::data::data_F8A330);
inline float& g_F8A334 = global<float>(game::exe::var::data::data_F8A334);
inline float& g_F8A338 = global<float>(game::exe::var::data::data_F8A338);
inline float& g_F8A33C = global<float>(game::exe::var::data::data_F8A33C);
inline u32& g_F8A340 = global<u32>(game::exe::var::data::data_F8A340);
inline float& g_F8A344 = global<float>(game::exe::var::data::data_F8A344);
inline float& g_F8A348 = global<float>(game::exe::var::data::data_F8A348);
inline float& g_F8A34C = global<float>(game::exe::var::data::data_F8A34C);
inline float& g_F8A350 = global<float>(game::exe::var::data::data_F8A350);
inline u32& g_F8A354 = global<u32>(game::exe::var::data::data_F8A354);
inline float& g_F8A358 = global<float>(game::exe::var::data::data_F8A358);
inline float& g_F8A35C = global<float>(game::exe::var::data::data_F8A35C);
inline float& g_F8A360 = global<float>(game::exe::var::data::data_F8A360);
inline float& g_F8A364 = global<float>(game::exe::var::data::data_F8A364);
inline u32& g_F8A368 = global<u32>(game::exe::var::data::data_F8A368);
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return callVia<s32>(k3_0099B660, game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, 0); }
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, game::exe::fn::ai::BSP_BotTask_AbandonIfStale, self); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotStateDepthChargePrepare_Arm(Word self) { return callVia<s32>(k3_009A5330, game::exe::fn::other::BSP_BotStateDepthChargePrepare_Arm, self); }
inline bool BotStateDepthChargeTurnTo_ShouldGiveUp(Word self) { return callVia<bool>(k3_009A5390, game::exe::fn::other::BSP_BotStateDepthChargeTurnTo_ShouldGiveUp, self); }
inline bool BotStateDepthChargeGoAway_IsFinished(Word self) { return callVia<bool>(k3_009A53B0, game::exe::fn::other::BSP_BotStateDepthChargeGoAway_IsFinished, self); }
inline bool BotTaskDepthCharge_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009A5420, game::exe::fn::ai::BSP_BotTaskDepthCharge_IsAttackState, self, {a1}); }
inline bool BotStateDepthChargeTurnTo_IsAimReady(Word self) { return callVia<bool>(k3_009A5610, game::exe::fn::other::BSP_BotStateDepthChargeTurnTo_IsAimReady, self); }
inline s32 BotTask_SetState(Word self, Word a1) { return callVia<s32>(k3_009A56C0, game::exe::fn::ai::BSP_BotTask_SetState, self, {a1}); }
inline s32 BotTaskDepthCharge_EnterAttackState(Word self) { return callVia<s32>(k3_009A57D0, game::exe::fn::ai::BSP_BotTaskDepthCharge_EnterAttackState, self); }
inline s32 BotApproachDepthCharge_Save(Word self, Word a1) { return callVia<s32>(k3_009A5E60, game::exe::fn::other::BSP_BotApproachDepthCharge_Save, self, {a1}); }
inline s32 BotApproachDepthCharge_Update(Word self, Word a1) { return callVia<s32>(k3_009A5F50, game::exe::fn::other::BSP_BotApproachDepthCharge_Update, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, game::exe::fn::other::BSP_BotApproach_SaveAltitudeLeg, self, {a1, a2, a3}); }
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, game::exe::fn::ai::BSP_BotApproachTargetRef_Save, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_18* GameTuning_GetSingleton(Word self) { return callVia<Object_18*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline Object_8* CommandTarget_ResolveObject(Word self) { return callVia<Object_8*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
