// by hand: fix_menu, 15.12.2026; the judge: proven
#include "had0d00_calls.h"

namespace game::had0d00 {
namespace {
// AD0D00
GuiRecord2C* GuiRecord2C_Assign(GuiRecord2C* self, Object_3* object) {
    auto* string = as<String>(advance(object, 4));
    auto* string2 = &self->field_4;
    self->field_0 = object->field_0;
    string2->assign(*string);
    auto* object2 = &object->field_1C;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object2->field_0;
    self->field_20 = object2->field_4;
    self->field_24 = object2->field_8;
    self->field_28 = object2->field_C;
    return self;
}

x32::Rep rows[] = {
    {0xAD0D00, "auto_menu", "GuiRecord2C_Assign", GAME_MEMBER(GuiRecord2C_Assign)},
};
const bool installed = install(rows);
}  // namespace
}
