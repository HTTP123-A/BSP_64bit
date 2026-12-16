// xsceneaed1b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaed1b0_calls.h"

namespace game::xsceneaed1b0 {
namespace {
// AED1B0
void function_AED1B0(u32, u32, u32) {

}

// AED1C0
void TerrainBlock_EmptyThreeArgumentSlot(u32, u32, u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_AED1B0), "lanec_scene", "function_AED1B0", GAME_STDCALL(function_AED1B0)},
    {EXE_ROW(fn::scene::TerrainBlock_EmptyThreeArgumentSlot_AED1C0), "lanec_scene", "TerrainBlock_EmptyThreeArgumentSlot", GAME_STDCALL(TerrainBlock_EmptyThreeArgumentSlot)},
};
const bool installed = install(rows);
}  // namespace
}
