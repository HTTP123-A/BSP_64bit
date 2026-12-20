// xscenebdda10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebdda10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebdda10e {
namespace {
// BDDA10
u8 VFS_OpenFileOverlapped(VFS* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    exe::function_4254B0(0, kText_cFileSystem_OpenFileOverlapped_entry);
    VFS vfs{};
    exe::VFS_OverlappedVisitor_Construct(&vfs, arg1, arg2, arg3, arg4);
    exe::VFS_VisitMatchingMounts(self, arg2, &vfs);
    const s32 value = part<u8>(vfs.field_14, 0);
    exe::VFS_OverlappedVisitor_Destroy(&vfs);
    return u8(value);
}

// BDEC00
void NativeVfsPairVector_PushBack(Object_4* self, String* string) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::NativeVfsPairVector_Reserve(self, value);
    }
    const s32 value2 = self->field_4 * 16 + self->field_0;
    if (value2 != 0) exe::NativeVfsStringPair_CopyConstruct(value2, string);
    ++self->field_4;
}

// BDEC70
void NativeVfsPairVector_Resize(Object_4* self, s32 count) {
    if (count > self->field_8) exe::NativeVfsPairVector_Reserve(self, count);
    const s32 value_4 = self->field_4;
    if (value_4 < count) {
        s32 value = value_4 * 16;
        s32 value2 = count - value_4;
        for (;;) {
            Object_5* object = pointer<Object_5>(self->field_0 + value);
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
    while (count < self->field_4) {
        --self->field_4;
        exe::NativeVfsStringPair_Destroy(self->field_4 * 16 + self->field_0);
    }
    self->field_4 = count;
}

// BDEEC0
s32 NativeVfsPriorityRecord_ConstructConsumePayload(s32 value, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_7& local2 = argumentObject<Object_7>(1);
    Object_6 local{};
    local.field_0 = extra;
    local.field_8 = value;
    local.field_4 = 0;
    exe::NativeVfsMountRecord_ConstructFromPayload(value, &local, &local2);
    const s32 value_4 = local2.field_4;
    local.field_4 = 1;
    if (value_4 != 0) {
        const s32 value2 = local2.field_0 + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, value2, 1);
    }
    return value;
}

// BDF590
// to polish: 4 places without a name
void VFS_AddAlias(VFS* self, String* string, String* string2) {
    struct { String part; u8 rest[8]; } string3_{};
    String& string3 = string3_.part;
    string3.length = 0;
    string3.characters.address = 0;
    at<s32>(&string3, 8) = 0;
    at<s32>(&string3, 12) = 0;
    string3.assign(*string);
    exe::Path_NormalizeResourceName(&string3, 0);
    advance(&string3, 8)->assign(*string2);
    exe::Path_NormalizeResourceName(advance(&string3, 8), 0);
    exe::NativeVfsPairVector_PushBack(&self->field_94, &string3);
    exe::NativeVfsStringPair_Destroy(&string3);
}

// BDF940
void VFS_ClearAliases(VFS* self) {
    exe::NativeVfsPairVector_Resize(&self->field_94, 0);
}

// BE0660
void VFS_RegisterProviderFactory(VFS* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* child_34 = self->field_34.get();
    auto* allocate2 = exe::VFSFactoryNode_Allocate(child_34, child_34->field_4, &local);
    exe::function_BDECE0(&self->field_30, 1);
    child_34->field_4.address = addressOf(allocate2);
    (*allocate2->field_4.get()).address = addressOf(allocate2);
}

// BE0750
bool UnmountNativeVfsName(BSP* self, Object_13* object, s32 arg2) {
    Path path{};
    exe::Path_CanonicalizeMountName(&path, arg2);
    exe::NativeString_TrimRightSet(&path, s32(game::exe::var::rdata::rdata_CE7898));
    auto* vfsMountTree = &self->field_3C;
    auto* child_0 = self->field_3C.field_4->field_0.get();
    VFS vfs{};
    vfs.field_4.address = addressOf(child_0);
    vfs.vfsMountTree_0.address = addressOf(vfsMountTree);
    auto* vfsMountTree_0 = vfsMountTree;
    bool leave = false;
    for (;;) {
        auto* child_4 = vfsMountTree->field_4.get();
        if (addressOf(vfsMountTree_0) == 0 || addressOf(vfsMountTree_0) != addressOf(vfsMountTree)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_4) {
            leave = true;
            break;
        }
        if (addressOf(vfsMountTree_0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(child_0) == at<u32>(addressOf(vfsMountTree_0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_18 = child_0->field_18.get();
        const s32 value_0 = child_18->field_8.field_0;
        const s32 value_02 = object->field_0;
        auto* object2 = &child_18->field_8;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = value_02 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, object->field_4);
            }
            if (stricmp == 0) {
                if (addressOf(child_0) == addressOf(vfsMountTree_0->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value_10 = child_0->field_10;
                const s32 value = path.at;
                if (value_10 == value) {
                    s32 stricmp2{};
                    if (value_10 == 0) {
                        stricmp2 = value != 0 ? -1 : 0;
                    }
                    else if (value == 0) {
                        stricmp2 = 1;
                    }
                    else {
                        stricmp2 = exe::stricmp(child_0->field_14, path.choice);
                    }
                    if (stricmp2 == 0) break;
                }
            }
        }
        exe::VFS_AdvanceMountIterator(&vfs);
        child_0 = vfs.field_4.get();
        vfsMountTree_0 = vfs.vfsMountTree_0.get();
    }
    if (leave) {
        as<String>(&path)->destroy();
        return false;
    }
    if (addressOf(child_0) == addressOf(vfsMountTree_0->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_182 = child_0->field_18.get();
    letGo(child_182);
    exe::VfsMountTree_EraseIterator(vfsMountTree, &vfs, vfsMountTree_0, child_0);
    as<String>(&path)->destroy();
    return true;
}

// BE0980
void VFS_EnterFileBlock(VFS* self, String* name, s32 arg) {
    auto* child_80 = self->field_80.get();
    auto* result = exe::AllocateNativeFileblockGateNode(child_80, child_80->field_4, &self->field_79);
    s32 growSizeChecked = exe::STL_list_GrowSizeChecked(&self->field_7C, 1);
    child_80->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    self->field_79 = u8(self->field_79 & u8(arg));
    auto* p = &self->field_79;
    if (self->field_78 != 0) growSizeChecked = callVirtual<s32>(self->field_88.get(), 2, {name});
    ++self->field_14;
    auto* string = &self->field_C;
    if (string != name) {
        growSizeChecked = exe::NativeString_Resize(string, name->length, 1);
        if (name->length != 0) {
            growSizeChecked = addressOf(std::memcpy(string->characters.get(), name->characters.get(), u32(string->length)));
        }
    }
    if (*p != 0) {
        auto* characters = name->characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109CEF0);
        exe::function_4254B0_2(growSizeChecked, kText_FileBlock_s, characters);
    }
}

// BE10A0
VfsSearchGroupPayload* VfsSearchGroupPayload_Construct(VfsSearchGroupPayload* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* object = &self->field_8;
    object->field_4 = exe::PooledStringList_AllocateSentinel();
    object->field_8 = 0;
    auto* object2 = &self->field_14;
    object2->field_4 = exe::PooledStringList_AllocateSentinel();
    object2->field_8 = 0;
    return self;
}

// BE1130
void VfsEnumerationVisitor_CollectMount(VfsEnumerationVisitor* self, Object_24* object, s32 arg2) {
    Object_25 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    local.field_8 = 0;
    callVirtual(object->field_8.get(), 5, {arg2, &self->field_4, self->field_C, &local});
    String string{};
    for (s32 i = 0; i < local.field_4; ++i) {
        String* string2 = pointer<String>(local.field_0 + i * 8);
        string.length = 0;
        string.characters.address = 0;
        string.assign(*string2);
        exe::VfsEnumerationResults_AppendUniqueName(self->vfsEnumerationResults_10, string.length, string.characters);
    }
    exe::NativeStringVector_Resize(&local, 0);
    exe::free(local.field_0);
}

// BE1220
void VFSRequestPayload_DestroyStorage(VFSRequestPayload* self) {
    auto* pooledStringList = &self->field_14;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free_BF65AC(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    auto* pooledStringList2 = &self->field_8;
    exe::PooledStringList_ClearStorage(pooledStringList2);
    exe::free_BF65AC(pooledStringList2->field_4);
    pooledStringList2->field_4 = 0;
    as<String>(self)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VFS_OpenFileOverlapped), "auto_scene", "VFS_OpenFileOverlapped", GAME_MEMBER(VFS_OpenFileOverlapped)},
    {EXE_ROW(fn::files::BSP_NativeVfsPairVector_PushBack), "auto_scene", "NativeVfsPairVector_PushBack", GAME_MEMBER(NativeVfsPairVector_PushBack)},
    {EXE_ROW(fn::nativeVfsPairVector::resize), "auto_scene", "NativeVfsPairVector_Resize", GAME_MEMBER(NativeVfsPairVector_Resize)},
    {EXE_ROW(fn::weapons::BSP_NativeVfsPriorityRecord_ConstructConsumePayl), "auto_scene", "NativeVfsPriorityRecord_ConstructConsumePayload", GAME_REGISTERS(NativeVfsPriorityRecord_ConstructConsumePayload)},
    {EXE_ROW(fn::files::BSP_VFS_AddAlias), "auto_scene", "VFS_AddAlias", GAME_MEMBER(VFS_AddAlias)},
    {EXE_ROW(fn::files::BSP_VFS_ClearAliases), "auto_scene", "VFS_ClearAliases", GAME_MEMBER(VFS_ClearAliases)},
    {EXE_ROW(fn::files::BSP_VFS_RegisterProviderFactory), "auto_scene", "VFS_RegisterProviderFactory", GAME_MEMBER(VFS_RegisterProviderFactory)},
    {EXE_ROW(fn::files::BSP_UnmountNativeVfsName), "auto_scene", "UnmountNativeVfsName", GAME_MEMBER(UnmountNativeVfsName)},
    {EXE_ROW(fn::vfs::enterFileBlock), "auto_scene", "VFS_EnterFileBlock", GAME_MEMBER(VFS_EnterFileBlock)},
    {EXE_ROW(fn::weapons::BSP_VfsSearchGroupPayload_Construct), "auto_scene", "VfsSearchGroupPayload_Construct", GAME_MEMBER(VfsSearchGroupPayload_Construct)},
    {EXE_ROW(fn::scene::VfsEnumerationVisitor_CollectMount), "auto_scene", "VfsEnumerationVisitor_CollectMount", GAME_MEMBER(VfsEnumerationVisitor_CollectMount)},
    {EXE_ROW(fn::weapons::BSP_VFSRequestPayload_DestroyStorage), "auto_scene", "VFSRequestPayload_DestroyStorage", GAME_MEMBER(VFSRequestPayload_DestroyStorage)},
};
extern "C" const x32::Fn k3a_00BDEC00 = GAME_MEMBER(NativeVfsPairVector_PushBack); extern "C" void k3_00BDEC00(x32::Cpu& c) { k3a_00BDEC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDEC70 = GAME_MEMBER(NativeVfsPairVector_Resize); extern "C" void k3_00BDEC70(x32::Cpu& c) { k3a_00BDEC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDEEC0 = GAME_REGISTERS(NativeVfsPriorityRecord_ConstructConsumePayload); extern "C" void k3_00BDEEC0(x32::Cpu& c) { k3a_00BDEEC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDF590 = GAME_MEMBER(VFS_AddAlias); extern "C" void k3_00BDF590(x32::Cpu& c) { k3a_00BDF590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDF940 = GAME_MEMBER(VFS_ClearAliases); extern "C" void k3_00BDF940(x32::Cpu& c) { k3a_00BDF940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0660 = GAME_MEMBER(VFS_RegisterProviderFactory); extern "C" void k3_00BE0660(x32::Cpu& c) { k3a_00BE0660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0750 = GAME_MEMBER(UnmountNativeVfsName); extern "C" void k3_00BE0750(x32::Cpu& c) { k3a_00BE0750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0980 = GAME_MEMBER(VFS_EnterFileBlock); extern "C" void k3_00BE0980(x32::Cpu& c) { k3a_00BE0980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE10A0 = GAME_MEMBER(VfsSearchGroupPayload_Construct); extern "C" void k3_00BE10A0(x32::Cpu& c) { k3a_00BE10A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1220 = GAME_MEMBER(VFSRequestPayload_DestroyStorage); extern "C" void k3_00BE1220(x32::Cpu& c) { k3a_00BE1220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
