// by hand: like, 15.12.2026; the judge: proven
#include "function_421470_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::mission_function_421470 {
namespace {
// 421470
void function_421470(s32 value, s32 extra, u32, u32) {
    s32 value2 = value + 8;
    for (; value != extra; value += 20) {
        as<String>(pointer<void>(value2 - 4))->destroy();
        value2 += 20;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_421470), "mission_function_421470", "function_421470", GAME_REGISTERS(function_421470)},
};
extern "C" const x32::Fn k3a_00421470 = GAME_REGISTERS(function_421470); extern "C" void k3_00421470(x32::Cpu& c) { k3a_00421470(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
