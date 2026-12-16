// xsceneaecf30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaecf30_calls.h"

namespace game::xsceneaecf30 {
namespace {
// AECF30
void function_AECF30(u32) {

}

// AED1A0
void TerrainBlock_EmptyThreeArgumentSlot(u32, u32, u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_AECF30), "lanec_scene", "function_AECF30", GAME_STDCALL(function_AECF30)},
    {EXE_ROW(fn::scene::TerrainBlock_EmptyThreeArgumentSlot), "lanec_scene", "TerrainBlock_EmptyThreeArgumentSlot", GAME_STDCALL(TerrainBlock_EmptyThreeArgumentSlot)},
};
const bool installed = install(rows);
}  // namespace
}
