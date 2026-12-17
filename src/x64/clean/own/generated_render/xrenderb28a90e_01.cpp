// xrenderb28a90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb28a90e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb28a90e {
namespace {
// B28A90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_B28A90(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x1970);
    if (ecx == 0) goto atB28AA2;
    enter(c, entry - 4, game::exe::fn::render::BSP_RenderWorker_RequestStop, game::exe::fn::render::D3D9Renderer_StopWorkerMode + 0x12);  // RenderWorker_RequestStop
atB28AA2:
    word8 = 0;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::render::BSP_Renderer_SetOptionalSynchronization, game::exe::fn::render::D3D9Renderer_StopWorkerMode + 0x1B);  // Renderer_SetOptionalSynchronization
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::render::BSP_D3D9Renderer_ClearStopPipeline, game::exe::fn::render::D3D9Renderer_StopWorkerMode + 0x22);  // D3D9Renderer_ClearStopPipeline
    word8 = 0x64u;
    enter(c, entry - 8, memory<u32>(game::exe::var::import::kernel32_Sleep), game::exe::fn::render::D3D9Renderer_StopWorkerMode + 0x2A);
    esi = word4;
    c.esp = entry + 4; return;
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B29670(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::other::EHHandler_00cbd2fb);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x144u;
    { const u8 left = memory<u8>(game::exe::var::render::guardFlag), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esi = ecx;
    if (zero) goto atB296AD;
    memory<u32>(esp + 0x1C) = esi;
    enter(c, esp, game::exe::fn::renderer::enterOptionalGuard, game::exe::fn::render::recreate + 0x39);  // Renderer_EnterOptionalGuard
    memory<u8>(esp + 0x18) = u8(u8(eax));
atB296AD:
    edi = memory<u32>(esi + 0x199C);
    push(c, edi);
    memory<u32>(esp + 0x160) = 0;
    enter(c, esp, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::render::recreate + 0x55);
    memory<u32>(edi + 0x18) += 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x98);
    push(c, 0);
    ecx = esi;
    memory<u8>(esi + 0x1D8A) = u8(0);
    enter(c, esp, edx, game::exe::fn::render::recreate + 0x6E);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_ResetBindingsBeforeRecreation, game::exe::fn::render::recreate + 0x75);  // D3D9Renderer_ResetBindingsBeforeRecreation
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_ReleaseDynamicBuffersForReset, game::exe::fn::render::recreate + 0x7C);  // D3D9Renderer_ReleaseDynamicBuffersForReset
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_ReleaseResourcesForReset, game::exe::fn::render::recreate + 0x83);  // D3D9Renderer_ReleaseResourcesForReset
    eax = memory<u32>(game::exe::var::data::data_108D534);
    ebp = memory<u32>(eax);
    edi = game::exe::var::render::vertexLayouts;
    memory<u32>(esp + 0x14) = ebp;
    memory<u32>(esp + 0x10) = edi;
    goto atB29710;
atB29710:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(game::exe::var::data::data_108D534);
    if (zero) goto atB29722;
    if (edi == game::exe::var::render::vertexLayouts) goto atB29727;
atB29722:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::recreate + 0xB7);  // LIBCRT_unmatched_00bf6713
atB29727:
    if (ebp == ebx) goto atB29759;
    if (edi != 0) goto atB29734;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::recreate + 0xC4);  // LIBCRT_unmatched_00bf6713
atB29734:
    if (ebp != memory<u32>(edi + 4)) goto atB2973E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::recreate + 0xCE);  // LIBCRT_unmatched_00bf6713
atB2973E:
    ecx = memory<u32>(ebp + 0x20);
    enter(c, esp, game::exe::fn::other::BSP_HardwareLayout_ReleaseDeviceDeclaration, game::exe::fn::render::recreate + 0xD6);  // HardwareLayout_ReleaseDeviceDeclaration
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::render::BSP_HardwareVertexLayoutTree_AdvanceIterator, game::exe::fn::render::recreate + 0xDF);  // HardwareVertexLayoutTree_AdvanceIterator
    ebp = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x10);
    goto atB29710;
atB29759:
    edi = 0;
    if (memory<u32>(esi + 0x1AB0) <= edi) goto atB29789;
    goto atB29770;
atB29770:
    ecx = memory<u32>(esi + 0x1AAC);
    ecx = memory<u32>(ecx + edi * 4);
    enter(c, esp, game::exe::fn::render::BSP_LogicalVertexBuffer_SaveForDeviceReset, game::exe::fn::render::recreate + 0x10E);  // LogicalVertexBuffer_SaveForDeviceReset
    edi += 1;
    if (edi < memory<u32>(esi + 0x1AB0)) goto atB29770;
