// xships843320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships843320e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships843320e {
namespace {
// 843320
s32 function_843320(Object_1* self, s32 arg1) {
    checked::checkIndex<76>(advance(self, 0x790), 0);
    const s32 value = (arg1 - self->field_794) / 76;
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_843320), "auto_ships", "function_843320", GAME_MEMBER(function_843320)},
};
extern "C" const x32::Fn k3a_00843320 = GAME_MEMBER(function_843320); extern "C" void k3_00843320(x32::Cpu& c) { k3a_00843320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
