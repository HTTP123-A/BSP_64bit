// xai9aec50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9aec50e_types.h"

namespace game::xai9aec50e {
constexpr u32 kTable_BotApproachKamikaze = game::exe::var::rdata::rdata_D1FD34;   // table of functions
constexpr u32 kTable_BotApproachKamikaze_ = game::exe::var::rdata::rdata_D1FD30;   // table of functions
constexpr u32 kTable_BotApproachKamikaze__ = game::exe::var::rdata::rdata_D1FB84;   // table of functions
constexpr u32 kTable_BotApproachKamikaze___ = game::exe::var::rdata::rdata_D1FBA0;   // table of functions
constexpr u32 kTable_BotTaskKamikaze = game::exe::var::rdata::rdata_D1FD3C;   // table of functions
constexpr u32 kTable_BotTaskKamikaze_ = game::exe::var::rdata::rdata_D1FD38;   // table of functions
constexpr u32 kText_Kamikaze = game::exe::var::text::Kamikaze;   // "Kamikaze"
constexpr u32 kText_Kamikaze_aim = game::exe::var::text::Kamikaze_aim;   // "Kamikaze/aim"
constexpr u32 kText_Kamikaze_follow = game::exe::var::text::Kamikaze_follow;   // "Kamikaze/follow"
constexpr u32 kText_Kamikaze_gotowards = game::exe::var::text::Kamikaze_gotowards;   // "Kamikaze/gotowards"
constexpr u32 kText_Kamikaze_moveto = game::exe::var::text::Kamikaze_moveto;   // "Kamikaze/moveto"
constexpr u32 kText_Kamikaze_prepare = game::exe::var::text::Kamikaze_prepare;   // "Kamikaze/prepare"
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return callVia<s32>(k3_0099B660, game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, 0); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, game::exe::fn::ai::BSP_BotTask_AbandonIfStale, self); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotApproachKamikaze_RedrawAltitudes(Word self) { return callVia<s32>(k3_009AB850, game::exe::fn::render::BSP_BotApproachKamikaze_RedrawAltitudes, self); }
inline s32 BotApproachKamikaze_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AB920, game::exe::fn::other::BSP_BotApproachKamikaze_ConstructBase, self, {a1, a2}); }
inline s32 BotTaskDropKamikaze_ConstructFromBag(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AEAE0, game::exe::fn::ai::BSP_BotTaskDropKamikaze_ConstructFromBag, self, {a1, a2}); }
inline BotApproachKamikaze* BotApproachKamikaze_Construct(Word self, Word a1, Word a2) { return callVia<BotApproachKamikaze*>(k3_009AED20, game::exe::fn::other::BSP_BotApproachKamikaze_Construct, self, {a1, a2}); }
inline bool BotStateKamikazeGoTowards_ReadyForAim(Word self) { return callVia<bool>(k3_009AEFC0, game::exe::fn::other::BSP_BotStateKamikazeGoTowards_ReadyForAim, self); }
inline s32 BotApproachKamikaze_Update(Word self, Word a1) { return callVia<s32>(k3_009AF0A0, game::exe::fn::other::BSP_BotApproachKamikaze_Update, self, {a1}); }
inline s32 BotTaskKamikaze_SetState(Word self, Word a1) { return callVia<s32>(k3_009AF230, game::exe::fn::ai::BSP_BotTaskKamikaze_SetState, self, {a1}); }
inline s32 BotTaskKamikaze_UpdateState(Word self, Word a1) { return callVia<s32>(k3_009AF310, game::exe::fn::ai::BSP_BotTaskKamikaze_UpdateState, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline Object_12* CommandTarget_ResolveObject(Word self) { return callVia<Object_12*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
