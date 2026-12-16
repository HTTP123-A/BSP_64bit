// xrenderce0cd0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0cd0_lc3_calls.h"

namespace game::xrenderce0cd0_lc3 {
namespace {
// CE0CD0
s32 MaterialPassPool_StaticShutdown() {
    return exe::MaterialPassPool_Destroy(game::exe::var::render::passes);
}

// CE0CE0
s32 VertexDeclarationPool_StaticShutdown() {
    return exe::VertexDeclarationPool_Destroy(game::exe::var::render::declarations);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MaterialPassPool_StaticShutdown), "lanec_render", "MaterialPassPool_StaticShutdown", GAME_STDCALL(MaterialPassPool_StaticShutdown)},
    {EXE_ROW(fn::render::BSP_VertexDeclarationPool_StaticShutdown), "lanec_render", "VertexDeclarationPool_StaticShutdown", GAME_STDCALL(VertexDeclarationPool_StaticShutdown)},
};
const bool installed = install(rows);
}  // namespace
}
