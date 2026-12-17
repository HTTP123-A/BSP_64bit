// xmenu651800f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu651800f_types.h"

namespace game::xmenu651800f {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_20>& g_E198C4 = global<Ref<Object_20>>(game::exe::var::view);
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 InputAction_Reset(Word self) { return callVia<s32>(k3_00A91E20, game::exe::fn::camera::BSP_InputAction_Reset, self); }
inline s32 RenderService_SetSightBlur(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B0CF80, game::exe::fn::render::BSP_RenderService_SetSightBlur, self, {a1, a2}); }
inline s32 RenderService_InvalidateListenerRoot(Word self) { return callVia<s32>(k3_00B0D180, game::exe::fn::ship::updateSubmarine, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline Object_15* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Object_15*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 SubmarineCamera_SelectMode(Word self, Word a1) { return callVia<s32>(k3_0042CB70, game::exe::fn::ships::BSP_SubmarineCamera_SelectMode, self, {a1}); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline SessionMessage161* SessionMessage7B_Construct(Word self, Word a1) { return callVia<SessionMessage161*>(k3_00464710, game::exe::fn::network::BSP_SessionMessage7B_Construct, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline InputAction* InputManager_GetSingleton(Word self) { return callVia<InputAction*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, game::exe::fn::session::setUnitView, self, {a1, a2}); }
inline s32 HudBinoculars_StepInputAxes(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_0051EAA0, game::exe::fn::camera::BSP_HudBinoculars_StepInputAxes, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline bool InputAction_IsReleasedPositive(Word self, Word a1) { return callVia<bool>(k3_00534E90, game::exe::fn::camera::BSP_InputAction_IsReleasedPositive, self, {a1}); }
inline s32 HudWeaponGroupScreen_StepGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00548410, game::exe::fn::weaponGroups::stepGroup, self, {a1, a2}); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return callVia<s32>(k3_005484F0, game::exe::fn::weaponGroups::update, self); }
inline SessionMessage161* SessionMessage161_Construct(Word self, Word a1) { return callVia<SessionMessage161*>(k3_00650310, game::exe::fn::network::BSP_SessionMessage161_Construct, self, {a1}); }
inline s32 HudUnitView_UpdateLensEffect(Word self, Word a1) { return callVia<s32>(k3_006515B0, game::exe::fn::hud::BSP_HudUnitView_UpdateLensEffect, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 UnitInstance_IssueOrder(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00816A40, game::exe::fn::other::BSP_UnitInstance_IssueOrder, self, {a1, a2, a3}); }
inline bool Submarine_IsAboveDeckGunDepth(Word self) { return callVia<bool>(k3_008527A0, game::exe::fn::submarine::deckGunCanFire, self); }
inline bool Submarine_IsShallowEnoughToEngage(Word self) { return callVia<bool>(k3_008527E0, game::exe::fn::submarine::tubesCanFire, self); }
inline u8 Entity_IsAboveDepthChargeDepth(Word self) { return callVia<u8>(k3_00852820, game::exe::fn::entity::isAtTorpedoDepth, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_17>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_17>*>(k3_008685E0, game::exe::fn::effect::startAtPlace, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline bool ship_spectate_last_catapulted(Word self) { return callVia<bool>(k3_009539E0, game::exe::fn::ships::ship_spectate_last_catapulted_009539e0, self); }
}
}
