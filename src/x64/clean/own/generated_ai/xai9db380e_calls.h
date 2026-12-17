// xai9db380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9db380e_types.h"

namespace game::xai9db380e {
constexpr u32 kFunction_ShipAiPathPlan_DestructBody = game::exe::fn::ships::BSP_ShipAiPathPlan_DestructBody;
constexpr u32 kFunction_ShipAiPathPlan_Init = game::exe::fn::ships::BSP_ShipAiPathPlan_Init;
constexpr u32 kTable_ShipAiPathPlan = game::exe::var::rdata::rdata_D2152C;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
inline s32& g_E0E300 = global<s32>(game::exe::var::data::data_E0E300);
inline float& g_F8A6C8 = global<float>(game::exe::var::data::data_F8A6C8);
inline float& g_F8A6CC = global<float>(game::exe::var::data::data_F8A6CC);
inline float& g_F8A6D0 = global<float>(game::exe::var::data::data_F8A6D0);
inline float& g_F8A6D4 = global<float>(game::exe::var::data::data_F8A6D4);
inline u32& g_F8A6D8 = global<u32>(game::exe::var::data::data_F8A6D8);
inline float& g_F8A6F0 = global<float>(game::exe::var::data::data_F8A6F0);
inline float& g_F8A6F4 = global<float>(game::exe::var::data::data_F8A6F4);
inline float& g_F8A6F8 = global<float>(game::exe::var::data::data_F8A6F8);
inline float& g_F8A6FC = global<float>(game::exe::var::data::data_F8A6FC);
inline u32& g_F8A700 = global<u32>(game::exe::var::data::data_F8A700);
namespace exe {
inline s32 ShipAiObserverMember_DestructBody(Word self) { return callVia<s32>(k3_009D60F0, game::exe::fn::ships::BSP_ShipAiObserverMember_DestructBody, self); }
inline s32 ShipAiAvoidZoneSearcher_RefreshCachedQuery(Word self, Word a1) { return callVia<s32>(k3_009D7050, game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_RefreshCachedQuery, self, {a1}); }
inline u8 ShipAi_ObstacleNodeEdgeRayClip(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u8>(k3_009D8210, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeEdgeRayClip, self, {a1, a2, a3, a4, a5}); }
inline Object_30* ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<Object_30*>(k3_009D8860, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeSupportPoint, self, {a1, a2}); }
inline s32 ShipAiDebug_DrawPathTree(Word self) { return callVia<s32>(k3_009D98C0, game::exe::fn::render::BSP_ShipAiDebug_DrawPathTree, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline s32 AvoidZoneSegmentList_NearestHit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004158E0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_NearestHit, self, {a1, a2, a3}); }
inline u8 AvoidZoneOutline_WalkToCircle(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<u8>(k3_00416270, game::exe::fn::ai::BSP_AvoidZoneOutline_WalkToCircle, 0, {a1, a2, a3, a4, a5, a6}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline Object_17* Geometry_HeadingToDirection(Word self, Word a1) { return callVia<Object_17*>(k3_006BC0C0, game::exe::fn::math::directionOf, self, {a1}); }
inline float UnitInstance_GetCurrentCommandYawRate(Word self) { return callFloatVia(k3_00811940, game::exe::fn::unitInstance::getCurrentCommandYawRate, self); }
inline s32 DebugDraw_CircleAroundAxis(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BB0, game::exe::fn::render::BSP_DebugDraw_CircleAroundAxis, self, edx_, {a1, a2, a3}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
