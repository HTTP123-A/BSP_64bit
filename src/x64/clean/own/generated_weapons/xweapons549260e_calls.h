// xweapons549260e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons549260e_types.h"

namespace game::xweapons549260e {
inline float& g_E0B698 = global<float>(game::exe::var::data::data_E0B698);
inline float& g_E0B69C = global<float>(game::exe::var::data::data_E0B69C);
inline float& g_E0B6A0 = global<float>(game::exe::var::data::data_E0B6A0);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_35>& g_E198C4 = global<Ref<Object_35>>(game::exe::var::view);
namespace exe {
inline BombViewCamera* operator_new(Word a1) { return call<BombViewCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline s32 ObserverRef_Set(Word self, Word a1) { return callVia<s32>(k3_0042ECA0, game::exe::fn::other::BSP_ObserverRef_Set_0042ECA0, self, {a1}); }
inline s32 TorpedoViewCamera_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042FEE0, game::exe::fn::weapons::BSP_TorpedoViewCamera_SetTarget, self, {a1}); }
inline s32 BombViewCamera_SetTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_004307F0, game::exe::fn::weapons::BSP_BombViewCamera_SetTarget, self, {a1, a2}); }
inline s32 CameraMover_SetTargetAndMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_00432E60, game::exe::fn::ai::BSP_CameraMover_SetTargetAndMode, self, {a1, a2}); }
inline BSP* TorpedoViewCamera_Construct(Word self) { return callVia<BSP*>(k3_00435120, game::exe::fn::weapons::BSP_TorpedoViewCamera_Construct, self); }
inline BSP* BombViewCamera_Construct(Word self) { return callVia<BSP*>(k3_00435280, game::exe::fn::weapons::BSP_BombViewCamera_Construct, self); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline Object_9* InputManager_GetSingleton(Word self) { return callVia<Object_9*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline u8 InputAction_WasPressedThisFrame(Word a1) { return callVia<u8>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return callVia<s32>(k3_0051E730, game::exe::fn::weaponGroups::aimBinoculars, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return callVia<s32>(k3_005470C0, game::exe::fn::weaponGroups::release, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00549260, game::exe::fn::weaponGroups::bind, self, {a1, a2}); }
inline s32 PlaneBombFireMessageC4_Construct(Word self) { return callVia<s32>(k3_00605270, game::exe::fn::weapons::BSP_PlaneBombFireMessageC4_Construct, self); }
inline s32 Math_DirectionAngleDeltas(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_00605630, game::exe::fn::other::BSP_Math_DirectionAngleDeltas, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 PlaneHudScreen_ApplyViewMode(Word self) { return callVia<s32>(k3_00608280, game::exe::fn::planes::BSP_PlaneHudScreen_ApplyViewMode, self); }
inline BSP* ShipCaptainCamera_Construct(Word self) { return callVia<BSP*>(k3_0064B650, game::exe::fn::ships::BSP_ShipCaptainCamera_Construct, self); }
inline s32 function_654EB0(Word self) { return callVia<s32>(k3_00654EB0, game::exe::fn::other::fn_654EB0, self); }
inline s32 function_6582D0(Word self) { return callVia<s32>(k3_006582D0, game::exe::fn::other::fn_6582D0, self); }
inline s32 function_664450(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00664450, game::exe::fn::other::fn_664450, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665340(Word self, Word a1) { return callVia<s32>(k3_00665340, game::exe::fn::other::fn_665340, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, game::exe::fn::armedPlane::carriesBombs, self, {a1}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B93F0, game::exe::fn::armedPlane::carriesTorpedo, self, {a1}); }
inline bool WeaponController_HasRocketKind33(Word self, Word a1) { return callVia<bool>(k3_007B9400, game::exe::fn::armedPlane::carriesRocket, self, {a1}); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B94F0, game::exe::fn::armedPlane::carriesDepthCharge, self, {a1}); }
inline bool WeaponController_HasParatrooperOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9500, game::exe::fn::armedPlane::carriesMen, self, {a1}); }
inline s32 WeaponController_FirstBombClass(Word self) { return callVia<s32>(k3_007B9510, game::exe::fn::planes::firstBomb, self); }
inline bool Unit_CanReleaseOrdnance(Word self) { return callVia<bool>(k3_007BB110, game::exe::fn::other::BSP_Unit_CanReleaseOrdnance, self); }
inline s32 Plane_PublishSlotByteDF0(Word self, Word a1) { return callVia<s32>(k3_007BB150, game::exe::fn::planes::BSP_Plane_PublishSlotByteDF0, self, {a1}); }
inline bool Plane_BombReleaseAttitudeGate(Word self) { return callVia<bool>(k3_007BC7A0, game::exe::fn::weapons::BSP_Plane_BombReleaseAttitudeGate, self); }
inline s32 Plane_OrdnanceReleasePointWorld(Word self, Word a1) { return callVia<s32>(k3_007BCCF0, game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, self, {a1}); }
inline s32 Plane_PredictBombImpactPoint(Word self, Word a1) { return callVia<s32>(k3_007C21D0, game::exe::fn::weapons::BSP_Plane_PredictBombImpactPoint, self, {a1}); }
inline s32 Plane_PredictRocketImpactPoint(Word self, Word a1) { return callVia<s32>(k3_007C2450, game::exe::fn::weapons::BSP_Plane_PredictRocketImpactPoint, self, {a1}); }
inline bool Plane_InParatrooperDropAltitude(Word self) { return callVia<bool>(k3_007C4D90, game::exe::fn::planes::BSP_Plane_InParatrooperDropAltitude, self); }
inline u8 Plane_DiveDropAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007C7600, game::exe::fn::planes::mayDive, self, {a1}); }
inline u8 Plane_LevelBombAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007C7750, game::exe::fn::weapons::BSP_Plane_LevelBombAttitudeGate, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
