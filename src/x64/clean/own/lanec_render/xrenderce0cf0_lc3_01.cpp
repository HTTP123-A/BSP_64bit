// xrenderce0cf0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0cf0_lc3_calls.h"

namespace game::xrenderce0cf0_lc3 {
namespace {
// CE0CF0
s32 HardwareVertexLayoutPool_StaticShutdown() {
    return exe::HardwareVertexLayoutPool_Destroy(game::exe::var::render::declaredLayouts);
}

// CE0D00
s32 PhysicalIndexBufferPool_StaticShutdown() {
    return exe::PhysicalBufferPool_Destroy(game::exe::var::render::indexBuffers);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_HardwareVertexLayoutPool_StaticShutdown), "lanec_render", "HardwareVertexLayoutPool_StaticShutdown", GAME_STDCALL(HardwareVertexLayoutPool_StaticShutdown)},
    {EXE_ROW(fn::app::BSP_PhysicalIndexBufferPool_StaticShutdown), "lanec_render", "PhysicalIndexBufferPool_StaticShutdown", GAME_STDCALL(PhysicalIndexBufferPool_StaticShutdown)},
};
const bool installed = install(rows);
}  // namespace
}
