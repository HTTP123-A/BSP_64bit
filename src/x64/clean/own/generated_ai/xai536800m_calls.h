// xai536800m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai536800m_types.h"

namespace game::xai536800m {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_HudFormationScreen = game::exe::var::rdata::rdata_CED6FC;   // table of functions
constexpr u32 kTable_HudFormationScreen_ = game::exe::var::rdata::rdata_CED6F8;   // table of functions
constexpr u32 kTable_HudFormationScreen__ = game::exe::var::rdata::rdata_CED6E0;   // table of functions
constexpr u32 kTable_HudFormationScreen___ = game::exe::var::rdata::rdata_CED6CC;   // table of functions
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
namespace exe {
inline Object_10* GuiListbox_ClearRows(Word self) { return callVia<Object_10*>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_10* memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 CameraMover_OrbitTargetFromYaw(Word self, Word a1) { return callVia<s32>(k3_0042C940, game::exe::fn::weaponGroups::turnCamera, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
template <class... A> s32 HudFormationScreen_HideAllWidgets(Word self, A... a) { return callVia<s32>(k3_00533A30, game::exe::fn::ai::BSP_HudFormationScreen_HideAllWidgets, self, {Word(a)...}); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline s32 function_5356E0(Word self, Word a1) { return callVia<s32>(k3_005356E0, game::exe::fn::other::fn_5356E0, self, {a1}); }
inline s32 function_538360(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00538360, game::exe::fn::other::fn_538360, self, {a1, a2, a3, a4, a5}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 Simple3dScene_Destruct(Word self) { return callVia<s32>(k3_0093CC80, game::exe::fn::other::BSP_Simple3dScene_Destruct, self); }
}
}
