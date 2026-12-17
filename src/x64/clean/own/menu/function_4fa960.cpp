// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_4fa960_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_function_4fa960 {
namespace {
// 4FA960
// the record at the place field_4, which is kept as a number with a point
s32 function_4FA960(Object_1* self) { return s32(u32(s64(self->field_4)) * 108u) + self->field_14; }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_4FA960), "menu_function_4fa960", "function_4FA960", GAME_MEMBER(function_4FA960)},
};
extern "C" const x32::Fn k3a_004FA960 = GAME_MEMBER(function_4FA960); extern "C" void k3_004FA960(x32::Cpu& c) { k3a_004FA960(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
