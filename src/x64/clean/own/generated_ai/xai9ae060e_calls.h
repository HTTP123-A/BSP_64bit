// xai9ae060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ae060e_types.h"

namespace game::xai9ae060e {
constexpr u32 kTable_BotTaskDropKamikaze = game::exe::var::rdata::rdata_D1FC68;   // table of functions
constexpr u32 kTable_BotTaskDropKamikaze_ = game::exe::var::rdata::rdata_D1FC64;   // table of functions
constexpr u32 kText_attackDist = game::exe::var::text::attackDist;   // "attackDist"
constexpr u32 kText_currentAvoidFlag = game::exe::var::text::currentAvoidFlag;   // "currentAvoidFlag"
constexpr u32 kText_insideAttackRange = game::exe::var::text::insideAttackRange;   // "insideAttackRange"
constexpr u32 kText_startDist = game::exe::var::text::startDist;   // "startDist"
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
constexpr u32 kText_targetDist = game::exe::var::text::targetDist;   // "targetDist"
constexpr u32 kText_targetHdg = game::exe::var::text::targetHdg;   // "targetHdg"
constexpr u32 kText_targetLock = game::exe::var::text::targetLock_D1FB5C;   // "targetLock"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
namespace exe {
inline bool BotTask_BreakOffAllowedForUnit(Word self) { return callVia<bool>(k3_0099C230, game::exe::fn::ai::BSP_BotTask_BreakOffAllowedForUnit, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotApproachDropKamikaze_ConstructFromBag(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AD920, game::exe::fn::other::BSP_BotApproachDropKamikaze_ConstructFromBag, self, {a1, a2}); }
inline s32 BotTaskDropKamikaze_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009ADBF0, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Construct, self, {a1, a2}); }
inline bool BotStateDropKamikazeFollow_ReleasePending(Word self) { return callVia<bool>(k3_009ADCC0, game::exe::fn::other::BSP_BotStateDropKamikazeFollow_ReleasePending, self); }
inline bool BotTaskDropKamikaze_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009ADD40, game::exe::fn::ai::BSP_BotTaskDropKamikaze_IsAttackState, self, {a1}); }
inline s32 BotStateDropKamikazeFollow_ArmRelease(Word self) { return callVia<s32>(k3_009AE060, game::exe::fn::other::BSP_BotStateDropKamikazeFollow_ArmRelease, self); }
inline s32 BotTaskDropKamikaze_SetState(Word self, Word a1) { return callVia<s32>(k3_009AE290, game::exe::fn::ai::BSP_BotTaskDropKamikaze_SetState, self, {a1}); }
inline s32 BotApproachDropKamikaze_Save(Word self, Word a1) { return callVia<s32>(k3_009AE2D0, game::exe::fn::other::BSP_BotApproachDropKamikaze_Save, self, {a1}); }
inline s32 BotTaskDropKamikaze_EnterEngagedState(Word self) { return callVia<s32>(k3_009AE530, game::exe::fn::ai::BSP_BotTaskDropKamikaze_EnterEngagedState, self); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, game::exe::fn::other::BSP_BotApproach_SaveAltitudeLeg, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, game::exe::fn::ai::BSP_BotApproachTargetRef_Save, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline Object_9* CommandTarget_ResolveObject(Word self) { return callVia<Object_9*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline bool PilotControl_AltLoadoutActive(Word self) { return callVia<bool>(k3_007B58D0, game::exe::fn::pilotControl::altLoadoutActive, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
