// xai9a1c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a1c70e_types.h"

namespace game::xai9a1c70e {
constexpr u32 kTable_BotApproachCloseToShip = game::exe::var::rdata::rdata_D1F470;   // table of functions
constexpr u32 kTable_BotStateCloseToShipStayClose = game::exe::var::rdata::rdata_D1F4A0;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip = game::exe::var::rdata::rdata_D1F4D0;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip_ = game::exe::var::rdata::rdata_D1F4CC;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip__ = game::exe::var::rdata::rdata_D1F4DC;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip___ = game::exe::var::rdata::rdata_D1F4D8;   // table of functions
constexpr u32 kTable_LandStateObserverVector = game::exe::var::rdata::rdata_CF5C94;   // table of functions
constexpr u32 kTable_ObservedOwnerBase = game::exe::var::rdata::rdata_CF5C20;   // table of functions
constexpr u32 kText_follow_CloseToShip = game::exe::var::text::follow_CloseToShip;   // "follow (CloseToShip)"
constexpr u32 kText_moveto_CloseToShip = game::exe::var::text::moveto_CloseToShip;   // "moveto (CloseToShip)"
constexpr u32 kText_stayclose_CloseToShip = game::exe::var::text::stayclose_CloseToShip;   // "stayclose (CloseToShip)"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline PointObserverElement* PointObserverElement_Construct(Word self, Word a1) { return callVia<PointObserverElement*>(k3_009A1CA0, game::exe::fn::other::BSP_PointObserverElement_Construct, self, {a1}); }
inline BotApproachCloseToShip* BotApproachCloseToShip_Construct(Word self, Word a1, Word a2) { return callVia<BotApproachCloseToShip*>(k3_009A1D60, game::exe::fn::ships::BSP_BotApproachCloseToShip_Construct, self, {a1, a2}); }
inline s32 BotApproachCloseToShip_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A1DC0, game::exe::fn::ships::BSP_BotApproachCloseToShip_ConstructFromStream, self, {a1, a2}); }
inline BotStateCloseToShipStayClose* BotStateCloseToShipStayClose_Construct(Word self, Word a1) { return callVia<BotStateCloseToShipStayClose*>(k3_009A1F00, game::exe::fn::ships::BSP_BotStateCloseToShipStayClose_Construct, self, {a1}); }
inline bool BotStateCloseToShipStayClose_TryDropOrdnance(Word self, Word a1, Word a2) { return callVia<bool>(k3_009A1FC0, game::exe::fn::ships::BSP_BotStateCloseToShipStayClose_TryDropOrdnance, self, {a1, a2}); }
inline BotTaskCloseToShip* BotTaskCloseToShip_ConstructApproachBlock(Word self, Word a1, Word a2) { return callVia<BotTaskCloseToShip*>(k3_009A2500, game::exe::fn::ships::BSP_BotTaskCloseToShip_ConstructApproachBlock, self, {a1, a2}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproach_SteerToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9D90, game::exe::fn::other::BSP_BotApproach_SteerToPoint, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline BotTaskCloseToShip* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<BotTaskCloseToShip*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_18* Vector2f_Normalize(Word self, Word edx_) { return callRegistersVia<Object_18*>(k3_004192E0, game::exe::fn::other::BSP_Vector2f_Normalize, self, edx_); }
inline Object_5* GameTuning_GetSingleton(Word self) { return callVia<Object_5*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 Plane_ReloadBombPlatforms(Word self) { return callVia<s32>(k3_007C1D80, game::exe::fn::planes::reloadRacks, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline s32 PilotControl_SetAttackMode(Word self, Word a1) { return callVia<s32>(k3_007ED3F0, game::exe::fn::planes::BSP_PilotControl_SetAttackMode, self, {a1}); }
}
}
