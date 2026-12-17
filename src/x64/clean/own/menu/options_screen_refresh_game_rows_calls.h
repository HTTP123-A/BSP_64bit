#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "options_screen_refresh_game_rows_types.h"

namespace game::menu_options_screen_refresh_game_rows {
inline s32* const table_E089F4 = &global<s32>(game::exe::var::data::stateTexts);
inline s32* const table_E08A2C = &global<s32>(game::exe::var::data::data_E08A2C);
namespace exe {
inline ControlBindingScreen* STL_inst(Word self, Word a1) { return callVia<ControlBindingScreen*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 OptionsScreen_SetRowValueText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005F0800, game::exe::fn::hud::BSP_OptionsScreen_SetRowValueText, self, {a1, a2, a3, a4}); }
inline s32 ControlBindingScreen_SetSliderRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F3750, game::exe::fn::camera::BSP_ControlBindingScreen_SetSliderRow, self, edx_); }
inline s32 Settings_GetUnitLabelKey(Word self) { return callVia<s32>(k3_008D4260, game::exe::fn::other::BSP_Settings_GetUnitLabelKey, self); }
inline s32 Settings_GetLanguageLockitId(Word self) { return callVia<s32>(k3_008D48C0, game::exe::fn::other::BSP_Settings_GetLanguageLockitId, self); }
}
}
