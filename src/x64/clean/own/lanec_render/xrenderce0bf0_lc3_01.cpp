// xrenderce0bf0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0bf0_lc3_calls.h"

namespace game::xrenderce0bf0_lc3 {
namespace {
// CE0BF0
s32 NativeMaterialPool_DestroyStatic() {
    return exe::NativeMaterialPool_Destroy(0xF8D3ACu);
}

// CE0C00
s32 NativeMaterialParameterPool_DestroyStatic() {
    return exe::NativeMaterialParameterPool_Destroy(0xF8D3E4u);
}

x32::Rep rows[] = {
    {0xCE0BF0, "lanec_render", "NativeMaterialPool_DestroyStatic", GAME_STDCALL(NativeMaterialPool_DestroyStatic)},
    {0xCE0C00, "lanec_render", "NativeMaterialParameterPool_DestroyStatic", GAME_STDCALL(NativeMaterialParameterPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
