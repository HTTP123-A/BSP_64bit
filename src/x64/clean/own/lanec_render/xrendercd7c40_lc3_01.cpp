// xrendercd7c40_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7c40_lc3_calls.h"

namespace game::xrendercd7c40_lc3 {
namespace {
// CD7C40
s32 PhysicalVertexBufferPool_StaticInitialize() {
    exe::PhysicalBufferPool_Construct(game::exe::var::render::vertexBuffers);
    return exe::function_BF6FF5(kFunction_PhysicalVertexBufferPool_StaticShutdown);
}

// CD7C60
s32 LogicalVertexBufferPool_StaticInitialize() {
    exe::LogicalVertexBufferPool_Construct(game::exe::var::render::vertexStreams);
    return exe::function_BF6FF5(kFunction_LogicalVertexBufferPool_StaticShutdown);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::PhysicalVertexBufferPool_StaticInitialize), "lanec_render", "PhysicalVertexBufferPool_StaticInitialize", GAME_STDCALL(PhysicalVertexBufferPool_StaticInitialize)},
    {EXE_ROW(fn::render::LogicalVertexBufferPool_StaticInitialize), "lanec_render", "LogicalVertexBufferPool_StaticInitialize", GAME_STDCALL(LogicalVertexBufferPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
