// xscenecd8460_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd8460_lc3_calls.h"

namespace game::xscenecd8460_lc3 {
namespace {
// CD8460
s32 GroupPool_InitializeStatic() {
    exe::GroupPool_Construct(0x10902F4u);
    return exe::function_BF6FF5(kFunction_GroupPool_DestroyStatic);
}

x32::Rep rows[] = {
    {0xCD8460, "lanec_scene", "GroupPool_InitializeStatic", GAME_STDCALL(GroupPool_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
