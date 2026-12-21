// xnetwork6e8320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6e8320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout6e8320 {
namespace {
// A4D416
s32 function_A4D416(s32 arg1) {
    return call<s32>(imported(kImport_xlive_5254), 0, {arg1});
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A4D416), "lanec_network", "function_A4D416", GAME_STDCALL(function_A4D416)},
};
const bool installed = install(rows);
}  // namespace
}
