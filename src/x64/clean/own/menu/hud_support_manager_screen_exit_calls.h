#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_support_manager_screen_exit_types.h"

namespace game::menu_hud_support_manager_screen_exit {
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 HudCounters_RestoreHiddenA5(Word self) { return callVia<s32>(k3_00529060, game::exe::fn::hud::BSP_HudCounters_RestoreHiddenA5, self); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, game::exe::fn::hud::BSP_HudCounters_Relayout, self); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline s32 HudPanel_SetVisible3(Word self, Word a1) { return callVia<s32>(k3_005BCA30, game::exe::fn::hud::BSP_HudPanel_SetVisible3, self, {a1}); }
inline s32 HudSupportManager_ClearLoadoutIcons(Word self) { return callVia<s32>(k3_0065ABB0, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, self); }
inline s32 SupportManager_PlayCloseSound(Word self) { return callVia<s32>(k3_0065FAA0, game::exe::fn::sound::BSP_SupportManager_PlayCloseSound, self); }
inline s32 HudSupportManagerScreen_LayoutScrollRows(Word self) { return callVia<s32>(k3_006619E0, game::exe::fn::hud::BSP_HudSupportManagerScreen_LayoutScrollRows, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
}
}
