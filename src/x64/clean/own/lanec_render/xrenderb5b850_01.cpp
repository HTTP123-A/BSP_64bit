// xrenderb5b850_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb5b850_calls.h"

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
    {0xB5B850, "lanec_render", "ShaderConstant_GetFirstDimension", GAME_MEMBER(ShaderConstant_GetFirstDimension)},
    {0xB5B860, "lanec_render", "ShaderConstant_GetArrayCount", GAME_MEMBER(ShaderConstant_GetArrayCount)},
};
const bool installed = install(rows);
}  // namespace
}
