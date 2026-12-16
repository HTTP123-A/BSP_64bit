// xsharedce0b20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0b20_lc4_calls.h"

namespace game::xsharedce0b20_lc4 {
namespace {
// CE0B20
s32 function_CE0B20() {
    return exe::GuiSoundPool_Destroy(game::exe::var::data::data_F8C0EC);
}

// CE0B30
s32 function_CE0B30() {
    return exe::GuiClipBoxPool_Destroy(game::exe::var::data::data_F8C13C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0B20), "lanec_shared", "function_CE0B20", GAME_STDCALL(function_CE0B20)},
    {EXE_ROW(fn::shared::fn_CE0B30), "lanec_shared", "function_CE0B30", GAME_STDCALL(function_CE0B30)},
};
const bool installed = install(rows);
}  // namespace
}
