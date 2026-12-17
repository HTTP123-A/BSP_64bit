// xrenderb25fe0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb25fe0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb25fe0e {
namespace {
// B25FE0
void RendererSingletonSubobject_Destroy(RendererSingletonSubobject* self) {
    self->field_0 = kTable_RendererSingletonSubobject;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    const s32 global_F8D394 = g_F8D394;
    const s32 value = global_F8D394 == 0 ? 0 : global_F8D394 + 12;
    exe::SingletonLifetime_Unregister(exe::SingletonLifetime_GetManager(), value);
    g_F8D394 = 0;
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    self->field_0 = kText_A;
}

// B26130
RendererRecordGuard* CG_scalar_deleting_dtor(RendererRecordGuard* self, u32 arg1) {
    self->field_0 = kTable_RendererRecordGuard;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_108D5A0 = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B26A10
void D3D9Renderer_DrawDebugFrustum(D3D9Renderer* self, s32 arg1, Camera* camera) {
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 52, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 3);
    exe::D3D9Renderer_SetRenderStateCached(self, 27, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 7, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 14, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 60, -0xFF001);
    exe::D3D9Renderer_BindVertexShader(self, 0);
    exe::D3D9Renderer_BindPixelShader(self, 0);
    callInterface(self->field_1A10.get(), 87, {0});
    callInterface(self->field_1A10.get(), 89, {2});
    exe::FUN(self, 0, 2, 3);
    exe::FUN(self, 0, 1, 2);
    callInterface(self->field_1A10.get(), 44, {256, arg1});
    Object_9* table = pointer<Object_9>(self->field_1A10->table);
    const s32 viewMatrix = exe::Camera_GetViewMatrix(camera);
    call(u32(table->field_B0), 0, {self->field_1A10, 2, viewMatrix});
    Object_9* table2 = pointer<Object_9>(self->field_1A10->table);
    const s32 projectionMatrix = exe::Camera_GetProjectionMatrix(camera);
    call(u32(table2->field_B0), 0, {self->field_1A10, 3, projectionMatrix});
    callVirtual(self, 77 /* BindVertexStream */, {0, 0});
    callVirtual(self, 78 /* BindIndexStream */, {0, 0});
    if (self->field_1D90 == 0 && self->field_1D8A == 0) {
        callInterface(self->field_1A10.get(), 84, {2, 0, 8, 12, game::exe::var::data::data_E13038, 101, game::exe::var::data::data_108D4D0, 12});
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
    exe::D3D9Renderer_SetRenderStateCached(self, 60, -1);
}

// B27440
void D3D9Renderer_DrawDebugTextureQuad320(D3D9Renderer* self, s32 arg1) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    const s32 global_CE2274 = g_CE2274;
    call(u32(global_CE2274), 0, {kText_Texture_db});
    exe::D3D9Renderer_BindPixelShader(self, 0);
    exe::D3D9Renderer_BindVertexShader(self, 0);
    callVirtual(self, 76 /* BindTexture */, {0, arg1});
    exe::FUN(self, 0, 2, 2);
    exe::FUN(self, 0, 1, 2);
    exe::FUN(self, 1, 1, 1);
    exe::FUN(self, 1, 4, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 52, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 3);
    exe::D3D9Renderer_SetRenderStateCached(self, 168, 15);
    Object_10 local{};
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.5f;
    local.field_C = 0.5f;
    local.field_10 = 0.0f;
    local.field_14 = 0.0f;
    local.field_18 = 3.2e+02f;
    local.field_1C = 0.0f;
    local.field_20 = 0.5f;
    local.field_24 = 0.5f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 3.2e+02f;
    local.field_38 = 0.5f;
    local.field_3C = 0.5f;
    local.field_40 = 0.0f;
    local.field_44 = 1.0f;
    local.field_48 = 3.2e+02f;
    local.field_4C = 3.2e+02f;
    local.field_50 = 0.5f;
    local.field_54 = 0.5f;
    local.field_58 = 1.0f;
    auto* child_1A10 = self->field_1A10.get();
    local.field_5C = 1.0f;
    callInterface(child_1A10, 87, {0});
    callInterface(self->field_1A10.get(), 89, {260});
    exe::D3D9Renderer_SetSamplerStateCached(self, 0, 1, 3);
    exe::D3D9Renderer_SetSamplerStateCached(self, 0, 2, 3);
    exe::FUN(self, 0, 11, 0);
    if (self->field_1D90 == 0 && self->field_1D8A == 0) callInterface(self->field_1A10.get(), 83, {5, 2, &local, 24});
    callVirtual(self, 76 /* BindTexture */, {0, 0});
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
    exe::D3D9Renderer_SetRenderStateCached(self, 60, -1);
    callVirtual(self, 76 /* BindTexture */, {0, 0});
    call(u32(global_CE2274), 0, {s32(game::exe::var::rdata::rdata_CE4CD4)});
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
}

// B27780
s32 D3D9Renderer_DrawDebugTextureQuad512(D3D9Renderer* self, s32 arg1, u32) {
    exe::D3D9Renderer_BindPixelShader(self, 0);
    exe::D3D9Renderer_BindVertexShader(self, 0);
    callVirtual(self, 76 /* BindTexture */, {0, arg1});
    exe::FUN(self, 0, 2, 2);
    exe::FUN(self, 0, 1, 2);
    exe::FUN(self, 1, 1, 1);
    exe::FUN(self, 1, 4, 1);
    exe::D3D9Renderer_SetRenderStateCached(self, 28, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 52, 0);
    exe::D3D9Renderer_SetRenderStateCached(self, 8, 3);
    exe::D3D9Renderer_SetRenderStateCached(self, 168, 15);
    auto* child_1A10 = self->field_1A10.get();
    Object_11 local{};
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.5f;
    local.field_C = 0.5f;
    local.field_10 = 0.0f;
    local.field_14 = 0.0f;
    local.field_18 = 512.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.5f;
    local.field_24 = 0.5f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 512.0f;
    local.field_38 = 0.5f;
    local.field_3C = 0.5f;
    local.field_40 = 0.0f;
    local.field_44 = 1.0f;
    local.field_48 = 512.0f;
    local.field_4C = 512.0f;
    local.field_50 = 0.5f;
    local.field_54 = 0.5f;
    local.field_58 = 1.0f;
    local.field_5C = 1.0f;
    callInterface(child_1A10, 87, {0});
    callInterface(self->field_1A10.get(), 89, {260});
    exe::D3D9Renderer_SetSamplerStateCached(self, 0, 1, 3);
    exe::D3D9Renderer_SetSamplerStateCached(self, 0, 2, 3);
    exe::FUN(self, 0, 11, 0);
    if (self->field_1D90 == 0 && self->field_1D8A == 0) callInterface(self->field_1A10.get(), 83, {5, 2, &local, 24});
    callVirtual(self, 76 /* BindTexture */, {0, 0});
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
    exe::D3D9Renderer_SetRenderStateCached(self, 60, -1);
    return callVirtual<s32>(self, 76 /* BindTexture */, {0, 0});
}

// B27E80
// to polish: 10 places without a name
void RenderCache_ConstructBanks(RenderCache* self) {
    const s32 global_CE2220 = g_CE2220;
    auto* object = &self->field_A8;
    s32 value = 19;
    for (;;) {
        object->field_0.address = 0;
        at<s32>(object, -168) = 0;
        at<s32>(object, -164) = 0;
        at<s32>(object, -160) = 0;
        at<s32>(object, -156) = 0;
        at<s32>(object, -152) = 0;
        at<s32>(object, -148) = 0;
        at<s32>(object, -144) = 0;
        at<s32>(object, -140) = 0;
        at<u8>(object, -136) = 0;
        auto* child_0 = object->field_0.get();
        if (child_0) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
            object->field_0.address = 0;
        }
        object = advance(object, 172);
        const s32 value2 = value - 1;
        if (value - 1 < 0) return;
        value = value2;
    }
}

