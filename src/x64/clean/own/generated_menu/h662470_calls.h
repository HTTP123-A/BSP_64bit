#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h662470_types.h"

namespace game::h662470 {
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 HudCounters_RestoreHiddenA5(Word self) { return call<s32>(0x529060, self); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, 0x529A30, self); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, 0x54E610, self); }
inline s32 HudPanel_SetVisible3(Word self, Word a1) { return call<s32>(0x5BCA30, self, {a1}); }
inline s32 HudSupportManager_ClearLoadoutIcons(Word self) { return callVia<s32>(k3_0065ABB0, 0x65ABB0, self); }
inline s32 SupportManager_PlayCloseSound(Word self) { return call<s32>(0x65FAA0, self); }
inline s32 HudSupportManagerScreen_LayoutScrollRows(Word self) { return callVia<s32>(k3_006619E0, 0x6619E0, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
}
}
