// xrendercd7cc0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7cc0_lc3_calls.h"

namespace game::xrendercd7cc0_lc3 {
namespace {
// CD7CC0
s32 ShaderStateListPool_StaticInitialize() {
    exe::ShaderStateListPool_Construct(game::exe::var::render::stateLists);
    return exe::function_BF6FF5(kFunction_ShaderStateListPool_StaticShutdown);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::ShaderStateListPool_StaticInitialize), "lanec_render", "ShaderStateListPool_StaticInitialize", GAME_STDCALL(ShaderStateListPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
