// xrender410630e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender410630e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrender410630e {
namespace {
// 410630
void ArchiveReaderRef_Destroy(ArchiveReaderRef* self) {
    self->field_0 = kTable_ArchiveReaderRef;
    auto* child_4 = self->field_4.get();
    --*child_4;
    auto* child_42 = self->field_4.get();
    if (*child_42 == 0) {
        exe::free_BF65AC(child_42);
        callVirtual(self->field_8.get(), 2);
    }
    self->field_0 = kTable_LuaReader;
}

// 4106A0
s32 ArchiveReaderRef_ForwardSlot04(ArchiveReaderRef* self, s32 arg1, s32 arg2) {
    return callVirtual<s32>(self->field_8.get(), 1, {arg1, arg2});
}

// 4106C0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_4106C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    { leaveTo(c, entry, edx); return; }
}

// 410700
s32 ArchiveReaderRef_ForwardSlot10(ArchiveReaderRef* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32, u32) {
    return callVirtual<s32>(self->field_8.get(), 4, {arg1, arg2, arg3, arg4});
}

// BEC240
void RenderEntryArray_Destroy(RenderEntryArray* self) {
    exe::free(self->field_0);
}

// BEC3B0
s32 Win32Platform_WindowProcThunk(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return callInterface<s32>(g_109CF04.get(), 10, {arg1, arg2, arg3, arg4});
}

// BEC3E0
void RenderEntryArray_ReallocateUnlessUsedCountMatches(RenderEntryArray* self, s32 arg1) {
    if (self->field_4 == arg1) return;
    self->field_4 = 0;
    self->field_8 = 0;
    exe::free(self->field_0);
    if (arg1 != 0) {
        s32 new_ = exe::operator_new((highProductUnsigned(u32(arg1), 40u) != 0u ? -1 : 0) | arg1 * 40);
        if (new_ == 0) {
            new_ = 0;
        }
        else {
            exe::vector_constructor_iterator(new_, 40, arg1, kFunction_RenderEntry_Initialize);
        }
        self->field_0 = new_;
    }
    self->field_8 = arg1;
}

// BEC870
RenderEntryCache* RenderEntryCache_Construct(RenderEntryCache* self) {
    exe::RenderEntryCacheBase_RegisterSingleton(self);
    self->field_0 = kTable_RenderEntryCache;
    self->field_4 = 0;
    if (self->field_8 != 0) {
        self->field_8 = 0;
        self->field_C = 0;
        exe::free(self->field_4);
        self->field_C = 0;
    }
    self->field_10.field_0 = exe::CriticalSection_Create();
    return self;
}

// BEC910
RenderEntryCache* RenderEntryCache_ScalarDelete(RenderEntryCache* self, u32 arg1) {
    self->field_0 = kTable_RenderEntryCache;
    exe::CriticalSection_DestroyOwned(&self->field_10);
    exe::free(self->field_4);
    exe::RenderEntryCacheBase_UnregisterSingleton(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// BF02F0
void StructuredReader_ReadRawBytesDebitActual(StructuredReader* self, s32 arg1, s32 arg2, s32* to) {
    Object_5& local = argumentObject<Object_5>(2);
    callVirtual(self->field_0.get(), 9, {arg1, local.field_0, &local});
    auto* child_4 = local.field_4.get();
    *child_4 -= local.field_0;
}

// C302A0
void TextureSource_SetTime(CausticsTextureSource* self, s32 arg1) {
    const u32 value_14 = self->field_14;
    if (value_14 != 0u) {
        const float x = floatOf(arg1) / (1e+03f / self->shoreWaveTextureSource2);
        u32 local{};
        local = u16(arg1) | 0xC00u;
        local = u32(s64(x));
        self->shoreWaveTextureSource1 = local % value_14;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_ArchiveReaderRef_Destroy), "auto_render", "ArchiveReaderRef_Destroy", GAME_MEMBER(ArchiveReaderRef_Destroy)},
    {EXE_ROW(fn::render::ArchiveReaderRef_ForwardSlot04), "auto_render", "ArchiveReaderRef_ForwardSlot04", GAME_MEMBER(ArchiveReaderRef_ForwardSlot04)},
    {s32(game::exe::fn::files::BSP_ArchiveReaderRef_ForwardSlot08), "auto_render", "ArchiveReaderRef_ForwardSlot08", enter_4106C0},
    {EXE_ROW(fn::render::ArchiveReaderRef_ForwardSlot10), "auto_render", "ArchiveReaderRef_ForwardSlot10", GAME_MEMBER(ArchiveReaderRef_ForwardSlot10)},
    {EXE_ROW(fn::render::RenderEntryArray_Destroy), "auto_render", "RenderEntryArray_Destroy", GAME_MEMBER(RenderEntryArray_Destroy)},
    {EXE_ROW(fn::other::BSP_Win32Platform_WindowProcThunk), "auto_render", "Win32Platform_WindowProcThunk", GAME_STDCALL(Win32Platform_WindowProcThunk)},
    {EXE_ROW(fn::render::BSP_RenderEntryArray_ReallocateUnlessUsedCountMa), "auto_render", "RenderEntryArray_ReallocateUnlessUsedCountMatches", GAME_MEMBER(RenderEntryArray_ReallocateUnlessUsedCountMatches)},
    {EXE_ROW(fn::render::BSP_RenderEntryCache_Construct), "auto_render", "RenderEntryCache_Construct", GAME_MEMBER(RenderEntryCache_Construct)},
    {EXE_ROW(fn::render::RenderEntryCache_ScalarDelete), "auto_render", "RenderEntryCache_ScalarDelete", GAME_MEMBER(RenderEntryCache_ScalarDelete)},
    {EXE_ROW(fn::render::BSP_StructuredReader_ReadRawBytesDebitActual), "auto_render", "StructuredReader_ReadRawBytesDebitActual", GAME_MEMBER(StructuredReader_ReadRawBytesDebitActual)},
    {EXE_ROW(fn::render::TextureSource_SetTime), "auto_render", "TextureSource_SetTime", GAME_MEMBER(TextureSource_SetTime)},
};
extern "C" const x32::Fn k3a_00BF02F0 = GAME_MEMBER(StructuredReader_ReadRawBytesDebitActual); extern "C" void k3_00BF02F0(x32::Cpu& c) { k3a_00BF02F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00410630 = GAME_MEMBER(ArchiveReaderRef_Destroy); extern "C" void k3_00410630(x32::Cpu& c) { k3a_00410630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEC3E0 = GAME_MEMBER(RenderEntryArray_ReallocateUnlessUsedCountMatches); extern "C" void k3_00BEC3E0(x32::Cpu& c) { k3a_00BEC3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEC870 = GAME_MEMBER(RenderEntryCache_Construct); extern "C" void k3_00BEC870(x32::Cpu& c) { k3a_00BEC870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
