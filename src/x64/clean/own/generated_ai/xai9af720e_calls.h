// xai9af720e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9af720e_types.h"

namespace game::xai9af720e {
constexpr u32 kTable_BotApproachLand = game::exe::var::rdata::rdata_D1FDB8;   // table of functions
constexpr u32 kText_follow_land = game::exe::var::text::follow_land;   // "follow (land)"
constexpr u32 kText_land_abort = game::exe::var::text::land_abort;   // "land/abort"
constexpr u32 kText_land_begin = game::exe::var::text::land_begin;   // "land/begin"
constexpr u32 kText_land_final = game::exe::var::text::land_final;   // "land/final"
constexpr u32 kText_land_line = game::exe::var::text::land_line;   // "land/line"
constexpr u32 kText_land_park = game::exe::var::text::land_park;   // "land/park"
constexpr u32 kText_land_standby = game::exe::var::text::land_standby;   // "land/standby"
constexpr u32 kText_moveto_land = game::exe::var::text::moveto_land;   // "moveto (land)"
namespace exe {
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotTaskKamikaze_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AEEF0, game::exe::fn::ai::BSP_BotTaskKamikaze_Construct, self, {a1, a2}); }
inline s32 BotApproachLand_Geometry(Word self, Word a1) { return callVia<s32>(k3_009AFAF0, game::exe::fn::other::BSP_BotApproachLand_Geometry, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_14* GameTuning_GetSingleton(Word self) { return callVia<Object_14*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 AirOpsBlock_HoldLandingRecord(Word self, Word a1) { return callVia<s32>(k3_006BCD80, game::exe::fn::planes::BSP_AirOpsBlock_HoldLandingRecord, self, {a1}); }
inline s32 AirOps_QueueIncoming(Word self, Word a1) { return callVia<s32>(k3_006C0B50, game::exe::fn::planes::joinLanding, self, {a1}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
