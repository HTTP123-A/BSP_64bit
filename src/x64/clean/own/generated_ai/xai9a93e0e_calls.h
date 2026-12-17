// xai9a93e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a93e0e_types.h"

namespace game::xai9a93e0e {
constexpr u32 kTable_BotTaskDogfight = game::exe::var::rdata::rdata_D1F9A4;   // table of functions
constexpr u32 kTable_BotTaskDogfight_ = game::exe::var::rdata::rdata_D1F9A0;   // table of functions
constexpr u32 kTable_BotTaskDogfight__ = game::exe::var::rdata::rdata_D1F8D8;   // table of functions
constexpr u32 kTable_BotTaskDogfight___ = game::exe::var::rdata::rdata_D1F918;   // table of functions
constexpr u32 kTable_BotTaskDogfight____ = game::exe::var::rdata::rdata_D1F938;   // table of functions
constexpr u32 kTable_BotTaskDogfight_____ = game::exe::var::rdata::rdata_D1F9B0;   // table of functions
constexpr u32 kTable_BotTaskDogfight______ = game::exe::var::rdata::rdata_D1F9AC;   // table of functions
constexpr u32 kTable_BotTaskDogfight_______ = game::exe::var::rdata::rdata_D1F9A8;   // table of functions
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTaskDogfight_RegisterStateNames(Word self) { return callVia<s32>(k3_009A6A60, game::exe::fn::ai::BSP_BotTaskDogfight_RegisterStateNames, self); }
inline s32 BotApproachDogfight_DestructBody(Word self) { return callVia<s32>(k3_009A6B90, game::exe::fn::other::BSP_BotApproachDogfight_DestructBody, self); }
inline s32 BotApproachDogfight_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A6C10, game::exe::fn::other::BSP_BotApproachDogfight_Construct, self, {a1, a2}); }
inline s32 BotApproachDogfight_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A6D40, game::exe::fn::files::BSP_BotApproachDogfight_ConstructFromStream, self, {a1, a2}); }
inline s32 BotStateDogfightAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009A70E0, game::exe::fn::ai::BSP_BotStateDogfightAttackRun_Construct, self, {a1}); }
inline s32 BotStateDogfightManeuver_Construct(Word self, Word a1) { return callVia<s32>(k3_009A84E0, game::exe::fn::other::BSP_BotStateDogfightManeuver_Construct, self, {a1}); }
inline BotTaskDogfight* BotTaskDogfight_ConstructApproachBlock(Word self, Word a1, Word a2) { return callVia<BotTaskDogfight*>(k3_009A94E0, game::exe::fn::ai::BSP_BotTaskDogfight_ConstructApproachBlock, self, {a1, a2}); }
inline s32 BotTaskDogfight_DestructBody(Word self) { return callVia<s32>(k3_009AB370, game::exe::fn::ai::BSP_BotTaskDogfight_DestructBody, self); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateDogfightMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2CA0, game::exe::fn::other::BSP_BotStateDogfightMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotStateMoveTo_ConstructFromStream(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2D00, game::exe::fn::files::BSP_BotStateMoveTo_ConstructFromStream, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
