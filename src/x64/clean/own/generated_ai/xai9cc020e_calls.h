// xai9cc020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9cc020e_types.h"

namespace game::xai9cc020e {
constexpr u32 kTable_BotTaskStrafe = game::exe::var::rdata::rdata_D210D0;   // table of functions
constexpr u32 kTable_BotTaskStrafe_ = game::exe::var::rdata::rdata_D210CC;   // table of functions
constexpr u32 kTable_BotTaskStrafe__ = game::exe::var::rdata::rdata_D20FE8;   // table of functions
constexpr u32 kTable_BotTaskStrafe___ = game::exe::var::rdata::rdata_D21020;   // table of functions
constexpr u32 kTable_BotTaskStrafe____ = game::exe::var::rdata::rdata_D210D8;   // table of functions
constexpr u32 kTable_BotTaskStrafe_____ = game::exe::var::rdata::rdata_D210D4;   // table of functions
constexpr u32 kTable_Vt00D21148 = game::exe::var::rdata::rdata_D21148;   // table of functions
constexpr u32 kText_follow_strafe = game::exe::var::text::follow_strafe;   // "follow (strafe)"
constexpr u32 kText_moveto_strafe = game::exe::var::text::moveto_strafe;   // "moveto (strafe)"
constexpr u32 kText_strafe_aim = game::exe::var::text::strafe_aim;   // "strafe/aim"
constexpr u32 kText_strafe_attackrun = game::exe::var::text::strafe_attackrun;   // "strafe/attackrun"
constexpr u32 kText_strafe_goaway = game::exe::var::text::strafe_goaway;   // "strafe/goaway"
constexpr u32 kText_strafe_gotowards = game::exe::var::text::strafe_gotowards;   // "strafe/gotowards"
constexpr u32 kText_strafe_prepare = game::exe::var::text::strafe_prepare;   // "strafe/prepare"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproachStrafe_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009CA4A0, game::exe::fn::other::BSP_BotApproachStrafe_Construct, self, {a1, a2}); }
inline s32 BotStateStrafeAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009CAC80, game::exe::fn::ai::BSP_BotStateStrafeAttackRun_Construct, self, {a1}); }
inline s32 BotStateStrafeGoAway_Construct(Word self, Word a1) { return callVia<s32>(k3_009CB500, game::exe::fn::other::BSP_BotStateStrafeGoAway_Construct, self, {a1}); }
inline s32 BotTaskStrafe_DestructApproachBlock(Word self) { return callVia<s32>(k3_009CBE90, game::exe::fn::ai::BSP_BotTaskStrafe_DestructApproachBlock, self); }
inline BotTaskStrafe* BotTaskStrafe_ConstructApproachBlock(Word self, Word a1, Word a2) { return callVia<BotTaskStrafe*>(k3_009CC020, game::exe::fn::ai::BSP_BotTaskStrafe_ConstructApproachBlock, self, {a1, a2}); }
inline BotTaskStrafe* BotTaskStrafe_Construct(Word self, Word a1, Word a2) { return callVia<BotTaskStrafe*>(k3_009CC230, game::exe::fn::ai::BSP_BotTaskStrafe_Construct, self, {a1, a2}); }
inline bool TakeoffStatePrepare_SitePermission(Word self) { return callVia<bool>(k3_009CDD10, game::exe::fn::planes::BSP_TakeoffStatePrepare_SitePermission, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline Plane* BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<Plane*>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline Plane* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Plane*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_24* GameTuning_GetSingleton(Word self) { return callVia<Object_24*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline bool Plane_ActuatorCAtOne(Word self) { return callVia<bool>(k3_007B8D10, game::exe::fn::models::BSP_Plane_ActuatorCAtOne, self); }
inline s32 function_7B9000(Word self) { return callVia<s32>(k3_007B9000, game::exe::fn::AI::fn_7B9000, self); }
inline s32 Plane_DetachIntoHangar(Word self) { return callVia<s32>(k3_007B96C0, game::exe::fn::planes::enterHangar, self); }
inline s32 Plane_FlightStateFiveToFour(Word self) { return callVia<s32>(k3_007C1680, game::exe::fn::render::BSP_Plane_FlightStateFiveToFour, self); }
inline s32 Plane_FlightStateFourToFive(Word self) { return callVia<s32>(k3_007C16F0, game::exe::fn::render::BSP_Plane_FlightStateFourToFive, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, game::exe::fn::planes::BSP_PlaneClass_StallRangeSpeed, self); }
}
}
