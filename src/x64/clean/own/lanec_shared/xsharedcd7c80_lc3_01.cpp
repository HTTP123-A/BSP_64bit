// xsharedcd7c80_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7c80_lc3_calls.h"

namespace game::xsharedcd7c80_lc3 {
namespace {
// CD7C80
s32 LogicalIndexBufferPool_StaticInitialize() {
    exe::LogicalIndexBufferPool_Construct(0x108FE50u);
    return exe::function_BF6FF5(kFunction_LogicalIndexBufferPool_StaticShutdown);
}

// CD7CA0
s32 Static_InitializeHardwareLayoutPool() {
    exe::HardwareVertexLayoutPool_Initialize(0x108FE9Cu);
    return exe::function_BF6FF5(kFunction_Static_DestroyHardwareLayoutPool);
}

x32::Rep rows[] = {
    {0xCD7C80, "lanec_shared", "LogicalIndexBufferPool_StaticInitialize", GAME_STDCALL(LogicalIndexBufferPool_StaticInitialize)},
    {0xCD7CA0, "lanec_shared", "Static_InitializeHardwareLayoutPool", GAME_STDCALL(Static_InitializeHardwareLayoutPool)},
};
const bool installed = install(rows);
}  // namespace
}
