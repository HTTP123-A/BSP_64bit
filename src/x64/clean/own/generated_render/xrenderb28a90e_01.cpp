// xrenderb28a90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb28a90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb28a90e {
namespace {
// B28A90
s32 D3D9Renderer_StopWorkerMode(D3D9Renderer* self) {
    auto* renderWorker_1970 = self->renderWorker_1970.get();
    if (renderWorker_1970) exe::RenderWorker_RequestStop(renderWorker_1970);
    exe::Renderer_SetOptionalSynchronization(0);
    exe::D3D9Renderer_ClearStopPipeline(self);
    return call<s32>(imported(kImport_Sleep), 0, {100});
}

// B28AC0
void D3D9Renderer_AppendDebugLine2D(D3D9Renderer* self, Object_7* object, Object_8* object2, s32 arg3, s32 arg4) {
    auto* singleton = exe::RendererRecordGuard_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* size = exe::Viewport_GetSize(callVirtual<Viewport*>(self, 42));
    const float x = float(size->field_0);
    auto* size2 = exe::Viewport_GetSize(callVirtual<Viewport*>(self, 42));
    const float x_4 = object->field_4;
    const float x2 = float(size2->field_4);
    const float x_42 = object2->field_4;
    const float x_0 = object->field_0;
    const float x_02 = object2->field_0;
    const float x3 = g_109CF04->field_D == 0 ? 1.0f : 0.75f;
    float x4 = x_0 * x3;
    float x5 = x3 * x_02;
    float x6{};
    float x7{};
    if (self->field_1D88 == 0) {
        x6 = -0.0f - x_4;
        x7 = -0.0f - x_42;
    }
    else {
        x4 = (x4 + 0.5f) * x;
        x6 = (x_4 + 0.5f) * x2;
        x5 = x * (x5 + 0.5f);
        x7 = x2 * (0.5f + x_42);
    }
    Object_9 local{};
    local.field_10 = arg3;
    auto* rendererRecords20 = &self->field_1D00;
    local.field_0 = x4;
    local.field_4 = x6;
    local.field_8 = 0.5f;
    local.field_C = 0.5f;
    exe::RendererRecords20_PushBack(rendererRecords20, &local);
    local.field_0 = x5;
    local.field_4 = x7;
    local.field_8 = 0.5f;
    local.field_C = 0.5f;
    local.field_10 = arg4;
    exe::RendererRecords20_PushBack(rendererRecords20, &local);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// B28D00
void D3D9Renderer_DrawDebugLineRecords(D3D9Renderer* self) {
    if (self->field_1D00.field_4 == 0) return;
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 52, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 3);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 15, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 7, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 14, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 168, 15);
    exe::D3D9Renderer_SetRenderStateCached(self, 136, 0);
    exe::D3D9Renderer_BindVertexShader(self, 0);
    exe::D3D9Renderer_BindPixelShader(self, 0);
    callInterface(self->field_1A10.get(), 89, {16450});
    exe::FUN(self, 0, 2, 0);
    exe::FUN(self, 0, 1, 2);
    auto* child_1A10 = self->field_1A10.get();
    Object_15 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callInterface(child_1A10, 44, {256, &local});
    auto* child_1A102 = self->field_1A10.get();
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callInterface(child_1A102, 44, {2, &local});
    auto* child_1A103 = self->field_1A10.get();
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callInterface(child_1A103, 44, {3, &local});
    callVirtual(self, 77 /* BindVertexStream */, {0, 0});
    callVirtual(self, 78 /* BindIndexStream */, {0, 0});
    if (self->field_1D90 == 0 && self->field_1D8A == 0) {
        const s32 value_4 = self->field_1D00.field_4;
        auto* child_1A104 = self->field_1A10.get();
        callVirtual(child_1A104, 83, {child_1A104, 2, value_4 - (value_4 >> 31) >> 1, self->field_1D00.field_0, 20});
    }
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 2);
    exe::D3D9Renderer_SetRenderStateCached(self, 7, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 137, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 22, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 15, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 29, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 15, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 2);
    exe::FUN(self, 0, 2, 3);
    exe::FUN(self, 0, 1, 2);
    exe::FUN(self, 0, 5, 3);
    exe::FUN(self, 0, 4, 2);
    exe::FUN(self, 1, 1, 1);
    exe::FUN(self, 1, 4, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 136, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 60, -1);
    auto* rendererRecords20 = &self->field_1D00;
    if (rendererRecords20->field_8 < 0) exe::RendererRecords20_Reserve(rendererRecords20, 0);
    while (rendererRecords20->field_4 > 0) --rendererRecords20->field_4;
    rendererRecords20->field_4 = 0;
}

