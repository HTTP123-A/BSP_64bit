// xrenderce0d20_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0d20_lc3_calls.h"

namespace game::xrenderce0d20_lc3 {
namespace {
// CE0D20
s32 LogicalVertexBufferPool_StaticShutdown() {
    return exe::LogicalVertexBufferPool_Destroy(game::exe::var::render::vertexStreams);
}

// CE0D30
s32 LogicalIndexBufferPool_StaticShutdown() {
    return exe::LogicalIndexBufferPool_Destroy(game::exe::var::render::indexStreams);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_LogicalVertexBufferPool_StaticShutdown), "lanec_render", "LogicalVertexBufferPool_StaticShutdown", GAME_STDCALL(LogicalVertexBufferPool_StaticShutdown)},
    {EXE_ROW(fn::app::BSP_LogicalIndexBufferPool_StaticShutdown), "lanec_render", "LogicalIndexBufferPool_StaticShutdown", GAME_STDCALL(LogicalIndexBufferPool_StaticShutdown)},
};
const bool installed = install(rows);
}  // namespace
}
