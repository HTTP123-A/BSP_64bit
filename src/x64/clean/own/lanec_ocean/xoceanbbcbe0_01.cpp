// xoceanbbcbe0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanbbcbe0_calls.h"

namespace game::xoceanbbcbe0 {
namespace {
// BBCBE0
void ShoreWaveTextureSource_IgnoreColor(u32) {

}

// BBCBF0
void ShoreWaveTextureSource_IgnoreScale(u32) {

}

// BBCE50
s32 TaggedLeaf_ReadDword0008(TaggedLeaf* self) {
    return self->field_8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::ShoreWaveTextureSource_IgnoreColor), "lanec_ocean", "ShoreWaveTextureSource_IgnoreColor", GAME_STDCALL(ShoreWaveTextureSource_IgnoreColor)},
    {EXE_ROW(fn::ocean::ShoreWaveTextureSource_IgnoreScale), "lanec_ocean", "ShoreWaveTextureSource_IgnoreScale", GAME_STDCALL(ShoreWaveTextureSource_IgnoreScale)},
    {EXE_ROW(fn::ocean::TaggedLeaf_ReadDword0008), "lanec_ocean", "TaggedLeaf_ReadDword0008", GAME_MEMBER(TaggedLeaf_ReadDword0008)},
};
const bool installed = install(rows);
}  // namespace
}