// B290D0
Object_18* D3D9Renderer_AppendDebugLine(D3D9Renderer* self, Vec3* to, Vec3* to2, s32 arg3, s32 arg4) {
    auto* singleton = exe::RendererRecordGuard_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    const float x = to->x;
    auto* rendererRecords16 = &self->field_1CF4;
    const float y = to->y;
    const s32 value_8 = rendererRecords16->field_8;
    const float z = to->z;
    if (rendererRecords16->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::RendererRecords16_Reserve(rendererRecords16, value);
    }
    Object_17* object = pointer<Object_17>(rendererRecords16->field_4 * 16 + rendererRecords16->field_0);
    if (object) {
        object->field_0 = x;
        object->field_4 = y;
        object->field_8 = z;
        object->field_C = arg3;
    }
    ++rendererRecords16->field_4;
    const float x2 = to2->x;
    const float y2 = to2->y;
    const s32 value_82 = rendererRecords16->field_8;
    const float z2 = to2->z;
    if (rendererRecords16->field_4 == value_82) {
        s32 value2 = value_82 * 2;
        if (value2 <= 1) value2 = 1;
        exe::RendererRecords16_Reserve(rendererRecords16, value2);
    }
    Object_18* object2 = pointer<Object_18>(rendererRecords16->field_4 * 16 + rendererRecords16->field_0);
    if (object2) {
        object2->field_0 = x2;
        object2->field_4 = y2;
        object2->field_8 = z2;
        object2->field_C = arg4;
    }
    ++rendererRecords16->field_4;
    if (!child_4) return object2;
    --child_4->field_18;
    auto* result = call<Object_18*>(imported(kImport_LeaveCriticalSection), 0, {child_4});
    return result;
}

// B29230
void D3D9Renderer_ClearDebugLineRecords(D3D9Renderer* self) {
    auto* rendererRecords16 = &self->field_1CF4;
    if (self->field_1CF4.field_8 < 0) exe::RendererRecords16_Reserve(rendererRecords16, 0);
    while (rendererRecords16->field_4 > 0) --rendererRecords16->field_4;
    rendererRecords16->field_4 = 0;
}

