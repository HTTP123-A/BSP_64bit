// xoceanb96e70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanb96e70_calls.h"

namespace game::xoceanb96e70 {
namespace {
// B96E70
void ocean_default_slot5() {

}

// B96E80
void ocean_default_slot6() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::ocean_default_slot5), "lanec_ocean", "ocean_default_slot5", GAME_STDCALL(ocean_default_slot5)},
    {EXE_ROW(fn::ocean::ocean_default_slot6), "lanec_ocean", "ocean_default_slot6", GAME_STDCALL(ocean_default_slot6)},
};
const bool installed = install(rows);
}  // namespace
}
