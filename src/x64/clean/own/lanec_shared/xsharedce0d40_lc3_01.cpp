// xsharedce0d40_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0d40_lc3_calls.h"

namespace game::xsharedce0d40_lc3 {
namespace {
// CE0D40
s32 Static_DestroyHardwareLayoutPool() {
    return exe::HardwareVertexLayoutPool_Destroy(0x108FE9Cu);
}

// CE0D50
s32 ShaderStateListPool_StaticShutdown() {
    return exe::ShaderStateListPool_Destroy(0x108FEE4u);
}

x32::Rep rows[] = {
    {0xCE0D40, "lanec_shared", "Static_DestroyHardwareLayoutPool", GAME_STDCALL(Static_DestroyHardwareLayoutPool)},
    {0xCE0D50, "lanec_shared", "ShaderStateListPool_StaticShutdown", GAME_STDCALL(ShaderStateListPool_StaticShutdown)},
};
const bool installed = install(rows);
}  // namespace
}