// B29270
void Renderer_AppendDebugSphereRecord(D3D9Renderer* self, Object_19* object, s32 arg2, s32 arg3) {
    auto* singleton = exe::RendererRecordGuard_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    Object_20 local{};
    local.field_0 = object->field_0;
    local.field_4 = object->field_4;
    local.field_8 = object->field_8;
    const float x_C = object->field_C;
    local.field_14 = arg2;
    local.field_C = x_C;
    local.field_10 = arg3;
    exe::RendererRecords24_Append(&self->field_1D0C, &local);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// B29330
void Renderer_AppendDebugRecord40(D3D9Renderer* self, Object_21* object, float x2, float x3, float x4, float x5, s32 arg6, float x7, float x8, float x9, float x10) {
    auto* singleton = exe::RendererRecordGuard_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    Object_22 local{};
    local.field_0.address = 0;
    if (object) {
        local.field_0.address = addressOf(object);
        hold(object);
    }
    local.field_4 = x2;
    local.field_8 = x3;
    local.field_C = x4;
    local.field_10 = x5;
    local.field_18 = x7;
    local.field_1C = x8;
    local.field_20 = x9;
    local.field_14 = arg6;
    local.field_24 = x10;
    exe::RendererRecords40_Append(&self->field_1D18, &local);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// B29670
void D3D9Renderer_RecreateDevice(D3D9Renderer* self) {
    HardwareVertexLayoutTree hardwareVertexLayoutTree{};
    if (g_108D6DC != 0) {
        hardwareVertexLayoutTree.d3D9Renderer_C.address = addressOf(self);
        hardwareVertexLayoutTree.field_8 = exe::Renderer_EnterOptionalGuard(self);
    }
    auto* child_199C = self->field_199C.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_199C});
    ++child_199C->field_18;
    self->field_1D8A = 0;
    callVirtual(self, 38 /* BindFrameTargets */, {0});
    exe::D3D9Renderer_ResetBindingsBeforeRecreation(self);
    exe::D3D9Renderer_ReleaseDynamicBuffersForReset(self);
    exe::D3D9Renderer_ReleaseResourcesForReset(self);
    auto* child_0 = g_108D534->field_0.get();
    hardwareVertexLayoutTree.field_4.address = addressOf(child_0);
    hardwareVertexLayoutTree.field_0 = game::exe::var::render::vertexLayouts;
    for (;;) {
        auto* object_26 = g_108D534.get();
        if (child_0 == object_26) break;
        exe::HardwareLayout_ReleaseDeviceDeclaration(child_0->hardwareLayout_20);
        exe::HardwareVertexLayoutTree_AdvanceIterator(&hardwareVertexLayoutTree);
        child_0 = hardwareVertexLayoutTree.field_4.get();
    }
    for (u32 i = 0u; i < self->field_1AB0; ++i) exe::LogicalVertexBuffer_SaveForDeviceReset(self->field_1AAC.get()[i]);
    for (u32 j = 0u; j < self->field_1ABC; ++j) exe::LogicalIndexBuffer_SaveForDeviceReset(self->field_1AB8.get()[j]);
    for (u32 k = 0u; k < self->field_1AC8; ++k) exe::VertexShader_SaveBytecodeAndRelease(self->field_1AC4.get()[k]);
    for (u32 m = 0u; m < self->field_1AD4; ++m) exe::PixelShader_SaveBytecodeAndRelease(self->field_1AD0.get()[m]);
    auto* child_1A78 = self->field_1A78.get();
    if (child_1A78 != advance(child_1A78, self->field_1A7C * 44)) {
        do {
            callVirtual(child_1A78->field_28.get(), 10);
            child_1A78 = advance(child_1A78, 44);
        } while (child_1A78 != advance(self->field_1A78.get(), self->field_1A7C * 44));
    }
    if (g_F8ABE8 != 0) exe::XLiveOnDestroyDevice();
    auto* child_1A10 = self->field_1A10.get();
    auto* p = &self->field_1A10;
    if (child_1A10) {
        callInterface(child_1A10, 1, {});
        callInterface(child_1A10, 2, {});
    }
    callInterface((*p).get(), 2, {});
    auto* child_1990 = self->field_1990.get();
    (*p).address = 0;
    struct { Object_24 part; u8 rest[108]; } local_{};
    Object_24& local = local_.part;
    callInterface(child_1990, 14, {0, 1, &local});
    const u32 value = local.field_1C & 0x10000u && local.field_C4 >= 257 ? 64u : 32u;
    void* p2 = &self->field_1A28;
    callInterface(self->field_1990.get(), 16, {0, 1, self->field_1A44, value | 4, p2, p});
    exe::D3D9Renderer_SetRenderStateCached(self, 161, self->field_1A38 != 0);
    exe::D3D9Renderer_InitializeDefaultStates(self);
    callVirtual(self, 60 /* SetGammaRamp */, {self->field_196C});
    exe::D3D9Renderer_RestoreResourcesAfterReset(self);
    if (self->field_1D8C == 0 && self->field_1D8A == 0) {
        auto* p3 = (*p).get();
        self->field_1D8C = 1;
        callVirtual(self->field_1974.get(), 8, {p3});
        callVirtual(self->field_1978.get(), 8, {*p});
    }
    if (g_F8ABE8 != 0) exe::XLiveOnCreateDevice(*p, p2);
    auto* child_02 = g_108D534->field_0.get();
    hardwareVertexLayoutTree.field_4.address = addressOf(child_02);
    hardwareVertexLayoutTree.field_0 = game::exe::var::render::vertexLayouts;
    s32 value_0 = game::exe::var::render::vertexLayouts;
    for (;;) {
        auto* object_262 = g_108D534.get();
        if (child_02 == object_262) break;
        exe::D3D9VertexLayout_CreateIfMissing(child_02->hardwareLayout_20, value_0);
        exe::HardwareVertexLayoutTree_AdvanceIterator(&hardwareVertexLayoutTree);
        child_02 = hardwareVertexLayoutTree.field_4.get();
        value_0 = hardwareVertexLayoutTree.field_0;
    }
    for (u32 n = 0u; n < self->field_1AB0; ++n) exe::LogicalVertexBuffer_RestoreAfterDeviceReset(self->field_1AAC.get()[n]);
    for (u32 index = 0u; index < self->field_1ABC; ++index) {
        exe::LogicalIndexBuffer_RestoreAfterDeviceReset(self->field_1AB8.get()[index]);
    }
    for (u32 index2 = 0u; index2 < self->field_1AC8; ++index2) exe::VertexShader_RestoreDeviceObject(self->field_1AC4.get()[index2]);
    for (u32 index3 = 0u; index3 < self->field_1AD4; ++index3) exe::PixelShader_RestoreDeviceObject(self->field_1AD0.get()[index3]);
    auto* child_1A782 = self->field_1A78.get();
    if (child_1A782 != advance(child_1A782, self->field_1A7C * 44)) {
        do {
            callVirtual(child_1A782->field_28.get(), 11);
            child_1A782 = advance(child_1A782, 44);
        } while (child_1A782 != advance(self->field_1A78.get(), self->field_1A7C * 44));
    }
    auto* child_199C2 = self->field_199C.get();
    --child_199C2->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_199C2});
    if (g_108D6DC != 0) {
        exe::Renderer_LeaveOptionalGuard(hardwareVertexLayoutTree.d3D9Renderer_C, at<s32>(&hardwareVertexLayoutTree, 8));
    }
}

