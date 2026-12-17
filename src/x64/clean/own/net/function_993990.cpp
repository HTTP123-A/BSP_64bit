// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_993990_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_function_993990 {
namespace {
// 993990
void function_993990(s32 value, s32 extra, u32, u32) {
    s32 value2 = value + 12;
    for (; value != extra; value += 80) {
        as<String>(pointer<void>(value2 - 4))->destroy();
        value2 += 80;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_993990), "net_function_993990", "function_993990", GAME_REGISTERS(function_993990)},
};
extern "C" const x32::Fn k3a_00993990 = GAME_REGISTERS(function_993990); extern "C" void k3_00993990(x32::Cpu& c) { k3a_00993990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
