// xrenderb1c210_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb1c210_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb1c210 {
namespace {
// B1C210
void RenderEntries_RotatePointers(RenderEntries* self, s32 extra, RenderEntries* renderEntries, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    const s32 value2 = s32(addressOf(renderEntries) - addressOf(self)) >> 2;
    s32 value3{};
    if (value == 0) {
        value3 = value2;
    }
    else {
        s32 value4 = value2;
        value3 = value;
        for (;;) {
            const s32 value5 = value4 % value3;
            if (value5 == 0) break;
            value4 = value3;
            value3 = value5;
        }
    }
    if (value3 < value2 && value3 > 0) {
        auto* renderEntries2 = self + value3;
        RenderEntries* renderEntries3{};
        s32 value6{};
        do {
            const s32 value_0 = renderEntries2->field_0;
            auto* renderEntries4 = renderEntries2 + value;
            if (renderEntries4 == renderEntries) renderEntries4 = self;
            if (renderEntries4 == renderEntries2) {
                renderEntries4 = renderEntries2;
            }
            else {
                auto* renderEntries5 = renderEntries2;
                for (;;) {
                    renderEntries5->field_0 = renderEntries4->field_0;
                    value6 = s32(addressOf(renderEntries) - addressOf(renderEntries4)) >> 2;
                    renderEntries3 = value >= value6 ? self + value - value6 : renderEntries4 + value;
                    if (renderEntries3 == renderEntries2) break;
                    renderEntries5 = renderEntries4;
                    renderEntries4 = renderEntries3;
                }
            }
            --value3;
            --renderEntries2;
            renderEntries4->field_0 = value_0;
        } while (value3 > 0);
    }
}

// B1CA50
InstanceBinding* InstanceBinding_AssignRetained(InstanceBinding* self, Ref<Object_3>* to) {
    auto* to2 = (*to).get();
    auto* child_0 = self->field_0.get();
    if (child_0 != to2) {
        self->field_0.address = addressOf(to2);
        hold(to2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderEntries_RotatePointers), "lanec_render", "RenderEntries_RotatePointers", GAME_REGISTERS(RenderEntries_RotatePointers)},
    {EXE_ROW(fn::render::InstanceBinding_AssignRetained), "lanec_render", "InstanceBinding_AssignRetained", GAME_REGISTERS(InstanceBinding_AssignRetained)},
};
extern "C" const x32::Fn k3a_00B1C210 = GAME_REGISTERS(RenderEntries_RotatePointers); extern "C" void k3_00B1C210(x32::Cpu& c) { k3a_00B1C210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
