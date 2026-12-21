// xlua859c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xlua859c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout859c60e {
namespace {
// 8869F0
void variant_set_int(Object_5* self, s32 arg1) {
    exe::variant_clear(self);
    self->field_4 = 0;
    self->field_8 = float(arg1);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::variant_set_int_008869f0), "auto_shared_lua", "variant_set_int", GAME_MEMBER(variant_set_int)},
};
extern "C" const x32::Fn k3a_008869F0 = GAME_MEMBER(variant_set_int); extern "C" void k3_008869F0(x32::Cpu& c) { k3a_008869F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
