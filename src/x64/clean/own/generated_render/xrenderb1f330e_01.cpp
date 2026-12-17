// xrenderb1f330e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb1f330e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb1f330e {
namespace {
// B1F330
void RenderCommandQueue_Destroy(RenderCommandQueue* self) {
    self->commands = kTable_RenderCommandQueue;
    exe::RenderCommandQueue_Execute(self);
    auto* renderQueueRows = &self->field_24;
    exe::RenderQueueRows_Resize(renderQueueRows, 0);
    exe::free(renderQueueRows->field_0);
    auto* renderCommandPointers = &self->field_14;
    exe::RenderCommandPointers_ResizeCleared(renderCommandPointers, 0);
    exe::free(renderCommandPointers->field_0);
    g_F8D440 = 0;
    self->commands = kText_A;
}

// B1F5E0
void RenderCommandQueue_SubmitDrawable(RenderCommandQueue* self, s32 arg1, Object_4* object, s32 arg3, Object_5* object2) {
    auto* allocate2 = as<RenderCommand>(allocate(68u));
    InstanceGroups* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::RenderCommand_Construct(allocate2, arg1, object, arg3);
    }
    const s32 value_1C = self->field_1C;
    auto* renderCommandPointers = &self->field_14;
    if (renderCommandPointers->field_4 == value_1C) {
        s32 value = value_1C * 2;
        if (value <= 1) value = 1;
        exe::RenderCommandPointers_Reserve(renderCommandPointers, value);
    }
    Ref<InstanceGroups>* p = pointer<Ref<InstanceGroups>>(renderCommandPointers->field_0 + renderCommandPointers->field_4 * 4);
    if (p) (*p).address = addressOf(construct);
    ++renderCommandPointers->field_4;
    if (object2->field_48 & object->field_19C) {
        callVirtual(object2, 8, {construct->field_28, 0, 1.0f, 0});
        exe::InstanceGroups_UploadAndQueue(construct);
    }
}

// B1F850
Viewport* Viewport_Construct(Viewport* self) {
    self->table = kTable_LogicalTextureBase;
    self->users = 1;
    self->table = kTable_Viewport;
    self->field_18 = 0.0f;
    self->field_8 = 0;
    self->field_C = 0;
    self->width = 640;
    self->height = 480;
    self->field_1C = 1.0f;
    auto* result = callVirtual<Object_9*>(g_F8D394.get(), 12);
    self->width = result->field_C;
    auto* result2 = callVirtual<Object_10*>(g_F8D394.get(), 12);
    self->height = result2->field_10;
    self->field_20 = 0;
    return self;
}

