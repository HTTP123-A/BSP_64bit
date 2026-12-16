// xsharedcd7c20_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7c20_lc3_calls.h"

namespace game::xsharedcd7c20_lc3 {
namespace {
// CD7C20
s32 PhysicalIndexBufferPool_StaticInitialize() {
    exe::PhysicalBufferPool_Construct(game::exe::var::render::indexBuffers);
    return exe::function_BF6FF5(kFunction_PhysicalIndexBufferPool_StaticShutdown);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::PhysicalIndexBufferPool_StaticInitialize), "lanec_shared", "PhysicalIndexBufferPool_StaticInitialize", GAME_STDCALL(PhysicalIndexBufferPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
