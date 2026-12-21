// xmemory468cd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmemory468cd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout468cd0 {
namespace {
// BE3FD0
void AllocationStats_LogStartupReport(s32 extra, s32 arg1) {
    if (!g_109CEFC) return;
    exe::function_4254B0(extra, kText_x);
    if (arg1 != 0) exe::function_4254B0_2(arg1, kText_s, arg1);
    const s32 value_8 = g_109CEFC->field_8;
    const s32 value = value_8 + s32((value_8 >> 31) & 0x3FFu) >> 10;
    exe::function_4254B0_2(value, kText_Alloc_at_startup_8dK, value);
    callVirtual(g_109CEFC.get(), 2);
    const s32 result = callVirtual<s32>(g_109CEFC.get(), 2);
    const s32 value2 = result + s32((result >> 31) & 0x3FFu) >> 10;
    exe::function_4254B0_2(value2, kText_Phy_allocated_8dK, value2);
}

void enter_BE3FD0(Cpu& c) { enterPrivate(c, 0, [&] { return AllocationStats_LogStartupReport(incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_AllocationStats_LogStartupReport), "lanec_shared_memory", "AllocationStats_LogStartupReport", enter_BE3FD0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BE3FD0 = &::game::xlayout468cd0::enter_BE3FD0; extern "C" void k3_00BE3FD0(x32::Cpu& c) { k3a_00BE3FD0(c); }   // K3 direct target (batch 6: adapter of this module)
