// xrenderb3c4c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "own/auto/checked_iterators.h"
#include "xrenderb3c4c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb3c4c0e {
namespace {
// B3C4C0
RenderSingleton0108FED8* RenderSingleton0108FED8_Construct_Provisional(RenderSingleton0108FED8* self) {
    exe::SingletonLifetimeClient_Construct(self);
    self->field_0 = kTable_RenderSingleton0108FED8;
    return self;
}

// B3C6E0
void CockpitHelper_DrawCockpit(CockpitHelper* self, RenderCommandQueue* renderCommandQueue, s32 arg2) {
    auto* sceneNode_8 = self->sceneNode_8.get();
    if (!sceneNode_8) return;
    if (sceneNode_8->field_44 != 0) {
        letGo(sceneNode_8);
        self->sceneNode_8.address = 0;
        return;
    }
    exe::SceneNode_SetVisibilityFactor(sceneNode_8, 1.0f, 0);
    exe::Camera_SetRenderModeAndMask(self->camera_C, 12);
    const s32 value_A4 = renderCommandQueue->field_A4;
    auto* singleton = exe::RenderCommandQueue_GetSingleton(renderCommandQueue);
    exe::RenderCommandQueue_SubmitDrawable(singleton, value_A4, self->camera_C, arg2, self->sceneNode_8);
    exe::RenderCommandQueue_ExecuteAndPopLast(exe::RenderCommandQueue_GetSingleton(0));
    exe::SceneNode_SetVisibilityFactor(self->sceneNode_8, 0, 0);
    auto* sceneNode_82 = self->sceneNode_8.get();
    Object_4 local{};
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
    callVirtual(sceneNode_82, 14, {&local});
}

// B3C800
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B3C800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EHHandler_00cbed14;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word24 = ebx;
    word28 = ebp;
    word2C = esi;
    esi = ecx;
    ebx = 0;
    word20 = ebx;
    memory<u32>(esi) = game::exe::vtable::EffectsCounted;
    word30 = edi;
    word1C = esi;
    ebp = 0;
    memory<u32>(esi + 4) = 1;
    ecx = 0x458u;
    word4 = ebp;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D61854;
    memory<u32>(esi + 8) = ebp;
    memory<u32>(esi + 0xC) = ebp;
    memory<u32>(esi + 0x18) = ebp;
    enter(c, entry - 0x30, game::exe::fn::render::takeCamera, game::exe::fn::other::BSP_CockpitHelper_Construct + 0x54);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    word18 = edi;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto atB3C88D;
    word34 = game::exe::var::text::CockpitCamera;  // "CockpitCamera"
    ecx = entry - 0x14;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_CockpitHelper_Construct + 0x71);  // NativeString_Assign
    eax = entry - 0x14;
    ebx = 1;
    word34 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(2);
    word20 = ebx;
    enter(c, entry - 0x34, game::exe::fn::render::startCamera, game::exe::fn::other::BSP_CockpitHelper_Construct + 0x8B);  // Camera_Construct
    goto atB3C88F;
atB3C88D:
    eax = 0;
atB3C88F:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esi + 0xC) = eax;
    word4 = ebp;
    if (zero) goto atB3C8BA;
    ecx = word10;
    if (ecx == ebp) goto atB3C8BA;
    eax = word14;
    word34 = 1;
    eax += 1;
    word38 = eax;
    word3C = ecx;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xB3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xBA);  // SizedStoragePool_ReturnBlock
