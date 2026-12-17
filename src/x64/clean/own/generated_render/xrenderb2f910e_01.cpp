// xrenderb2f910e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb2f910e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb2f910e {
namespace {
// B2F910
void NativeDeclarationRecord_Destroy(String* self) {
    auto* pooledStringList = as<PooledStringList>(advance(self, 8));
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    self->destroy();
}

// B2F990
s32 RenderResourceRecord_DestroyStorage(RenderResourceRecord* self) {
    auto* pooledStringList = &self->field_8;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_0 + 1;
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    const s32 returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, value, 1);
    return returnBlock;
}

// B2FBB0
// to polish: 14 places without a name
String* NativeDeclarationRecord_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::PooledStringList_CopyConstruct(advance(self, 8), advance(string, 8));
    at<s32>(self, 20) = at<s32>(string, 20);
    at<s32>(self, 24) = at<s32>(string, 24);
    at<s32>(self, 28) = at<s32>(string, 28);
    at<s32>(self, 32) = at<s32>(string, 32);
    at<s32>(self, 36) = at<s32>(string, 36);
    at<s32>(self, 40) = at<s32>(string, 40);
    return self;
}

// B2FC60
// to polish: 14 places without a name
String* NativeRenderResourceRecord_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::PooledStringList_CopyConstruct(advance(self, 8), advance(string, 8));
    at<s32>(self, 20) = at<s32>(string, 20);
    at<s32>(self, 24) = at<s32>(string, 24);
    at<s32>(self, 28) = at<s32>(string, 28);
    at<s32>(self, 32) = at<s32>(string, 32);
    at<s32>(self, 36) = at<s32>(string, 36);
    at<s32>(self, 40) = at<s32>(string, 40);
    return self;
}