atB29789:
    edi = 0;
    if (memory<u32>(esi + 0x1ABC) <= edi) goto atB297B9;
    goto atB297A0;
atB297A0:
    edx = memory<u32>(esi + 0x1AB8);
    ecx = memory<u32>(edx + edi * 4);
    enter(c, esp, game::exe::fn::other::BSP_LogicalIndexBuffer_SaveForDeviceReset, game::exe::fn::render::recreate + 0x13E);  // LogicalIndexBuffer_SaveForDeviceReset
    edi += 1;
    if (edi < memory<u32>(esi + 0x1ABC)) goto atB297A0;
atB297B9:
    edi = 0;
    if (memory<u32>(esi + 0x1AC8) <= edi) goto atB297E9;
    goto atB297D0;
atB297D0:
    eax = memory<u32>(esi + 0x1AC4);
    ecx = memory<u32>(eax + edi * 4);
    enter(c, esp, game::exe::fn::render::BSP_VertexShader_SaveBytecodeAndRelease, game::exe::fn::render::recreate + 0x16E);  // VertexShader_SaveBytecodeAndRelease
    edi += 1;
    if (edi < memory<u32>(esi + 0x1AC8)) goto atB297D0;
atB297E9:
    edi = 0;
    if (memory<u32>(esi + 0x1AD4) <= edi) goto atB29819;
    goto atB29800;
atB29800:
    ecx = memory<u32>(esi + 0x1AD0);
    ecx = memory<u32>(ecx + edi * 4);
    enter(c, esp, game::exe::fn::render::BSP_PixelShader_SaveBytecodeAndRelease, game::exe::fn::render::recreate + 0x19E);  // PixelShader_SaveBytecodeAndRelease
    edi += 1;
    if (edi < memory<u32>(esi + 0x1AD4)) goto atB29800;
atB29819:
    edx = memory<u32>(esi + 0x1A7C);
    edi = memory<u32>(esi + 0x1A78);
    edx = edx * 0x2Cu;
    edx += edi;
    if (edi == edx) goto atB29850;
    edi = edi;
atB29830:
    ecx = memory<u32>(edi + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, esp, edx, game::exe::fn::render::recreate + 0x1CA);
    eax = memory<u32>(esi + 0x1A7C);
    eax = eax * 0x2Cu;
    eax += memory<u32>(esi + 0x1A78);
    edi += 0x2Cu;
    if (edi != eax) goto atB29830;
atB29850:
    if (memory<u32>(game::exe::var::users) == 0) goto atB2985E;
    enter(c, esp, game::exe::fn::network::XLiveOnDestroyDevice, game::exe::fn::render::recreate + 0x1EE);  // XLiveOnDestroyDevice
atB2985E:
    ebp = memory<u32>(esi + 0x1A10);
    { const u32 result = u32(ebp); zero = result == 0; }
    edi = esi + 0x1A10;
    if (zero) goto atB29880;
    ecx = memory<u32>(ebp);
    edx = memory<u32>(ecx + 4);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::render::recreate + 0x207);
    eax = memory<u32>(ebp);
    ecx = memory<u32>(eax + 8);
    push(c, ebp);
    enter(c, esp, ecx, game::exe::fn::render::recreate + 0x210);
atB29880:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    push(c, eax);
    eax = memory<u32>(edx + 8);
    enter(c, esp, eax, game::exe::fn::render::recreate + 0x21A);
    eax = memory<u32>(esi + 0x1990);
    edx = esp + 0x20;
    push(c, edx);
    push(c, 1);
    memory<u32>(edi) = 0;
    ecx = memory<u32>(eax);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(ecx + 0x38);
    enter(c, esp, eax, game::exe::fn::render::recreate + 0x237);
    if ((memory<u32>(esp + 0x3C) & 0x10000u) == 0) goto atB298C6;
    ecx = memory<u16>(esp + 0xE4);
    { const u32 left = ecx, right = 0x101u, result = u32(left - right); carry = left < right; }
    ecx = 0x40u;
    if (!carry) goto atB298CB;
atB298C6:
    ecx = 0x20u;
