// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h5f4c90_calls.h"

namespace game::h5f4c90 {
namespace {
// 5F4C90
// to polish: 3 places without a name
void OptionsScreen_RefreshGameRows(OptionsScreen* self) {
    auto* settings = &self->field_D8;
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, exe::Settings_GetLanguageLockitId(settings));
    exe::OptionsScreen_SetRowValueText(self, 0, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, exe::Settings_GetUnitLabelKey(settings));
    exe::OptionsScreen_SetRowValueText(self, 1, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_E1]);
    exe::OptionsScreen_SetRowValueText(self, 2, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E08A2C[self->field_E4]);
    exe::OptionsScreen_SetRowValueText(self, 3, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_E8]);
    exe::OptionsScreen_SetRowValueText(self, 4, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(&string, table_E089F4[self->field_154]);
    exe::OptionsScreen_SetRowValueText(self, 5, &string, 0, 0);
    string.destroy();
    const float x_158 = self->field_158;
    exe::ControlBindingScreen_SetSliderRow(exe::STL_inst(self->list, 6), s32((x_158 + x_158) * 1e+01f + 0.5f));
    exe::NativeString_Assign(&string, table_E089F4[self->field_122]);
    exe::OptionsScreen_SetRowValueText(self, 7, &string, 0, 0);
    string.destroy();
    exe::NativeString_Assign(advance(&string, 8), table_E089F4[self->field_18A]);
    exe::OptionsScreen_SetRowValueText(self, 8, advance(&string, 8), 0, 0);
    advance(&string, 8)->destroy();
}

x32::Rep rows[] = {
    {0x5F4C90, "auto_menu", "OptionsScreen_RefreshGameRows", GAME_MEMBER(OptionsScreen_RefreshGameRows)},
};
const bool installed = install(rows);
}  // namespace
}