// B2FE20
void NativeDeclarationRecordArray_Reserve(Object_5* self, s32 arg1) {
    if (arg1 < 64) arg1 = 64;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 44);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 44;
        String* string = pointer<String>(value + new_);
        if (string) exe::NativeDeclarationRecord_CopyConstruct(string, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::NativeDeclarationRecord_Destroy(self->field_0 + j * 44);
    exe::free_BF6989(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B2FF00
void NativeRenderResourceRecordArray_Reserve(Object_6* self, s32 arg1) {
    if (arg1 < 64) arg1 = 64;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 44);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 44;
        String* string = pointer<String>(value + new_);
        if (string) exe::NativeRenderResourceRecord_CopyConstruct(string, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::RenderResourceRecord_DestroyStorage(self->field_0 + j * 44);
    exe::free_BF6989(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B32900
s32 D3D9Renderer_SecondaryScalarDelete(D3D9Renderer* self, s32 arg1) {
    return exe::CG_scalar_deleting_dtor(advance(self, -12), arg1);
}

// B33A70
RendererPrimaryBase* RendererPrimaryBase_Construct(RendererPrimaryBase* self) {
    self->field_0 = kTable_RendererPrimaryBase;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// B33AA0
void Renderer_SetOptionalSynchronization(s32 arg1) {
    const s32 value = u8(arg1);
    g_108D6DC = u8(value);
    g_108D6DD = u8(value);
}

// B33AC0
void Renderer_SetObservedSynchronizationMode(s32 arg) {
    g_108D6DD = u8(arg);
}

// B33AD0
bool Renderer_EnterOptionalGuard(Renderer* self) {
    ++g_108D6E0;
    if (g_108D6DC != 0) {
        auto* child_4 = self->field_4.get();
        if (child_4) {
            call(imported(kImport_EnterCriticalSection), 0, {child_4});
            ++child_4->field_18;
            return true;
        }
    }
    return false;
}

// B33B00
void Renderer_LeaveOptionalGuard(Renderer* self, u32) {
    s32 global_108D6DC = g_108D6DC;
    --g_108D6E0;
    if (u8(global_108D6DC) != 0) {
        auto* child_4 = self->field_4.get();
        if (child_4) {
            --child_4->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_4});
            global_108D6DC = g_108D6DC;
        }
    }
    if (g_108D6E0 == 0 && g_108D6DD != u8(global_108D6DC)) g_108D6DD = u8(global_108D6DC);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NativeDeclarationRecord_Destroy), "auto_render", "NativeDeclarationRecord_Destroy", GAME_MEMBER(NativeDeclarationRecord_Destroy)},
    {EXE_ROW(fn::render::BSP_RenderResourceRecord_DestroyStorage), "auto_render", "RenderResourceRecord_DestroyStorage", GAME_MEMBER(RenderResourceRecord_DestroyStorage)},
    {EXE_ROW(fn::other::BSP_NativeDeclarationRecord_CopyConstruct), "auto_render", "NativeDeclarationRecord_CopyConstruct", GAME_MEMBER(NativeDeclarationRecord_CopyConstruct)},
    {EXE_ROW(fn::render::BSP_NativeRenderResourceRecord_CopyConstruct), "auto_render", "NativeRenderResourceRecord_CopyConstruct", GAME_MEMBER(NativeRenderResourceRecord_CopyConstruct)},
    {EXE_ROW(fn::render::NativeDeclarationRecordArray_Reserve), "auto_render", "NativeDeclarationRecordArray_Reserve", GAME_MEMBER(NativeDeclarationRecordArray_Reserve)},
    {EXE_ROW(fn::render::NativeRenderResourceRecordArray_Reserve), "auto_render", "NativeRenderResourceRecordArray_Reserve", GAME_MEMBER(NativeRenderResourceRecordArray_Reserve)},
    {EXE_ROW(fn::render::D3D9Renderer_SecondaryScalarDelete), "auto_render", "D3D9Renderer_SecondaryScalarDelete", GAME_MEMBER(D3D9Renderer_SecondaryScalarDelete)},
    {EXE_ROW(fn::render::BSP_RendererPrimaryBase_Construct), "auto_render", "RendererPrimaryBase_Construct", GAME_MEMBER(RendererPrimaryBase_Construct)},
    {EXE_ROW(fn::render::BSP_Renderer_SetOptionalSynchronization), "auto_render", "Renderer_SetOptionalSynchronization", GAME_STDCALL(Renderer_SetOptionalSynchronization)},
    {EXE_ROW(fn::render::BSP_Renderer_SetObservedSynchronizationMode), "auto_render", "Renderer_SetObservedSynchronizationMode", GAME_STDCALL(Renderer_SetObservedSynchronizationMode)},
    {EXE_ROW(fn::renderer::enterOptionalGuard), "auto_render", "Renderer_EnterOptionalGuard", GAME_MEMBER(Renderer_EnterOptionalGuard)},
    {EXE_ROW(fn::renderer::leaveOptionalGuard), "auto_render", "Renderer_LeaveOptionalGuard", GAME_MEMBER(Renderer_LeaveOptionalGuard)},
};
extern "C" const x32::Fn k3a_00B33B00 = GAME_MEMBER(Renderer_LeaveOptionalGuard); extern "C" void k3_00B33B00(x32::Cpu& c) { k3a_00B33B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2F910 = GAME_MEMBER(NativeDeclarationRecord_Destroy); extern "C" void k3_00B2F910(x32::Cpu& c) { k3a_00B2F910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2F990 = GAME_MEMBER(RenderResourceRecord_DestroyStorage); extern "C" void k3_00B2F990(x32::Cpu& c) { k3a_00B2F990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2FBB0 = GAME_MEMBER(NativeDeclarationRecord_CopyConstruct); extern "C" void k3_00B2FBB0(x32::Cpu& c) { k3a_00B2FBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2FC60 = GAME_MEMBER(NativeRenderResourceRecord_CopyConstruct); extern "C" void k3_00B2FC60(x32::Cpu& c) { k3a_00B2FC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33A70 = GAME_MEMBER(RendererPrimaryBase_Construct); extern "C" void k3_00B33A70(x32::Cpu& c) { k3a_00B33A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33AD0 = GAME_MEMBER(Renderer_EnterOptionalGuard); extern "C" void k3_00B33AD0(x32::Cpu& c) { k3a_00B33AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33AA0 = GAME_STDCALL(Renderer_SetOptionalSynchronization); extern "C" void k3_00B33AA0(x32::Cpu& c) { k3a_00B33AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33AC0 = GAME_STDCALL(Renderer_SetObservedSynchronizationMode); extern "C" void k3_00B33AC0(x32::Cpu& c) { k3a_00B33AC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
