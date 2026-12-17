// xrenderb5e0c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb5e0c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb5e0c0e {
namespace {
// B5E0C0
s32 RendererSurfaceSave_RunWorker(RendererSurfaceSave* self) {
    auto* child_4C = self->field_4C.get();
    const s32 global_CE2218 = g_CE2218;
    call(u32(global_CE2218), 0, {child_4C});
    ++child_4C->field_18;
    auto* child_4C2 = self->field_4C.get();
    const s32 value_44 = self->field_44;
    const s32 global_CE2210 = g_CE2210;
    --child_4C2->field_18;
    call(u32(global_CE2210), 0, {child_4C2});
    if (u8(value_44) == 0) {
        Object_4* child_40{};
        Object_5* child_48{};
        Object_5* child_482{};
        s32 value{};
        Object_5* child_483{};
        s32 value_442{};
        Object_5* child_484{};
        Object_5* child_485{};
        Object_5* child_486{};
        do {
            auto* child_487 = self->field_48.get();
            call(u32(global_CE2218), 0, {child_487});
            ++child_487->field_18;
            auto* child_488 = self->field_48.get();
            s32 value_3C = self->field_3C;
            --child_488->field_18;
            call(u32(global_CE2210), 0, {child_488});
            auto* child_489 = self->field_48.get();
            call(u32(global_CE2218), 0, {child_489});
            ++child_489->field_18;
            auto* child_402 = self->field_40.get();
            auto* child_4810 = self->field_48.get();
            --child_4810->field_18;
            call(u32(global_CE2210), 0, {child_4810});
            if ((s32(addressOf(child_402)) - value_3C + 5) % 5 > 0) {
                do {
                    value = at<s32>(&self->items_14, value_3C * 8 + 4);
                    if (value == 0) value = game::exe::var::data::data_108FE98;
                    exe::function_C2DFF8(value, 0, self->items_0[value_3C], 0, 0);
                    child_486 = self->field_48.get();
                    call(u32(global_CE2218), 0, {child_486});
                    ++child_486->field_18;
                    child_483 = self->field_48.get();
                    self->field_3C = (self->field_3C + 1) % 5;
                    --child_483->field_18;
                    call(u32(global_CE2210), 0, {child_483});
                    child_48 = self->field_48.get();
                    call(u32(global_CE2218), 0, {child_48});
                    ++child_48->field_18;
                    child_482 = self->field_48.get();
                    value_3C = self->field_3C;
                    --child_482->field_18;
                    call(u32(global_CE2210), 0, {child_482});
                    child_484 = self->field_48.get();
                    call(u32(global_CE2218), 0, {child_484});
                    ++child_484->field_18;
                    child_485 = self->field_48.get();
                    child_40 = self->field_40.get();
                    --child_485->field_18;
                    call(u32(global_CE2210), 0, {child_485});
                } while ((s32(addressOf(child_40)) - value_3C + 5) % 5 > 0);
            }
            call(imported(kImport_Sleep), 0, {10});
            auto* child_4C3 = self->field_4C.get();
            call(u32(global_CE2218), 0, {child_4C3});
            ++child_4C3->field_18;
            auto* child_4C4 = self->field_4C.get();
            value_442 = self->field_44;
            --child_4C4->field_18;
            call(u32(global_CE2210), 0, {child_4C4});
        } while (u8(value_442) == 0);
    }
    auto* child_4C5 = self->field_4C.get();
    call(u32(global_CE2218), 0, {child_4C5});
    ++child_4C5->field_18;
    self->field_45 = 1;
    auto* child_4C6 = self->field_4C.get();
    --child_4C6->field_18;
    call(u32(global_CE2210), 0, {child_4C6});
    return 0;
}

// B5E230
s32 RendererSurfaceSave_ThreadEntry(RendererSurfaceSave* actualOwner) {
    return exe::RendererSurfaceSave_RunWorker(actualOwner);
}

// B5E270
RendererWorkerRecord* RendererWorkerRecord_Construct(RendererWorkerRecord* self) {
    exe::function_BF7CD1(&self->field_14, 8, 5, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_45 = 0;
    self->field_50 = 0;
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_48.address = addressOf(exe::CriticalSection_Create());
    self->field_4C.address = addressOf(exe::CriticalSection_Create());
    return self;
}

// B5E2F0
void RendererWorkerRecord_Destroy(RendererWorkerRecord* self) {
    exe::RendererWorkerRecord_StopAndClose(self);
    auto* child_48 = self->field_48.get();
    const s32 global_CE2210 = g_CE2210;
    if (child_48) {
        while (child_48->field_18 > 0) {
            --child_48->field_18;
            call(u32(global_CE2210), 0, {child_48});
        }
        call(imported(kImport_DeleteCriticalSection), 0, {child_48});
        exe::free(child_48);
    }
    auto* child_4C = self->field_4C.get();
    if (child_4C) {
        while (child_4C->field_18 > 0) {
            --child_4C->field_18;
            call(u32(global_CE2210), 0, {child_4C});
        }
        call(imported(kImport_DeleteCriticalSection), 0, {child_4C});
        exe::free(child_4C);
    }
    exe::destroyArray(&self->field_14, 8, 5, kFunction_NativeString_DestroyStorage);
}

// B5E380
s32 RendererSurfaceSave_AcquireProducerSurface(RendererSurfaceSave* self, Object_8* object) {
    if (self->field_50 == 0) {
        const s32 result = call<s32>(imported(kImport_CreateThread), 0, {0, 0, kFunction_RendererSurfaceSave_ThreadEntry, self, 0, 0});
        self->field_50 = result;
        call(imported(kImport_SetThreadPriority), 0, {result, 0});
    }
    auto* child_48 = self->field_48.get();
    const s32 global_CE2218 = g_CE2218;
    call(u32(global_CE2218), 0, {child_48});
    ++child_48->field_18;
    const s32 global_CE2210 = g_CE2210;
    Object_9 local{};
    local.field_0.address = self->field_40.address;
    auto* child_482 = self->field_48.get();
    --child_482->field_18;
    call(u32(global_CE2210), 0, {child_482});
    auto* child_483 = self->field_48.get();
    call(u32(global_CE2218), 0, {child_483});
    ++child_483->field_18;
    auto* child_484 = self->field_48.get();
    const s32 value_3C = self->field_3C;
    --child_484->field_18;
    call(u32(global_CE2210), 0, {child_484});
    const s32 value = s32(addressOf(&local.field_0->field_1)) % 5;
    local.field_4 = value;
    if (value == value_3C) {
        s32 value_3C2{};
        do {
            call(imported(kImport_Sleep), 0, {10});
            auto* child_485 = self->field_48.get();
            call(u32(global_CE2218), 0, {child_485});
            ++child_485->field_18;
            auto* child_486 = self->field_48.get();
            value_3C2 = self->field_3C;
            --child_486->field_18;
            call(u32(global_CE2210), 0, {child_486});
        } while (local.field_4 == value_3C2);
    }
    auto* child_0 = local.field_0.get();
    auto* p = as<s32>(advance(self, s32(addressOf(child_0)) * 4));
    if (self->items_0[s32(addressOf(child_0))] == 0) {
        local.field_0.address = 0;
        callInterface(object, 18, {0, 0, 0, &local});
        callInterface(local.field_0.get(), 12, {&local.field_8});
        callInterface(object, 36, {local.field_20, local.field_24, 21, 2, p, 0});
    }
    return *p;
}

// B5E490
void RendererSurfaceSave_PublishFilename(RendererSurfaceSave* self, String* string) {
    auto* child_48 = self->field_48.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_48});
    ++child_48->field_18;
    auto* string2 = as<String>(advance(self, s32(self->field_40.address) * 8 + 20));
    string2->assign(*string);
    self->field_40.address = s32(addressOf(&self->field_40->field_1)) % 5;
    auto* child_482 = self->field_48.get();
    --child_482->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_482});
}

