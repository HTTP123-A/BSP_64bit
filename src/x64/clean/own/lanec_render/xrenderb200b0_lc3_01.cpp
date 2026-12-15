// xrenderb200b0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb200b0_lc3_calls.h"

namespace game::xrenderb200b0_lc3 {
namespace {
// B200B0
s32 D3D9Renderer_GetSettingsShaderCeiling(D3D9Renderer* self) {
    return self->field_1B48;
}

// B200C0
void D3D9Renderer_SelectShaderModelNoOp(u32) {

}

x32::Rep rows[] = {
    {0xB200B0, "lanec_render", "D3D9Renderer_GetSettingsShaderCeiling", GAME_MEMBER(D3D9Renderer_GetSettingsShaderCeiling)},
    {0xB200C0, "lanec_render", "D3D9Renderer_SelectShaderModelNoOp", GAME_STDCALL(D3D9Renderer_SelectShaderModelNoOp)},
};
const bool installed = install(rows);
}  // namespace
}
