// xrenderb3cd20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3cd20_calls.h"

namespace game::xrenderb3cd20 {
namespace {
// B3CD20
s32 D3D9Surface_GetHeight(D3D9Surface* self) {
    return self->field_20;
}

// B3CD30
s32 D3D9Surface_GetSampleCount(D3D9Surface* self) {
    return self->field_24;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9Surface_GetHeight), "lanec_render", "D3D9Surface_GetHeight", GAME_MEMBER(D3D9Surface_GetHeight)},
    {EXE_ROW(fn::render::D3D9Surface_GetSampleCount), "lanec_render", "D3D9Surface_GetSampleCount", GAME_MEMBER(D3D9Surface_GetSampleCount)},
};
const bool installed = install(rows);
}  // namespace
}
