// xscenebd9200e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebd9200e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebd9200e {
namespace {
// BD9200
void VfsProviderManager_DecrementBlockCount(VfsProviderManager* self) {
    --self->field_1C;
    self->field_20 = self->field_1C > 0;
}

// BD9210
void VfsProviderManager_SetBlockActiveByte(VfsProviderManager* self, s32 byteWord) {
    self->field_20 = u8(byteWord);
}

// BD9220
void VfsProviderManager_RecomputeBlockActiveByte(VfsProviderManager* self) {
    self->field_20 = self->field_1C > 0;
}

// BD9230
void FileManager_SetProviderPolicy(FileManager* self, s32 arg1) {
    self->field_88 = arg1;
}

// BD9E30
void NotifyNativeVfsRequestFailure(BSP* self, u32) {
    call(u32(self->field_90), self);
}

// BD9E80
s32 VfsFileDateVisitor_ReadProvider(VFS* self, Object_8* object, s32 arg2) {
    u32 local[5]{};
    auto* result = callVirtual<Object_9*>(object->field_8.get(), 8, {local, arg2});
    self->field_4.address = result->field_0.address;
    self->field_8 = result->field_4;
    self->field_C = result->field_8;
    self->field_10 = result->field_C;
    const s32 value_10 = result->field_10;
    self->field_14 = value_10;
    return value_10;
}

// BDA2C0
// to polish: block left with break
Object_11* VFS_ExtensionPrefixUpperBound(VFS* self, Object_10* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    Object_11* child_0{};
    s32 stricmp{};
    while (child_42->field_1D == 0) {
        do {
            if (key->field_0 == 0) {
                stricmp = child_42->field_C != 0 ? -1 : 0;
            }
            else {
                if (child_42->field_C == 0) {
                    child_42 = child_42->field_8.get();
                    break;
                }
                stricmp = exe::stricmp(key->field_4, child_42->field_10);
            }
            if (stricmp >= 0) {
                child_42 = child_42->field_8.get();
            }
            else {
                child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
        } while (false);
    }
    return child_4;
}

// BDB040
s32 VFS_CreateProviderForPath(VFS* self, s32 arg1, s32 arg2) {
    auto* child_0 = self->field_30.field_4->field_0.get();
    auto* object = &self->field_30;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (addressOf(object) != addressOf(object)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_4) return 0;
        if (addressOf(child_0) == addressOf(object->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 result = callVirtual<s32>(child_0->field_8.get(), 1, {arg1, arg2});
        if (result != 0) return result;
        if (addressOf(child_0) == addressOf(object->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        child_0 = child_0->field_0.get();
    }
}

// BDB120
Object_14* VFS_FindMountedSystemName(VFS* self, Object_13* object) {
    auto* object2 = &self->field_3C;
    auto* child_0 = self->field_3C.field_4->field_0.get();
    VFS vfs{};
    vfs.field_4.address = addressOf(child_0);
    vfs.field_0.address = addressOf(object2);
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (vfs.field_0.address == 0 || vfs.field_0.address != addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_4) return nullptr;
        if (vfs.field_0.address == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(child_0) == at<u32>(vfs.field_0.address, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_18 = child_0->field_18.get();
        const s32 value_0 = object->field_0;
        const s32 value_02 = child_18->field_8.field_0;
        auto* object3 = &child_18->field_8;
        if (value_02 == value_0) {
            s32 stricmp{};
            if (value_02 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = value_0 + 1;
            }
            else {
                stricmp = exe::stricmp(object3->field_4, object->field_4);
            }
            if (stricmp == 0) {
                if (addressOf(child_0) == at<u32>(vfs.field_0.address, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
                return child_0->field_18.get();
            }
        }
        exe::VFS_AdvanceMountIterator(&vfs);
        child_0 = vfs.field_4.get();
    }
}

// BDB1E0
Object_16* VFS_FindFirstExtensionGroup(VFS* self, Object_16* object, Object_17* object2) {
    auto* object3 = &self->field_60;
    auto* child_0 = self->field_60.field_4->field_0.get();
    s32 stricmp{};
    s32 value_8{};
    s32 value_0{};
    Object_20* child_4{};
    for (;;) {
        auto* child_42 = object3->field_4.get();
        if (addressOf(object3) != addressOf(object3)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_42) break;
        if (addressOf(child_0) == addressOf(object3->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_02 = child_0->field_10.field_4->field_0.get();
        auto* object4 = &child_0->field_10;
        for (;;) {
            if (addressOf(child_0) == addressOf(object3->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            child_4 = object4->field_4.get();
            if (addressOf(object4) != addressOf(object4)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (child_02 == child_4) break;
            if (addressOf(child_02) == addressOf(object4->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            value_8 = child_02->field_8;
            value_0 = object2->field_0;
            if (value_8 == value_0) {
                if (value_8 == 0) {
                    stricmp = value_0 != 0 ? -1 : 0;
                }
                else if (value_0 == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(child_02->field_C, object2->field_4);
                }
                if (stricmp == 0) {
                    object->field_0.address = addressOf(object3);
                    object->field_4.address = addressOf(child_0);
                    return object;
                }
            }
            if (addressOf(child_02) == addressOf(object4->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            child_02 = child_02->field_0.get();
        }
        if (addressOf(child_0) == addressOf(object3->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        child_0 = child_0->field_0.get();
    }
    auto* child_43 = object3->field_4.get();
    object->field_0.address = addressOf(object3);
    object->field_4.address = addressOf(child_43);
    return object;
}

// BDB2E0
s32 VfsSearchGroup_SelectValueList(Object_21* object, s32 arg2) {
    if (arg2 == 0) {
        if (at<u32>(object, 0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (u32(object->field_4) == at<u32>(at<u32>(object, 0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        return object->field_4 + 16;
    }
    if (arg2 == 1) {
        if (at<u32>(object, 0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (u32(object->field_4) == at<u32>(at<u32>(object, 0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        return object->field_4 + 28;
    }
    return 0;
}

// BDB5E0
void VfsNameProbeVisitor_Destruct(VfsNameProbeVisitor* self) {
    self->field_8.destroy();
    self->field_0 = kTable_VFS;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsProviderManager_DecrementBlockCount), "auto_scene", "VfsProviderManager_DecrementBlockCount", GAME_MEMBER(VfsProviderManager_DecrementBlockCount)},
    {EXE_ROW(fn::files::BSP_VfsProviderManager_SetBlockActiveByte), "auto_scene", "VfsProviderManager_SetBlockActiveByte", GAME_MEMBER(VfsProviderManager_SetBlockActiveByte)},
    {EXE_ROW(fn::files::BSP_VfsProviderManager_RecomputeBlockActiveByte), "auto_scene", "VfsProviderManager_RecomputeBlockActiveByte", GAME_MEMBER(VfsProviderManager_RecomputeBlockActiveByte)},
    {EXE_ROW(fn::other::BSP_FileManager_SetProviderPolicy), "auto_scene", "FileManager_SetProviderPolicy", GAME_MEMBER(FileManager_SetProviderPolicy)},
    {EXE_ROW(fn::scene::NotifyNativeVfsRequestFailure), "auto_scene", "NotifyNativeVfsRequestFailure", GAME_MEMBER(NotifyNativeVfsRequestFailure)},
    {EXE_ROW(fn::scene::VfsFileDateVisitor_ReadProvider), "auto_scene", "VfsFileDateVisitor_ReadProvider", GAME_MEMBER(VfsFileDateVisitor_ReadProvider)},
    {EXE_ROW(fn::files::BSP_VFS_ExtensionPrefixUpperBound), "auto_scene", "VFS_ExtensionPrefixUpperBound", GAME_MEMBER(VFS_ExtensionPrefixUpperBound)},
    {EXE_ROW(fn::scene::VFS_CreateProviderForPath), "auto_scene", "VFS_CreateProviderForPath", GAME_MEMBER(VFS_CreateProviderForPath)},
    {EXE_ROW(fn::files::BSP_VFS_FindMountedSystemName), "auto_scene", "VFS_FindMountedSystemName", GAME_MEMBER(VFS_FindMountedSystemName)},
    {EXE_ROW(fn::scene::VFS_FindFirstExtensionGroup), "auto_scene", "VFS_FindFirstExtensionGroup", GAME_MEMBER(VFS_FindFirstExtensionGroup)},
    {EXE_ROW(fn::files::BSP_VfsSearchGroup_SelectValueList), "auto_scene", "VfsSearchGroup_SelectValueList", GAME_STDCALL(VfsSearchGroup_SelectValueList)},
    {EXE_ROW(fn::files::BSP_VfsNameProbeVisitor_Destruct), "auto_scene", "VfsNameProbeVisitor_Destruct", GAME_MEMBER(VfsNameProbeVisitor_Destruct)},
};
extern "C" const x32::Fn k3a_00BDA2C0 = GAME_MEMBER(VFS_ExtensionPrefixUpperBound); extern "C" void k3_00BDA2C0(x32::Cpu& c) { k3a_00BDA2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB120 = GAME_MEMBER(VFS_FindMountedSystemName); extern "C" void k3_00BDB120(x32::Cpu& c) { k3a_00BDB120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB2E0 = GAME_STDCALL(VfsSearchGroup_SelectValueList); extern "C" void k3_00BDB2E0(x32::Cpu& c) { k3a_00BDB2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB5E0 = GAME_MEMBER(VfsNameProbeVisitor_Destruct); extern "C" void k3_00BDB5E0(x32::Cpu& c) { k3a_00BDB5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD9210 = GAME_MEMBER(VfsProviderManager_SetBlockActiveByte); extern "C" void k3_00BD9210(x32::Cpu& c) { k3a_00BD9210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD9220 = GAME_MEMBER(VfsProviderManager_RecomputeBlockActiveByte); extern "C" void k3_00BD9220(x32::Cpu& c) { k3a_00BD9220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD9230 = GAME_MEMBER(FileManager_SetProviderPolicy); extern "C" void k3_00BD9230(x32::Cpu& c) { k3a_00BD9230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
