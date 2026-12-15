// xrenderb57630_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb57630_lc3_calls.h"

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
    {0xB57630, "lanec_render", "ShaderStateDefinition_CopyConstruct", GAME_MEMBER(ShaderStateDefinition_CopyConstruct)},
};
const bool installed = install(rows);
}  // namespace
}
