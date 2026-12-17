// xai9ec770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ec770e_types.h"

namespace game::xai9ec770e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_ShipAi = game::exe::var::rdata::rdata_D21990;   // table of functions
constexpr u32 kTable_ShipAi_ = game::exe::var::rdata::rdata_D21898;   // table of functions
constexpr u32 kTable_ShipAi__ = game::exe::var::rdata::rdata_D21A40;   // table of functions
constexpr u32 kTable_ShipAi___ = game::exe::var::rdata::rdata_D21A3C;   // table of functions
constexpr u32 kTable_ShipAi____ = game::exe::var::rdata::rdata_D21598;   // table of functions
constexpr u32 kTable_ShipAi_____ = game::exe::var::rdata::rdata_D215C8;   // table of functions
constexpr u32 kTable_ShipAi______ = game::exe::var::rdata::rdata_D215F8;   // table of functions
constexpr u32 kTable_ShipAi_______ = game::exe::var::rdata::rdata_D21658;   // table of functions
constexpr u32 kTable_ShipAi________ = game::exe::var::rdata::rdata_D21628;   // table of functions
constexpr u32 kTable_ShipAi_________ = game::exe::var::rdata::rdata_D21688;   // table of functions
constexpr u32 kTable_ShipAi__________ = game::exe::var::rdata::rdata_D216B8;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_attackmove = game::exe::var::strings::attackMove;   // "attackmove"
constexpr u32 kText_cruise = game::exe::var::text::cruise;   // "cruise"
constexpr u32 kText_follow = game::exe::var::text::follow_CFB52C;   // "follow"
constexpr u32 kText_kamikaze_attack = game::exe::var::text::kamikaze_attack;   // "kamikaze_attack"
constexpr u32 kText_land = game::exe::var::text::land;   // "land"
constexpr u32 kText_moveonpath = game::exe::var::scene::textMoveonpath;   // "moveonpath"
constexpr u32 kText_movetopos = game::exe::var::text::movetopos;   // "movetopos"
constexpr u32 kText_stop = game::exe::var::text::stop;   // "stop"
constexpr u32 kText_sub_attack = game::exe::var::text::sub_attack;   // "sub_attack"
inline Ref<Object_32>& g_E188A8 = global<Ref<Object_32>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<Object_38>& g_F89AD8 = global<Ref<Object_38>>(game::exe::var::data::data_F89AD8);
inline Ref<Object_24>& g_F8A688 = global<Ref<Object_24>>(game::exe::var::data::data_F8A688);
namespace exe {
inline bool ShipAi_NeighbourPassSideGate(Word self, Word a1, Word a2) { return callVia<bool>(k3_009D8010, game::exe::fn::ships::BSP_ShipAi_NeighbourPassSideGate, self, {a1, a2}); }
inline Object_23* ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<Object_23*>(k3_009D8860, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeSupportPoint, self, {a1, a2}); }
inline s32 ShipAi_NeighbourPostPassSide(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D8C60, game::exe::fn::ships::BSP_ShipAi_NeighbourPostPassSide, self, {a1, a2}); }
inline s32 ShipAiPathPlan_Reset(Word self) { return callVia<s32>(k3_009D9D40, game::exe::fn::ships::BSP_ShipAiPathPlan_Reset, self); }
inline bool ShipAiPathPlan_CorridorWidthChanged(Word self, Word a1, Word a2) { return callVia<bool>(k3_009D9DE0, game::exe::fn::ships::BSP_ShipAiPathPlan_CorridorWidthChanged, self, {a1, a2}); }
inline s32 ShipAi_SubmarinePeriscopePrepass(Word self, Word a1) { return callVia<s32>(k3_009DB8F0, game::exe::fn::ships::BSP_ShipAi_SubmarinePeriscopePrepass, self, {a1}); }
inline s32 ShipAi_ResolveCommandGoalPosition(Word self, Word a1) { return callVia<s32>(k3_009DBCC0, game::exe::fn::ships::BSP_ShipAi_ResolveCommandGoalPosition, self, {a1}); }
inline s32 Recon_FindTargetInUnionList(Word self, Word a1) { return callVia<s32>(k3_009DFBE0, game::exe::fn::ai::BSP_Recon_FindTargetInUnionList, self, {a1}); }
inline s32 ShipAi_LatchCommandTarget(Word self, Word a1) { return callVia<s32>(k3_009E2FB0, game::exe::fn::ships::BSP_ShipAi_LatchCommandTarget, self, {a1}); }
inline bool ShipAi_RequestPathPlan(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_009E3780, game::exe::fn::ships::BSP_ShipAi_RequestPathPlan, self, {a1, a2, a3, a4}); }
inline s32 ShipAi_NavigationBlockConstruct(Word self, Word a1) { return callVia<s32>(k3_009E4330, game::exe::fn::ships::BSP_ShipAi_NavigationBlockConstruct, self, {a1}); }
inline s32 ShipAiSubAttack_Construct(Word self, Word a1) { return callVia<s32>(k3_009E4F90, game::exe::fn::ships::BSP_ShipAiSubAttack_Construct, self, {a1}); }
inline ShipAi* ShipAi_ObstacleNodeConstruct(Word self, Word a1, Word a2, Word a3) { return callVia<ShipAi*>(k3_009E52E0, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeConstruct, self, {a1, a2, a3}); }
inline s32 ShipAi_AttackMoveConstruct(Word self, Word a1) { return callVia<s32>(k3_009E8450, game::exe::fn::ships::BSP_ShipAi_AttackMoveConstruct, self, {a1}); }
inline Object_27* ShipAi_ContactTrackConstruct_Provisional(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Object_27*>(k3_009EACA0, game::exe::fn::ships::BSP_ShipAi_ContactTrackConstruct_Provisional, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 ShipAi_NeighbourNearBoxRefresh(Word self, Word a1) { return callVia<s32>(k3_009EAE20, game::exe::fn::ships::BSP_ShipAi_NeighbourNearBoxRefresh, self, {a1}); }
inline s32 ShipAi_NeighbourAvoidBoxRefresh(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<s32>(k3_009EAFC0, game::exe::fn::ships::BSP_ShipAi_NeighbourAvoidBoxRefresh, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 ShipAi_ScanObstacleSector(Word self, Word a1) { return callVia<s32>(k3_009EB660, game::exe::fn::ships::BSP_ShipAi_ScanObstacleSector, self, {a1}); }
inline s32 ShipAiPathSearch_Tick(Word self, Word a1) { return callVia<s32>(k3_009EC680, game::exe::fn::ships::BSP_ShipAiPathSearch_Tick, self, {a1}); }
inline s32 ShipAi_AdmitTorpedoContactTrack_Provisional(Word self, Word a1) { return callVia<s32>(k3_009F0AD0, game::exe::fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional, self, {a1}); }
inline s32 ShipAi_NeighbourListAdd(Word self, Word a1) { return callVia<s32>(k3_009F0D20, game::exe::fn::ships::BSP_ShipAi_NeighbourListAdd, self, {a1}); }
inline ShipAi* ShipAi_BrainRecordConstruct(Word self, Word a1) { return callVia<ShipAi*>(k3_009F1160, game::exe::fn::ships::BSP_ShipAi_BrainRecordConstruct, self, {a1}); }
inline ShipAi* CriticalSection_Create() { return callVia<ShipAi*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, game::exe::fn::zones::ofKind, self, {a1}); }
inline GameSettings* AvoidZoneManager_FirstLayer(Word self) { return callVia<GameSettings*>(k3_00412170, game::exe::fn::ai::BSP_AvoidZoneManager_FirstLayer, self); }
inline GameSettings* AvoidZoneManager_LastLayer(Word self) { return callVia<GameSettings*>(k3_00412180, game::exe::fn::ai::BSP_AvoidZoneManager_LastLayer, self); }
inline s32 TRIV_body(Word a1) { return callVia<s32>(k3_004121A0, game::exe::fn::other::TRIV_body_004121a0, 0, {a1}); }
inline GameSettings* AvoidZoneManager_NextLayerOrLast(Word self, Word a1) { return callVia<GameSettings*>(k3_004121B0, game::exe::fn::ai::BSP_AvoidZoneManager_NextLayerOrLast, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return callVia<s32>(k3_004178F0, game::exe::fn::avoidZoneGroup::zoneContainingPoint, self, {a1}); }
inline s32 AvoidZoneGroup_OffsetPointSequential(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00417B10, game::exe::fn::avoidZoneGroup::offsetPointSequential, self, {a1, a2, a3, a4}); }
inline GameSettings* AvoidZoneManager_PreviousLayerOrFirst(Word self, Word a1) { return callVia<GameSettings*>(k3_00417D60, game::exe::fn::ai::BSP_AvoidZoneManager_PreviousLayerOrFirst, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline s32 GameSettings_GetSingleton(Word self) { return callVia<s32>(k3_00424C40, game::exe::fn::settings::get, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, self); }
inline float ShipGroup_StationExtent(Word self) { return callFloatVia(k3_0070D400, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, self); }
inline float ShipGroup_StationExtent_70D5D0(Word self) { return callFloatVia(k3_0070D5D0, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, self); }
inline GameSettings* ShipGroup_ControllerAreaKey(Word self) { return callVia<GameSettings*>(k3_0070E450, game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, self); }
inline s32 EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<s32>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
inline Recon* Recon_EnsureSlot(Word self) { return callVia<Recon*>(k3_008053C0, game::exe::fn::entity::knowledgeOf, self); }
inline Object_9* UnitInstance_WeaponDirectorDirect(Word self) { return callVia<Object_9*>(k3_0080E160, game::exe::fn::unitInstance::weaponDirectorDirect, self); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline bool VehicleClass_IsTorpedoBoatOrSmallLandingShip(Word self) { return callVia<bool>(k3_00827F70, game::exe::fn::mission::isSmallBoat, self); }
inline u8 Entity_IsSurfaceTargetThunk(Word self) { return callVia<u8>(k3_00922DC0, game::exe::fn::entity::isSurfaceTargetThunk, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
