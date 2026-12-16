// by hand: fix_network, 15.12.2026; the judge: proven
#include "h7d7a80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7d7a80 {
namespace {
// 7D7A80
u8 function_7D7A80(Object_1* self) {
    return self->field_94;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_7D7A80), "auto_mixed", "function_7D7A80", GAME_MEMBER(function_7D7A80)},
};
extern "C" const x32::Fn k3a_007D7A80 = GAME_MEMBER(function_7D7A80); extern "C" void k3_007D7A80(x32::Cpu& c) { k3a_007D7A80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
