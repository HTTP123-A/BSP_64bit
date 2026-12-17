// by hand: fix_rest, 15.12.2026; the judge: proven
#include "function_93b300_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ships_function_93b300 {
namespace {
// 93B300
void function_93B300(s32 first, s32 end, u32, u32) {
    for (; first != end; first += 16) pointer<String>(first + 4)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_93B300), "ships_function_93b300", "function_93B300", GAME_REGISTERS(function_93B300)},
};
extern "C" const x32::Fn k3a_0093B300 = GAME_REGISTERS(function_93B300); extern "C" void k3_0093B300(x32::Cpu& c) { k3a_0093B300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
