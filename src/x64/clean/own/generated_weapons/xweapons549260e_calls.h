// xweapons549260e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons549260e_types.h"

namespace game::xweapons549260e {
inline float& g_E0B698 = global<float>(0xE0B698);
inline float& g_E0B69C = global<float>(0xE0B69C);
inline float& g_E0B6A0 = global<float>(0xE0B6A0);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_35>& g_E198C4 = global<Ref<Object_35>>(0xE198C4);
namespace exe {
inline BombViewCamera* operator_new(Word a1) { return call<BombViewCamera*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline s32 ObserverRef_Set(Word self, Word a1) { return callVia<s32>(k3_0042ECA0, 0x42ECA0, self, {a1}); }
inline s32 TorpedoViewCamera_SetTarget(Word self, Word a1) { return call<s32>(0x42FEE0, self, {a1}); }
inline s32 BombViewCamera_SetTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_004307F0, 0x4307F0, self, {a1, a2}); }
inline s32 CameraMover_SetTargetAndMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_00432E60, 0x432E60, self, {a1, a2}); }
inline BSP* TorpedoViewCamera_Construct(Word self) { return call<BSP*>(0x435120, self); }
inline BSP* BombViewCamera_Construct(Word self) { return callVia<BSP*>(k3_00435280, 0x435280, self); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline Object_9* InputManager_GetSingleton(Word self) { return call<Object_9*>(0x4BEC00, self); }
inline u8 InputAction_WasPressedThisFrame(Word a1) { return call<u8>(0x4C43C0, 0, {a1}); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return call<s32>(0x51E730, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return call<s32>(0x51E8E0, self); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return call<s32>(0x5470C0, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return call<s32>(0x549260, self, {a1, a2}); }
inline s32 PlaneBombFireMessageC4_Construct(Word self) { return call<s32>(0x605270, self); }
inline s32 Math_DirectionAngleDeltas(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegisters<s32>(0x605630, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 PlaneHudScreen_ApplyViewMode(Word self) { return call<s32>(0x608280, self); }
inline BSP* ShipCaptainCamera_Construct(Word self) { return callVia<BSP*>(k3_0064B650, 0x64B650, self); }
inline s32 function_654EB0(Word self) { return call<s32>(0x654EB0, self); }
inline s32 function_6582D0(Word self) { return call<s32>(0x6582D0, self); }
inline s32 function_664450(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x664450, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665340(Word self, Word a1) { return call<s32>(0x665340, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, 0x7B9140, self, {a1}); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, 0x7B9320, self, {a1}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return call<bool>(0x7B93F0, self, {a1}); }
inline bool WeaponController_HasRocketKind33(Word self, Word a1) { return call<bool>(0x7B9400, self, {a1}); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return call<bool>(0x7B94F0, self, {a1}); }
inline bool WeaponController_HasParatrooperOrdnance(Word self, Word a1) { return call<bool>(0x7B9500, self, {a1}); }
inline s32 WeaponController_FirstBombClass(Word self) { return callVia<s32>(k3_007B9510, 0x7B9510, self); }
inline bool Unit_CanReleaseOrdnance(Word self) { return callVia<bool>(k3_007BB110, 0x7BB110, self); }
inline s32 Plane_PublishSlotByteDF0(Word self, Word a1) { return callVia<s32>(k3_007BB150, 0x7BB150, self, {a1}); }
inline bool Plane_BombReleaseAttitudeGate(Word self) { return callVia<bool>(k3_007BC7A0, 0x7BC7A0, self); }
inline s32 Plane_OrdnanceReleasePointWorld(Word self, Word a1) { return callVia<s32>(k3_007BCCF0, 0x7BCCF0, self, {a1}); }
inline s32 Plane_PredictBombImpactPoint(Word self, Word a1) { return callVia<s32>(k3_007C21D0, 0x7C21D0, self, {a1}); }
inline s32 Plane_PredictRocketImpactPoint(Word self, Word a1) { return callVia<s32>(k3_007C2450, 0x7C2450, self, {a1}); }
inline bool Plane_InParatrooperDropAltitude(Word self) { return callVia<bool>(k3_007C4D90, 0x7C4D90, self); }
inline u8 Plane_DiveDropAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007C7600, 0x7C7600, self, {a1}); }
inline u8 Plane_LevelBombAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007C7750, 0x7C7750, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
