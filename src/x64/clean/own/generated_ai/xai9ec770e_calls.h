// xai9ec770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ec770e_types.h"

namespace game::xai9ec770e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_ShipAi = 0xD21990;   // table of functions
constexpr u32 kTable_ShipAi_ = 0xD21898;   // table of functions
constexpr u32 kTable_ShipAi__ = 0xD21A40;   // table of functions
constexpr u32 kTable_ShipAi___ = 0xD21A3C;   // table of functions
constexpr u32 kTable_ShipAi____ = 0xD21598;   // table of functions
constexpr u32 kTable_ShipAi_____ = 0xD215C8;   // table of functions
constexpr u32 kTable_ShipAi______ = 0xD215F8;   // table of functions
constexpr u32 kTable_ShipAi_______ = 0xD21658;   // table of functions
constexpr u32 kTable_ShipAi________ = 0xD21628;   // table of functions
constexpr u32 kTable_ShipAi_________ = 0xD21688;   // table of functions
constexpr u32 kTable_ShipAi__________ = 0xD216B8;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_attackmove = 0xCECCA8;   // "attackmove"
constexpr u32 kText_cruise = 0xCFB568;   // "cruise"
constexpr u32 kText_follow = 0xCFB52C;   // "follow"
constexpr u32 kText_kamikaze_attack = 0xD21A9C;   // "kamikaze_attack"
constexpr u32 kText_land = 0xCFB614;   // "land"
constexpr u32 kText_moveonpath = 0xCFB654;   // "moveonpath"
constexpr u32 kText_movetopos = 0xD21AB8;   // "movetopos"
constexpr u32 kText_stop = 0xCFB5B8;   // "stop"
constexpr u32 kText_sub_attack = 0xD21AAC;   // "sub_attack"
inline Ref<Object_32>& g_E188A8 = global<Ref<Object_32>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<Object_38>& g_F89AD8 = global<Ref<Object_38>>(0xF89AD8);
inline Ref<Object_24>& g_F8A688 = global<Ref<Object_24>>(0xF8A688);
namespace exe {
inline bool ShipAi_NeighbourPassSideGate(Word self, Word a1, Word a2) { return callVia<bool>(k3_009D8010, 0x9D8010, self, {a1, a2}); }
inline Object_23* ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<Object_23*>(k3_009D8860, 0x9D8860, self, {a1, a2}); }
inline s32 ShipAi_NeighbourPostPassSide(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D8C60, 0x9D8C60, self, {a1, a2}); }
inline s32 ShipAiPathPlan_Reset(Word self) { return callVia<s32>(k3_009D9D40, 0x9D9D40, self); }
inline bool ShipAiPathPlan_CorridorWidthChanged(Word self, Word a1, Word a2) { return callVia<bool>(k3_009D9DE0, 0x9D9DE0, self, {a1, a2}); }
inline s32 ShipAi_SubmarinePeriscopePrepass(Word self, Word a1) { return callVia<s32>(k3_009DB8F0, 0x9DB8F0, self, {a1}); }
inline s32 ShipAi_ResolveCommandGoalPosition(Word self, Word a1) { return callVia<s32>(k3_009DBCC0, 0x9DBCC0, self, {a1}); }
inline s32 Recon_FindTargetInUnionList(Word self, Word a1) { return callVia<s32>(k3_009DFBE0, 0x9DFBE0, self, {a1}); }
inline s32 ShipAi_LatchCommandTarget(Word self, Word a1) { return call<s32>(0x9E2FB0, self, {a1}); }
inline bool ShipAi_RequestPathPlan(Word self, Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x9E3780, self, {a1, a2, a3, a4}); }
inline s32 ShipAi_NavigationBlockConstruct(Word self, Word a1) { return call<s32>(0x9E4330, self, {a1}); }
inline s32 ShipAiSubAttack_Construct(Word self, Word a1) { return call<s32>(0x9E4F90, self, {a1}); }
inline ShipAi* ShipAi_ObstacleNodeConstruct(Word self, Word a1, Word a2, Word a3) { return callVia<ShipAi*>(k3_009E52E0, 0x9E52E0, self, {a1, a2, a3}); }
inline s32 ShipAi_AttackMoveConstruct(Word self, Word a1) { return call<s32>(0x9E8450, self, {a1}); }
inline Object_27* ShipAi_ContactTrackConstruct_Provisional(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Object_27*>(k3_009EACA0, 0x9EACA0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 ShipAi_NeighbourNearBoxRefresh(Word self, Word a1) { return call<s32>(0x9EAE20, self, {a1}); }
inline s32 ShipAi_NeighbourAvoidBoxRefresh(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<s32>(0x9EAFC0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 ShipAi_ScanObstacleSector(Word self, Word a1) { return call<s32>(0x9EB660, self, {a1}); }
inline s32 ShipAiPathSearch_Tick(Word self, Word a1) { return callVia<s32>(k3_009EC680, 0x9EC680, self, {a1}); }
inline s32 ShipAi_AdmitTorpedoContactTrack_Provisional(Word self, Word a1) { return callVia<s32>(k3_009F0AD0, 0x9F0AD0, self, {a1}); }
inline s32 ShipAi_NeighbourListAdd(Word self, Word a1) { return callVia<s32>(k3_009F0D20, 0x9F0D20, self, {a1}); }
inline ShipAi* ShipAi_BrainRecordConstruct(Word self, Word a1) { return callVia<ShipAi*>(k3_009F1160, 0x9F1160, self, {a1}); }
inline ShipAi* CriticalSection_Create() { return callVia<ShipAi*>(k3_00BD1860, 0xBD1860, 0); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, 0x4120D0, self, {a1}); }
inline GameSettings* AvoidZoneManager_FirstLayer(Word self) { return callVia<GameSettings*>(k3_00412170, 0x412170, self); }
inline GameSettings* AvoidZoneManager_LastLayer(Word self) { return callVia<GameSettings*>(k3_00412180, 0x412180, self); }
inline s32 TRIV_body(Word a1) { return call<s32>(0x4121A0, 0, {a1}); }
inline GameSettings* AvoidZoneManager_NextLayerOrLast(Word self, Word a1) { return callVia<GameSettings*>(k3_004121B0, 0x4121B0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return callVia<s32>(k3_004178F0, 0x4178F0, self, {a1}); }
inline s32 AvoidZoneGroup_OffsetPointSequential(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00417B10, 0x417B10, self, {a1, a2, a3, a4}); }
inline GameSettings* AvoidZoneManager_PreviousLayerOrFirst(Word self, Word a1) { return call<GameSettings*>(0x417D60, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline s32 GameSettings_GetSingleton(Word self) { return call<s32>(0x424C40, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, 0x64A610, self); }
inline float ShipGroup_StationExtent(Word self) { return callFloat(0x70D400, self); }
inline float ShipGroup_StationExtent_70D5D0(Word self) { return callFloatVia(k3_0070D5D0, 0x70D5D0, self); }
inline GameSettings* ShipGroup_ControllerAreaKey(Word self) { return callVia<GameSettings*>(k3_0070E450, 0x70E450, self); }
inline s32 EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<s32>(k3_0071EB60, 0x71EB60, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
inline Recon* Recon_EnsureSlot(Word self) { return call<Recon*>(0x8053C0, self); }
inline Object_9* UnitInstance_WeaponDirectorDirect(Word self) { return call<Object_9*>(0x80E160, self); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline bool VehicleClass_IsTorpedoBoatOrSmallLandingShip(Word self) { return callVia<bool>(k3_00827F70, 0x827F70, self); }
inline u8 Entity_IsSurfaceTargetThunk(Word self) { return callVia<u8>(k3_00922DC0, 0x922DC0, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
