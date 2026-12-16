// xsharedcd8a80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8a80_lc4_calls.h"

namespace game::xsharedcd8a80_lc4 {
namespace {
// CD8A80
s32 function_CD8A80() {
    exe::NativeString_Resize(&g_109CEF4, 13, 1);
    auto* characters = g_109CEF4.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_filelog__txt), u32(g_109CEF4.length + 1));
    return exe::function_BF6FF5(kFunction_CE1050);
}

// CD8AC0
s32 function_CD8AC0() {
    exe::function_BF7CD1(game::exe::var::data::data_109D018, 28, 100, kFunction_STL_StringAt4_InitEmpty, kFunction_LegacySboString_Destroy);
    return exe::function_BF6FF5(kFunction_CE1080);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8A80), "lanec_shared", "function_CD8A80", GAME_STDCALL(function_CD8A80)},
    {EXE_ROW(fn::shared::function_CD8AC0), "lanec_shared", "function_CD8AC0", GAME_STDCALL(function_CD8AC0)},
};
const bool installed = install(rows);
}  // namespace
}
