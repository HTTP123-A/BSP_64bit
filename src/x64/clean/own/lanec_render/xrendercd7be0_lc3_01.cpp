// xrendercd7be0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7be0_lc3_calls.h"

namespace game::xrendercd7be0_lc3 {
namespace {
// CD7BE0
s32 VertexDeclarationPool_StaticInitialize() {
    exe::VertexDeclarationPool_Construct(0x108FD38u);
    return exe::function_BF6FF5(kFunction_VertexDeclarationPool_StaticShutdown);
}

// CD7C00
s32 HardwareVertexLayoutPool_StaticInitialize() {
    exe::HardwareVertexLayoutPool_Construct(0x108FD70u);
    return exe::function_BF6FF5(kFunction_HardwareVertexLayoutPool_StaticShutdown);
}

x32::Rep rows[] = {
    {0xCD7BE0, "lanec_render", "VertexDeclarationPool_StaticInitialize", GAME_STDCALL(VertexDeclarationPool_StaticInitialize)},
    {0xCD7C00, "lanec_render", "HardwareVertexLayoutPool_StaticInitialize", GAME_STDCALL(HardwareVertexLayoutPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
