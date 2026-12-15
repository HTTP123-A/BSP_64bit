// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h44c7c0_calls.h"

namespace game::h44c7c0 {
namespace {
// 44C7C0
PanelSequenceSlot* PanelSequenceSlot_Assign(PanelSequenceSlot* self, Object_3* object) {
    auto* string = as<String>(advance(object, 4));
    auto* string2 = &self->field_4;
    self->active00 = object->field_0;
    string2->assign(*string);
    auto* string3 = &object->field_C;
    auto* string4 = &self->field_C;
    string4->assign(*string3);
    return self;
}

x32::Rep rows[] = {
    {0x44C7C0, "auto_menu", "PanelSequenceSlot_Assign", GAME_MEMBER(PanelSequenceSlot_Assign)},
};
const bool installed = install(rows);
}  // namespace
}
