// xrenderb3ccf0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3ccf0_calls.h"

namespace game::xrenderb3ccf0 {
namespace {
// B3CCF0
void* NativeTaggedB3_address_10(D3D9Surface* self) {
    return &self->field_10;
}

// B3CD00
s32 NativeTaggedB3_ReadDword18(D3D9Surface* self) {
    return self->field_18;
}

// B3CD10
s32 D3D9Surface_GetWidth(D3D9Surface* self) {
    return self->field_1C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::NativeTaggedB3_address_10), "lanec_render", "NativeTaggedB3_address_10", GAME_MEMBER(NativeTaggedB3_address_10)},
    {EXE_ROW(fn::render::NativeTaggedB3_ReadDword18), "lanec_render", "NativeTaggedB3_ReadDword18", GAME_MEMBER(NativeTaggedB3_ReadDword18)},
    {EXE_ROW(fn::render::D3D9Surface_GetWidth), "lanec_render", "D3D9Surface_GetWidth", GAME_MEMBER(D3D9Surface_GetWidth)},
};
const bool installed = install(rows);
}  // namespace
}