atB298CB:
    eax = memory<u32>(esi + 0x1990);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x40);
    push(c, edi);
    ecx |= 4;
    ebp = esi + 0x1A28;
    push(c, ebp);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1A44);
    push(c, ecx);
    push(c, 1);
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::recreate + 0x280);
    eax = 0;
    { const u32 left = memory<u32>(esi + 0x1A38), right = eax, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    setLow(eax, (!zero) ? 1 : 0);
    push(c, eax);
    push(c, 0xA1u);
    enter(c, esp, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::render::recreate + 0x298);  // D3D9Renderer_SetRenderStateCached
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_InitializeDefaultStates, game::exe::fn::render::recreate + 0x29F);  // D3D9Renderer_InitializeDefaultStates
    fpu.push(memory<float>(esi + 0x196C));
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xF0);
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::render::recreate + 0x2B5);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_RestoreResourcesAfterReset, game::exe::fn::render::recreate + 0x2BC);  // D3D9Renderer_RestoreResourcesAfterReset
    if (memory<u8>(esi + 0x1D8C) != 0) goto atB29965;
    if (memory<u8>(esi + 0x1D8A) != 0) goto atB29965;
    ecx = memory<u32>(esi + 0x1974);
    eax = memory<u32>(edi);
    memory<u8>(esi + 0x1D8C) = u8(1);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x20);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::recreate + 0x2E5);
    ecx = memory<u32>(esi + 0x1978);
    eax = memory<u32>(ecx);
    edx = memory<u32>(edi);
    eax = memory<u32>(eax + 0x20);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::render::recreate + 0x2F5);
atB29965:
    if (memory<u32>(game::exe::var::users) == 0) goto atB29977;
    ecx = memory<u32>(edi);
    push(c, ebp);
    push(c, ecx);
    enter(c, esp, game::exe::fn::network::XLiveOnCreateDevice, game::exe::fn::render::recreate + 0x307);  // XLiveOnCreateDevice
atB29977:
    edx = memory<u32>(game::exe::var::data::data_108D534);
    ebp = memory<u32>(edx);
    edi = game::exe::var::render::vertexLayouts;
    memory<u32>(esp + 0x14) = ebp;
    memory<u32>(esp + 0x10) = edi;
    esp = esp;
atB29990:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(game::exe::var::data::data_108D534);
    if (zero) goto atB299A2;
    if (edi == game::exe::var::render::vertexLayouts) goto atB299A7;
atB299A2:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::recreate + 0x337);  // LIBCRT_unmatched_00bf6713
atB299A7:
    if (ebp == ebx) goto atB299D9;
    if (edi != 0) goto atB299B4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::recreate + 0x344);  // LIBCRT_unmatched_00bf6713
atB299B4:
    if (ebp != memory<u32>(edi + 4)) goto atB299BE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::render::recreate + 0x34E);  // LIBCRT_unmatched_00bf6713
atB299BE:
    ecx = memory<u32>(ebp + 0x20);
    enter(c, esp, game::exe::fn::render::BSP_D3D9VertexLayout_CreateIfMissing, game::exe::fn::render::recreate + 0x356);  // D3D9VertexLayout_CreateIfMissing
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::render::BSP_HardwareVertexLayoutTree_AdvanceIterator, game::exe::fn::render::recreate + 0x35F);  // HardwareVertexLayoutTree_AdvanceIterator
    ebp = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x10);
    goto atB29990;
atB299D9:
    edi = 0;
    if (memory<u32>(esi + 0x1AB0) <= edi) goto atB29A09;
    goto atB299F0;
atB299F0:
    eax = memory<u32>(esi + 0x1AAC);
    ecx = memory<u32>(eax + edi * 4);
    enter(c, esp, game::exe::fn::render::BSP_LogicalVertexBuffer_RestoreAfterDeviceReset, game::exe::fn::render::recreate + 0x38E);  // LogicalVertexBuffer_RestoreAfterDeviceReset
    edi += 1;
    if (edi < memory<u32>(esi + 0x1AB0)) goto atB299F0;
atB29A09:
    edi = 0;
    if (memory<u32>(esi + 0x1ABC) <= edi) goto atB29A39;
    goto atB29A20;
atB29A20:
    ecx = memory<u32>(esi + 0x1AB8);
    ecx = memory<u32>(ecx + edi * 4);
    enter(c, esp, game::exe::fn::other::BSP_LogicalIndexBuffer_RestoreAfterDeviceReset, game::exe::fn::render::recreate + 0x3BE);  // LogicalIndexBuffer_RestoreAfterDeviceReset
    edi += 1;
    if (edi < memory<u32>(esi + 0x1ABC)) goto atB29A20;
atB29A39:
    edi = 0;
    if (memory<u32>(esi + 0x1AC8) <= edi) goto atB29A69;
    goto atB29A50;
atB29A50:
    edx = memory<u32>(esi + 0x1AC4);
    ecx = memory<u32>(edx + edi * 4);
    enter(c, esp, game::exe::fn::render::BSP_VertexShader_RestoreDeviceObject, game::exe::fn::render::recreate + 0x3EE);  // VertexShader_RestoreDeviceObject
    edi += 1;
    if (edi < memory<u32>(esi + 0x1AC8)) goto atB29A50;
