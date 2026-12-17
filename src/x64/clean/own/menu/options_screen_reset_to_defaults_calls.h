#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "options_screen_reset_to_defaults_types.h"

namespace game::menu_options_screen_reset_to_defaults {
inline s32& g_F88A38 = global<s32>(game::exe::var::data::data_F88A38);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D43A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4D43A, game::exe::fn::menu::fn_A4D43A, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_BF9DAA(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF9DAA, 0, {a1, a2, a3, a4, a5}); }
}
}
