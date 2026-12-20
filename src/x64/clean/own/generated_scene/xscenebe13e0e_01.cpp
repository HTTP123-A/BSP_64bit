// xscenebe13e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe13e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe13e0e {
namespace {
// BE13E0
// to polish: 2 places without a name
VfsSearchGroupPayload* VfsSearchGroupPayload_CopyConstruct(VfsSearchGroupPayload* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::PooledStringList_CopyConstruct(&self->field_8, advance(string, 8));
    exe::PooledStringList_CopyConstruct(&self->field_14, advance(string, 20));
    return self;
}

// BE1480
// to polish: 14 places without a name
void VFS_RegisterExtensionPrefix(VFS* self, s32 arg1, s32 arg2) {
    auto* child_4 = self->field_54.field_4.get();
    auto* vfsExtensionPrefixTree = &self->field_54;
    u32 local[2]{};
    auto* extensionPrefixPair = exe::VFS_FindExtensionPrefixPair(self, local, arg1, arg2);
    if (at<u32>(extensionPrefixPair, 0) == 0 || at<u32>(extensionPrefixPair, 0) != addressOf(vfsExtensionPrefixTree)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (extensionPrefixPair->field_4.get() != child_4) return;
    struct { String part; u8 rest[24]; } string_{};
    String& string = string_.part;
    exe::String_LowercaseAscii(advance(&string, 8), exe::String_LowercaseAscii(&string, exe::VfsExtensionPrefixPair_Construct(&string, arg1, arg2)));
    Object_12* object = pointer<Object_12>(at<s32>(&string, 8));
    Object_13* object2 = pointer<Object_13>(at<s32>(&string, 12));
    if (s32(addressOf(object)) > 0) {
        s32 value = 0;
        do {
            if (at<u8>(object2, value) == 92) {
                at<u8>(object2, value) = 47;
                object2 = pointer<Object_13>(at<s32>(&string, 12));
            }
            ++value;
        } while (value < s32(addressOf(object)));
        object = pointer<Object_12>(at<s32>(&string, 8));
    }
    if (!object2) object2 = pointer<Object_13>(game::exe::var::data::data_109CEF0);
    if (at<u8>(object2, s32(addressOf(object)) + -1) != 47) exe::NativeString_AppendByte(advance(&string, 8), 47);
    exe::VfsExtensionPrefixPair_CopyConstruct(advance(&string, 16), &string);
    u32 local2[3]{};
    exe::VfsExtensionPrefixTree_InsertEqual(vfsExtensionPrefixTree, local2, advance(&string, 16));
    exe::TrafficStringPair_Destroy(advance(&string, 16));
    exe::VfsExtensionPrefixPair_Destroy(&string);
}

// BE1740
// to polish: 5 places without a name
void VFS_RegisterPrioritizedMount(VFS* self, Object_12* object, Object_14* object2, s32 arg3, s32 arg4) {
    struct { Path part; u8 rest[4]; } path_{};
    Path& path = path_.part;
    exe::Path_CanonicalizeMountName(&path, object2);
    exe::NativeString_TrimRightSet(&path, s32(game::exe::var::rdata::rdata_CE7898));
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.length = 0;
    string.characters.address = 0;
    string.assign(*as<String>(&path));
    at<s32>(&string, 8) = addressOf(object);
    at<u8>(&string, 12) = u8(arg4);
    struct { Object_16 part; u8 rest[8]; } local2_{};
    Object_16& local2 = local2_.part;
    exe::NativeVfsMountRecord_CopyConstruct(&local2, exe::NativeVfsPriorityRecord_ConstructConsumePayload(&local2.field_14, arg3, string.length, string.characters, at<s32>(&string, 8), at<s32>(&string, 12)));
    u32 local[3]{};
    exe::VFS_InsertMountDescendingPriority(advance(self, 60), local, &local2);
    local2.field_4.destroy();
    local2.field_18.destroy();
    as<String>(&path)->destroy();
}

// BE1890
Object_12* VFS_MountSystemPath(VFS* self, Object_17* path, Object_14* root, s32 priority, s32 zero, s32 minusOne) {
    auto* result = callVirtual<Object_12*>(self, 6 /* CreateProviderForPath */, {path, root});
    if (!result) {
        const s32 value_90 = g_109CEEC->field_90;
        call(u32(value_90), value_90);
        return result;
    }
    result->field_10 = minusOne;
    s32 value_4 = root->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_109CEF0;
    s32 value_42 = path->field_4;
    if (value_42 == 0) value_42 = game::exe::var::data::data_109CEF0;
    exe::function_4254B0(value_4, kText_cFileSystem_Mount_deviceid_d_filearchive, minusOne, result, value_42, value_4);
    exe::VFS_RegisterPrioritizedMount(self, result, root, priority, zero);
    return result;
}

// BE19E0
void VFSRequestList_ClearStorage(VFSRequestList* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::VFSRequestPayload_DestroyStorage(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// BE1AC0
Object_22* VfsSearchGroupList_EraseNode(VfsSearchGroupList* self, Object_22* object, VfsSearchGroupList* vfsSearchGroupList, Object_23* object2) {
    if (addressOf(vfsSearchGroupList) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(object2) == at<u32>(addressOf(vfsSearchGroupList), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        object2->field_4->field_0.address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::VFSRequestPayload_DestroyStorage(&object2->field_8);
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->vfsSearchGroupList_0.address = addressOf(vfsSearchGroupList);
    return object;
}

// BE1B90
void VFS_UnregisterSearchGroupValue(VFS* self, String* string, String* string2, s32 arg3) {
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    s32 length2{};
    String* resize{};
    char* characters{};
    if (&string3 == string2) {
        resize = &string3;
        length2 = 0;
        characters = nullptr;
    }
    else {
        resize = exe::NativeString_Resize(&string3, string2->length, 1);
        length2 = string3.length;
        if (string2->length != 0) resize = as<String>(std::memcpy(string3.characters.get(), string2->characters.get(), u32(length2)));
        characters = string3.characters.get();
    }
    exe::String_LowercaseAscii(&string3, resize);
    if (arg3 == 1) {
        for (s32 i = 0; i < length2; ++i) {
            if (at<char>(characters, i) == 92) at<char>(characters, i) = 47;
        }
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109CEF0);
        if (at<char>(characters, s32(u32(length2) - 1)) != 47) {
            exe::NativeString_AppendByte(&string3, 47);
            length2 = string3.length;
        }
    }
    Object_25 local{};
    exe::VFS_FindSearchGroup(self, &local, string);
    auto* selectValueList = exe::VfsSearchGroup_SelectValueList(&local, arg3);
    auto* child_4 = self->field_60.field_4.get();
    auto* vfsSearchGroupList = &self->field_60;
    auto* vfsSearchGroupList_0 = local.vfsSearchGroupList_0.get();
    Object_22 local2{};
    char* characters2{};
    if (addressOf(vfsSearchGroupList_0) == 0 || addressOf(vfsSearchGroupList_0) != addressOf(vfsSearchGroupList)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (local.field_4.get() == child_4) {
        characters2 = string3.characters.get();
        if (!characters2) return;
    }
    else {
        auto* child_0 = selectValueList->field_4->field_0.get();
        bool leave = false;
        for (;;) {
            if (child_0 == selectValueList->field_4.get()) {
                leave = true;
                break;
            }
            const s32 value_8 = child_0->field_8;
            if (value_8 == length2) {
                s32 stricmp{};
                if (value_8 == 0) {
                    stricmp = length2 != 0 ? -1 : 0;
                }
                else if (length2 == 0) {
                    stricmp = length2 + 1;
                }
                else {
                    stricmp = exe::stricmp(child_0->field_C, string3.characters);
                }
                if (stricmp == 0) break;
            }
            if (addressOf(child_0) == addressOf(selectValueList->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            child_0 = child_0->field_0.get();
        }
        if (!leave) {
            exe::RenderAliasList_EraseNode(selectValueList, &local2, selectValueList, child_0);
            if (addressOf(vfsSearchGroupList_0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
            auto* child_42 = local.field_4.get();
            if (addressOf(child_42) == addressOf(vfsSearchGroupList_0->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            bool empty = child_42->field_18 == 0;
            if (empty) {
                if (addressOf(child_42) == addressOf(vfsSearchGroupList_0->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
                empty = child_42->field_24 == 0;
            }
            if (empty) {
                exe::VfsSearchGroupList_EraseNode(vfsSearchGroupList, &local2, vfsSearchGroupList_0, child_42);
                characters2 = string3.characters.get();
                if (!characters2) return;
            }
            else {
                characters2 = string3.characters.get();
                if (!characters2) return;
            }
        }
        else {
            characters2 = string3.characters.get();
            if (!characters2) return;
        }
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
}

// BE1D60
void VFSRequestList_DestroyStorage(VFSRequestList* self) {
    exe::VFSRequestList_ClearStorage(self);
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// BE1DC0
VFS* NativeVfsManager_ConstructStorage(VFS* self) {
    exe::VfsManagerBase_ConstructAndPublish(self);
    self->table = kTable_VFS;
    self->field_4.address = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = -1;
    self->field_1C = 0;
    self->field_20 = 0;
    auto* object = &self->field_30;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    object->field_4 = exe::RawListHead_Allocate0C();
    object->field_8 = 0;
    auto* vfs = advance(self, 60);
    auto* allocate24 = exe::RawTreeNode_Allocate24();
    vfs->field_4.address = addressOf(allocate24);
    allocate24->field_21 = 1;
    auto* child_4 = vfs->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = vfs->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = vfs->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    vfs->field_8 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    auto* vfsExtensionPrefixTree = &self->field_54;
    auto* allocate20 = exe::RawTreeNode_Allocate20();
    vfsExtensionPrefixTree->field_4.address = addressOf(allocate20);
    allocate20->field_1D = 1;
    auto* child_44 = vfsExtensionPrefixTree->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = vfsExtensionPrefixTree->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = vfsExtensionPrefixTree->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    vfsExtensionPrefixTree->field_8 = 0;
    auto* vfsSearchGroupList = &self->field_60;
    vfsSearchGroupList->field_4.address = addressOf(exe::RawListHead_Allocate28());
    vfsSearchGroupList->field_8 = 0;
    auto* object2 = &self->field_6C;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    object2->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_47 = object2->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object2->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object2->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object2->field_8 = 0;
    auto* object3 = &self->field_7C;
    self->field_78 = 0;
    self->field_79 = 1;
    object3->field_4 = exe::RawListHead_Allocate0C_7F82F0();
    object3->field_8 = 0;
    self->field_88 = 0;
    self->field_8C = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    exe::Path_CanonicalizeAndDiscard(0, kText_a_b);
    exe::Path_CanonicalizeAndDiscard(0, kText_A_NAGYBETU_C);
    exe::Path_CanonicalizeAndDiscard(0, kText_a_b_c_d);
    exe::Path_CanonicalizeAndDiscard(0, kText_a_b_c_d_);
    exe::Path_CanonicalizeAndDiscard(0, kText_a_b_a_d_y_dy_x_c_d);
    exe::Path_CanonicalizeAndDiscard(0, kText_a_b_c_d__);
    return self;
}

// BE2310
void VFS_RegisterSearchGroupValue(VFS* self, String* string, String* string2, s32 arg3) {
    Object_25 local{};
    auto* searchGroup = exe::VFS_FindSearchGroup(self, &local, string);
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    s32 length2{};
    char* characters{};
    if (&string3 == string2) {
        length2 = 0;
        characters = nullptr;
    }
    else {
        searchGroup = exe::NativeString_Resize(&string3, string2->length, 1);
        if (string2->length != 0) {
            searchGroup = as<String>(std::memcpy(string3.characters.get(), string2->characters.get(), u32(string3.length)));
        }
        characters = string3.characters.get();
        length2 = string3.length;
    }
    exe::String_LowercaseAscii(&string3, searchGroup);
    if (arg3 == 1) {
        for (s32 i = 0; i < length2; ++i) {
            if (at<char>(characters, i) == 92) at<char>(characters, i) = 47;
        }
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109CEF0);
        if (at<char>(characters, s32(u32(length2) - 1)) != 47) {
            exe::NativeString_AppendByte(&string3, 47);
            length2 = string3.length;
        }
    }
    auto* child_4 = self->field_60.field_4.get();
    auto* vfsSearchGroupList = &self->field_60;
    String string4{};
    struct { VfsSearchGroupPayload part; u8 rest[8]; } vfsSearchGroupPayload_{};
    VfsSearchGroupPayload& vfsSearchGroupPayload = vfsSearchGroupPayload_.part;
    SizedStoragePool* singleton{};
    s32 value{};
    char* characters2{};
    RenderAliasList* selectValueList{};
    if (local.vfsSearchGroupList_0.address == 0 || local.vfsSearchGroupList_0.address != addressOf(vfsSearchGroupList)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (local.field_4.get() == child_4) {
        string4.length = 0;
        string4.characters.address = 0;
        char* characters3{};
        String* resize{};
        if (&string4 == string) {
            resize = &string4;
            characters3 = nullptr;
        }
        else {
            resize = exe::NativeString_Resize(&string4, string->length, 1);
            characters3 = string4.characters.get();
            if (string->length != 0) resize = as<String>(std::memcpy(characters3, string->characters.get(), u32(string4.length)));
        }
        exe::String_LowercaseAscii(&string4, resize);
        exe::VfsSearchGroupPayload_Construct(&vfsSearchGroupPayload, &string4);
        auto* child_0 = vfsSearchGroupList->field_4->field_0.get();
        auto* buyNode = exe::VfsSearchGroupList_BuyNode(child_0, child_0->field_4, &vfsSearchGroupPayload);
        exe::function_BDED80(vfsSearchGroupList, 1);
        child_0->field_4.address = addressOf(buyNode);
        (*buyNode->field_4.get()).address = addressOf(buyNode);
        local.field_4.address = vfsSearchGroupList->field_4->field_0.address;
        local.vfsSearchGroupList_0.address = addressOf(vfsSearchGroupList);
        selectValueList = exe::VfsSearchGroup_SelectValueList(&local, arg3);
        exe::VFSRequestPayload_DestroyStorage(&vfsSearchGroupPayload);
        if (characters3) {
            const s32 value2 = string4.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, value2, 1);
        }
    }
    else {
        selectValueList = exe::VfsSearchGroup_SelectValueList(&local, arg3);
        auto* child_02 = selectValueList->field_4->field_0.get();
        bool leave = false;
        for (;;) {
            if (child_02 == selectValueList->field_4.get()) {
                leave = true;
                break;
            }
            const s32 value_8 = child_02->field_8;
            if (value_8 == length2) {
                s32 stricmp{};
                if (value_8 == 0) {
                    stricmp = length2 != 0 ? -1 : 0;
                }
                else if (length2 == 0) {
                    stricmp = length2 + 1;
                }
                else {
                    stricmp = exe::stricmp(child_02->field_C, string3.characters);
                }
                if (stricmp == 0) break;
            }
            if (addressOf(child_02) == addressOf(selectValueList->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            child_02 = child_02->field_0.get();
        }
        if (!leave) {
            characters2 = string3.characters.get();
            if (characters2) {
                value = length2 + 1;
                singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
            }
            return;
        }
    }
    auto* child_42 = selectValueList->field_4.get();
    auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_42, child_42->field_4, &string3);
    exe::NativeAliasList_GrowCount(selectValueList, 1);
    child_42->field_4.address = addressOf(allocateCopy);
    (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
    characters2 = string3.characters.get();
    if (characters2) {
        value = string3.length + 1;
        singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
}

// BE25E0
void VFS_RegisterSearchExtension(VFS* self, String* string, String* string2) {
    exe::VFS_RegisterSearchGroupValue(self, string, string2, 0);
}

// BE2600
void VFS_RegisterSearchDirectory(VFS* self, String* string, String* string2) {
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    String* resize{};
    s32 length2{};
    char* characters{};
    if (&string3 == string2) {
        resize = &string3;
        length2 = 0;
        characters = nullptr;
    }
    else {
        resize = exe::NativeString_Resize(&string3, string2->length, 1);
        characters = string3.characters.get();
        length2 = string3.length;
        if (string2->length != 0) resize = as<String>(std::memcpy(characters, string2->characters.get(), u32(length2)));
    }
    exe::String_LowercaseAscii(&string3, resize);
    for (s32 i = 0; i < length2; ++i) {
        if (characters[i] == 92) characters[i] = 47;
    }
    auto* p = characters ? characters : pointer<char>(game::exe::var::data::data_109CEF0);
    if (p[length2 - 1] != 47) {
        exe::NativeString_AppendByte(&string3, 47);
        characters = string3.characters.get();
        length2 = string3.length;
    }
    exe::VFS_RegisterSearchGroupValue(self, string, &string3, 1);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsSearchGroupPayload_CopyConstruct), "auto_scene", "VfsSearchGroupPayload_CopyConstruct", GAME_MEMBER(VfsSearchGroupPayload_CopyConstruct)},
    {EXE_ROW(fn::scene::VFS_RegisterExtensionPrefix), "auto_scene", "VFS_RegisterExtensionPrefix", GAME_MEMBER(VFS_RegisterExtensionPrefix)},
    {EXE_ROW(fn::files::BSP_VFS_RegisterPrioritizedMount), "auto_scene", "VFS_RegisterPrioritizedMount", GAME_MEMBER(VFS_RegisterPrioritizedMount)},
    {EXE_ROW(fn::files::BSP_VFS_MountSystemPath), "auto_scene", "VFS_MountSystemPath", GAME_MEMBER(VFS_MountSystemPath)},
    {EXE_ROW(fn::files::BSP_VFSRequestList_ClearStorage), "auto_scene", "VFSRequestList_ClearStorage", GAME_MEMBER(VFSRequestList_ClearStorage)},
    {EXE_ROW(fn::files::BSP_VfsSearchGroupList_EraseNode), "auto_scene", "VfsSearchGroupList_EraseNode", GAME_MEMBER(VfsSearchGroupList_EraseNode)},
    {EXE_ROW(fn::scene::VFS_UnregisterSearchGroupValue), "auto_scene", "VFS_UnregisterSearchGroupValue", GAME_MEMBER(VFS_UnregisterSearchGroupValue)},
    {EXE_ROW(fn::scene::VFSRequestList_DestroyStorage), "auto_scene", "VFSRequestList_DestroyStorage", GAME_MEMBER(VFSRequestList_DestroyStorage)},
    {EXE_ROW(fn::files::BSP_NativeVfsManager_ConstructStorage), "auto_scene", "NativeVfsManager_ConstructStorage", GAME_MEMBER(NativeVfsManager_ConstructStorage)},
    {EXE_ROW(fn::files::BSP_VFS_RegisterSearchGroupValue), "auto_scene", "VFS_RegisterSearchGroupValue", GAME_MEMBER(VFS_RegisterSearchGroupValue)},
    {EXE_ROW(fn::scene::VFS_RegisterSearchExtension), "auto_scene", "VFS_RegisterSearchExtension", GAME_MEMBER(VFS_RegisterSearchExtension)},
    {EXE_ROW(fn::scene::VFS_RegisterSearchDirectory), "auto_scene", "VFS_RegisterSearchDirectory", GAME_MEMBER(VFS_RegisterSearchDirectory)},
};
extern "C" const x32::Fn k3a_00BE1740 = GAME_MEMBER(VFS_RegisterPrioritizedMount); extern "C" void k3_00BE1740(x32::Cpu& c) { k3a_00BE1740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1890 = GAME_MEMBER(VFS_MountSystemPath); extern "C" void k3_00BE1890(x32::Cpu& c) { k3a_00BE1890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE19E0 = GAME_MEMBER(VFSRequestList_ClearStorage); extern "C" void k3_00BE19E0(x32::Cpu& c) { k3a_00BE19E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1AC0 = GAME_MEMBER(VfsSearchGroupList_EraseNode); extern "C" void k3_00BE1AC0(x32::Cpu& c) { k3a_00BE1AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE1DC0 = GAME_MEMBER(NativeVfsManager_ConstructStorage); extern "C" void k3_00BE1DC0(x32::Cpu& c) { k3a_00BE1DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE2310 = GAME_MEMBER(VFS_RegisterSearchGroupValue); extern "C" void k3_00BE2310(x32::Cpu& c) { k3a_00BE2310(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
