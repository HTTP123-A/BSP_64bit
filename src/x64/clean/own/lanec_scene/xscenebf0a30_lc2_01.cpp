// xscenebf0a30_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf0a30_lc2_calls.h"

namespace game::xscenebf0a30_lc2 {
namespace {
// BF0A30
bool CsvTable_SaveStub(u32) {
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::CsvTable_SaveStub), "lanec_scene", "CsvTable_SaveStub", GAME_STDCALL(CsvTable_SaveStub)},
};
const bool installed = install(rows);
}  // namespace
}
