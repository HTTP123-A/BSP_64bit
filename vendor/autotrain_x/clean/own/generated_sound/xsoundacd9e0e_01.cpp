// xsoundacd9e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsoundacd9e0e_calls.h"

namespace game::xsoundacd9e0e {
namespace {
// ACD9E0
GuiSound* GuiSound_Assign(GuiSound* self, Ref<Object_2>* to) {
    auto* child_0 = self->field_0.get();
    if (child_0 != (*to).get()) {
        const s32 global_CE221C = g_CE221C;
        if (!child_0) {
            child_0 = nullptr;
        }
        else {
            call(u32(global_CE221C), 0, {&child_0->field_4});
        }
        auto* to2 = (*to).get();
        auto* child_02 = self->field_0.get();
        if (child_02 != to2) {
            self->field_0.address = addressOf(to2);
            if (to2) call(u32(global_CE221C), 0, {&to2->field_4});
            if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
        }
        auto* child_03 = self->field_0.get();
        if (child_03) call(u32(global_CE221C), 0, {&child_03->field_4});
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

// ACDB30
GuiSound* GuiSound_ConstructDefault(GuiSound* self) {
    exe::UIContext_Construct(self, 14);
    self->field_0.address = addressOf(pointer<Object_2>(kTable_GuiSound));
    self->field_EC = 0;
    self->field_F0 = 0;
    self->field_F4 = 0;
    self->field_F8 = 0;
    self->field_FC = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    return self;
}

x32::Rep rows[] = {
    {0xACD9E0, "auto_sound", "GuiSound_Assign", GAME_REGISTERS(GuiSound_Assign)},
    {0xACDB30, "auto_sound", "GuiSound_ConstructDefault", GAME_MEMBER(GuiSound_ConstructDefault)},
};
const bool installed = install(rows);
}  // namespace
}