atB3C8BA:
    fpu.push(optics::cockpitDetailNear);
    word34 = ecx;
    ecx = memory<u32>(esi + 0xC);
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x34, game::exe::fn::camera::setValue1D4, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xCC);  // Camera_SetNearPlane
    fpu.push(optics::cockpitDetailFar);
    word34 = ecx;
    ecx = memory<u32>(esi + 0xC);
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x34, game::exe::fn::planes::BSP_Camera_SetFarPlane, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xDE);  // Camera_SetFarPlane
    ecx = memory<u32>(esi + 0xC);
    word34 = 6;
    enter(c, entry - 0x34, game::exe::fn::render::clearFlags, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xE8);  // Camera_SetClearFlags
    fpu.push(1.0);
    word34 = ecx;
    part<float>(word34, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xC);
    enter(c, entry - 0x34, game::exe::fn::camera::BSP_Camera_SetClearDepth, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xF6);  // Camera_SetClearDepth
    word34 = 0x34u;
    enter(c, entry - 0x34, game::exe::fn::crt::newMemory, game::exe::fn::other::BSP_CockpitHelper_Construct + 0xFD);  // operator_new_00bf681b
    word18 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atB3C918;
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::render::startViewport, game::exe::fn::other::BSP_CockpitHelper_Construct + 0x114);  // Viewport_Construct
    edi = eax;
    goto atB3C91A;
atB3C918:
    edi = 0;
atB3C91A:
    ecx = memory<u32>(esi + 0xC);
    word34 = edi;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x34, game::exe::fn::render::setViewport, game::exe::fn::other::BSP_CockpitHelper_Construct + 0x128);  // Camera_SetViewport
    ecx = edi + 4;
    word34 = ecx;
    enter(c, entry - 0x34, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_CockpitHelper_Construct + 0x132);
    if (eax != 0) goto atB3C93E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x30, eax, game::exe::fn::other::BSP_CockpitHelper_Construct + 0x13E);
atB3C93E:
    ecx = wordC;
    edi = word30;
    eax = esi;
    esi = word2C;
    ebp = word28;
    ebx = word24;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// B3C960
