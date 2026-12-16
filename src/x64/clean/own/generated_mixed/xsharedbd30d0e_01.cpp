// xsharedbd30d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbd30d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbd30d0e {
namespace {
// BD30D0
void RandomThreads_Shutdown() {
    exe::CriticalSection_DestroyOwned(game::exe::var::data::data_1090AC0);
}

// BD30F0
void RefCounted_DestroyBase(RefCounted* self) {
    self->refCount = kTable_LogicalTextureBase;
}

// BD5680
u8 TaggedValue_Equals(TaggedValue* self, Object_3* right) {
    const s32 tag = self->tag;
    if (tag == 0) return u8(u8(exe::stricmp(self->value, right->field_4) != 0 ? -1 : 0) + 1);
    if (tag == 1) return self->value == right->field_4;
    if (tag != 2) {
        if (tag == 3) return part<u8>(self->value, 0) == part<u8>(right->field_4, 0);
        if (tag == 4) return self->value == right->field_4;
        if (tag == 5) return exe::Vector3_ExactEquals(self->value, right->field_4);
        if (tag == 6) return exe::Vec2f_Equal(self->value, right->field_4);
        if (tag == 7) return exe::Matrix4x4_Equals(self->value, right->field_4);
        if (tag == 8) return exe::Vector4_ExactEquals(self->value, right->field_4);
        if (tag == 9) return 1;
        if (tag != 10) return 0;
    }
    if (floatOf(self->value) != floatOf(right->field_4)) return 0;
    return 1;
}

// BDCB30
void FileBlock_Destroy(FileBlock* self) {
    self->words = kTable_FileBlock;
    auto* string = &self->field_14;
    exe::VFS_LeaveFileBlock(g_109CEEC, string);
    string->destroy();
    exe::RefCounted_DestroyBase(self);
}

// BE0A30
FileBlock* FileBlock_Construct(FileBlock* self, String* name, s32 mode) {
    self->words = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->words = kTable_FileBlock;
    auto* string = &self->field_14;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*name);
    exe::FileBlock_PrepareIdentifier(self);
    exe::VFS_EnterFileBlock(g_109CEEC, string, mode);
    return self;
}

// BE2700
s32 AllocationStats_ReadZeroedBudget() {
    struct { Object_6 part; u8 rest[20]; } local_{};
    Object_6& local = local_.part;
    std::memset(&local, 0, 52u);
    return 0x40000000 - local.field_1C;
}

// BE2720
s32 AllocationStats_ReadZeroedBudgetVariant() {
    struct { Object_7 part; u8 rest[20]; } local_{};
    Object_7& local = local_.part;
    std::memset(&local, 0, 52u);
    return local.field_1C;
}

// BE2900
AllocationStats* AllocationStats_Construct(AllocationStats* self) {
    exe::AllocationStats_BaseConstruct(self);
    self->vtable = kTable_AllocationStats;
    self->budget = 0x40000000;
    self->startupAllocated = 0;
    return self;
}

// BE2AC0
WindowPlatformBase* WindowPlatformBase_Construct(WindowPlatformBase* self) {
    exe::PlatformBase_RegisterSingleton(self);
    self->field_0 = kTable_WindowPlatformBase;
    self->field_4.length = 0;
    self->field_4.characters.address = 0;
    self->field_C = 0;
    self->field_D = 0;
    const float x = float(self->field_24) / float(self->field_28);
    self->field_14 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_2C = 0;
    self->field_18 = 32;
    self->field_24 = 640;
    self->field_28 = 480;
    self->field_10 = x;
    return self;
}

// BE2B10
void WindowPlatformBase_Destroy(WindowPlatformBase* self) {
    self->field_0 = kTable_WindowPlatformBase;
    self->field_4.destroy();
    exe::PlatformBase_UnregisterSingleton(self);
}

// BE2BA0
s32 FrameJobPool_ThreadEntry(Object_10* object) {
    callVirtual(object, 3);
    return 0;
}

// BE2C30
void FrameJobPool_UnwindBase(FrameJobPool* self) {
    self->field_0 = kTable_FrameJobPool;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_RandomThreads_Shutdown), "auto_mixed", "RandomThreads_Shutdown", GAME_STDCALL(RandomThreads_Shutdown)},
    {EXE_ROW(fn::counted::end), "auto_mixed", "RefCounted_DestroyBase", GAME_MEMBER(RefCounted_DestroyBase)},
    {EXE_ROW(fn::taggedValue::equals), "auto_mixed", "TaggedValue_Equals", GAME_MEMBER(TaggedValue_Equals)},
    {EXE_ROW(fn::other::BSP_FileBlock_Destroy), "auto_mixed", "FileBlock_Destroy", GAME_MEMBER(FileBlock_Destroy)},
    {EXE_ROW(fn::other::BSP_FileBlock_Construct), "auto_mixed", "FileBlock_Construct", GAME_MEMBER(FileBlock_Construct)},
    {EXE_ROW(fn::mixed::AllocationStats_ReadZeroedBudget), "auto_mixed", "AllocationStats_ReadZeroedBudget", GAME_STDCALL(AllocationStats_ReadZeroedBudget)},
    {EXE_ROW(fn::mixed::AllocationStats_ReadZeroedBudgetVariant), "auto_mixed", "AllocationStats_ReadZeroedBudgetVariant", GAME_STDCALL(AllocationStats_ReadZeroedBudgetVariant)},
    {EXE_ROW(fn::other::BSP_AllocationStats_Construct), "auto_mixed", "AllocationStats_Construct", GAME_MEMBER(AllocationStats_Construct)},
    {EXE_ROW(fn::other::BSP_WindowPlatformBase_Construct), "auto_mixed", "WindowPlatformBase_Construct", GAME_MEMBER(WindowPlatformBase_Construct)},
    {EXE_ROW(fn::other::BSP_WindowPlatformBase_Destroy), "auto_mixed", "WindowPlatformBase_Destroy", GAME_MEMBER(WindowPlatformBase_Destroy)},
    {EXE_ROW(fn::app::BSP_FrameJobPool_ThreadEntry), "auto_mixed", "FrameJobPool_ThreadEntry", GAME_STDCALL(FrameJobPool_ThreadEntry)},
    {EXE_ROW(fn::mixed::FrameJobPool_UnwindBase), "auto_mixed", "FrameJobPool_UnwindBase", GAME_MEMBER(FrameJobPool_UnwindBase)},
};
extern "C" const x32::Fn k3a_00BD5680 = GAME_MEMBER(TaggedValue_Equals); extern "C" void k3_00BD5680(x32::Cpu& c) { k3a_00BD5680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCB30 = GAME_MEMBER(FileBlock_Destroy); extern "C" void k3_00BDCB30(x32::Cpu& c) { k3a_00BDCB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0A30 = GAME_MEMBER(FileBlock_Construct); extern "C" void k3_00BE0A30(x32::Cpu& c) { k3a_00BE0A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE2900 = GAME_MEMBER(AllocationStats_Construct); extern "C" void k3_00BE2900(x32::Cpu& c) { k3a_00BE2900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE2AC0 = GAME_MEMBER(WindowPlatformBase_Construct); extern "C" void k3_00BE2AC0(x32::Cpu& c) { k3a_00BE2AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE2B10 = GAME_MEMBER(WindowPlatformBase_Destroy); extern "C" void k3_00BE2B10(x32::Cpu& c) { k3a_00BE2B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD30F0 = GAME_MEMBER(RefCounted_DestroyBase); extern "C" void k3_00BD30F0(x32::Cpu& c) { k3a_00BD30F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
