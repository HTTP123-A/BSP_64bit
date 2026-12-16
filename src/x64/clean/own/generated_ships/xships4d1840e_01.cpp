// xships4d1840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4d1840e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4d1840e {
namespace {
// 4D1840
bool function_4D1840(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_4CF5B0();
    const s32 result = exe::function_4B8960(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_4D1840), "auto_ships", "function_4D1840", GAME_MEMBER(function_4D1840)},
};
extern "C" const x32::Fn k3a_004D1840 = GAME_MEMBER(function_4D1840); extern "C" void k3_004D1840(x32::Cpu& c) { k3a_004D1840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