// B5E720
void RefCounted_DestroyBase(RefCounted* self) {
    exe::RefCounted_DestroyBase(self);
}

// B5F9B0
LogicalTextureBase* construct_native_pixel_shader(LogicalTextureBase* self, Object_12* object) {
    self->vtable00 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->vtable00 = kTable_D3D9PixelShader;
    self->field_C = 0;
    self->field_8.address = 0;
    if (object) {
        self->field_8.address = addressOf(object);
        callInterface(object, 1, {});
    }
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters = string.characters.get();
    s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_PixelShader), u32(length2 + 1));
    at<s32>(&string, 8) = self->field_8.address;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, length2, 1);
    auto* characters2 = string2.characters.get();
    if (length2 != 0) std::memcpy(characters2, string.characters.get(), u32(string2.length));
    exe::bsp_resource_support_get_singleton(0);
    if (characters2) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    auto* characters3 = string.characters.get();
    if (characters3) {
        ++length2;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length2, 1);
    }
    exe::register_native_pixel_shader(g_F8D394, length2, self);
    return self;
}

// B5FAF0
LogicalTextureBase* construct_native_vertex_shader(LogicalTextureBase* self, Object_12* object) {
    self->vtable00 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->vtable00 = kTable_D3D9VertexShader;
    self->field_C = 0;
    self->field_8.address = 0;
    if (object) {
        self->field_8.address = addressOf(object);
        callInterface(object, 1, {});
    }
    exe::register_native_vertex_shader(g_F8D394, 0, self);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_VertexShader), u32(length2 + 1));
    at<s32>(&string, 8) = self->field_8.address;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, length2, 1);
    auto* characters2 = string2.characters.get();
    if (length2 != 0) std::memcpy(characters2, string.characters.get(), u32(string2.length));
    exe::bsp_resource_support_get_singleton(0);
    if (characters2) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    auto* characters3 = string.characters.get();
    if (characters3) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length2 + 1, 1);
    }
    return self;
}

