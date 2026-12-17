// xai7b5780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b5780e_types.h"

namespace game::xai7b5780e {
constexpr u32 kTable_BotApproachRocket = game::exe::var::rdata::rdata_D05908;   // table of functions
constexpr u32 kTable_BotApproachRocket_ = game::exe::var::rdata::rdata_D05904;   // table of functions
constexpr u32 kTable_BotApproachRocket__ = game::exe::var::rdata::rdata_D057B8;   // table of functions
constexpr u32 kTable_BotApproachRocket___ = game::exe::var::rdata::rdata_D05808;   // table of functions
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05860;   // table of functions
constexpr u32 kTable_BotCondition_ = game::exe::var::rdata::rdata_D05840;   // table of functions
constexpr u32 kTable_BotCondition__ = game::exe::var::rdata::rdata_D05870;   // table of functions
constexpr u32 kTable_BotCondition___ = game::exe::var::rdata::rdata_D05880;   // table of functions
constexpr u32 kTable_BotStateRocketGoAway = game::exe::var::rdata::rdata_D05824;   // table of functions
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_Rocket_aim = game::exe::var::text::Rocket_aim;   // "Rocket/aim"
constexpr u32 kText_Rocket_attackrun = game::exe::var::text::Rocket_attackrun;   // "Rocket/attackrun"
constexpr u32 kText_Rocket_goaway = game::exe::var::text::Rocket_goaway;   // "Rocket/goaway"
constexpr u32 kText_Rocket_gotowards = game::exe::var::text::Rocket_gotowards;   // "Rocket/gotowards"
constexpr u32 kText_Rocket_prepare = game::exe::var::text::Rocket_prepare;   // "Rocket/prepare"
constexpr u32 kText_follow_Rocket = game::exe::var::text::follow_Rocket;   // "follow (Rocket)"
constexpr u32 kText_moveto_Rocket = game::exe::var::text::moveto_Rocket;   // "moveto (Rocket)"
namespace exe {
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline float PilotBot_PitchForAltitude(Word self, Word a1) { return callFloatVia(k3_009FB700, game::exe::fn::planes::BSP_PilotBot_PitchForAltitude, self, {a1}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_009FD570, game::exe::fn::ai::BSP_Bot_FlyToPointHeading, self, {a1, a2, a3, a4, a5, a6}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return callVia<s32>(k3_004BEF00, game::exe::fn::other::BSP_InterfaceRequest_Construct, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 BotApproachRocket_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B41E0, game::exe::fn::weapons::BSP_BotApproachRocket_ConstructBase, self, {a1, a2}); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BotStateRocketAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_007B4D90, game::exe::fn::weapons::BSP_BotStateRocketAttackRun_Construct, self, {a1}); }
inline BotStateRocketGoAway* BotStateRocketGoAway_Construct(Word self, Word a1) { return callVia<BotStateRocketGoAway*>(k3_007B5780, game::exe::fn::weapons::BSP_BotStateRocketGoAway_Construct, self, {a1}); }
inline BotCondition* BotCondition_ConstructBase(Word self, Word a1) { return callVia<BotCondition*>(k3_007B5C70, game::exe::fn::other::BSP_BotCondition_ConstructBase, self, {a1}); }
}
}
