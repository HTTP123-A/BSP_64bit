// xai9ad5e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ad5e0e_types.h"

namespace game::xai9ad5e0e {
constexpr u32 kTable_BotApproachDropKamikaze = game::exe::var::rdata::rdata_D1FC60;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze_ = game::exe::var::rdata::rdata_D1FC5C;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze__ = game::exe::var::rdata::rdata_D1FC08;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze___ = game::exe::var::rdata::rdata_D1FC40;   // table of functions
constexpr u32 kTable_BotApproachDropKamikaze____ = game::exe::var::rdata::rdata_D1FC24;   // table of functions
constexpr u32 kTable_BotTaskDropKamikaze = game::exe::var::rdata::rdata_D1FC68;   // table of functions
constexpr u32 kTable_BotTaskDropKamikaze_ = game::exe::var::rdata::rdata_D1FC64;   // table of functions
constexpr u32 kText_DropKamikaze = game::exe::var::text::DropKamikaze;   // "DropKamikaze"
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTaskDropKamikaze_RegisterStateNames(Word self) { return callVia<s32>(k3_009AB740, game::exe::fn::ai::BSP_BotTaskDropKamikaze_RegisterStateNames, self); }
inline s32 BotApproachDropKamikaze_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009ABAB0, game::exe::fn::other::BSP_BotApproachDropKamikaze_ConstructBase, self, {a1, a2}); }
inline s32 BotApproachDropKamikaze_ConstructBaseFromBag(Word self, Word a1, Word a2) { return callVia<s32>(k3_009ABBE0, game::exe::fn::other::BSP_BotApproachDropKamikaze_ConstructBaseFromBag, self, {a1, a2}); }
inline BotApproachDropKamikaze* BotApproachDropKamikaze_Construct(Word self, Word a1, Word a2) { return callVia<BotApproachDropKamikaze*>(k3_009AD720, game::exe::fn::other::BSP_BotApproachDropKamikaze_Construct, self, {a1, a2}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, game::exe::fn::other::BSP_BotState_ConstructBase, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
