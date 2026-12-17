// xmenu5cd1a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5cd1a0e_types.h"

namespace game::xmenu5cd1a0e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_HudMovieCameraDebugScreen = game::exe::var::rdata::rdata_CF1968;   // table of functions
constexpr u32 kTable_HudMovieCameraDebugScreen_ = game::exe::var::rdata::rdata_CF1950;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<UnitInstance>& g_E188D8 = global<Ref<UnitInstance>>(game::exe::var::playerObject);
inline u8& g_E19894 = global<u8>(game::exe::var::data::locked);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
inline Ref<Object_32>& g_F8A2FC = global<Ref<Object_32>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 RenderService_SetValue224(Word self, Word a1) { return callVia<s32>(k3_00B0D0B0, game::exe::fn::render::BSP_RenderService_SetValue224, self, {a1}); }
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, game::exe::fn::other::BSP_RandomThreads_Seed, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_13* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_13*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, game::exe::fn::other::BSP_CutscenePlayer_Destruct, self); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, game::exe::fn::menu::copyWide, self, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 GuiScreens_ParkWidgets(Word a1, Word a2) { return callVia<s32>(k3_004D6480, game::exe::fn::mission::hidePanels, 0, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_5CB4D0(Word self, Word a1) { return callVia<s32>(k3_005CB4D0, game::exe::fn::other::fn_5CB4D0, self, {a1}); }
inline Object_13* function_5CB520(Word self) { return callVia<Object_13*>(k3_005CB520, game::exe::fn::other::fn_5CB520, self); }
inline Object_13* function_5CB540(Word self) { return callVia<Object_13*>(k3_005CB540, game::exe::fn::other::fn_5CB540, self); }
inline s32 function_5CB560(Word self, Word a1) { return callVia<s32>(k3_005CB560, game::exe::fn::other::fn_5CB560, self, {a1}); }
inline s32 function_5CB690(Word self) { return callVia<s32>(k3_005CB690, game::exe::fn::other::fn_5CB690, self); }
inline s32 HudMovieScreen_EnsureCamera(Word self) { return callVia<s32>(k3_005CC170, game::exe::fn::movieCamera::make, self); }
inline Object_25* function_5CC2E0() { return callVia<Object_25*>(k3_005CC2E0, game::exe::fn::other::fn_5CC2E0, 0); }
inline Object_24* function_5CC330() { return callVia<Object_24*>(k3_005CC330, game::exe::fn::other::fn_5CC330, 0); }
inline s32 HudMovieScreen_EngageMovieInterface(Word self, Word a1) { return callVia<s32>(k3_005CD1A0, game::exe::fn::movieCamera::follow, self, {a1}); }
inline s32 function_5CD710(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005CD710, game::exe::fn::other::fn_5CD710, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5CE2C0(Word self, Word a1) { return callVia<s32>(k3_005CE2C0, game::exe::fn::menu::fn_5CE2C0, self, {a1}); }
inline s32 function_5CE340(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005CE340, game::exe::fn::other::fn_5CE340, self, {a1, a2, a3, a4, a5}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, game::exe::fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
