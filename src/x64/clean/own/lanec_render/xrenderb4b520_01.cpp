// xrenderb4b520_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb4b520_calls.h"

namespace game::xrenderb4b520 {
namespace {
// B4B520
void PhysicalVertexBuffer_NoOpSlot10() {

}

// B4B800
s32 PhysicalIndexBuffer_GetCapacity(D3D9IndexBuffer* self) {
    return self->field_18;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::PhysicalVertexBuffer_NoOpSlot10), "lanec_render", "PhysicalVertexBuffer_NoOpSlot10", GAME_STDCALL(PhysicalVertexBuffer_NoOpSlot10)},
    {EXE_ROW(fn::render::PhysicalIndexBuffer_GetCapacity), "lanec_render", "PhysicalIndexBuffer_GetCapacity", GAME_MEMBER(PhysicalIndexBuffer_GetCapacity)},
};
const bool installed = install(rows);
}  // namespace
}
