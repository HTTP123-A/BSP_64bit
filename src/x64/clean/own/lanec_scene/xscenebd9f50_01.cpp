// xscenebd9f50_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebd9f50_calls.h"

namespace game::xscenebd9f50 {
namespace {
// BD9F50
VFS* VfsExistsVisitor_ScalarDelete(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD9F70
VFS* VfsFlaggedExistsVisitor_ScalarDelete(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BDB5D0
u8 VfsNameProbeVisitor_ReadResultByte(VFS* self) {
    return self->field_4;
}

// BDB670
u8 VfsDeviceRouteVisitor_Result(VFS* self) {
    return self->field_4;
}

// BDBEB0
bool VfsEnumerationVisitor_ContinueFalse() {
    return false;
}

// BE2740
bool AllocationStats_ReturnFalse() {
    return false;
}

// BE2C40
bool FrameJobPoolBase_ReturnFalse() {
    return false;
}

// BE3150
void FrameJobPool_Dispatch(FrameJobOwner* self, s32 arg1) {
    exe::FrameJobScope_Enter();
    self->field_18 = 1;
    if (u8(arg1) == 0) {
        for (s32 i = 0; i < self->field_14; ++i) callVirtual(self->field_10.get()[i].get(), 1);
    }
    else {
        exe::FrameJobPool_WakeWorkers(self);
        if (self->field_14 > 0) {
            const s32 global_CE22CC = g_CE22CC;
            s32 value = 0;
            do {
                call(u32(global_CE22CC), 0, {self->field_4.get()[value]});
                ++value;
            } while (value < self->field_14);
        }
    }
    exe::FrameJobPool_DrainAndWait(self);
    self->field_18 = 0;
    exe::FrameJobScope_Leave();
}

// BE40D0
s32 Stream_WriteDword(MemoryStream* self, s32 arg1, s32 arg2) {
    Object_4& local = argumentObject<Object_4>(1);
    local.field_0 = local.field_0;
    return callVirtual<s32>(self, 10, {&local, 4, local.field_4});
}

// BE4340
s32 Stream_ReadWord3C(MemoryStream* self, s32 arg1) {
    Object_5 local{};
    local.field_0 = arg1;
    const u32 result = callVirtual<u32>(self, 9 /* Read */, {&local, 2, local.field_0});
    return (result & 0xFFFF0000u) | part<u16>(local.field_0, 0);
}

// BE5C40
bool FileStore_ContainsName(FileStore* self, s32 arg1) {
    auto* fileStore = advance(self, 20);
    Object_7 local{};
    exe::FileStore_FindNativeName(fileStore, &local, arg1);
    const s32 value_4 = fileStore->field_4;
    return local.field_4 != value_4;
}

// BE6040
String* FileStore_CopyName(String* string, String* string2) {
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return string;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsExistsVisitor_ScalarDelete), "lanec_scene", "VfsExistsVisitor_ScalarDelete", GAME_MEMBER(VfsExistsVisitor_ScalarDelete)},
    {EXE_ROW(fn::scene::VfsFlaggedExistsVisitor_ScalarDelete), "lanec_scene", "VfsFlaggedExistsVisitor_ScalarDelete", GAME_MEMBER(VfsFlaggedExistsVisitor_ScalarDelete)},
    {EXE_ROW(fn::scene::VfsNameProbeVisitor_ReadResultByte), "lanec_scene", "VfsNameProbeVisitor_ReadResultByte", GAME_MEMBER(VfsNameProbeVisitor_ReadResultByte)},
    {EXE_ROW(fn::scene::VfsDeviceRouteVisitor_Result), "lanec_scene", "VfsDeviceRouteVisitor_Result", GAME_MEMBER(VfsDeviceRouteVisitor_Result)},
    {EXE_ROW(fn::scene::VfsEnumerationVisitor_ContinueFalse), "lanec_scene", "VfsEnumerationVisitor_ContinueFalse", GAME_STDCALL(VfsEnumerationVisitor_ContinueFalse)},
    {EXE_ROW(fn::scene::AllocationStats_ReturnFalse), "lanec_scene", "AllocationStats_ReturnFalse", GAME_STDCALL(AllocationStats_ReturnFalse)},
    {EXE_ROW(fn::scene::FrameJobPoolBase_ReturnFalse), "lanec_scene", "FrameJobPoolBase_ReturnFalse", GAME_STDCALL(FrameJobPoolBase_ReturnFalse)},
    {EXE_ROW(fn::scene::FrameJobPool_Dispatch), "lanec_scene", "FrameJobPool_Dispatch", GAME_MEMBER(FrameJobPool_Dispatch)},
    {EXE_ROW(fn::scene::Stream_WriteDword), "lanec_scene", "Stream_WriteDword", GAME_MEMBER(Stream_WriteDword)},
    {EXE_ROW(fn::scene::Stream_ReadWord3C), "lanec_scene", "Stream_ReadWord3C", GAME_MEMBER(Stream_ReadWord3C)},
    {EXE_ROW(fn::scene::FileStore_ContainsName), "lanec_scene", "FileStore_ContainsName", GAME_MEMBER(FileStore_ContainsName)},
    {EXE_ROW(fn::scene::FileStore_CopyName), "lanec_scene", "FileStore_CopyName", GAME_STDCALL(FileStore_CopyName)},
};
const bool installed = install(rows);
}  // namespace
}
