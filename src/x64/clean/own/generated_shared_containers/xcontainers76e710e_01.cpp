// xcontainers76e710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers76e710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout76e710e {
namespace {
// 76EB40
Object_10* Pod10Range_UninitializedCopy(Object_9* self, Object_9* object, Object_10* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 10)) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 10);
    }
    return object2;
}

// 76F280
void SboStringRecord_Destroy(Object_21* self) {
    if (self->field_20 >= 16u) exe::free(self->field_C);
    self->field_20 = 15u;
    self->field_1C = 0;
    part<u8>(self->field_C, 0) = 0;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_76EB40), "auto_shared_containers", "Pod10Range_UninitializedCopy", GAME_REGISTERS(Pod10Range_UninitializedCopy)},
    {EXE_ROW(fn::network::fn_76F280), "auto_shared_containers", "SboStringRecord_Destroy", GAME_MEMBER(SboStringRecord_Destroy)},
};
extern "C" const x32::Fn k3a_0076F280 = GAME_MEMBER(SboStringRecord_Destroy); extern "C" void k3_0076F280(x32::Cpu& c) { k3a_0076F280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076EB40 = GAME_REGISTERS(Pod10Range_UninitializedCopy); extern "C" void k3_0076EB40(x32::Cpu& c) { k3a_0076EB40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
