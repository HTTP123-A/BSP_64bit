// xrenderb4b810_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb4b810_calls.h"

namespace game::xrenderb4b810 {
namespace {
// B4B810
void PrivateIndexBuffer_RecreateNoOp(u32) {

}

// B4B840
s32 D3D9PhysicalIndexBuffer_GetNativeBuffer(D3D9IndexBuffer* self) {
    return self->field_28;
}

// B4B9B0
s32 PhysicalVertexBuffer_GetCapacity(D3D9VertexBuffer* self) {
    return self->field_18;
}

// B4B9C0
void PrivateVertexBuffer_RecreateNoOp(u32) {

}

// B4B9D0
Object_3* D3D9VertexBuffer_Unlock(D3D9VertexBuffer* self) {
    auto* child_28 = self->field_28.get();
    if (!child_28) return child_28;
    auto* result = callInterface<Object_3*>(child_28, 12, {});
    --self->field_20;
    return result;
}

// B4B9F0
Object_3* D3D9PhysicalVertexBuffer_GetNativeBuffer(D3D9VertexBuffer* self) {
    return self->field_28.get();
}

// B4BA00
s32 D3D9VertexBuffer_Lock(D3D9VertexBuffer* self, s32 arg1, s32 arg2, s32 arg3, s32* to, s32 arg5) {
    Object_4& local = argumentObject<Object_4>(2);
    const s32 value_0 = local.field_0;
    if (self->field_1C + value_0 > self->field_18) exe::DiagnosticSink_GetOrCreate(self);
    local.field_0 = 0;
    s32 value = local.field_C == 0 ? 2048 : 2064;
    if (self->field_14 & 0x1000u) {
        value = self->field_1C != 0 ? 4096 : 8192;
        if (value_0 != 0) exe::DiagnosticSink_GetOrCreate(0);
        ++self->field_24;
    }
    auto* child_28 = self->field_28.get();
    s32 value_02{};
    if (!child_28) {
        self->field_1C = 0;
        value_02 = 0xf8d4b8;
    }
    else {
        callInterface(child_28, 11, {self->field_1C + value_0, arg1, &local, value});
        value_02 = local.field_0;
    }
    *local.field_8.get() = self->field_1C;
    if (self->field_14 & 0x1000u) self->field_1C = self->field_1C + arg1 + value_0;
    ++self->field_20;
    return value_02;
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
    {0xB4B810, "lanec_render", "PrivateIndexBuffer_RecreateNoOp", GAME_STDCALL(PrivateIndexBuffer_RecreateNoOp)},
    {0xB4B840, "lanec_render", "D3D9PhysicalIndexBuffer_GetNativeBuffer", GAME_MEMBER(D3D9PhysicalIndexBuffer_GetNativeBuffer)},
    {0xB4B9B0, "lanec_render", "PhysicalVertexBuffer_GetCapacity", GAME_MEMBER(PhysicalVertexBuffer_GetCapacity)},
    {0xB4B9C0, "lanec_render", "PrivateVertexBuffer_RecreateNoOp", GAME_STDCALL(PrivateVertexBuffer_RecreateNoOp)},
    {0xB4B9D0, "lanec_render", "D3D9VertexBuffer_Unlock", GAME_MEMBER(D3D9VertexBuffer_Unlock)},
    {0xB4B9F0, "lanec_render", "D3D9PhysicalVertexBuffer_GetNativeBuffer", GAME_MEMBER(D3D9PhysicalVertexBuffer_GetNativeBuffer)},
    {0xB4BA00, "lanec_render", "D3D9VertexBuffer_Lock", GAME_MEMBER(D3D9VertexBuffer_Lock)},
    {0xB4EC40, "lanec_render", "PostEffectOwner_NoOpSlot0C", GAME_STDCALL(PostEffectOwner_NoOpSlot0C)},
    {0xB4FFD0, "lanec_render", "function_B4FFD0", GAME_STDCALL(function_B4FFD0)},
    {0xB50020, "lanec_render", "vector4_add", GAME_MEMBER(vector4_add)},
    {0xB51000, "lanec_render", "LuminanceOwner_LockReadbackSurface", GAME_MEMBER(LuminanceOwner_LockReadbackSurface)},
    {0xB540A0, "lanec_render", "NativeTaggedB5_NoOp", GAME_STDCALL(NativeTaggedB5_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