// B5FD40
void CG_adjustor_thunk(CG* self) {
    self->vtable = kTable_CG;
    exe::RefCounted_DestroyBase(self);
}

// B5FD70
CG* function_B5FD70(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// B60F60
s32 VertexShader_CompileWithDiagnostics(VertexShader* self, s32 extra, Object_16* object, s32 arg1, u32) {
    Object_17 local{};
    local.field_C = exe::D3D9Renderer_GetDevice(g_F8D394);
    local.field_0.address = 0;
    local.field_8.address = 0;
    const s32 result = exe::function_C2E00A(arg1, s32(std::strlen(as<char>(pointer<void>(arg1)))), 0, 0, kText_main, extra, 4608, &local, &local.field_8, 0);
    auto* child_0 = local.field_0.get();
    if (!child_0) return result;
    local.field_4.address = 0;
    exe::function_C2E004(callInterface<s32>(child_0, 3, {}), 0, 0, &local.field_4);
    auto* object_19 = g_109CEEC.get();
    auto* assign = exe::NativeString_Assign(&local.field_28, kText_vsa);
    auto* result2 = callVirtual<Object_20*>(object_19, 1, {exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&local.field_20, kText_shaderfx_debug), &local.field_18, self), &local.field_10, assign), 53});
    local.field_10.destroy();
    local.field_18.destroy();
    local.field_20.destroy();
    local.field_28.destroy();
    callVirtual(result2, 23, {exe::NativeString_Assign(&local.field_30, callInterface<s32>(local.field_4.get(), 3, {}))});
    as<String>(&local.field_28.characters)->destroy();
    letGo(result2);
    auto* child_02 = local.field_0.get();
    if (child_02) {
        callInterface(child_02, 2, {});
        local.field_0.address = 0;
    }
    auto* child_8 = local.field_8.get();
    const s32 result3 = callInterface<s32>(child_8, 91, {callInterface<s32>(object, 3, {arg1}), 0});
    auto* child_03 = local.field_0.get();
    if (child_03) {
        callInterface(child_03, 2, {});
        local.field_0.address = 0;
    }
    auto* child_82 = local.field_8.get();
    if (child_82) callInterface(child_82, 2, {});
    return result3;
}

