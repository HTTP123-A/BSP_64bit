// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_47bb70_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_function_47bb70 {
namespace {
// 47BB70
s32 function_47BB70(Object_1* object, s32 arg2) {
    return callVirtual<s32>(object, 2, {arg2});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_47BB70), "effects_function_47bb70", "function_47BB70", GAME_STDCALL(function_47BB70)},
};
extern "C" const x32::Fn k3a_0047BB70 = GAME_STDCALL(function_47BB70); extern "C" void k3_0047BB70(x32::Cpu& c) { k3a_0047BB70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
