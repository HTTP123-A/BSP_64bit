// xai9ddcc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ddcc0e_types.h"

namespace game::xai9ddcc0e {
constexpr u32 kFunction_ShipAiPathPlan_DestructBody = game::exe::fn::ships::BSP_ShipAiPathPlan_DestructBody;
constexpr u32 kTable_ObservedOwnerBase = game::exe::var::rdata::rdata_CF5C20;   // table of functions
constexpr u32 kTable_ShipAi = game::exe::var::rdata::rdata_D21854;   // table of functions
constexpr u32 kTable_ShipAiPathNode = game::exe::var::rdata::rdata_D214F8;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
inline s32& g_E0E300 = global<s32>(game::exe::var::data::data_E0E300);
inline float& g_F8A6A0 = global<float>(game::exe::var::data::data_F8A6A0);
inline float& g_F8A6A4 = global<float>(game::exe::var::data::data_F8A6A4);
inline float& g_F8A6A8 = global<float>(game::exe::var::data::data_F8A6A8);
inline float& g_F8A6AC = global<float>(game::exe::var::data::data_F8A6AC);
inline u8& g_F8A6B0 = global<u8>(game::exe::var::data::data_F8A6B0);
inline float& g_F8A6DC = global<float>(game::exe::var::data::data_F8A6DC);
inline float& g_F8A6E0 = global<float>(game::exe::var::data::data_F8A6E0);
inline float& g_F8A6E4 = global<float>(game::exe::var::data::data_F8A6E4);
inline float& g_F8A6E8 = global<float>(game::exe::var::data::data_F8A6E8);
inline u8& g_F8A6EC = global<u8>(game::exe::var::data::data_F8A6EC);
inline float& g_F8A6F0 = global<float>(game::exe::var::data::data_F8A6F0);
inline float& g_F8A6F4 = global<float>(game::exe::var::data::data_F8A6F4);
inline float& g_F8A6F8 = global<float>(game::exe::var::data::data_F8A6F8);
inline float& g_F8A6FC = global<float>(game::exe::var::data::data_F8A6FC);
inline u8& g_F8A700 = global<u8>(game::exe::var::data::data_F8A700);
namespace exe {
inline s32 CollisionNode_CopyCachedWorldBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A8E0, game::exe::fn::other::BSP_CollisionNode_CopyCachedWorldBounds, self, {a1, a2}); }
inline s32 ShipAi_AddThrottleProfileBand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009D56F0, game::exe::fn::planes::BSP_ShipAi_AddThrottleProfileBand, self, {a1, a2, a3}); }
inline s32 ShipAiPathNode_DecideDirection(Word self) { return callVia<s32>(k3_009D5930, game::exe::fn::ships::BSP_ShipAiPathNode_DecideDirection, self); }
inline DebugDraw* ShipAiDebug_ColourRecordA() { return callVia<DebugDraw*>(k3_009D5E10, game::exe::fn::ships::BSP_ShipAiDebug_ColourRecordA, 0); }
inline s32 ShipAiPathNode_ObserverDestructBody(Word self) { return callVia<s32>(k3_009D5EB0, game::exe::fn::ships::BSP_ShipAiPathNode_ObserverDestructBody, self); }
inline s32 ShipAiDebug_ColourRecordB() { return callVia<s32>(k3_009D5FD0, game::exe::fn::ships::BSP_ShipAiDebug_ColourRecordB, 0); }
inline s32 ShipAiObserverMember_DestructBody(Word self) { return callVia<s32>(k3_009D60F0, game::exe::fn::ships::BSP_ShipAiObserverMember_DestructBody, self); }
inline bool Circle2f_TangentPointPair(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_009D6550, game::exe::fn::other::BSP_Circle2f_TangentPointPair, self, {a1, a2, a3}); }
inline s32 ShipAi_MarkThrottleBandBlocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D67F0, game::exe::fn::planes::BSP_ShipAi_MarkThrottleBandBlocked, self, {a1, a2}); }
inline bool ShipAi_SnapThrottleToProfile(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<bool>(game::exe::fn::planes::BSP_ShipAi_SnapThrottleToProfile, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ShipAiDebug_DrawBoxLines(Word self) { return call<s32>(game::exe::fn::render::BSP_ShipAiDebug_DrawBoxLines, self); }
inline s32 ShipAiPathNode_Init(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D9150, game::exe::fn::ships::BSP_ShipAiPathNode_Init, self, {a1, a2}); }
inline s32 ShipAiPathNode_LinkNext(Word self, Word a1) { return callVia<s32>(k3_009D9230, game::exe::fn::ships::BSP_ShipAiPathNode_LinkNext, self, {a1}); }
inline s32 ShipAiPathNode_LinkAlt(Word self, Word a1) { return callVia<s32>(k3_009D92E0, game::exe::fn::ships::BSP_ShipAiPathNode_LinkAlt, self, {a1}); }
inline s32 ShipAiPathPlan_Reset(Word self) { return callVia<s32>(k3_009D9D40, game::exe::fn::ships::BSP_ShipAiPathPlan_Reset, self); }
inline bool ShipAi_TorpedoAvoidanceAllowed(Word self) { return callVia<bool>(k3_009DA1D0, game::exe::fn::weapons::BSP_ShipAi_TorpedoAvoidanceAllowed, self); }
inline s32 function_9DBDF0(Word self) { return callVia<s32>(k3_009DBDF0, game::exe::fn::AI::fn_9DBDF0, self); }
inline bool ShipAi_RefreshContactTrack_Provisional(Word self) { return callVia<bool>(k3_009DC060, game::exe::fn::ships::BSP_ShipAi_RefreshContactTrack_Provisional, self); }
inline s32 ShipAiDebug_DrawPlan(Word self) { return callVia<s32>(k3_009DD9C0, game::exe::fn::render::BSP_ShipAiDebug_DrawPlan, self); }
inline s32 ShipAi_RebuildHullGeometry(Word self) { return callVia<s32>(k3_009DE2F0, game::exe::fn::ships::BSP_ShipAi_RebuildHullGeometry, self); }
inline ShipAi* ShipAi_NavigationBlockSeedDefaults(Word self) { return callVia<ShipAi*>(k3_009DFCB0, game::exe::fn::ships::BSP_ShipAi_NavigationBlockSeedDefaults, self); }
inline s32 ShipAi_HullPreStep(Word self, Word a1) { return callVia<s32>(k3_009E0270, game::exe::fn::ships::BSP_ShipAi_HullPreStep, self, {a1}); }
inline bool ShipAiPathSearch_ProbeEdge(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_009E3040, game::exe::fn::ships::BSP_ShipAiPathSearch_ProbeEdge, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, game::exe::fn::zones::ofKind, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_Clear, self); }
inline s32 AvoidZoneDebug_DrawSelectedSegments(Word self, Word a1) { return call<s32>(game::exe::fn::render::BSP_AvoidZoneDebug_DrawSelectedSegments, self, {a1}); }
inline Object_35* AvoidZone_PushPointOutside(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_35*>(k3_00417580, game::exe::fn::ai::BSP_AvoidZone_PushPointOutside, self, {a1, a2, a3, a4}); }
inline AvoidZone* AvoidZoneManager_ZoneContainingPoint(Word self, Word a1, Word a2) { return callVia<AvoidZone*>(k3_00417E40, game::exe::fn::ai::BSP_AvoidZoneManager_ZoneContainingPoint, self, {a1, a2}); }
inline bool AvoidZoneManager_SegmentHitPoint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00417EF0, game::exe::fn::ai::BSP_AvoidZoneManager_SegmentHitPoint, self, {a1, a2, a3, a4}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline s32 AvoidZoneGroup_NearestBoundaryPoint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0041B840, game::exe::fn::units::nearestBoundary, self, {a1, a2, a3, a4}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline float Unit_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloatVia(k3_00811A30, game::exe::fn::unit::turnCircleRadiusAtThrottle, self, {a1}); }
inline float UnitAiOrder_TurnLimitAt(Word self, Word a1) { return callFloatVia(k3_00811D80, game::exe::fn::other::BSP_UnitAiOrder_TurnLimitAt, self, {a1}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, game::exe::fn::ship::turnRadius, self); }
inline float ShipClass_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloatVia(k3_0082E960, game::exe::fn::planes::BSP_ShipClass_TurnCircleRadiusAtThrottle, self, {a1}); }
inline s32 DebugDraw_CircleAroundAxis(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BB0, game::exe::fn::render::BSP_DebugDraw_CircleAroundAxis, self, edx_, {a1, a2, a3}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
