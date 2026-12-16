// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h44c270_calls.h"

namespace game::h44c270 {
namespace {
// 44C270
s32 DialogCommandSetPanel_Write(DialogCommand* self, Object_2* object) {
    exe::DialogCommand_WriteBase(self, object);
    Object_3 local{};
    local.field_0 = 0;
    s32 value_C = self->field_C;
    if (value_C == 0) value_C = game::exe::var::data::noText;
    local.field_4 = value_C;
    callVirtual(object, 3, {0, kText_name, local.field_0, local.field_4});
    local.field_0 = 0;
    s32 value_14 = self->field_14;
    if (value_14 == 0) value_14 = game::exe::var::data::noText;
    local.field_4 = value_14;
    return callVirtual<s32>(object, 3, {0, kText_character, local.field_0, local.field_4});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::DialogCommandSetPanel_Write), "auto_menu", "DialogCommandSetPanel_Write", GAME_MEMBER(DialogCommandSetPanel_Write)},
};
const bool installed = install(rows);
}  // namespace
}
