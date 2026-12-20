// xweapons4181a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons4181a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons4181a0e {
namespace {
// 4181A0
s32 function_4181A0(Object_1* self, s32 arg1) {
    checked::checkIndex<12>(self, arg1);
    return self->field_4 + arg1 * 12;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::fn_4181A0), "auto_weapons", "function_4181A0", GAME_MEMBER(function_4181A0)},
};
extern "C" const x32::Fn k3a_004181A0 = GAME_MEMBER(function_4181A0); extern "C" void k3_004181A0(x32::Cpu& c) { k3a_004181A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
