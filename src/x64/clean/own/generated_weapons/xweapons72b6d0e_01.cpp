// xweapons72b6d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons72b6d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons72b6d0e {
namespace {
// 72B6D0
void NativeVector14_Resize(GunBarrelTable* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NativeVector14_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 20;
        s32 value2 = arg1 - value_4;
        for (;;) {
            auto* object = as<Object_2>(advance(self->field_0.get(), value));
            if (object) {
                object->field_0 = kTable_GunBarrelTable;
                object->field_C = 0;
                object->field_10 = 0;
            }
            value += 20;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* child_0 = self->field_0.get();
        const s32 value4 = self->field_4 * 5;
        call(u32(*child_0[value4].get()), child_0 + value4, {0});
    }
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::gun::resizeModes), "auto_weapons", "NativeVector14_Resize", GAME_MEMBER(NativeVector14_Resize)},
};
extern "C" const x32::Fn k3a_0072B6D0 = GAME_MEMBER(NativeVector14_Resize); extern "C" void k3_0072B6D0(x32::Cpu& c) { k3a_0072B6D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
