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

// B1DDD0
// to polish: 9 places without a name
void RenderCommand_Destroy(RenderCommand* self) {
    self->table = kTable_RenderCommand;
    auto* renderCommand = as<RenderCommand>(&self->renderBatch_C);
    auto* p = pointer<char>(0x2);
    char* p2{};
    for (;;) {
        Object_10* table = pointer<Object_10>(renderCommand->table);
        letGo(table);
        renderCommand = advance(renderCommand, 4);
        p2 = p - 1;
        if (p == pointer<char>(0x1)) break;
        p = p2;
    }
    auto* grouping = self->grouping.get();
    if (grouping != advance(grouping, s32(self->instanceGroup_30.address) * 4)) {
        do {
            char* p3 = pointer<char>(at<s32>(grouping, 0));
            if (p3 != p2) {
                exe::InstanceGroup_Destroy(p3);
                exe::free(p3);
                at<s32>(grouping, 0) = addressOf(p2);
            }
            grouping += 4;
        } while (grouping != advance(self->grouping.get(), s32(self->instanceGroup_30.address) * 4));
    }
    auto* text2 = self->text.get();
    if (addressOf(text2) != addressOf(p2)) {
        letGo(text2);
        self->text.address = addressOf(p2);
    }
    auto* instanceGroup_28 = self->instanceGroup_28.get();
    if (instanceGroup_28 != p2) {
        letGo(instanceGroup_28);
        self->instanceGroup_28.address = addressOf(p2);
    }
    const s32 value_40 = self->field_40;
    if (value_40 < s32(addressOf(p2)) && value_40 < 1) {
        auto* new_ = as<char>(exe::operator_new(4));
        if (s32(self->instanceGroup_3C.address) > s32(addressOf(p2))) {
            auto* p4 = new_;
            s32 value = 0;
            do {
                if (p4 != p2) at<s32>(p4, 0) = at<s32>(self->instanceGroup_38.get(), value * 4);
                ++value;
                p4 += 4;
            } while (value < s32(self->instanceGroup_3C.address));
        }
        exe::free_BF6989(self->instanceGroup_38);
        self->instanceGroup_38.address = addressOf(new_);
        self->field_40 = 1;
    }
    auto* instanceGroup_3C = self->instanceGroup_3C.get();
    if (s32(addressOf(instanceGroup_3C)) < s32(addressOf(p2))) {
        s32 value2 = s32(addressOf(instanceGroup_3C)) * 4;
        do {
            auto* p5 = as<Ref<char>>(self->instanceGroup_38.get() + value2);
            if (p5) (*p5).address = addressOf(p2);
            value2 += 4;
        } while (value2 < 0);
    }
    while (s32(self->instanceGroup_3C.address) > s32(addressOf(p2))) {
        self->instanceGroup_3C.address = addressOf(self->instanceGroup_3C.get() - 1);
    }
    self->instanceGroup_3C.address = addressOf(p2);
    exe::free_BF6989(self->instanceGroup_38);
    const s32 value_34 = self->field_34;
    if (value_34 < s32(addressOf(p2)) && value_34 < 1) {
        auto* new_2 = as<char>(exe::operator_new(4));
        if (s32(self->instanceGroup_30.address) > s32(addressOf(p2))) {
            auto* p6 = new_2;
            s32 value3 = 0;
            do {
                if (p6 != p2) at<s32>(p6, 0) = at<s32>(self->grouping.get(), value3 * 4);
                ++value3;
                p6 += 4;
            } while (value3 < s32(self->instanceGroup_30.address));
        }
        exe::free_BF6989(self->grouping);
        self->grouping.address = addressOf(new_2);
        self->field_34 = 1;
    }
    auto* instanceGroup_30 = self->instanceGroup_30.get();
    if (s32(addressOf(instanceGroup_30)) < s32(addressOf(p2))) {
        s32 value4 = s32(addressOf(instanceGroup_30)) * 4;
        do {
            auto* p7 = as<Ref<char>>(self->grouping.get() + value4);
            if (p7) (*p7).address = addressOf(p2);
            value4 += 4;
        } while (value4 < 0);
    }
    while (s32(self->instanceGroup_30.address) > s32(addressOf(p2))) {
        self->instanceGroup_30.address = addressOf(self->instanceGroup_30.get() - 1);
    }
    self->instanceGroup_30.address = addressOf(p2);
    exe::free_BF6989(self->grouping);
    auto* characters = self->context.characters.get();
    if (characters != p2) {
        const s32 value5 = self->context.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value5, 1);
    }
}

