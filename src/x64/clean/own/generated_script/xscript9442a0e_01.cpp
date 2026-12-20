// xscript9442a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript9442a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript9442a0e {
namespace {
// 9442A0
void function_9442A0(Object_1* self) {
    auto* child_4 = self->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), self->field_8.address);
    for (;;) {
        auto* child_8 = self->field_8.get();
        checked::checkIteratorRange(self->field_4.address, addressOf(child_8));
        if (child_4 == child_8) return;
        checked::checkIterator(addressOf(child_4) < self->field_8.address);
        auto* child_C = child_4->field_C.get();
        if (child_C) {
            callVirtual(child_C, 0, {1});
            child_4->field_C.address = 0;
        }
        checked::checkIterator(addressOf(child_4) < self->field_8.address);
        child_4 = advance(child_4, 16);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_9442A0), "auto_script", "function_9442A0", GAME_MEMBER(function_9442A0)},
};
extern "C" const x32::Fn k3a_009442A0 = GAME_MEMBER(function_9442A0); extern "C" void k3_009442A0(x32::Cpu& c) { k3a_009442A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
