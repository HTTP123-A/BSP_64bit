// by hand: fix_menu, 15.12.2026; the judge: proven
#include "gui_named_value_array_resize_calls.h"

namespace game::menu_gui_named_value_array_resize {
namespace {
// AB4850
void GuiNamedValueArray_Resize(GuiNamedValueArray* self, s32 size) {
    if (size > self->capacity) exe::GuiNamedValueArray_Reserve(self, size);
    const s32 size2 = self->size;
    if (size2 < size) {
        s32 value = size2 * 12;
        s32 value2 = size - size2;
        for (;;) {
            Object_2* object = pointer<Object_2>(self->data + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (size < self->size) {
        --self->size;
        String* string = pointer<String>(self->data + self->size * 12);
        string->destroy();
    }
    self->size = size;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiNamedValueArray_Resize), "menu_gui_named_value_array_resize", "GuiNamedValueArray_Resize", GAME_MEMBER(GuiNamedValueArray_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