// B282B0
// to polish: 2 places without a name
HardwareLayoutPair* HardwareLayoutPair_Construct(HardwareLayoutPair* self, Object_16* sourceKey, s32* valueAddress) {
    const s32 value = s32(addressOf(sourceKey) - addressOf(self));
    auto* hardwareLayoutPair = self;
    for (s32 i = 0; i < sourceKey->field_10; ++i) at<s32>(hardwareLayoutPair, i * 4) = at<s32>(hardwareLayoutPair, i * 4 + value);
    self->field_10 = sourceKey->field_10;
    self->field_14 = *valueAddress;
    return self;
}

// B283F0
RendererBase* RendererBase_Construct(RendererBase* self) {
    exe::RendererPrimaryBase_Construct(self);
    auto* rendererSingletonSubobject = &self->field_C;
    exe::RendererSingletonSubobject_Construct(rendererSingletonSubobject);
    rendererSingletonSubobject->field_0 = kTable_RendererBase;
    self->field_0 = kTable_RendererBase_;
    self->field_10 = 0;
    self->field_18 = 0x40000000;
    return self;
}

// B28480
Object_18* function_B28480(Object_18* object) {
    object->field_2 = 0;
    object->field_1 = 0;
    object->field_0 = 0;
    object->field_3 = 0;
    return object;
}

