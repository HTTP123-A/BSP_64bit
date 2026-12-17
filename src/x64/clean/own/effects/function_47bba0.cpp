// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_47bba0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_function_47bba0 {
namespace {
// 47BBA0
s32 function_47BBA0(Object_1* object) {
    return callVirtual<s32>(object, 2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_47BBA0), "effects_function_47bba0", "function_47BBA0", GAME_STDCALL(function_47BBA0)},
};
extern "C" const x32::Fn k3a_0047BBA0 = GAME_STDCALL(function_47BBA0); extern "C" void k3_0047BBA0(x32::Cpu& c) { k3a_0047BBA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
