// by hand: fix_menu, 15.12.2026; the judge: proven
#include "gui_record_2c_assign_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_gui_record_2c_assign {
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
    {EXE_ROW(fn::hud::BSP_GuiRecord2C_Assign), "menu_gui_record_2c_assign", "GuiRecord2C_Assign", GAME_MEMBER(GuiRecord2C_Assign)},
};
extern "C" const x32::Fn k3a_00AD0D00 = GAME_MEMBER(GuiRecord2C_Assign); extern "C" void k3_00AD0D00(x32::Cpu& c) { k3a_00AD0D00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
