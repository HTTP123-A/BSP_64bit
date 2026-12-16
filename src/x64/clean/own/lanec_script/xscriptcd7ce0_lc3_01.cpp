// xscriptcd7ce0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptcd7ce0_lc3_calls.h"

namespace game::xscriptcd7ce0_lc3 {
namespace {
// CD7CE0
s32 Static_RegisterLuaRegionCleanup() {
    return exe::function_BF6FF5(kFunction_Static_DestroyLuaRegion);
}

// CD7D10
s32 Static_InitializeNodePool() {
    exe::NativeNodePool_Construct(game::exe::var::scene::nodePool);
    return exe::function_BF6FF5(kFunction_Static_DestroyNodePool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::Static_RegisterLuaRegionCleanup), "lanec_script", "Static_RegisterLuaRegionCleanup", GAME_STDCALL(Static_RegisterLuaRegionCleanup)},
    {EXE_ROW(fn::script::Static_InitializeNodePool), "lanec_script", "Static_InitializeNodePool", GAME_STDCALL(Static_InitializeNodePool)},
};
const bool installed = install(rows);
}  // namespace
}
