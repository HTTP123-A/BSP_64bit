// xrenderb1d8a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb1d8a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb1d8a0e {
namespace {
// B1D8A0
void RenderBatchPool_DestroySlots(RenderBatchPool* self) {
    for (s32 i = 0; i < self->field_4; ++i) exe::free(self->field_0.get()[i]);
    exe::RenderBatchPool_ResizeSlots(self, 0);
    exe::free_BF6989(self->field_0);
}

// B1D950
// to polish: 5 places without a name, block left with break
void RenderCommand_ExecuteBatches(RenderCommand* self) {
    if (!exe::D3D9Renderer_CanExecuteCommand(g_F8D394)) return;
    auto* instanceGroup_28 = self->instanceGroup_28.get();
    Camera* camera_4 = pointer<Camera>(at<s32>(instanceGroup_28, 8));
    Object_6* object = pointer<Object_6>(at<s32>(instanceGroup_28, 20));
    Object_4 local{};
    local.camera_4.address = addressOf(camera_4);
    callVirtual(g_F8D394.get(), 38 /* BindFrameTargets */, {object});
    exe::Camera_ExecuteFrameCommand(camera_4);
    exe::ShaderConstants_GatherAndUploadSystemPrefix(self->text, camera_4);
    auto* renderDiagnostics = g_F8D39C.get();
    if (renderDiagnostics) exe::RenderDiagnostics_SetCommandLabel(renderDiagnostics, &self->context);
    callVirtual(g_F8D394.get(), 69 /* CommandHookNoOp */, {&self->field_1C});
    if (callVirtual<bool>(g_F8D394.get(), 11 /* IsFrameActive */)) {
        s32 value{};
        RenderCommand* renderCommand_8{};
        do {
            if (g_108D6DC == 0) {
                auto* renderBatch_C = self->renderBatch_C.get();
                auto* renderCommand = as<RenderCommand>(&self->renderBatch_C);
                local.renderCommand_8.address = addressOf(renderCommand);
                if (exe::RenderBatch_GetCount(renderBatch_C) > 50) {
                    auto* renderBatch_10 = self->renderBatch_10.get();
                    if (exe::RenderBatch_GetCount(renderBatch_10) > 50) {
                        s32 value2 = 0;
                        do {
                            at<s32>(pointer<u8>(renderCommand->table), 8) = value2;
                            auto* singleton = exe::FrameJobPool_GetSingleton(0);
                            Object_10* table = pointer<Object_10>(renderCommand->table);
                            self = as<RenderCommand>(&singleton->field_4);
                            callVirtual(self, 1, {exe::RenderBatchPreparationJob_GetSingleton(0), table});
                            ++value2;
                            renderCommand = advance(renderCommand, 4);
                        } while (value2 < 2);
                        auto* singleton2 = exe::FrameJobPool_GetSingleton(0);
                        call(u32(singleton2->field_4->field_8), &singleton2->field_4, {1});
                        camera_4 = local.camera_4.get();
                        renderCommand_8 = local.renderCommand_8.get();
                        value = 0;
                        break;
                    }
                }
            }
            renderCommand_8 = as<RenderCommand>(&self->renderBatch_C);
            self = renderCommand_8;
            s32 value3 = 0;
            do {
                callVirtual(pointer<void>(self->table), 3, {value3});
                ++value3;
                self = advance(self, 4);
            } while (value3 < 2);
            value = 0;
        } while (false);
        do {
            callVirtual(pointer<void>(renderCommand_8->table), 2, {value, camera_4});
            ++value;
            renderCommand_8 = advance(renderCommand_8, 4);
        } while (value < 2);
    }
    exe::RenderDiagnostics_ResetCommandLabel(self);
}

// B1DB30
// to polish: 8 places without a name
void RenderQueueRows_Reserve(RenderQueueRows* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 20);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 20;
        auto* string = as<String>(&new_->items_0[value]);
        if (string) {
            auto* string2 = as<String>(&self->field_0->items_0[value]);
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            at<float>(string, 8) = at<float>(string2, 8);
            at<float>(string, 12) = at<float>(string2, 12);
            at<float>(string, 16) = at<float>(string2, 16);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 20 + 4));
        auto* p = as<s32>(child_0 + j);
        if (sizedStoragePool) {
            const s32 value3 = *p + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B1E930
RenderBatchPool* RenderBatchPool_DeletingDestructor(RenderBatchPool* self, s32 extra, u32 arg1) {
    g_108FE8C.address = 0;
    self->field_0.address = addressOf(pointer<s32>(kText_A));
    exe::RenderBatchPool_DestroySlots(&self->field_4, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// B1EB80
void ShadowQueue_AppendCommand(ShadowQueue* self, InstanceGroups* instanceGroups, s32 arg2) {
    const s32 value_1C = self->field_1C;
    auto* renderCommandPointers = &self->field_14;
    if (self->field_14.field_4 == value_1C) {
        s32 value = value_1C * 2;
        if (value <= 1) value = 1;
        exe::RenderCommandPointers_Reserve(renderCommandPointers, value);
    }
    auto* p = as<Ref<InstanceGroups>>(renderCommandPointers->field_0.get() + renderCommandPointers->field_4);
    if (p) (*p).address = addressOf(instanceGroups);
    ++renderCommandPointers->field_4;
    if (u8(arg2) != 0) {
        exe::Scene_TraverseVisibleNodes(instanceGroups->scene_4, instanceGroups->field_28);
        exe::InstanceGroups_UploadAndQueue(instanceGroups);
    }
}

// B1EBE0
void RenderCommandQueue_Execute(RenderCommandQueue* self) {
    for (s32 i = 0; i < self->field_14.field_4; ++i) {
        auto* instanceGroup_28 = self->field_14.field_0.get()[i]->instanceGroup_28.get();
        auto* instanceGroup_30 = self->instanceGroup_30.get();
        if (instanceGroup_30 != instanceGroup_28) {
            self->instanceGroup_30.address = addressOf(instanceGroup_28);
            hold(instanceGroup_28);
            if (instanceGroup_30 && call<s32>(imported(kImport_InterlockedDecrement), 0, {instanceGroup_30 + 4}) == 0) {
                callVirtual(instanceGroup_30, 0);
            }
        }
        callVirtual(self->field_14.field_0.get()[i].get(), 0 /* ExecuteBatches */);
        auto* instanceGroup_302 = self->instanceGroup_30.get();
        if (instanceGroup_302) {
            letGo(instanceGroup_302);
            self->instanceGroup_30.address = 0;
        }
        if (self->field_20 == 0) {
            auto* renderCommand = self->field_14.field_0.get()[i].get();
            if (renderCommand) {
                exe::RenderCommand_Destroy(renderCommand);
                exe::free(renderCommand);
            }
        }
    }
    if (self->field_20 == 0) exe::RenderCommandPointers_ResizeCleared(&self->field_14, 0);
}

// B1F170
RenderCommand* RenderCommand_Construct(RenderCommand* self, ShaderConstants* shaderConstants, Camera* camera, Object_6* object) {
    self->table = kTable_RenderCommand;
    self->text.address = 0;
    self->context.length = 0;
    self->context.characters.address = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->instanceGroup_28.address = 0;
    self->grouping.address = 0;
    self->instanceGroup_30.address = 0;
    self->field_34 = 0;
    self->instanceGroup_38.address = 0;
    self->instanceGroup_3C.address = 0;
    self->field_40 = 0;
    exe::RenderCommand_InitializeContextAndBatches(self, shaderConstants, camera, camera, object);
    return self;
}

// B1F1F0
RenderCommand* RenderCommand_ConstructWithSeparateOwner(RenderCommand* self, ShaderConstants* shaderConstants, Camera* camera, Camera* camera2, Object_6* object) {
    self->table = kTable_RenderCommand;
    self->text.address = 0;
    self->context.length = 0;
    self->context.characters.address = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->instanceGroup_28.address = 0;
    self->grouping.address = 0;
    self->instanceGroup_30.address = 0;
    self->field_34 = 0;
    self->instanceGroup_38.address = 0;
    self->instanceGroup_3C.address = 0;
    self->field_40 = 0;
    exe::RenderCommand_InitializeContextAndBatches(self, shaderConstants, camera, camera2, object);
    return self;
}

// B1F280
RenderCommandQueue* RenderCommandQueue_Construct(RenderCommandQueue* self) {
    self->commands = kTable_RenderCommandQueue;
    self->field_4 = 0;
    self->field_8.field_0 = 0;
    self->field_8.field_4 = 0;
    self->field_8.field_8 = 0;
    self->field_14.field_0.address = 0;
    self->field_14.field_4 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->instanceGroup_30.address = 0;
    if (self->field_20 == 2) callVirtual(g_F8D394.get(), 71 /* StopWorkerMode */);
    self->field_20 = 0;
    auto* object = &self->field_8;
    s32 value = 2;
    for (;;) {
        at<u8>(object, -4) = 0;
        object->field_0 = 0;
        object = advance(object, 8);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    self->field_8.field_0 = 0;
    self->field_4 = 1;
    self->field_8.field_8 = 0;
    self->field_8.field_4 = 1;
    return self;
}

// ---- functions whose arguments come in registers
void enter_B1E930(Cpu& c) { enterPrivate(c, 1, [&] { return RenderBatchPool_DeletingDestructor(incoming<RenderBatchPool*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderBatchPool_DestroySlots), "auto_render", "RenderBatchPool_DestroySlots", GAME_MEMBER(RenderBatchPool_DestroySlots)},
    {EXE_ROW(fn::render::RenderCommand_ExecuteBatches), "auto_render", "RenderCommand_ExecuteBatches", GAME_MEMBER(RenderCommand_ExecuteBatches)},
    {EXE_ROW(fn::render::BSP_RenderQueueRows_Reserve), "auto_render", "RenderQueueRows_Reserve", GAME_MEMBER(RenderQueueRows_Reserve)},
    {s32(game::exe::fn::render::BSP_RenderBatchPool_DeletingDestructor), "auto_render", "RenderBatchPool_DeletingDestructor", enter_B1E930},
    {EXE_ROW(fn::render::BSP_ShadowQueue_AppendCommand), "auto_render", "ShadowQueue_AppendCommand", GAME_MEMBER(ShadowQueue_AppendCommand)},
    {EXE_ROW(fn::render::drawQueue), "auto_render", "RenderCommandQueue_Execute", GAME_MEMBER(RenderCommandQueue_Execute)},
    {EXE_ROW(fn::render::BSP_RenderCommand_Construct), "auto_render", "RenderCommand_Construct", GAME_MEMBER(RenderCommand_Construct)},
    {EXE_ROW(fn::render::BSP_RenderCommand_ConstructWithSeparateOwner), "auto_render", "RenderCommand_ConstructWithSeparateOwner", GAME_MEMBER(RenderCommand_ConstructWithSeparateOwner)},
    {EXE_ROW(fn::render::RenderCommandQueue_Construct), "auto_render", "RenderCommandQueue_Construct", GAME_MEMBER(RenderCommandQueue_Construct)},
};
extern "C" const x32::Fn k3a_00B1EB80 = GAME_MEMBER(ShadowQueue_AppendCommand); extern "C" void k3_00B1EB80(x32::Cpu& c) { k3a_00B1EB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1EBE0 = GAME_MEMBER(RenderCommandQueue_Execute); extern "C" void k3_00B1EBE0(x32::Cpu& c) { k3a_00B1EBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F170 = GAME_MEMBER(RenderCommand_Construct); extern "C" void k3_00B1F170(x32::Cpu& c) { k3a_00B1F170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F1F0 = GAME_MEMBER(RenderCommand_ConstructWithSeparateOwner); extern "C" void k3_00B1F1F0(x32::Cpu& c) { k3a_00B1F1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1DB30 = GAME_MEMBER(RenderQueueRows_Reserve); extern "C" void k3_00B1DB30(x32::Cpu& c) { k3a_00B1DB30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
