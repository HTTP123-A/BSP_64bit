#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "settings_restore_selected_user_controls_types.h"

namespace game::menu_settings_restore_selected_user_controls {
inline Ref<Object_5>& g_E188A8 = owners::game<Ref<Object_5>>();
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XUserReadProfileSettings(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A4D4A0, game::exe::fn::other::XUserReadProfileSettings, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_3* operator_new(Word a1) { return call<Object_3*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
