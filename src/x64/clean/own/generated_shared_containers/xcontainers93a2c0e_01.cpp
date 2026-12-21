// xcontainers93a2c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers93a2c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout93a2c0e {
namespace {
// 98E340
Object_13* ByteStringIterator_Construct(Object_13* self, u32 arg1, Object_14* object) {
    self->field_0.address = 0;
    if (object && arg1 != 0u) {
        const u32 value_18 = object->field_18;
        auto* child_0 = &object->field_4;
        auto* object2 = value_18 < 16u ? child_0 : child_0->field_0.get();
        if (addressOf(object2) <= arg1 && value_18 >= 16u) child_0 = child_0->field_0.get();
    }
    self->field_0.address = addressOf(object);
    self->field_4 = arg1;
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_98E340), "auto_shared_containers", "ByteStringIterator_Construct", GAME_MEMBER(ByteStringIterator_Construct)},
};
extern "C" const x32::Fn k3a_0098E340 = GAME_MEMBER(ByteStringIterator_Construct); extern "C" void k3_0098E340(x32::Cpu& c) { k3a_0098E340(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
