// xsound5b9eb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b9eb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b9eb0e {
namespace {
// 5B9EB0
bool function_5B9EB0(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x15555555)) exe::function_5B9C60();
    const s32 result = exe::function_5B62D0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 12;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_5B9EB0), "auto_sound", "function_5B9EB0", GAME_MEMBER(function_5B9EB0)},
};
extern "C" const x32::Fn k3a_005B9EB0 = GAME_MEMBER(function_5B9EB0); extern "C" void k3_005B9EB0(x32::Cpu& c) { k3a_005B9EB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