// B284D0
s32 function_B284D0(RendererBase* self, s32 arg1) {
    return exe::RendererBase_ScalarDelete(advance(self, -12), arg1);
}

// B284E0
void RendererBase_Destroy(RendererBase* self) {
    auto* rendererSingletonSubobject = &self->field_C;
    self->field_0 = kTable_RendererBase_;
    rendererSingletonSubobject->field_0 = kTable_RendererBase;
    exe::RendererSingletonSubobject_Destroy(rendererSingletonSubobject);
    exe::RendererPrimaryBase_Destroy(self);
}

// B28570
void D3D9Renderer_EndStructuredRoot() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererSingletonSubobject_Destroy), "auto_render", "RendererSingletonSubobject_Destroy", GAME_MEMBER(RendererSingletonSubobject_Destroy)},
    {EXE_ROW(fn::render::CG_scalar_deleting_dtor), "auto_render", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::render::D3D9Renderer_DrawDebugFrustum), "auto_render", "D3D9Renderer_DrawDebugFrustum", GAME_MEMBER(D3D9Renderer_DrawDebugFrustum)},
    {EXE_ROW(fn::render::D3D9Renderer_DrawDebugTextureQuad320), "auto_render", "D3D9Renderer_DrawDebugTextureQuad320", GAME_MEMBER(D3D9Renderer_DrawDebugTextureQuad320)},
    {EXE_ROW(fn::render::D3D9Renderer_DrawDebugTextureQuad512), "auto_render", "D3D9Renderer_DrawDebugTextureQuad512", GAME_MEMBER(D3D9Renderer_DrawDebugTextureQuad512)},
    {EXE_ROW(fn::render::RenderCache_ConstructBanks), "auto_render", "RenderCache_ConstructBanks", GAME_MEMBER(RenderCache_ConstructBanks)},
    {EXE_ROW(fn::other::BSP_HardwareLayoutPair_Construct), "auto_render", "HardwareLayoutPair_Construct", GAME_MEMBER(HardwareLayoutPair_Construct)},
    {EXE_ROW(fn::render::BSP_RendererBase_Construct), "auto_render", "RendererBase_Construct", GAME_MEMBER(RendererBase_Construct)},
    {EXE_ROW(fn::render::function_B28480), "auto_render", "function_B28480", GAME_STDCALL(function_B28480)},
    {EXE_ROW(fn::render::function_B284D0), "auto_render", "function_B284D0", GAME_MEMBER(function_B284D0)},
    {EXE_ROW(fn::render::RendererBase_Destroy), "auto_render", "RendererBase_Destroy", GAME_MEMBER(RendererBase_Destroy)},
    {EXE_ROW(fn::render::D3D9Renderer_EndStructuredRoot), "auto_render", "D3D9Renderer_EndStructuredRoot", GAME_STDCALL(D3D9Renderer_EndStructuredRoot)},
};
extern "C" const x32::Fn k3a_00B25FE0 = GAME_MEMBER(RendererSingletonSubobject_Destroy); extern "C" void k3_00B25FE0(x32::Cpu& c) { k3a_00B25FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B283F0 = GAME_MEMBER(RendererBase_Construct); extern "C" void k3_00B283F0(x32::Cpu& c) { k3a_00B283F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B282B0 = GAME_MEMBER(HardwareLayoutPair_Construct); extern "C" void k3_00B282B0(x32::Cpu& c) { k3a_00B282B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
