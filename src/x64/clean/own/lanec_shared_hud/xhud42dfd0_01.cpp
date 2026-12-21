// xhud42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xhud42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42dfd0 {
namespace {
// 65EFA0
void HudSupportManagerScreen_SyncWeaponCursor(HudSupportManagerScreen* self) {
    auto* child_4 = self->field_414.field_4.get();
    auto* object = &self->field_414;
    Object_23 local{};
    local.field_0.address = self->selectedNode->field_8->field_174;
    Object_24 local2{};
    auto* find = exe::STL_Tree_Find(object, &local2, &local);
    if (find->field_4.get() == child_4) {
        auto* child_2E8 = self->field_2E8.get();
        auto* child_2E82 = (*child_2E8).get();
        self->field_2A0 = child_2E82->field_8;
        return;
    }
    auto* child_0 = object->field_4->field_0.get();
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        local2.field_4.address = object->field_4.address;
        if (child_0 == local2.field_4.get()) return;
        if (child_0->field_C == self->selectedNode->field_8->field_174) break;
        exe::function_57F5F0(&local);
        child_0 = local.field_4.get();
    }
    if (child_0->field_10 >= 3) {
        self->field_330 = child_0->field_10 - 3;
        self->field_32C = 3;
    }
    else {
        self->field_330 = 0;
        self->field_32C = child_0->field_10;
    }
    auto* child_02 = (*self->field_2E8.get()).get();
    local.field_0.address = 0;
    for (;;) {
        if (s32(local.field_0.address) >= child_0->field_10) {
            self->field_2A0 = child_02->field_8;
            return;
        }
        child_02 = child_02->field_0.get();
        local.field_0.address = addressOf(advance(local.field_0.get(), 1));
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::HudSupportManagerScreen_SyncWeaponCursor), "lanec_shared_hud", "HudSupportManagerScreen_SyncWeaponCursor", GAME_MEMBER(HudSupportManagerScreen_SyncWeaponCursor)},
};
const bool installed = install(rows);
}  // namespace
}
