// xscript839ce0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript839ce0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript839ce0e {
namespace {
// 839CE0
void function_839CE0(SettingsRecord30* settingsRecord30, SettingsRecord30* settingsRecord302, s32 arg3) {
    for (; settingsRecord30 != settingsRecord302; settingsRecord30 += 12) exe::SettingsRecord30_Assign(settingsRecord30, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_839CE0), "auto_script", "function_839CE0", GAME_CDECL(function_839CE0)},
};
extern "C" const x32::Fn k3a_00839CE0 = GAME_CDECL(function_839CE0); extern "C" void k3_00839CE0(x32::Cpu& c) { k3a_00839CE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
