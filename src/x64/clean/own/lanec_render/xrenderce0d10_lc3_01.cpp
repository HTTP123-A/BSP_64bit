// xrenderce0d10_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0d10_lc3_calls.h"

namespace game::xrenderce0d10_lc3 {
namespace {
// CE0D10
s32 PhysicalVertexBufferPool_StaticShutdown() {
    return exe::PhysicalBufferPool_Destroy(game::exe::var::render::vertexBuffers);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_PhysicalVertexBufferPool_StaticShutdown), "lanec_render", "PhysicalVertexBufferPool_StaticShutdown", GAME_STDCALL(PhysicalVertexBufferPool_StaticShutdown)},
};
const bool installed = install(rows);
}  // namespace
}
