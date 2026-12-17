// xai9c26d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c26d0e_types.h"

namespace game::xai9c26d0e {
constexpr u32 kTable_BotStateDogfightMoveTo = game::exe::var::rdata::rdata_D20B24;   // table of functions
constexpr u32 kTable_BotStateDogfightMoveTo_ = game::exe::var::rdata::rdata_D20B0C;   // table of functions
constexpr u32 kTable_BotStateFollow = game::exe::var::rdata::rdata_D20AB8;   // table of functions
constexpr u32 kTable_BotStateMoveTo = game::exe::var::rdata::rdata_D20AEC;   // table of functions
constexpr u32 kTable_BotStateMoveTo_ = game::exe::var::rdata::rdata_D20AD4;   // table of functions
constexpr u32 kTable_BotTaskMoveTo = game::exe::var::rdata::rdata_D20B48;   // table of functions
constexpr u32 kTable_BotTaskMoveTo_ = game::exe::var::rdata::rdata_D20B44;   // table of functions
constexpr u32 kTable_BotTaskMoveTo__ = game::exe::var::rdata::rdata_D20A80;   // table of functions
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_MotherShipSite = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kText_circle_moveto = game::exe::var::text::circle_moveto;   // "circle (moveto)"
constexpr u32 kText_diffAlt = game::exe::var::text::diffAlt;   // "diffAlt"
constexpr u32 kText_follow_moveto = game::exe::var::text::follow_moveto;   // "follow (moveto)"
constexpr u32 kText_minAlt = game::exe::var::text::minAlt;   // "minAlt"
constexpr u32 kText_moveto_moveto = game::exe::var::text::moveto_moveto;   // "moveto (moveto)"
constexpr u32 kText_refDist = game::exe::var::text::refDist;   // "refDist"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline float BotState_BlendDesiredSpeed(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009BECD0, game::exe::fn::other::BSP_BotState_BlendDesiredSpeed, self, {a1, a2, a3}); }
inline s32 BotApproachMoveTo_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C1C30, game::exe::fn::other::BSP_BotApproachMoveTo_Construct, self, {a1, a2}); }
inline s32 BotApproachMoveTo_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C1DC0, game::exe::fn::files::BSP_BotApproachMoveTo_ConstructFromStream, self, {a1, a2}); }
inline float BotApproachMoveTo_TargetSpeed(Word self) { return callFloatVia(k3_009C23B0, game::exe::fn::ai::BSP_BotApproachMoveTo_TargetSpeed, self); }
inline s32 BotStateMoveToCircle_Construct(Word self, Word a1) { return callVia<s32>(k3_009C25D0, game::exe::fn::other::BSP_BotStateMoveToCircle_Construct, self, {a1}); }
inline s32 BotTaskMoveTo_DestructApproachBlock(Word self) { return callVia<s32>(k3_009C2880, game::exe::fn::ai::BSP_BotTaskMoveTo_DestructApproachBlock, self); }
inline s32 BotTaskMoveTo_DestructBody(Word self) { return callVia<s32>(k3_009C2920, game::exe::fn::ai::BSP_BotTaskMoveTo_DestructBody, self); }
inline BotStateFollow* BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<BotStateFollow*>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline BotStateMoveTo* BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<BotStateMoveTo*>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float BotApproach_CircleSteer(Word self, Word a1, Word a2, Word a3, Word a4) { return callFloatVia(k3_009FBB20, game::exe::fn::other::BSP_BotApproach_CircleSteer, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return callVia<Object_8*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
