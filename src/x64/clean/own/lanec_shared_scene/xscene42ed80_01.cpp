// xscene42ed80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene42ed80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42ed80 {
namespace {
// B7BDF0
void DirectionalLight_SetShadowOwner(DirectionalLight* self, Object_11* owner) {
    auto* child_174 = self->field_174.get();
    if (child_174 != owner) {
        self->field_174.address = addressOf(owner);
        hold(owner);
        if (child_174 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_174->field_4}) == 0) callVirtual(child_174, 0);
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DirectionalLight_SetShadowOwner), "lanec_shared_scene", "DirectionalLight_SetShadowOwner", GAME_MEMBER(DirectionalLight_SetShadowOwner)},
};
extern "C" const x32::Fn k3a_00B7BDF0 = GAME_MEMBER(DirectionalLight_SetShadowOwner); extern "C" void k3_00B7BDF0(x32::Cpu& c) { k3a_00B7BDF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
