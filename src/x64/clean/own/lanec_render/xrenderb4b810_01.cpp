// xrenderb4b810_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb4b810_calls.h"

namespace game::xrenderb4b810 {
namespace {
// B4B9B0
s32 PhysicalVertexBuffer_GetCapacity(D3D9VertexBuffer* self) {
    return self->field_18;
}

// B4EC40
void PostEffectOwner_NoOpSlot0C() {

}

// B4FFD0
void function_B4FFD0() {

}

// B50020
Object_6* vector4_add(BSP* self, Object_6* output, Object_7* right) {
    output->field_0 = right->field_0 + self->model;
    output->field_4 = right->field_4 + self->order;
    output->field_8 = right->field_8 + self->field_8;
    output->field_C = right->field_C + self->particles;
    return output;
}

// B51000
s32 LuminanceOwner_LockReadbackSurface(LuminanceOwner* self) {
    auto* child_248 = self->field_248.get();
    auto* d3D9Renderer = g_F8D394.get();
    exe::D3D9Renderer_GetRenderTargetData(d3D9Renderer, exe::RenderTextureSurfaceOwner_GetPrimarySurface(self->renderTextureSurfaceOwner_238), child_248);
    Object_9 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    callVirtual(self->field_248.get(), 11, {&local, 0, 16});
    callVirtual(self->field_248.get(), 12);
    return exe::DiagnosticSink_GetOrCreate(0);
}

// B540A0
void NativeTaggedB5_NoOp() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::PhysicalVertexBuffer_GetCapacity), "lanec_render", "PhysicalVertexBuffer_GetCapacity", GAME_MEMBER(PhysicalVertexBuffer_GetCapacity)},
    {EXE_ROW(fn::render::PostEffectOwner_NoOpSlot0C), "lanec_render", "PostEffectOwner_NoOpSlot0C", GAME_STDCALL(PostEffectOwner_NoOpSlot0C)},
    {EXE_ROW(fn::render::function_B4FFD0), "lanec_render", "function_B4FFD0", GAME_STDCALL(function_B4FFD0)},
    {EXE_ROW(fn::render::vector4_add), "lanec_render", "vector4_add", GAME_MEMBER(vector4_add)},
    {EXE_ROW(fn::render::LuminanceOwner_LockReadbackSurface), "lanec_render", "LuminanceOwner_LockReadbackSurface", GAME_MEMBER(LuminanceOwner_LockReadbackSurface)},
    {EXE_ROW(fn::render::NativeTaggedB5_NoOp), "lanec_render", "NativeTaggedB5_NoOp", GAME_STDCALL(NativeTaggedB5_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