// B1F8F0
Viewport* Viewport_DeletingDestructor(Viewport* self, u32 arg1) {
    self->table = kTable_Viewport;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// B1F9F0
void FrameTargets_ResizeRecords(FrameTargets* self, s32 arg1) {
    if (arg1 > self->actualGroupProfile00d5e600) exe::FrameTargets_ReserveRecordStorage(self, arg1);
    const s32 users = self->users;
    if (users < arg1) {
        s32 value = users * 16;
        s32 value2 = arg1 - users;
        for (;;) {
            Object_13* object = pointer<Object_13>(self->table + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
            }
            value += 16;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->users) --self->users;
    self->users = arg1;
}

// B1FC00
// to polish: 4 places without a name
void FrameTargets_Destroy(FrameTargets* self) {
    self->table = kTable_FrameTargets;
    auto* object = &self->field_28;
    s32 value = 4;
    for (;;) {
        Object_14* object2 = pointer<Object_14>(at<s32>(object, -32));
        if (object2) {
            letGo(object2);
            at<s32>(object, -32) = 0;
        }
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callInterface(child_0, 2, {});
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        letGo(child_18);
        self->field_18.address = 0;
    }
    auto* child_38 = self->field_38.get();
    if (child_38) {
        callInterface(child_38, 2, {});
        self->field_38.address = 0;
    }
    auto* frameTargets = advance(self, 28);
    exe::FrameTargets_ResizeRecords(frameTargets, 0);
    exe::free(frameTargets->table);
    exe::RefCounted_DestroyBase(self);
}

// B1FEE0
float function_B1FEE0(D3D9Renderer* self) {
    return self->field_196C;
}

// B20C50
bool Platform_IsActiveAndFocused(Platform* self) {
    if (self->field_41 != 0) {
        const s32 result = call<s32>(imported(kImport_GetFocus), 0);
        if (result == self->field_30) return true;
    }
    return false;
}

// B21110
void Renderer_DestroyOptionalGuard(Renderer* self) {
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self->renderer_4, self->table);
}

// B21740
void D3D9Renderer_StartWorker(D3D9Renderer* self, s32 arg1, s32 arg2, s32 arg3) {
    if (self->renderWorker_1970) {
        exe::Renderer_SetOptionalSynchronization(1);
        exe::RenderWorker_Start(self->renderWorker_1970, arg1, arg2, arg3);
    }
}

// B22360
void RendererRecordGuard_DestroyBase(RendererRecordGuard* self) {
    g_108D5A0 = 0;
    self->field_0 = kText_A;
}

// B22940
// to polish: 7 places without a name
void RendererRecords20_Reserve(RendererRecords20* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 20);
    Object_23* object = pointer<Object_23>(new_ + 8);
    const s32 value = -8 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 20) != pointer<Object_23>(0x8)) {
            auto* object2 = as<Object_24>(advance(object, i * 20 + value + self->field_0));
            at<float>(object, i * 20 + -8) = object2->field_0;
            at<float>(object, i * 20 + -4) = object2->field_4;
            at<float>(object, i * 20) = object2->field_8;
            at<float>(object, i * 20 + 4) = object2->field_C;
            at<s32>(object, i * 20 + 8) = object2->field_10;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RenderCommandQueue_Destroy), "auto_render", "RenderCommandQueue_Destroy", GAME_MEMBER(RenderCommandQueue_Destroy)},
    {EXE_ROW(fn::render::BSP_RenderCommandQueue_SubmitDrawable), "auto_render", "RenderCommandQueue_SubmitDrawable", GAME_MEMBER(RenderCommandQueue_SubmitDrawable)},
    {EXE_ROW(fn::render::startViewport), "auto_render", "Viewport_Construct", GAME_MEMBER(Viewport_Construct)},
    {EXE_ROW(fn::render::Viewport_DeletingDestructor), "auto_render", "Viewport_DeletingDestructor", GAME_MEMBER(Viewport_DeletingDestructor)},
    {EXE_ROW(fn::ai::BSP_FrameTargets_ResizeRecords), "auto_render", "FrameTargets_ResizeRecords", GAME_MEMBER(FrameTargets_ResizeRecords)},
    {EXE_ROW(fn::render::FrameTargets_Destroy), "auto_render", "FrameTargets_Destroy", GAME_MEMBER(FrameTargets_Destroy)},
    {EXE_ROW(fn::render::function_B1FEE0), "auto_render", "function_B1FEE0", GAME_MEMBER(function_B1FEE0)},
    {EXE_ROW(fn::other::BSP_Platform_IsActiveAndFocused), "auto_render", "Platform_IsActiveAndFocused", GAME_MEMBER(Platform_IsActiveAndFocused)},
    {EXE_ROW(fn::render::Renderer_DestroyOptionalGuard), "auto_render", "Renderer_DestroyOptionalGuard", GAME_MEMBER(Renderer_DestroyOptionalGuard)},
    {EXE_ROW(fn::render::D3D9Renderer_StartWorker), "auto_render", "D3D9Renderer_StartWorker", GAME_MEMBER(D3D9Renderer_StartWorker)},
    {EXE_ROW(fn::render::RendererRecordGuard_DestroyBase), "auto_render", "RendererRecordGuard_DestroyBase", GAME_MEMBER(RendererRecordGuard_DestroyBase)},
    {EXE_ROW(fn::render::BSP_RendererRecords20_Reserve), "auto_render", "RendererRecords20_Reserve", GAME_MEMBER(RendererRecords20_Reserve)},
};
extern "C" const x32::Fn k3a_00B1F5E0 = GAME_MEMBER(RenderCommandQueue_SubmitDrawable); extern "C" void k3_00B1F5E0(x32::Cpu& c) { k3a_00B1F5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F850 = GAME_MEMBER(Viewport_Construct); extern "C" void k3_00B1F850(x32::Cpu& c) { k3a_00B1F850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F9F0 = GAME_MEMBER(FrameTargets_ResizeRecords); extern "C" void k3_00B1F9F0(x32::Cpu& c) { k3a_00B1F9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B20C50 = GAME_MEMBER(Platform_IsActiveAndFocused); extern "C" void k3_00B20C50(x32::Cpu& c) { k3a_00B20C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B22940 = GAME_MEMBER(RendererRecords20_Reserve); extern "C" void k3_00B22940(x32::Cpu& c) { k3a_00B22940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
