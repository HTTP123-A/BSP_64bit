#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5ec990_types.h"

namespace game::h5ec990 {
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_E19610 = global<s32>(0xE19610);
inline s32& g_E19614 = global<s32>(0xE19614);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 function_5662F0(Word self) { return callVia<s32>(k3_005662F0, 0x5662F0, self); }
inline MultiMenu* MultiModeSelector_SetMode(Word self) { return call<MultiMenu*>(0x5D5660, self); }
inline s32 MultiModeSelectorScreen_SetCustomMode(Word self, Word a1) { return callVia<s32>(k3_005EC4C0, 0x5EC4C0, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline s32 Session_SetModeHost(Word self) { return callVia<s32>(k3_00770E40, 0x770E40, self); }
}
}
