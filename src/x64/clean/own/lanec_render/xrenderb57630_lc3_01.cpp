// xrenderb57630_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb57630_lc3_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb57630_lc3 {
namespace {
// B57630
// to polish: 2 places without a name
ShaderStateDefinition* ShaderStateDefinition_CopyConstruct(ShaderStateDefinition* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    self->field_C = at<s32>(string, 12);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderStateDefinition_CopyConstruct), "lanec_render", "ShaderStateDefinition_CopyConstruct", GAME_MEMBER(ShaderStateDefinition_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00B57630 = GAME_MEMBER(ShaderStateDefinition_CopyConstruct); extern "C" void k3_00B57630(x32::Cpu& c) { k3a_00B57630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
