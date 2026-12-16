// xrendercd78d0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd78d0_lc3_calls.h"

namespace game::xrendercd78d0_lc3 {
namespace {
// CD78D0
s32 NativeMaterialPool_InitializeStatic() {
    exe::NativeMaterialPool_Construct(game::exe::var::render::materials);
    return exe::function_BF6FF5(kFunction_NativeMaterialPool_DestroyStatic);
}

// CD78F0
s32 NativeMaterialParameterPool_InitializeStatic() {
    exe::NativeMaterialParameterPool_Construct(game::exe::var::render::parameters);
    return exe::function_BF6FF5(kFunction_NativeMaterialParameterPool_DestroyStatic);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::NativeMaterialPool_InitializeStatic), "lanec_render", "NativeMaterialPool_InitializeStatic", GAME_STDCALL(NativeMaterialPool_InitializeStatic)},
    {EXE_ROW(fn::render::NativeMaterialParameterPool_InitializeStatic), "lanec_render", "NativeMaterialParameterPool_InitializeStatic", GAME_STDCALL(NativeMaterialParameterPool_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