// ---- functions whose arguments come in registers
void enter_B60F60(Cpu& c) { enterPrivate(c, 2, [&] { return VertexShader_CompileWithDiagnostics(incoming<VertexShader*>(c.ecx), incoming<s32>(c.edx), incoming<Object_16*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererSurfaceSave_RunWorker), "auto_render", "RendererSurfaceSave_RunWorker", GAME_MEMBER(RendererSurfaceSave_RunWorker)},
    {EXE_ROW(fn::render::BSP_RendererSurfaceSave_ThreadEntry), "auto_render", "RendererSurfaceSave_ThreadEntry", GAME_STDCALL(RendererSurfaceSave_ThreadEntry)},
    {EXE_ROW(fn::render::BSP_RendererWorkerRecord_Construct), "auto_render", "RendererWorkerRecord_Construct", GAME_MEMBER(RendererWorkerRecord_Construct)},
    {EXE_ROW(fn::render::BSP_RendererWorkerRecord_Destroy), "auto_render", "RendererWorkerRecord_Destroy", GAME_MEMBER(RendererWorkerRecord_Destroy)},
    {EXE_ROW(fn::render::BSP_RendererSurfaceSave_AcquireProducerSurface), "auto_render", "RendererSurfaceSave_AcquireProducerSurface", GAME_MEMBER(RendererSurfaceSave_AcquireProducerSurface)},
    {EXE_ROW(fn::render::BSP_RendererSurfaceSave_PublishFilename), "auto_render", "RendererSurfaceSave_PublishFilename", GAME_MEMBER(RendererSurfaceSave_PublishFilename)},
    {EXE_ROW(fn::render::RefCounted_DestroyBase), "auto_render", "RefCounted_DestroyBase", GAME_MEMBER(RefCounted_DestroyBase)},
    {EXE_ROW(fn::render::construct_native_pixel_shader_00b5f9b0), "auto_render", "construct_native_pixel_shader", GAME_MEMBER(construct_native_pixel_shader)},
    {EXE_ROW(fn::render::construct_native_vertex_shader_00b5faf0), "auto_render", "construct_native_vertex_shader", GAME_MEMBER(construct_native_vertex_shader)},
    {EXE_ROW(fn::render::CG_adjustor_thunk), "auto_render", "CG_adjustor_thunk", GAME_MEMBER(CG_adjustor_thunk)},
    {EXE_ROW(fn::render::function_B5FD70), "auto_render", "function_B5FD70", GAME_MEMBER(function_B5FD70)},
    {s32(game::exe::fn::render::BSP_VertexShader_CompileWithDiagnostics), "auto_render", "VertexShader_CompileWithDiagnostics", enter_B60F60},
};
extern "C" const x32::Fn k3a_00B5E0C0 = GAME_MEMBER(RendererSurfaceSave_RunWorker); extern "C" void k3_00B5E0C0(x32::Cpu& c) { k3a_00B5E0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5E270 = GAME_MEMBER(RendererWorkerRecord_Construct); extern "C" void k3_00B5E270(x32::Cpu& c) { k3a_00B5E270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5E2F0 = GAME_MEMBER(RendererWorkerRecord_Destroy); extern "C" void k3_00B5E2F0(x32::Cpu& c) { k3a_00B5E2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5E380 = GAME_MEMBER(RendererSurfaceSave_AcquireProducerSurface); extern "C" void k3_00B5E380(x32::Cpu& c) { k3a_00B5E380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5E490 = GAME_MEMBER(RendererSurfaceSave_PublishFilename); extern "C" void k3_00B5E490(x32::Cpu& c) { k3a_00B5E490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5F9B0 = GAME_MEMBER(construct_native_pixel_shader); extern "C" void k3_00B5F9B0(x32::Cpu& c) { k3a_00B5F9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5FAF0 = GAME_MEMBER(construct_native_vertex_shader); extern "C" void k3_00B5FAF0(x32::Cpu& c) { k3a_00B5FAF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B60F60 = &::game::xrenderb5e0c0e::enter_B60F60; extern "C" void k3_00B60F60(x32::Cpu& c) { k3a_00B60F60(c); }   // K3 direct target (batch 6: adapter of this module)