// B1E870
Object_16* RenderBatchPool_GetSingleton() {
    auto* object_16 = g_108FE8C.get();
    if (object_16) return object_16;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_108FE8C) {
        auto* allocate2 = as<Object_16>(allocate(16u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_4.field_0.address = 0;
            allocate2->field_4.field_4 = 0;
            allocate2->field_C = 0;
            allocate2->field_0 = kTable_RenderBatchPool;
        }
        g_108FE8C.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_108FE8C);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_162 = g_108FE8C.get();
    return object_162;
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

// B1EDC0
// to polish: 16 places without a name
void RenderCommand_InitializeContextAndBatches(RenderCommand* self, ShaderConstants* shaderConstants, Camera* camera, Camera* camera2, Object_6* object) {
    auto* allocate2 = as<char>(allocate(24u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        at<s32>(allocate2, 0) = kTable_LogicalTextureBase;
        at<s32>(allocate2, 4) = 1;
        at<s32>(allocate2, 0) = kTable_RenderCommandContext;
        at<s32>(allocate2, 8) = 0;
        at<s32>(allocate2, 12) = 0;
        at<s32>(allocate2, 16) = 0;
        at<s32>(allocate2, 20) = 0;
    }
    const s32 global_CE2220 = g_CE2220;
    const s32 global_CE221C = g_CE221C;
    self->instanceGroup_28.address = addressOf(allocate2);
    auto* text2 = self->text.get();
    if (text2 != shaderConstants) {
        self->text.address = addressOf(shaderConstants);
        if (shaderConstants) call(u32(global_CE221C), 0, {&shaderConstants->field_4});
        if (text2 && call<s32>(u32(global_CE2220), 0, {&text2->field_4}) == 0) callVirtual(text2, 0);
    }
    auto* instanceGroup_28 = self->instanceGroup_28.get();
    Camera* camera3 = pointer<Camera>(at<s32>(instanceGroup_28, 8));
    auto* p = as<Ref<Camera>>(instanceGroup_28 + 8);
    if (camera3 != camera) {
        (*p).address = addressOf(camera);
        if (camera) call(u32(global_CE221C), 0, {&camera->references});
        if (camera3 && call<s32>(u32(global_CE2220), 0, {&camera3->references}) == 0) {
            callVirtual(camera3, 0 /* InvokeDeletingDestructor */);
        }
    }
    auto* instanceGroup_282 = self->instanceGroup_28.get();
    Camera* camera4 = pointer<Camera>(at<s32>(instanceGroup_282, 12));
    auto* p2 = as<Ref<Camera>>(instanceGroup_282 + 12);
    if (camera4 != camera2) {
        (*p2).address = addressOf(camera2);
        if (camera2) call(u32(global_CE221C), 0, {&camera2->references});
        if (camera4 && call<s32>(u32(global_CE2220), 0, {&camera4->references}) == 0) {
            callVirtual(camera4, 0 /* InvokeDeletingDestructor */);
        }
    }
    auto* instanceGroup_283 = self->instanceGroup_28.get();
    Object_6* object2 = pointer<Object_6>(at<s32>(instanceGroup_283, 20));
    auto* p3 = as<Ref<Object_6>>(instanceGroup_283 + 20);
    if (object2 != object) {
        (*p3).address = addressOf(object);
        if (object) call(u32(global_CE221C), 0, {advance(object, 4)});
        if (object2 && call<s32>(u32(global_CE2220), 0, {advance(object2, 4)}) == 0) callVirtual(object2, 0);
    }
    auto* instanceGroup_284 = self->instanceGroup_28.get();
    at<s32>(instanceGroup_284, 16) = addressOf(self);
    auto* renderCommand = as<RenderCommand>(&self->renderBatch_C);
    s32 value = 2;
    for (;;) {
        renderCommand->table = addressOf(exe::RenderBatchPool_Acquire(&exe::RenderBatchPool_GetSingleton(0)->field_4));
        renderCommand = advance(renderCommand, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    if (self->context.length != 1) {
        auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 2, 1);
        self->context.destroy();
        self->context.characters.address = addressOf(allocateBlock);
        self->context.length = 1;
        allocateBlock[1] = 0;
    }
    auto* characters = self->context.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::passName), u32(self->context.length));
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
    {EXE_ROW(fn::render::endCommand), "auto_render", "RenderCommand_Destroy", GAME_MEMBER(RenderCommand_Destroy)},
    {EXE_ROW(fn::render::BSP_RenderBatchPool_GetSingleton), "auto_render", "RenderBatchPool_GetSingleton", GAME_STDCALL(RenderBatchPool_GetSingleton)},
    {s32(game::exe::fn::render::BSP_RenderBatchPool_DeletingDestructor), "auto_render", "RenderBatchPool_DeletingDestructor", enter_B1E930},
    {EXE_ROW(fn::render::BSP_ShadowQueue_AppendCommand), "auto_render", "ShadowQueue_AppendCommand", GAME_MEMBER(ShadowQueue_AppendCommand)},
    {EXE_ROW(fn::render::drawQueue), "auto_render", "RenderCommandQueue_Execute", GAME_MEMBER(RenderCommandQueue_Execute)},
    {EXE_ROW(fn::render::BSP_RenderCommand_InitializeContextAndBatches), "auto_render", "RenderCommand_InitializeContextAndBatches", GAME_MEMBER(RenderCommand_InitializeContextAndBatches)},
    {EXE_ROW(fn::render::BSP_RenderCommand_Construct), "auto_render", "RenderCommand_Construct", GAME_MEMBER(RenderCommand_Construct)},
    {EXE_ROW(fn::render::BSP_RenderCommand_ConstructWithSeparateOwner), "auto_render", "RenderCommand_ConstructWithSeparateOwner", GAME_MEMBER(RenderCommand_ConstructWithSeparateOwner)},
    {EXE_ROW(fn::render::RenderCommandQueue_Construct), "auto_render", "RenderCommandQueue_Construct", GAME_MEMBER(RenderCommandQueue_Construct)},
};
extern "C" const x32::Fn k3a_00B1DDD0 = GAME_MEMBER(RenderCommand_Destroy); extern "C" void k3_00B1DDD0(x32::Cpu& c) { k3a_00B1DDD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1E870 = GAME_STDCALL(RenderBatchPool_GetSingleton); extern "C" void k3_00B1E870(x32::Cpu& c) { k3a_00B1E870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1EB80 = GAME_MEMBER(ShadowQueue_AppendCommand); extern "C" void k3_00B1EB80(x32::Cpu& c) { k3a_00B1EB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1EBE0 = GAME_MEMBER(RenderCommandQueue_Execute); extern "C" void k3_00B1EBE0(x32::Cpu& c) { k3a_00B1EBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1EDC0 = GAME_MEMBER(RenderCommand_InitializeContextAndBatches); extern "C" void k3_00B1EDC0(x32::Cpu& c) { k3a_00B1EDC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F170 = GAME_MEMBER(RenderCommand_Construct); extern "C" void k3_00B1F170(x32::Cpu& c) { k3a_00B1F170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F1F0 = GAME_MEMBER(RenderCommand_ConstructWithSeparateOwner); extern "C" void k3_00B1F1F0(x32::Cpu& c) { k3a_00B1F1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1DB30 = GAME_MEMBER(RenderQueueRows_Reserve); extern "C" void k3_00B1DB30(x32::Cpu& c) { k3a_00B1DB30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
