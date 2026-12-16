// xships4f1740e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4f1740e_calls.h"

namespace game::xships4f1740e {
namespace {
// 4F1740
s32 SensorCategory_Unclassified() {
    return 6;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SensorCategory_Unclassified), "auto_ships", "SensorCategory_Unclassified", GAME_STDCALL(SensorCategory_Unclassified)},
};
const bool installed = install(rows);
}  // namespace
}
