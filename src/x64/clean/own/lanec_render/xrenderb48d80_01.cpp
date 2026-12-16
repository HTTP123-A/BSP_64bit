// xrenderb48d80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb48d80_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb48d80 {
namespace {
// B48D80
s32 D3D9LogicalIndexStream_GetFlags(LogicalIndexStream* self) {
    return self->field_10;
}

// B48D90
s32 D3D9LogicalIndexStream_GetCount(LogicalIndexStream* self) {
    return self->indexCount;
}

// B48DA0
s32 D3D9LogicalIndexStream_GetFormat(LogicalIndexStream* self) {
    return self->format;
}

// B48DB0
s32 function_B48DB0(LogicalIndexStream* self) {
    return self->offset;
}

// B48DC0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_B48DC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x1C);
    { leaveTo(c, entry, edx); return; }
}

// B49470
void function_B49470() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9LogicalIndexStream_GetFlags), "lanec_render", "D3D9LogicalIndexStream_GetFlags", GAME_MEMBER(D3D9LogicalIndexStream_GetFlags)},
    {EXE_ROW(fn::render::D3D9LogicalIndexStream_GetCount), "lanec_render", "D3D9LogicalIndexStream_GetCount", GAME_MEMBER(D3D9LogicalIndexStream_GetCount)},
    {EXE_ROW(fn::render::D3D9LogicalIndexStream_GetFormat), "lanec_render", "D3D9LogicalIndexStream_GetFormat", GAME_MEMBER(D3D9LogicalIndexStream_GetFormat)},
    {EXE_ROW(fn::render::function_B48DB0), "lanec_render", "function_B48DB0", GAME_MEMBER(function_B48DB0)},
    {s32(game::exe::fn::render::BSP_D3D9LogicalIndexStream_GetBuffer), "lanec_render", "D3D9LogicalIndexStream_GetBuffer", enter_B48DC0},
    {EXE_ROW(fn::render::function_B49470), "lanec_render", "function_B49470", GAME_STDCALL(function_B49470)},
};
const bool installed = install(rows);
}  // namespace
}
