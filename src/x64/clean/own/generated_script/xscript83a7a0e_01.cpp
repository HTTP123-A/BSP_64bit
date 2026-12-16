// xscript83a7a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript83a7a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript83a7a0e {
namespace {
// 83A7A0
s32 function_83A7A0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNSettingsKeyedStrings(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// 83A7E0
s32 function_83A7E0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNSettingsRecords30(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 48 + arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_83A7A0), "auto_script", "function_83A7A0", GAME_MEMBER(function_83A7A0)},
    {EXE_ROW(fn::script::fn_83A7E0), "auto_script", "function_83A7E0", GAME_MEMBER(function_83A7E0)},
};
extern "C" const x32::Fn k3a_0083A7A0 = GAME_MEMBER(function_83A7A0); extern "C" void k3_0083A7A0(x32::Cpu& c) { k3a_0083A7A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0083A7E0 = GAME_MEMBER(function_83A7E0); extern "C" void k3_0083A7E0(x32::Cpu& c) { k3a_0083A7E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
