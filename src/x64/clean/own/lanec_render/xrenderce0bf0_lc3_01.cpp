// xrenderce0bf0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0bf0_lc3_calls.h"

namespace game::xrenderce0bf0_lc3 {
namespace {
// CE0BF0
s32 NativeMaterialPool_DestroyStatic() {
    return exe::NativeMaterialPool_Destroy(game::exe::var::render::materials);
}

// CE0C00
s32 NativeMaterialParameterPool_DestroyStatic() {
    return exe::NativeMaterialParameterPool_Destroy(game::exe::var::render::parameters);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NativeMaterialPool_DestroyStatic), "lanec_render", "NativeMaterialPool_DestroyStatic", GAME_STDCALL(NativeMaterialPool_DestroyStatic)},
    {EXE_ROW(fn::render::BSP_NativeMaterialParameterPool_DestroyStatic), "lanec_render", "NativeMaterialParameterPool_DestroyStatic", GAME_STDCALL(NativeMaterialParameterPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
