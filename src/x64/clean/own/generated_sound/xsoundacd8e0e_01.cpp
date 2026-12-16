// xsoundacd8e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsoundacd8e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsoundacd8e0e {
namespace {
// ACD8E0
GuiSoundRefPtr* GuiSoundRefPtr_CopyAssign(GuiSoundRefPtr* self, Ref<Object_2>* to) {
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

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_GuiSoundRefPtr_CopyAssign_00acd8e0), "auto_sound", "GuiSoundRefPtr_CopyAssign", GAME_REGISTERS(GuiSoundRefPtr_CopyAssign)},
};
extern "C" const x32::Fn k3a_00ACD8E0 = GAME_REGISTERS(GuiSoundRefPtr_CopyAssign); extern "C" void k3_00ACD8E0(x32::Cpu& c) { k3a_00ACD8E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
