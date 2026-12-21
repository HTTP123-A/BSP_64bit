// xnetwork42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42dfd0 {
namespace {
// A4D452
s32 function_A4D452(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_78), 0, {arg1, arg2, arg3});
}

// A4D458
s32 function_A4D458(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_71), 0, {arg1, arg2, arg3});
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A4D452), "lanec_network", "function_A4D452", GAME_STDCALL(function_A4D452)},
    {EXE_ROW(fn::network::fn_A4D458), "lanec_network", "function_A4D458", GAME_STDCALL(function_A4D458)},
};
const bool installed = install(rows);
}  // namespace
}