// B29BA0
void RendererRecords16_Destroy(RendererRecords16* self) {
    if (self->field_8 < 0) exe::RendererRecords16_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// B29BE0
void RendererRecords20_Destroy(RendererRecords20* self) {
    if (self->field_8 < 0) exe::RendererRecords20_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// B29C20
void RendererRecords24_Destroy(RendererRecords24* self) {
    if (self->field_8 < 0) exe::RendererRecords24_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// B29C60
void RendererRecords40_Destroy(RendererRecords40* self) {
    if (self->field_8 < 0) exe::RendererRecords40_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9Renderer_StopWorkerMode), "auto_render", "D3D9Renderer_StopWorkerMode", GAME_MEMBER(D3D9Renderer_StopWorkerMode)},
    {EXE_ROW(fn::render::D3D9Renderer_AppendDebugLine2D), "auto_render", "D3D9Renderer_AppendDebugLine2D", GAME_MEMBER(D3D9Renderer_AppendDebugLine2D)},
    {EXE_ROW(fn::render::D3D9Renderer_DrawDebugLineRecords), "auto_render", "D3D9Renderer_DrawDebugLineRecords", GAME_MEMBER(D3D9Renderer_DrawDebugLineRecords)},
    {EXE_ROW(fn::render::D3D9Renderer_AppendDebugLine), "auto_render", "D3D9Renderer_AppendDebugLine", GAME_MEMBER(D3D9Renderer_AppendDebugLine)},
    {EXE_ROW(fn::render::D3D9Renderer_ClearDebugLineRecords), "auto_render", "D3D9Renderer_ClearDebugLineRecords", GAME_MEMBER(D3D9Renderer_ClearDebugLineRecords)},
    {EXE_ROW(fn::render::Renderer_AppendDebugSphereRecord), "auto_render", "Renderer_AppendDebugSphereRecord", GAME_MEMBER(Renderer_AppendDebugSphereRecord)},
    {EXE_ROW(fn::render::Renderer_AppendDebugRecord40), "auto_render", "Renderer_AppendDebugRecord40", GAME_MEMBER(Renderer_AppendDebugRecord40)},
    {EXE_ROW(fn::render::recreate), "auto_render", "D3D9Renderer_RecreateDevice", GAME_MEMBER(D3D9Renderer_RecreateDevice)},
    {EXE_ROW(fn::render::RendererRecords16_Destroy), "auto_render", "RendererRecords16_Destroy", GAME_MEMBER(RendererRecords16_Destroy)},
    {EXE_ROW(fn::render::RendererRecords20_Destroy), "auto_render", "RendererRecords20_Destroy", GAME_MEMBER(RendererRecords20_Destroy)},
    {EXE_ROW(fn::render::RendererRecords24_Destroy), "auto_render", "RendererRecords24_Destroy", GAME_MEMBER(RendererRecords24_Destroy)},
    {EXE_ROW(fn::render::RendererRecords40_Destroy), "auto_render", "RendererRecords40_Destroy", GAME_MEMBER(RendererRecords40_Destroy)},
};
extern "C" const x32::Fn k3a_00B29670 = GAME_MEMBER(D3D9Renderer_RecreateDevice); extern "C" void k3_00B29670(x32::Cpu& c) { k3a_00B29670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
