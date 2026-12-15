// xrenderb1d0b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb1d0b0_calls.h"

namespace game::xrenderb1d0b0 {
namespace {
// B1D0B0
void RenderBatchSingleton_Destruct(RenderBatchSingleton* self) {
    self->field_0 = kTable_RenderLabelLock;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F8D43C = 0;
    self->field_0 = kText_A;
}

// B1D0E0
RenderLabelLock* function_B1D0E0(RenderLabelLock* self, u32 arg1) {
    self->field_0 = kTable_RenderLabelLock;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F8D43C = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B1FE10
void function_B1FE10(u32) {

}

// B1FE30
void function_B1FE30(u32) {

}

// B1FE40
void D3D9Renderer_BeginStructuredRoot() {

}

// B1FE50
u8 Renderer_GetSecondaryStreamRegistrationByte(D3D9Renderer* self) {
    return self->field_19AC;
}

// B1FF10
void function_B1FF10(u32, u32) {

}

// B1FF40
float function_B1FF40() {
    return 1.0f;
}

// B20210
void D3D9Renderer_CommandHookNoOp(u32) {

}

// B215B0
void function_B215B0(u32) {

}

// B215C0
void function_B215C0(u32) {

}

x32::Rep rows[] = {
    {0xB1D0B0, "lanec_render", "RenderBatchSingleton_Destruct", GAME_MEMBER(RenderBatchSingleton_Destruct)},
    {0xB1D0E0, "lanec_render", "function_B1D0E0", GAME_MEMBER(function_B1D0E0)},
    {0xB1FE10, "lanec_render", "function_B1FE10", GAME_STDCALL(function_B1FE10)},
    {0xB1FE30, "lanec_render", "function_B1FE30", GAME_STDCALL(function_B1FE30)},
    {0xB1FE40, "lanec_render", "D3D9Renderer_BeginStructuredRoot", GAME_STDCALL(D3D9Renderer_BeginStructuredRoot)},
    {0xB1FE50, "lanec_render", "Renderer_GetSecondaryStreamRegistrationByte", GAME_MEMBER(Renderer_GetSecondaryStreamRegistrationByte)},
    {0xB1FF10, "lanec_render", "function_B1FF10", GAME_STDCALL(function_B1FF10)},
    {0xB1FF40, "lanec_render", "function_B1FF40", GAME_STDCALL(function_B1FF40)},
    {0xB20210, "lanec_render", "D3D9Renderer_CommandHookNoOp", GAME_STDCALL(D3D9Renderer_CommandHookNoOp)},
    {0xB215B0, "lanec_render", "function_B215B0", GAME_STDCALL(function_B215B0)},
    {0xB215C0, "lanec_render", "function_B215C0", GAME_STDCALL(function_B215C0)},
};
const bool installed = install(rows);
}  // namespace
}
