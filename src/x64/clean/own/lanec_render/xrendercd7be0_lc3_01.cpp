// xrendercd7be0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7be0_lc3_calls.h"

namespace game::xrendercd7be0_lc3 {
namespace {
// CD7BE0
s32 VertexDeclarationPool_StaticInitialize() {
    exe::VertexDeclarationPool_Construct(game::exe::var::render::declarations);
    return exe::function_BF6FF5(kFunction_VertexDeclarationPool_StaticShutdown);
}

// CD7C00
s32 HardwareVertexLayoutPool_StaticInitialize() {
    exe::HardwareVertexLayoutPool_Construct(game::exe::var::render::declaredLayouts);
    return exe::function_BF6FF5(kFunction_HardwareVertexLayoutPool_StaticShutdown);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::VertexDeclarationPool_StaticInitialize), "lanec_render", "VertexDeclarationPool_StaticInitialize", GAME_STDCALL(VertexDeclarationPool_StaticInitialize)},
    {EXE_ROW(fn::render::HardwareVertexLayoutPool_StaticInitialize), "lanec_render", "HardwareVertexLayoutPool_StaticInitialize", GAME_STDCALL(HardwareVertexLayoutPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
