#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "x_live_system_pump_signin_ui_types.h"

namespace game::net_x_live_system_pump_signin_ui {
inline Ref<Localization>& g_F8BC4C = owners::translator<Ref<Localization>>();
namespace exe {
inline s32 XLiveSystem_ResetUiSlots(Word self) { return callVia<s32>(k3_00A3E700, game::exe::fn::network::BSP_XLiveSystem_ResetUiSlots, self); }
inline s32 XLiveSystem_BuildStoragePath(Word self) { return callVia<s32>(k3_00A3ED10, game::exe::fn::network::BSP_XLiveSystem_BuildStoragePath, self); }
inline s32 XenonSystemManager_ResetSignInState(Word self) { return callVia<s32>(k3_00A40020, game::exe::fn::other::BSP_XenonSystemManager_ResetSignInState, self); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 XUserGetSigninInfo(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D560, game::exe::fn::other::XUserGetSigninInfo, 0, {a1, a2, a3}); }
inline s32 XShowSigninUI(Word a1, Word a2) { return callVia<s32>(k3_00A4D5BA, game::exe::fn::other::XShowSigninUI, 0, {a1, a2}); }
inline s32 XShowMessageBoxUI(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<s32>(k3_00A4D5C0, game::exe::fn::other::XShowMessageBoxUI, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9FAD0, game::exe::fn::mission::translate, self, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, game::exe::fn::other::BSP_WideString_Destruct, self); }
}
}
