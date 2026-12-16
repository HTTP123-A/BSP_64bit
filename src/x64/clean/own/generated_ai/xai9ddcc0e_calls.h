// xai9ddcc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ddcc0e_types.h"

namespace game::xai9ddcc0e {
constexpr u32 kFunction_ShipAiPathPlan_DestructBody = 0x9DBDB0;
constexpr u32 kTable_ObservedOwnerBase = 0xCF5C20;   // table of functions
constexpr u32 kTable_ShipAi = 0xD21854;   // table of functions
constexpr u32 kTable_ShipAiPathNode = 0xD214F8;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
inline s32& g_E0E300 = global<s32>(0xE0E300);
inline float& g_F8A6A0 = global<float>(0xF8A6A0);
inline float& g_F8A6A4 = global<float>(0xF8A6A4);
inline float& g_F8A6A8 = global<float>(0xF8A6A8);
inline float& g_F8A6AC = global<float>(0xF8A6AC);
inline u8& g_F8A6B0 = global<u8>(0xF8A6B0);
inline float& g_F8A6DC = global<float>(0xF8A6DC);
inline float& g_F8A6E0 = global<float>(0xF8A6E0);
inline float& g_F8A6E4 = global<float>(0xF8A6E4);
inline float& g_F8A6E8 = global<float>(0xF8A6E8);
inline u8& g_F8A6EC = global<u8>(0xF8A6EC);
inline float& g_F8A6F0 = global<float>(0xF8A6F0);
inline float& g_F8A6F4 = global<float>(0xF8A6F4);
inline float& g_F8A6F8 = global<float>(0xF8A6F8);
inline float& g_F8A6FC = global<float>(0xF8A6FC);
inline u8& g_F8A700 = global<u8>(0xF8A700);
namespace exe {
inline s32 CollisionNode_CopyCachedWorldBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A8E0, 0x98A8E0, self, {a1, a2}); }
inline s32 ShipAi_AddThrottleProfileBand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009D56F0, 0x9D56F0, self, {a1, a2, a3}); }
inline s32 ShipAiPathNode_DecideDirection(Word self) { return callVia<s32>(k3_009D5930, 0x9D5930, self); }
inline DebugDraw* ShipAiDebug_ColourRecordA() { return callVia<DebugDraw*>(k3_009D5E10, 0x9D5E10, 0); }
inline s32 ShipAiPathNode_ObserverDestructBody(Word self) { return callVia<s32>(k3_009D5EB0, 0x9D5EB0, self); }
inline s32 ShipAiDebug_ColourRecordB() { return call<s32>(0x9D5FD0, 0); }
inline s32 ShipAiObserverMember_DestructBody(Word self) { return callVia<s32>(k3_009D60F0, 0x9D60F0, self); }
inline bool Circle2f_TangentPointPair(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_009D6550, 0x9D6550, self, {a1, a2, a3}); }
inline s32 ShipAi_MarkThrottleBandBlocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D67F0, 0x9D67F0, self, {a1, a2}); }
inline bool ShipAi_SnapThrottleToProfile(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<bool>(0x9D6B40, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ShipAiDebug_DrawBoxLines(Word self) { return call<s32>(0x9D7260, self); }
inline s32 ShipAiPathNode_Init(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D9150, 0x9D9150, self, {a1, a2}); }
inline s32 ShipAiPathNode_LinkNext(Word self, Word a1) { return callVia<s32>(k3_009D9230, 0x9D9230, self, {a1}); }
inline s32 ShipAiPathNode_LinkAlt(Word self, Word a1) { return call<s32>(0x9D92E0, self, {a1}); }
inline s32 ShipAiPathPlan_Reset(Word self) { return callVia<s32>(k3_009D9D40, 0x9D9D40, self); }
inline bool ShipAi_TorpedoAvoidanceAllowed(Word self) { return callVia<bool>(k3_009DA1D0, 0x9DA1D0, self); }
inline s32 function_9DBDF0(Word self) { return callVia<s32>(k3_009DBDF0, 0x9DBDF0, self); }
inline bool ShipAi_RefreshContactTrack_Provisional(Word self) { return call<bool>(0x9DC060, self); }
inline s32 ShipAiDebug_DrawPlan(Word self) { return callVia<s32>(k3_009DD9C0, 0x9DD9C0, self); }
inline s32 ShipAi_RebuildHullGeometry(Word self) { return call<s32>(0x9DE2F0, self); }
inline ShipAi* ShipAi_NavigationBlockSeedDefaults(Word self) { return callVia<ShipAi*>(k3_009DFCB0, 0x9DFCB0, self); }
inline s32 ShipAi_HullPreStep(Word self, Word a1) { return callVia<s32>(k3_009E0270, 0x9E0270, self, {a1}); }
inline bool ShipAiPathSearch_ProbeEdge(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_009E3040, 0x9E3040, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, 0x4120D0, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, 0x4158A0, self); }
inline s32 AvoidZoneDebug_DrawSelectedSegments(Word self, Word a1) { return call<s32>(0x4166E0, self, {a1}); }
inline Object_35* AvoidZone_PushPointOutside(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_35*>(k3_00417580, 0x417580, self, {a1, a2, a3, a4}); }
inline AvoidZone* AvoidZoneManager_ZoneContainingPoint(Word self, Word a1, Word a2) { return callVia<AvoidZone*>(k3_00417E40, 0x417E40, self, {a1, a2}); }
inline bool AvoidZoneManager_SegmentHitPoint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00417EF0, 0x417EF0, self, {a1, a2, a3, a4}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline s32 AvoidZoneGroup_NearestBoundaryPoint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0041B840, 0x41B840, self, {a1, a2, a3, a4}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, 0x64A610, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline float Unit_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloat(0x811A30, self, {a1}); }
inline float UnitAiOrder_TurnLimitAt(Word self, Word a1) { return callFloatVia(k3_00811D80, 0x811D80, self, {a1}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, 0x82E850, self); }
inline float ShipClass_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloat(0x82E960, self, {a1}); }
inline s32 DebugDraw_CircleAroundAxis(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BB0, 0x860BB0, self, edx_, {a1, a2, a3}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
