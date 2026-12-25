// xships64d8d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships64d8d0e_types.h"

namespace game::xships64d8d0e {
constexpr u32 kTable_HudSubmarineScreen = game::exe::vtable::HudSubmarineScreen;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(game::exe::var::view);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, game::exe::fn::shared::fn_AA85B0, self, {a1}); }
inline s32 RenderService_SetSightBlur(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B0CF80, game::exe::fn::render::BSP_RenderService_SetSightBlur, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_12* GameSettings_GetSingleton(Word self) { return callVia<Object_12*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 CameraMover_SetTargetAndMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_00432E60, game::exe::fn::ai::BSP_CameraMover_SetTargetAndMode, self, {a1, a2}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline Object_15* InputManager_GetSingleton(Word self) { return callVia<Object_15*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return callVia<s32>(k3_0051E730, game::exe::fn::weaponGroups::aimBinoculars, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00521370, game::exe::fn::other::BSP_Direction_ToPitchYaw, self, edx_, {a1}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return callVia<s32>(k3_005470C0, game::exe::fn::weaponGroups::release, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00549260, game::exe::fn::weaponGroups::bind, self, {a1, a2}); }
inline BSP* ShipCaptainCamera_Construct(Word self) { return callVia<BSP*>(k3_0064B650, game::exe::fn::ships::BSP_ShipCaptainCamera_Construct, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
