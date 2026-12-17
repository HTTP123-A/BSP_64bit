// xai9a2920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a2920e_types.h"

namespace game::xai9a2920e {
constexpr u32 kTable_BotTaskCloseToShip = game::exe::var::rdata::rdata_D1F4DC;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip_ = game::exe::var::rdata::rdata_D1F4D8;   // table of functions
constexpr u32 kText_DepthCharge_aim = game::exe::var::text::DepthCharge_aim;   // "DepthCharge/aim"
constexpr u32 kText_DepthCharge_attackrun = game::exe::var::text::DepthCharge_attackrun;   // "DepthCharge/attackrun"
constexpr u32 kText_DepthCharge_done = game::exe::var::text::DepthCharge_done;   // "DepthCharge/done"
constexpr u32 kText_DepthCharge_goaway = game::exe::var::text::DepthCharge_goaway;   // "DepthCharge/goaway"
constexpr u32 kText_DepthCharge_leave = game::exe::var::text::DepthCharge_leave;   // "DepthCharge/leave"
constexpr u32 kText_DepthCharge_prepare = game::exe::var::text::DepthCharge_prepare;   // "DepthCharge/prepare"
constexpr u32 kText_DepthCharge_turnto = game::exe::var::text::DepthCharge_turnto;   // "DepthCharge/turnto"
constexpr u32 kText_beginDist = game::exe::var::text::beginDist;   // "beginDist"
constexpr u32 kText_dropOrdnance = game::exe::var::text::dropOrdnance;   // "dropOrdnance"
constexpr u32 kText_dropStarted = game::exe::var::text::dropStarted;   // "dropStarted"
constexpr u32 kText_follow_DepthCharge = game::exe::var::text::follow_DepthCharge;   // "follow (DepthCharge)"
constexpr u32 kText_moveto_DepthCharge = game::exe::var::text::moveto_DepthCharge;   // "moveto (DepthCharge)"
constexpr u32 kText_shipName = game::exe::var::text::shipName;   // "shipName"
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return callVia<s32>(k3_0099B660, game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, 0); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotApproachCloseToShip_DestructBody(Word self) { return callVia<s32>(k3_009A2440, game::exe::fn::ships::BSP_BotApproachCloseToShip_DestructBody, self); }
inline s32 BotTaskCloseToShip_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A2610, game::exe::fn::ships::BSP_BotTaskCloseToShip_ConstructApproachBlockFro, self, {a1, a2}); }
inline s32 BotTaskCloseToShip_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A2730, game::exe::fn::ships::BSP_BotTaskCloseToShip_Construct, self, {a1, a2}); }
inline s32 BotTaskCloseToShip_AttackModeCountdown(Word self, Word a1) { return callVia<s32>(k3_009A2810, game::exe::fn::ships::BSP_BotTaskCloseToShip_AttackModeCountdown, self, {a1}); }
inline s32 BotTaskCloseToShip_SetState(Word self, Word a1) { return callVia<s32>(k3_009A29B0, game::exe::fn::ships::BSP_BotTaskCloseToShip_SetState, self, {a1}); }
inline s32 BotTaskCloseToShip_SelectState(Word self, Word a1) { return callVia<s32>(k3_009A29F0, game::exe::fn::ships::BSP_BotTaskCloseToShip_SelectState, self, {a1}); }
inline s32 BotApproachCloseToShip_Save(Word self, Word a1) { return callVia<s32>(k3_009A2C50, game::exe::fn::ships::BSP_BotApproachCloseToShip_Save, self, {a1}); }
inline s32 BotStateMoveTo_SetRanges(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BDE80, game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, self, {a1, a2, a3}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline BotStateMoveTo* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<BotStateMoveTo*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return callVia<Object_12*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
