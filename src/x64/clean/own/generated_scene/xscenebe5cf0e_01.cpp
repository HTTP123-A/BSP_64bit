// xscenebe5cf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe5cf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe5cf0e {
namespace {
// BE5CF0
void DestroyNativeFileStoreResidentPair(BSP* self) {
    auto* child_8 = self->field_8.get();
    if (child_8) {
        letGo(child_8);
        self->field_8.address = 0;
    }
    as<String>(self)->destroy();
}

// BE6090
BSP* ConstructNativeFileStoreResidentPair(BSP* self, String* string, Object_3* object) {
    self->model = 0;
    self->order = 0;
    as<String>(self)->assign(*string);
    self->field_8.address = 0;
    auto* child_0 = object->field_0.get();
    if (child_0) {
        self->field_8.address = addressOf(child_0);
        hold(child_0);
    }
    return self;
}

// BE6120
BSP* ConstructNativeFileStorePendingPair(BSP* self, String* string, Ref<String>* to) {
    self->model = 0;
    self->order = 0;
    as<String>(self)->assign(*string);
    self->field_8.address = (*to).address;
    return self;
}

// BE6170
// to polish: 2 places without a name
BSP* CopyNativeFileStoreResidentPair_BE6170(BSP* self, String* string) {
    self->model = 0;
    self->order = 0;
    as<String>(self)->assign(*string);
    self->field_8.address = 0;
    String* string2 = pointer<String>(at<s32>(string, 8));
    if (string2) {
        self->field_8.address = addressOf(string2);
        hold(string2);
    }
    return self;
}

// BE6250
// to polish: 2 places without a name
CopyNativeFileStoreResidentPair_2* CopyNativeFileStoreResidentPair_BE6250(CopyNativeFileStoreResidentPair_2* self, String* string) {
    self->fileStore_0.address = 0;
    self->field_4.address = 0;
    as<String>(self)->assign(*string);
    self->field_8.address = 0;
    String* string2 = pointer<String>(at<s32>(string, 8));
    if (string2) {
        self->field_8.address = addressOf(string2);
        hold(string2);
    }
    return self;
}

// BE6480
// to polish: block left with break
void FileStore_AppendFilteredNames(FileStore* self, Object_6* object, Object_7* object2, u32, s32 arg4) {
    auto* child_18 = self->field_18.get();
    auto* fileStore = advance(self, 20);
    auto* child_0 = child_18->field_0.get();
    FileStoreResidentIterator fileStoreResidentIterator{};
    fileStoreResidentIterator.field_4.address = addressOf(child_0);
    fileStoreResidentIterator.fileStore_0.address = addressOf(fileStore);
    fileStoreResidentIterator.field_C.address = addressOf(child_18);
    s32 value_4{};
    s32 value{};
    s32 strstr{};
    for (;;) {
        if (fileStoreResidentIterator.fileStore_0.address == 0 || fileStoreResidentIterator.fileStore_0.address != addressOf(fileStore)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == fileStoreResidentIterator.field_C.get()) return;
        if (fileStoreResidentIterator.fileStore_0.address == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(child_0) == at<u32>(fileStoreResidentIterator.fileStore_0.address, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value_42 = child_0->field_C.field_4;
        const s32 value_43 = object->field_4;
        auto* object3 = &child_0->field_C;
        if (value_42 != 0 && value_43 != 0) {
            const s32 strstr2 = exe::strstr(value_42, value_43);
            if (strstr2 != 0) {
                const s32 value_44 = object3->field_4;
                if (strstr2 == value_44) {
                    do {
                        value_4 = object2->field_4;
                        if (value_44 != 0 && value_4 != 0) {
                            strstr = exe::strstr(value_44, value_4);
                            if (strstr != 0) {
                                value = strstr - object3->field_4;
                                break;
                            }
                        }
                        value = -1;
                    } while (false);
                    if (value == object3->field_0 - object2->field_0) exe::NativeStringVector_Append(arg4, object3);
                }
            }
        }
        exe::FileStoreResidentIterator_Advance(&fileStoreResidentIterator);
        child_0 = fileStoreResidentIterator.field_4.get();
    }
}

// BE6630
BSP* AllocateNativeFileStorePendingNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    auto* allocate2 = as<BSP>(allocate(28u));
    if (allocate2) exe::ConstructNativeFileStorePendingNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// BE6720
void FileStoreResidentTree_EraseSubtree(FileStoreResidentTree* self, Object_12* object) {
    if (object->field_19 == 0) {
        for (;;) {
            exe::FileStoreResidentTree_EraseSubtree(self, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::FileStorePayload_Destroy(&object->field_C);
            exe::free(object);
            if (child_0->field_19 != 0) break;
            object = child_0;
        }
    }
}

// BE7130
void FileStore_RemoveFile(FileStore* self, String* string) {
    String string2{};
    exe::NativeResourcePath_CopyConstructNormalized(&string2, string);
    auto* fileStore = advance(self, 20);
    CopyNativeFileStoreResidentPair_2 copyNativeFileStoreResidentPair_2{};
    exe::FileStore_FindNativeOpenName(fileStore, &copyNativeFileStoreResidentPair_2, &string2);
    auto* fileStore_0 = copyNativeFileStoreResidentPair_2.fileStore_0.get();
    auto* child_4 = fileStore->field_4.get();
    if (addressOf(fileStore_0) == 0 || addressOf(fileStore_0) != addressOf(fileStore)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_42 = copyNativeFileStoreResidentPair_2.field_4.get();
    char* characters{};
    s32 value{};
    if (child_42 == child_4) {
        characters = string2.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109DB6C);
        value = kText_WARNING_cFileStore_RemoveFile_remove_fil;
    }
    else {
        exe::FileStoreResidentTree_EraseIterator(fileStore, &copyNativeFileStoreResidentPair_2, fileStore_0, child_42);
        characters = string2.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109DB6C);
        value = kText_cFileStore_RemoveFile_s_removed;
    }
    exe::function_4254B0(characters, value, characters);
    string2.destroy();
}

// BE72C0
void FileStore_ClearStore(FileStore* self) {
    auto* fileStore = advance(self, 20);
    CopyNativeFileStoreResidentPair_2 copyNativeFileStoreResidentPair_2{};
    while (self->field_1C != 0) {
        auto* child_4 = fileStore->field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (addressOf(child_0) == addressOf(child_4)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0->field_14->field_4 != 1) {
            if (addressOf(child_0) == addressOf(fileStore->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            const s32 value_4 = child_0->field_14->field_4;
            if (addressOf(child_0) == addressOf(fileStore->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
            s32 value_10 = child_0->field_10;
            if (value_10 == 0) value_10 = game::exe::var::data::data_109DB6C;
            exe::function_4254B0_3(value_10, kText_WARNING_cFileStore_ClearStore_remove_fil, value_10, value_4);
        }
        exe::FileStoreResidentTree_EraseIterator(fileStore, &copyNativeFileStoreResidentPair_2, fileStore, child_0);
    }
}

// BE7760
void FileStore_AddFile(FileStore* self, String* string, String* string2) {
    Object_3& local2 = argumentObject<Object_3>(1);
    String string3{};
    exe::NativeResourcePath_CopyConstructNormalized(&string3, local2.field_0);
    auto* fileStore = advance(self, 20);
    CopyNativeFileStoreResidentPair_2 copyNativeFileStoreResidentPair_2{};
    auto* nativeOpenName = exe::FileStore_FindNativeOpenName(fileStore, &copyNativeFileStoreResidentPair_2, &string3);
    const u32 owner = at<u32>(nativeOpenName, 0);
    auto* child_4 = nativeOpenName->field_4.get();
    auto* child_42 = fileStore->field_4.get();
    if (owner == 0 || owner != addressOf(fileStore)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (child_4 == child_42) {
        auto* child_43 = local2.field_4.get();
        const s32 value = addressOf(&child_43->characters);
        call(imported(kImport_InterlockedIncrement), 0, {value});
        local2.field_0.address = addressOf(child_43);
        BSP bsp{};
        exe::CopyNativeFileStoreResidentPair(&copyNativeFileStoreResidentPair_2, exe::ConstructNativeFileStoreResidentPair(&bsp, &string3, &local2));
        u32 local[3]{};
        exe::InsertNativeFileStoreResidentPair(fileStore, local, &copyNativeFileStoreResidentPair_2);
        exe::FileStorePayload_Destroy(&copyNativeFileStoreResidentPair_2);
        exe::DestroyNativeFileStoreResidentPair(&bsp);
        if (child_43 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value}) == 0) callVirtual(child_43, 0);
    }
    else {
        auto* characters = string3.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_109DB6C);
        exe::function_4254B0(characters, kText_WARNING_cFileStore_AddFile_File_s_added, characters);
    }
    string3.destroy();
}

// BE78B0
// to polish: 5 places without a name
void FileStore_CompletePendingRequest(FileStore* self, String* string, s32 arg2, String* string2) {
    struct { String part; u8 rest[8]; } string3_{};
    String& string3 = string3_.part;
    exe::NativeResourcePath_CopyConstructNormalized(&string3, string);
    auto* bsp = &self->field_20;
    exe::FindNativeFileStorePendingName(bsp, advance(&string3, 8), &string3);
    const u32 owner = at<u32>(&string3, 8);
    if (owner == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    Object_17* object = pointer<Object_17>(at<s32>(&string3, 12));
    if (addressOf(object) == at<u32>(owner, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_14 = object->field_14;
    exe::FileStorePendingTree_EraseIterator(bsp, advance(&string3, 8), at<s32>(&string3, 8), object);
    exe::FileStore_AddFile(self, &string3, string2);
    call(u32(value_14), string, {string, arg2});
    string3.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_DestroyNativeFileStoreResidentPair), "auto_scene", "DestroyNativeFileStoreResidentPair", GAME_MEMBER(DestroyNativeFileStoreResidentPair)},
    {EXE_ROW(fn::files::BSP_ConstructNativeFileStoreResidentPair), "auto_scene", "ConstructNativeFileStoreResidentPair", GAME_MEMBER(ConstructNativeFileStoreResidentPair)},
    {EXE_ROW(fn::scene::ConstructNativeFileStorePendingPair), "auto_scene", "ConstructNativeFileStorePendingPair", GAME_MEMBER(ConstructNativeFileStorePendingPair)},
    {EXE_ROW(fn::scene::CopyNativeFileStoreResidentPair_BE6170), "auto_scene", "CopyNativeFileStoreResidentPair_BE6170", GAME_MEMBER(CopyNativeFileStoreResidentPair_BE6170)},
    {EXE_ROW(fn::files::BSP_CopyNativeFileStoreResidentPair_00be6250), "auto_scene", "CopyNativeFileStoreResidentPair_BE6250", GAME_MEMBER(CopyNativeFileStoreResidentPair_BE6250)},
    {EXE_ROW(fn::scene::FileStore_AppendFilteredNames), "auto_scene", "FileStore_AppendFilteredNames", GAME_MEMBER(FileStore_AppendFilteredNames)},
    {EXE_ROW(fn::scene::AllocateNativeFileStorePendingNode), "auto_scene", "AllocateNativeFileStorePendingNode", GAME_STDCALL(AllocateNativeFileStorePendingNode)},
    {EXE_ROW(fn::files::BSP_FileStoreResidentTree_EraseSubtree), "auto_scene", "FileStoreResidentTree_EraseSubtree", GAME_MEMBER(FileStoreResidentTree_EraseSubtree)},
    {EXE_ROW(fn::menu::removeFile), "auto_scene", "FileStore_RemoveFile", GAME_MEMBER(FileStore_RemoveFile)},
    {EXE_ROW(fn::files::BSP_FileStore_ClearStore), "auto_scene", "FileStore_ClearStore", GAME_MEMBER(FileStore_ClearStore)},
    {EXE_ROW(fn::files::BSP_FileStore_AddFile), "auto_scene", "FileStore_AddFile", GAME_MEMBER(FileStore_AddFile)},
    {EXE_ROW(fn::files::BSP_FileStore_CompletePendingRequest), "auto_scene", "FileStore_CompletePendingRequest", GAME_MEMBER(FileStore_CompletePendingRequest)},
};
extern "C" const x32::Fn k3a_00BE5CF0 = GAME_MEMBER(DestroyNativeFileStoreResidentPair); extern "C" void k3_00BE5CF0(x32::Cpu& c) { k3a_00BE5CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE6090 = GAME_MEMBER(ConstructNativeFileStoreResidentPair); extern "C" void k3_00BE6090(x32::Cpu& c) { k3a_00BE6090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE6250 = GAME_MEMBER(CopyNativeFileStoreResidentPair_BE6250); extern "C" void k3_00BE6250(x32::Cpu& c) { k3a_00BE6250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE6720 = GAME_MEMBER(FileStoreResidentTree_EraseSubtree); extern "C" void k3_00BE6720(x32::Cpu& c) { k3a_00BE6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE7130 = GAME_MEMBER(FileStore_RemoveFile); extern "C" void k3_00BE7130(x32::Cpu& c) { k3a_00BE7130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE72C0 = GAME_MEMBER(FileStore_ClearStore); extern "C" void k3_00BE72C0(x32::Cpu& c) { k3a_00BE72C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE7760 = GAME_MEMBER(FileStore_AddFile); extern "C" void k3_00BE7760(x32::Cpu& c) { k3a_00BE7760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE78B0 = GAME_MEMBER(FileStore_CompletePendingRequest); extern "C" void k3_00BE78B0(x32::Cpu& c) { k3a_00BE78B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
