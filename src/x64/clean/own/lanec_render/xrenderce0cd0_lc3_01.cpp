// xrenderce0cd0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0cd0_lc3_calls.h"

namespace game::xrenderce0cd0_lc3 {
namespace {
// CE0CD0
s32 MaterialPassPool_StaticShutdown() {
    return exe::MaterialPassPool_Destroy(0x108FBF8u);
}

// CE0CE0
s32 VertexDeclarationPool_StaticShutdown() {
    return exe::VertexDeclarationPool_Destroy(0x108FD38u);
}

x32::Rep rows[] = {
    {0xCE0CD0, "lanec_render", "MaterialPassPool_StaticShutdown", GAME_STDCALL(MaterialPassPool_StaticShutdown)},
    {0xCE0CE0, "lanec_render", "VertexDeclarationPool_StaticShutdown", GAME_STDCALL(VertexDeclarationPool_StaticShutdown)},
};
const bool installed = install(rows);
}  // namespace
}
