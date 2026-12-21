// xstrings656670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xstrings656670e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout656670e {
namespace {
// 67D6B0
void WideString_AssignZ(WideString* self, u16* to) {
    const s32 value = addressOf(to + 1);
    auto* p = to;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) {
            exe::STL_WString_AssignN(self, to, s32(addressOf(p2)) - value >> 1);
            return;
        }
        p = p2;
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_WideString_AssignZ_0067d6b0), "auto_shared_strings", "WideString_AssignZ", GAME_MEMBER(WideString_AssignZ)},
};
extern "C" const x32::Fn k3a_0067D6B0 = GAME_MEMBER(WideString_AssignZ); extern "C" void k3_0067D6B0(x32::Cpu& c) { k3a_0067D6B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
