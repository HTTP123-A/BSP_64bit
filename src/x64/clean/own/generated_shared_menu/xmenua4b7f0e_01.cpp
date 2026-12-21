// xmenua4b7f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4b7f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayouta4b7f0e {
namespace {
// AA83F0
Object_25* GuiWidget_DestroyMarkedChildren(Object_23* self) {
    auto* child_4 = self->field_64.field_4.get();
    auto* object = &self->field_64;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        auto* child_42 = object->field_4.get();
        if (child_0 == child_42) return child_4;
        auto* child_8 = child_0->field_8.get();
        child_0 = child_0->field_0.get();
        if (child_8->field_76 == 0) {
            child_4 = exe::function_AA83F0(child_8);
        }
        else {
            child_4 = callVirtual<Object_25*>(child_8, 1, {1});
        }
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_AA83F0), "auto_shared_menu", "GuiWidget_DestroyMarkedChildren", GAME_MEMBER(GuiWidget_DestroyMarkedChildren)},
};
extern "C" const x32::Fn k3a_00AA83F0 = GAME_MEMBER(GuiWidget_DestroyMarkedChildren); extern "C" void k3_00AA83F0(x32::Cpu& c) { k3a_00AA83F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
