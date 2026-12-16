// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h44c7c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_PanelSequenceSlot_Assign), "auto_menu", "PanelSequenceSlot_Assign", GAME_MEMBER(PanelSequenceSlot_Assign)},
};
extern "C" const x32::Fn k3a_0044C7C0 = GAME_MEMBER(PanelSequenceSlot_Assign); extern "C" void k3_0044C7C0(x32::Cpu& c) { k3a_0044C7C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