void CockpitHelper_BeginFrame(CockpitHelper* self, Camera* camera, u32) {
    auto* sceneNode_8 = self->sceneNode_8.get();
    if (sceneNode_8) {
        if (sceneNode_8->field_44 == 0) {
            const s32 size = exe::Viewport_GetSize(exe::Camera_GetViewport(camera));
            exe::Viewport_SetDimensions(exe::Camera_GetViewport(self->camera_C), size);
            exe::Camera_SetFieldOfView(self->camera_C, optics::camera(camera).angle);
            exe::Camera_SetSystemFogOwner(self->camera_C, optics::fogAddress(camera));
            exe::Camera_SetAspectRatio(self->camera_C, camera->field_1C8);
            auto* sceneNode_82 = self->sceneNode_8.get();
            if (!(sceneNode_82->field_5C & 2)) exe::Transform_RefreshWorldMatrix(sceneNode_82);
            if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
            struct { Object_10 part; u8 rest[4]; } local_{};
            Object_10& local = local_.part;
            local.field_10 = camera->position;
            auto* sceneNode_83 = self->sceneNode_8.get();
            const s32 value = sceneNode_83->field_5C & 2;
            local.field_14 = camera->field_124;
            local.field_18 = camera->field_128;
            if (value == 0) exe::Transform_RefreshWorldMatrix(sceneNode_83);
            local.field_1C = sceneNode_83->worldPosition;
            local.field_20 = sceneNode_83->field_124;
            local.field_24 = sceneNode_83->field_128;
            local.field_0 = local.field_1C - local.field_10;
            local.field_4 = local.field_20 - local.field_14;
            local.field_8 = local.field_24 - local.field_18;
            const s32 viewMatrix = exe::Camera_GetViewMatrix(camera);
            std::memcpy(&local.field_6C, pointer<void>(viewMatrix), 64u);
            auto* sceneNode_84 = self->sceneNode_8.get();
            local.field_9C = 0.0f;
            local.field_A0 = 0.0f;
            local.field_A4 = 0.0f;
            if (!(sceneNode_84->field_5C & 2)) exe::Transform_RefreshWorldMatrix(sceneNode_84);
            const float x_0 = local.field_0;
            std::memcpy(&local.field_2C, &sceneNode_84->worldPlace, 64u);
            auto* sceneNode_85 = self->sceneNode_8.get();
            local.field_5C = x_0;
            local.field_60 = local.field_4;
            local.field_64 = local.field_8;
            callVirtual(sceneNode_85, 13, {&local.field_2C});
            exe::Camera_SetViewMatrix(self->camera_C, &local.field_6C);
            auto* lightingOwner = exe::Scene_GetLightingOwner(self->sceneNode_8->root);
            exe::SceneNode_SetVisibilityFactor(self->sceneNode_8, 1.0f, 0);
            auto* object_12 = g_F8BBF0.get();
            if (object_12->field_C != 0 && object_12->field_D != 0 && lightingOwner) {
                auto* child_1C = lightingOwner->field_1C.get();
                auto* child_1C2 = (*child_1C).get();
                checked::checkIterator(addressOf(child_1C2) != addressOf(child_1C));
                auto* shadowMapOwner = exe::Light_GetShadowMapOwner(child_1C2->light_8);
                if (shadowMapOwner) {
                    auto* result = callVirtual<Object_15*>(self->sceneNode_8.get(), 17, {&local});
                    auto* camera_C = self->camera_C.get();
                    const s32 value2 = camera_C->flags & 2;
                    local.field_28 = result->field_C;
                    if (value2 == 0) exe::Transform_RefreshWorldMatrix(camera_C);
                    local.field_0 = camera_C->position;
                    local.field_4 = camera_C->field_124;
                    auto* camera_C2 = self->camera_C.get();
                    local.field_8 = camera_C->field_128;
                    float x_28 = local.field_28;
                    local.field_10 = local.field_0 + x_28;
                    local.field_14 = local.field_4 + x_28;
                    local.field_18 = local.field_8 + x_28;
                    if (!(camera_C2->flags & 2)) {
                        exe::Transform_RefreshWorldMatrix(camera_C2);
                        x_28 = local.field_28;
                    }
                    auto* camera_C3 = self->camera_C.get();
                    local.field_0 = camera_C2->position;
                    auto* sceneNode_86 = self->sceneNode_8.get();
                    local.field_4 = camera_C2->field_124;
                    local.field_8 = camera_C2->field_128;
                    local.field_1C = local.field_0 - x_28;
                    local.field_20 = local.field_4 - x_28;
                    local.field_24 = local.field_8 - x_28;
                    exe::DirectionalShadowOwner_RenderSingleView(shadowMapOwner, sceneNode_86, camera_C3, &local.field_1C, &local.field_10);
                    exe::RenderCommandQueue_ExecuteAndPopLast(exe::RenderCommandQueue_GetSingleton(0));
                }
            }
        }
        else {
            letGo(sceneNode_8);
            self->sceneNode_8.address = 0;
        }
    }
}

// B3CD40
bool D3D9Surface_LockRect(D3D9Surface* self, s32 arg1, s32 arg2, s32 arg3) {
    callInterface(self->field_2C.get(), 13, {arg1, arg2, arg3});
    return true;
}

// B3CD60
s32 D3D9Surface_UnlockRect(D3D9Surface* self) {
    return callInterface<s32>(self->field_2C.get(), 14, {});
}

// B3CD70
s32 D3D9Surface_LoadFromSurface(D3D9Surface* self, Object_19* object, s32 arg2, s32 arg3) {
    return (exe::function_C2DFD4(self->field_2C, 0, arg3, object->field_2C, 0, arg2, 1, 0) != 0 ? -1 : 0) + 1;
}

// B3CDA0
void D3D9Surface_StretchFrom(D3D9Surface* self, Object_20* object) {
    auto* child_2C = self->field_2C.get();
    Object_21 local{};
    local.field_0.address = 0;
    callInterface(child_2C, 3, {&local});
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = callVirtual<s32>(self, 7 /* GetWidth */);
    const s32 result = callVirtual<s32>(self, 8 /* GetHeight */);
    auto* child_2C2 = self->field_2C.get();
    const s32 value_2C = object->field_2C;
    local.field_10 = result;
    callInterface(local.field_0.get(), 34, {value_2C, 0, child_2C2, &local.field_4, 2});
    callInterface(local.field_0.get(), 2, {});
}

