// xai9c98c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c98c0e_types.h"

namespace game::xai9c98c0e {
constexpr u32 kTable_BotApproachRetreat = game::exe::var::rdata::rdata_D20F50;   // table of functions
constexpr u32 kTable_BotApproachRetreat_ = game::exe::var::rdata::rdata_D20F48;   // table of functions
constexpr u32 kTable_BotApproachRetreat__ = game::exe::var::rdata::rdata_D20EA8;   // table of functions
constexpr u32 kTable_BotApproachRetreat___ = game::exe::var::rdata::rdata_D20EC4;   // table of functions
constexpr u32 kTable_BotApproachRetreat____ = game::exe::var::rdata::rdata_D20EE0;   // table of functions
constexpr u32 kTable_BotTaskRetreat = game::exe::var::rdata::rdata_D20F58;   // table of functions
constexpr u32 kTable_BotTaskRetreat_ = game::exe::var::rdata::rdata_D20F54;   // table of functions
constexpr u32 kTable_Vt00D20E84 = game::exe::var::rdata::rdata_D20E84;   // table of functions
constexpr u32 kText_enterzone_retreat = game::exe::var::text::enterzone_retreat;   // "enterzone (retreat)"
constexpr u32 kText_follow_retreat = game::exe::var::text::follow_retreat;   // "follow (retreat)"
constexpr u32 kText_leave_retreat = game::exe::var::text::leave_retreat;   // "leave (retreat)"
constexpr u32 kText_moveto_retreat = game::exe::var::text::moveto_retreat;   // "moveto (retreat)"
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotApproachZone_Construct(Word self, Word a1) { return callVia<s32>(k3_009C91B0, game::exe::fn::other::BSP_BotApproachZone_Construct, self, {a1}); }
inline s32 BotTaskRetreat_DestructApproachBlock(Word self) { return callVia<s32>(k3_009C9A80, game::exe::fn::ai::BSP_BotTaskRetreat_DestructApproachBlock, self); }
inline BotApproachRetreat* BotApproachRetreat_Construct(Word self, Word a1) { return callVia<BotApproachRetreat*>(k3_009C9BB0, game::exe::fn::other::BSP_BotApproachRetreat_Construct, self, {a1}); }
inline BotTaskRetreat* BotTaskRetreat_Construct(Word self, Word a1) { return callVia<BotTaskRetreat*>(k3_009C9D00, game::exe::fn::ai::BSP_BotTaskRetreat_Construct, self, {a1}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotApproach_SteerToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9D90, game::exe::fn::other::BSP_BotApproach_SteerToPoint, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return callVia<Object_8*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
