// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h864fd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h864fd0 {
namespace {
// 864FD0
u8 function_864FD0(Object_1* self, s32 arg1) {
    return exe::UnitGunneryVisibility_Test(self->unitGunneryVisibility_68, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::canSeeTargetCall), "auto_ai", "function_864FD0", GAME_MEMBER(function_864FD0)},
};
extern "C" const x32::Fn k3a_00864FD0 = GAME_MEMBER(function_864FD0); extern "C" void k3_00864FD0(x32::Cpu& c) { k3a_00864FD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
