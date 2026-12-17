// by hand: fix_rest, 15.12.2026; the judge: proven
#include "function_7480a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes_function_7480a0 {
namespace {
// 7480A0
void function_7480A0(s32 first, s32 end, u32, u32) {
    for (; first != end; first += 20) pointer<String>(first + 8)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::fn_7480A0), "planes_function_7480a0", "function_7480A0", GAME_REGISTERS(function_7480A0)},
};
extern "C" const x32::Fn k3a_007480A0 = GAME_REGISTERS(function_7480A0); extern "C" void k3_007480A0(x32::Cpu& c) { k3a_007480A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