// B3D7B0
s32 D3D9Texture_DispatchRetainedRelease(D3D9Texture* self) {
    return callVirtual<s32>(self, 8 /* ReleaseCachedLevelsForReset */);
}

// B3D9B0
void TextureSurfaceCache_Reserve(TextureSurfaceCache* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            object->items_0[i].field_0 = child_0->items_0[i].field_0;
            object->items_0[i].field_4 = child_0->items_0[i].field_4;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B3DA20
void TextureSurfaceCache_Resize(TextureSurfaceCache* self, s32 arg1) {
    if (arg1 > self->field_8) exe::TextureSurfaceCache_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* object = &self->field_0->items_0[i];
        if (object) {
            object->field_0 = 0;
            object->field_4 = 0;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderSingleton0108FED8_Construct_Provisiona), "auto_render", "RenderSingleton0108FED8_Construct_Provisional", GAME_MEMBER(RenderSingleton0108FED8_Construct_Provisional)},
    {EXE_ROW(fn::render::drawCockpit), "auto_render", "CockpitHelper_DrawCockpit", GAME_MEMBER(CockpitHelper_DrawCockpit)},
    {EXE_ROW(fn::other::BSP_CockpitHelper_Construct), "auto_render", "CockpitHelper_Construct", enter_B3C800},
    {EXE_ROW(fn::render::startCockpit), "auto_render", "CockpitHelper_BeginFrame", GAME_MEMBER(CockpitHelper_BeginFrame)},
    {EXE_ROW(fn::render::D3D9Surface_LockRect), "auto_render", "D3D9Surface_LockRect", GAME_MEMBER(D3D9Surface_LockRect)},
    {EXE_ROW(fn::render::D3D9Surface_UnlockRect), "auto_render", "D3D9Surface_UnlockRect", GAME_MEMBER(D3D9Surface_UnlockRect)},
    {EXE_ROW(fn::render::D3D9Surface_LoadFromSurface), "auto_render", "D3D9Surface_LoadFromSurface", GAME_MEMBER(D3D9Surface_LoadFromSurface)},
    {EXE_ROW(fn::d3D9Surface::stretchFrom), "auto_render", "D3D9Surface_StretchFrom", GAME_MEMBER(D3D9Surface_StretchFrom)},
    {EXE_ROW(fn::render::D3D9Texture_DispatchRetainedRelease), "auto_render", "D3D9Texture_DispatchRetainedRelease", GAME_MEMBER(D3D9Texture_DispatchRetainedRelease)},
    {EXE_ROW(fn::render::BSP_TextureSurfaceCache_Reserve), "auto_render", "TextureSurfaceCache_Reserve", GAME_MEMBER(TextureSurfaceCache_Reserve)},
    {EXE_ROW(fn::render::TextureSurfaceCache_Resize), "auto_render", "TextureSurfaceCache_Resize", GAME_MEMBER(TextureSurfaceCache_Resize)},
};
extern "C" const x32::Fn k3a_00B3C960 = GAME_MEMBER(CockpitHelper_BeginFrame); extern "C" void k3_00B3C960(x32::Cpu& c) { k3a_00B3C960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3CDA0 = GAME_MEMBER(D3D9Surface_StretchFrom); extern "C" void k3_00B3CDA0(x32::Cpu& c) { k3a_00B3CDA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3C4C0 = GAME_MEMBER(RenderSingleton0108FED8_Construct_Provisional); extern "C" void k3_00B3C4C0(x32::Cpu& c) { k3a_00B3C4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3C6E0 = GAME_MEMBER(CockpitHelper_DrawCockpit); extern "C" void k3_00B3C6E0(x32::Cpu& c) { k3a_00B3C6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3C800 = enter_B3C800; extern "C" void k3_00B3C800(x32::Cpu& c) { k3a_00B3C800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3D9B0 = GAME_MEMBER(TextureSurfaceCache_Reserve); extern "C" void k3_00B3D9B0(x32::Cpu& c) { k3a_00B3D9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