atB29A69:
    edi = 0;
    if (memory<u32>(esi + 0x1AD4) <= edi) goto atB29A99;
    goto atB29A80;
atB29A80:
    eax = memory<u32>(esi + 0x1AD0);
    ecx = memory<u32>(eax + edi * 4);
    enter(c, esp, game::exe::fn::render::BSP_PixelShader_RestoreDeviceObject, game::exe::fn::render::recreate + 0x41E);  // PixelShader_RestoreDeviceObject
    edi += 1;
    if (edi < memory<u32>(esi + 0x1AD4)) goto atB29A80;
atB29A99:
    ecx = memory<u32>(esi + 0x1A7C);
    edi = memory<u32>(esi + 0x1A78);
    ecx = ecx * 0x2Cu;
    ecx += edi;
    if (edi == ecx) goto atB29AD0;
    edi = edi;
atB29AB0:
    ecx = memory<u32>(edi + 0x28);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x2C);
    enter(c, esp, eax, game::exe::fn::render::recreate + 0x44A);
    ecx = memory<u32>(esi + 0x1A7C);
    ecx = ecx * 0x2Cu;
    ecx += memory<u32>(esi + 0x1A78);
    edi += 0x2Cu;
    if (edi != ecx) goto atB29AB0;
atB29AD0:
    esi = memory<u32>(esi + 0x199C);
    edi |= 0xFFFFFFFFu;
    memory<u32>(esi + 0x18) += edi;
    push(c, esi);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::render::recreate + 0x473);
    { const u8 left = memory<u8>(game::exe::var::render::guardFlag), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x15C) = edi;
    if (zero) goto atB29B01;
    edx = memory<u32>(esp + 0x18);
    ecx = memory<u32>(esp + 0x1C);
    push(c, edx);
    enter(c, esp, game::exe::fn::renderer::leaveOptionalGuard, game::exe::fn::render::recreate + 0x491);  // Renderer_LeaveOptionalGuard
atB29B01:
    ecx = memory<u32>(esp + 0x154);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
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
    {EXE_ROW(fn::render::D3D9Renderer_StopWorkerMode), "auto_render", "D3D9Renderer_StopWorkerMode", enter_B28A90},
    {EXE_ROW(fn::render::D3D9Renderer_AppendDebugLine2D), "auto_render", "D3D9Renderer_AppendDebugLine2D", GAME_MEMBER(D3D9Renderer_AppendDebugLine2D)},
    {EXE_ROW(fn::render::D3D9Renderer_DrawDebugLineRecords), "auto_render", "D3D9Renderer_DrawDebugLineRecords", GAME_MEMBER(D3D9Renderer_DrawDebugLineRecords)},
    {EXE_ROW(fn::render::D3D9Renderer_AppendDebugLine), "auto_render", "D3D9Renderer_AppendDebugLine", GAME_MEMBER(D3D9Renderer_AppendDebugLine)},
    {EXE_ROW(fn::render::D3D9Renderer_ClearDebugLineRecords), "auto_render", "D3D9Renderer_ClearDebugLineRecords", GAME_MEMBER(D3D9Renderer_ClearDebugLineRecords)},
    {EXE_ROW(fn::render::Renderer_AppendDebugSphereRecord), "auto_render", "Renderer_AppendDebugSphereRecord", GAME_MEMBER(Renderer_AppendDebugSphereRecord)},
    {EXE_ROW(fn::render::Renderer_AppendDebugRecord40), "auto_render", "Renderer_AppendDebugRecord40", GAME_MEMBER(Renderer_AppendDebugRecord40)},
    {EXE_ROW(fn::render::recreate), "auto_render", "D3D9Renderer_RecreateDevice", enter_B29670},
    {EXE_ROW(fn::render::RendererRecords16_Destroy), "auto_render", "RendererRecords16_Destroy", GAME_MEMBER(RendererRecords16_Destroy)},
    {EXE_ROW(fn::render::RendererRecords20_Destroy), "auto_render", "RendererRecords20_Destroy", GAME_MEMBER(RendererRecords20_Destroy)},
    {EXE_ROW(fn::render::RendererRecords24_Destroy), "auto_render", "RendererRecords24_Destroy", GAME_MEMBER(RendererRecords24_Destroy)},
    {EXE_ROW(fn::render::RendererRecords40_Destroy), "auto_render", "RendererRecords40_Destroy", GAME_MEMBER(RendererRecords40_Destroy)},
};
extern "C" const x32::Fn k3a_00B29670 = enter_B29670; extern "C" void k3_00B29670(x32::Cpu& c) { k3a_00B29670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
