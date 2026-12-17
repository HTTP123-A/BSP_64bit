// by hand: fix_menu, 15.12.2026; the judge: proven
#include "dialog_command_set_panel_write_calls.h"

namespace game::menu_dialog_command_set_panel_write {
namespace {
// 44C270
s32 DialogCommandSetPanel_Write(DialogCommand* self, Object_2* object) {
    exe::DialogCommand_WriteBase(self, object);
    Object_3 local{};
    local.field_0 = 0;
    s32 value_C = self->field_C;
    if (value_C == 0) value_C = game::exe::var::data::noText;
    local.field_4 = value_C;
    callVirtual(object, 3, {0, game::exe::var::text::name, local.field_0, local.field_4});
    local.field_0 = 0;
    s32 value_14 = self->field_14;
    if (value_14 == 0) value_14 = game::exe::var::data::noText;
    local.field_4 = value_14;
    return callVirtual<s32>(object, 3, {0, game::exe::var::text::character, local.field_0, local.field_4});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::DialogCommandSetPanel_Write), "menu_dialog_command_set_panel_write", "DialogCommandSetPanel_Write", GAME_MEMBER(DialogCommandSetPanel_Write)},
};
const bool installed = install(rows);
}  // namespace
}
