// xmath778590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmath778590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout778590e {
namespace {
// 7789D0
float Math_ClampedAcos(float x) {
    if (x > 1.0f) return 0.0f;
    if (!(-1.0f > x)) return std::acos(x);
    return 3.1415927f;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_7789D0), "auto_shared_math", "Math_ClampedAcos", GAME_STDCALL(Math_ClampedAcos)},
};
extern "C" const x32::Fn k3a_007789D0 = GAME_STDCALL(Math_ClampedAcos); extern "C" void k3_007789D0(x32::Cpu& c) { k3a_007789D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
