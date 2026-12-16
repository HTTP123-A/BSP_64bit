// xrenderb5b850_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb5b850_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb5b850 {
namespace {
// B5B850
s32 ShaderConstant_GetFirstDimension(ShaderConstant* self) {
    return self->field_C;
}

// B5B860
s32 ShaderConstant_GetArrayCount(ShaderConstant* self) {
    return self->field_10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderConstant_GetFirstDimension), "lanec_render", "ShaderConstant_GetFirstDimension", GAME_MEMBER(ShaderConstant_GetFirstDimension)},
    {EXE_ROW(fn::render::BSP_ShaderConstant_GetArrayCount), "lanec_render", "ShaderConstant_GetArrayCount", GAME_MEMBER(ShaderConstant_GetArrayCount)},
};
extern "C" const x32::Fn k3a_00B5B850 = GAME_MEMBER(ShaderConstant_GetFirstDimension); extern "C" void k3_00B5B850(x32::Cpu& c) { k3a_00B5B850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5B860 = GAME_MEMBER(ShaderConstant_GetArrayCount); extern "C" void k3_00B5B860(x32::Cpu& c) { k3a_00B5B860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
