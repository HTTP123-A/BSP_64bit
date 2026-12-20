// xweapons472990e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons472990e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons472990e {
namespace {
// 472990
void BulletVisualClassRegistry_ClearSingletonPointer(BulletVisualClassRegistry* self) {
    g_E18690 = 0;
    self->field_0 = kText_A;
}

// 4738C0
void* BulletVisualClassRegistry_Index(BulletVisualClassRegistry* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_4736C0(self, &local.field_8, self, child_4, &local);
        self = result->bulletVisualClassRegistry_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BulletVisualClassRegistry_ClearSingletonPointer), "auto_weapons", "BulletVisualClassRegistry_ClearSingletonPointer", GAME_MEMBER(BulletVisualClassRegistry_ClearSingletonPointer)},
    {EXE_ROW(fn::weapons::BSP_BulletVisualClassRegistry_Index), "auto_weapons", "BulletVisualClassRegistry_Index", GAME_MEMBER(BulletVisualClassRegistry_Index)},
};
extern "C" const x32::Fn k3a_004738C0 = GAME_MEMBER(BulletVisualClassRegistry_Index); extern "C" void k3_004738C0(x32::Cpu& c) { k3a_004738C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
