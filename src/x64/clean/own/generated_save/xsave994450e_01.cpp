// xsave994450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave994450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave994450e {
namespace {
// 994850
// to polish: 6 places without a name
ContentPackageRecord* ContentPackageRecord_CopyConstruct(ContentPackageRecord* self, String* string) {
    self->name00 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->field_8;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    self->field_10 = at<u8>(string, 16);
    self->field_11 = at<u8>(string, 17);
    self->field_12 = at<u8>(string, 18);
    self->field_13 = at<u8>(string, 19);
    self->field_14 = at<s32>(string, 20);
    return self;
}

// 994920
// to polish: 3 places without a name
void ContentPackageArray_Reserve(ContentPackageArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->capacity >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 24);
    for (s32 i = 0; i < self->count; ++i) {
        const s32 value = i * 24;
        auto* contentPackageRecord = as<ContentPackageRecord>(advance(new_, value));
        if (contentPackageRecord) exe::ContentPackageRecord_CopyConstruct(contentPackageRecord, advance(self->data.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->count; ++j) exe::ContentPackageRecord_Destruct(advance(self->data.get(), j * 24));
    exe::free(self->data);
    self->data.address = addressOf(new_);
    self->capacity = arg1;
}

// 994A00
void ContentPackageArray_PushBack(ContentPackageArray* self, String* string) {
    const s32 capacity = self->capacity;
    if (self->count == capacity) {
        s32 value = capacity * 2;
        if (value <= 1) value = 1;
        exe::ContentPackageArray_Reserve(self, value);
    }
    auto* contentPackageRecord = as<ContentPackageRecord>(advance(self->data.get(), self->count * 24));
    if (contentPackageRecord) exe::ContentPackageRecord_CopyConstruct(contentPackageRecord, string);
    ++self->count;
}

// 994A80
void ContentPackageArray_Resize(ContentPackageArray* self, s32 arg1) {
    if (arg1 > self->capacity) exe::ContentPackageArray_Reserve(self, arg1);
    const s32 count = self->count;
    if (count < arg1) {
        s32 value = count * 24;
        s32 value2 = arg1 - count;
        for (;;) {
            auto* object = as<Object_9>(advance(self->data.get(), value));
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_11 = 0;
                object->field_12 = 0;
                object->field_13 = 0;
                object->field_14 = -1;
            }
            value += 24;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->count) {
        --self->count;
        exe::ContentPackageRecord_Destruct(advance(self->data.get(), self->count * 24));
    }
    self->count = arg1;
}

// 994F40
// to polish: block left with break
void DownloadManager_RefreshLicenses(DownloadManager* self) {
    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) return;
    auto* contentPackageArray_4 = &self->field_10;
    auto* contentPackageArray = &self->directories20;
    struct { Object_10 part; u8 rest[508]; } local_{};
    Object_10& local = local_.part;
    local.contentPackageArray_4.address = addressOf(contentPackageArray_4);
    exe::ContentPackageArray_Assign(contentPackageArray_4, contentPackageArray);
    exe::ContentPackageArray_Resize(contentPackageArray, 0);
    const u32 value_838 = self->field_838;
    local.field_8 = 0u;
    if (value_838 != 0u) {
        auto* object = as<Object_3>(self->items_38);
        local.field_C.address = addressOf(object);
        bool leave{};
        char* characters{};
        u32 value{};
        s32 count{};
        s32 length2{};
        s32 value2{};
        s32 value3{};
        s32 value4{};
        SizedStoragePool* singleton{};
        u32 value_8382{};
        do {
            do {
                local.field_0 = 0u;
                local.field_10.length = 0;
                local.field_10.characters.address = 0;
                local.field_18 = 0;
                local.field_1C = 0;
                local.field_20 = 0;
                local.field_21 = 0;
                local.field_22 = 0;
                local.field_23 = 0;
                local.field_24 = -1;
                if (exe::function_A4D4B2(0, object, 0, &local) == -0x7FF8FF86 && local.field_0 <= 256u) {
                    local.field_30 = 0;
                    exe::function_A4D4B2(0, object, &local.field_30, &local);
                    exe::NativeString_ConstructFromWideLowBytes(&local.field_28, &local.field_30);
                    length2 = local.field_28.length;
                    exe::NativeString_Resize(&local.field_10, length2, 1);
                    characters = local.field_28.characters.get();
                    if (length2 != 0) std::memcpy(local.field_10.characters.get(), characters, u32(local.field_10.length));
                    if (characters) {
                        singleton = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                    }
                    count = self->field_10.count;
                    if (count > 0) {
                        value2 = -1;
                        value4 = 0;
                        value3 = 0;
                        leave = false;
                        do {
                            if (value2 != -1) {
                                leave = true;
                                break;
                            }
                            value2 = exe::NativeString_MatchesAtOffset(advance(local.contentPackageArray_4->data.get(), value4), &local.field_10, 0) ? value3 : value2;
                            ++value3;
                            value4 += 24;
                        } while (value3 < count);
                        if (leave) {
                            exe::ContentPackageArray_PushBack(&self->directories20, advance(local.contentPackageArray_4->data.get(), value2 * 24));
                            break;
                        }
                        if (value2 != -1) {
                            exe::ContentPackageArray_PushBack(&self->directories20, advance(local.contentPackageArray_4->data.get(), value2 * 24));
                            break;
                        }
                    }
                    exe::ContentPackageArray_PushBack(&self->directories20, &local.field_10);
                }
            } while (false);
            exe::ContentPackageRecord_Destruct(&local.field_10);
            value = local.field_8 + 1;
            object = advance(local.field_C.get(), 32);
            value_8382 = self->field_838;
            local.field_8 = value;
            local.field_C.address = addressOf(object);
        } while (value < value_8382);
        contentPackageArray_4 = local.contentPackageArray_4.get();
    }
    exe::ContentPackageArray_Resize(contentPackageArray_4, 0);
}

// 995150
// to polish: block left with break
void DownloadManager_Destruct(DownloadManager* self) {
    self->list = kTable_DownloadManager;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String* compose{};
    SizedStoragePool* singleton{};
    char* p{};
    SizedStoragePool* sizedStoragePool{};
    SizedStoragePool* sizedStoragePool2{};
    SizedStoragePool* singleton2{};
    for (s32 i = 0; i < self->field_24; ++i) {
        const s32 value = i * 8;
        String* string7 = pointer<String>(self->field_20 + value);
        string3.length = 0;
        string3.characters.address = 0;
        char* characters{};
        if (&string3 == string7) {
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string3, string7->length, 1);
            characters = string3.characters.get();
            if (string7->length != 0) std::memcpy(characters, string7->characters.get(), u32(string3.length));
        }
        String* string8 = pointer<String>(self->field_2C + value);
        string2.length = 0;
        string2.characters.address = 0;
        char* characters2{};
        if (&string2 == string8) {
            characters2 = nullptr;
        }
        else {
            exe::NativeString_Resize(&string2, string8->length, 1);
            if (string8->length != 0) std::memcpy(string2.characters.get(), string8->characters.get(), u32(string2.length));
            characters2 = string2.characters.get();
        }
        do {
            if (string3.length == 0) {
                if (characters2) {
                    sizedStoragePool2 = pointer<SizedStoragePool>(string2.length + 1);
                    singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool2, 1);
                }
                if (!characters) break;
                sizedStoragePool = pointer<SizedStoragePool>(0x1);
            }
            else {
                if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_F8A308);
                p = characters ? characters : pointer<char>(game::exe::var::data::data_F8A308);
                exe::function_4254B0(characters2, kText_Unmount_active_content_dir_s_mpkg_s, p, characters2);
                string4.construct(pointer<char>(game::exe::var::strings::dot));
                at<s32>(&string, 8) = addressOf(&string4);
                string.length = 0;
                string.characters.address = 0;
                if (&string != &string3) {
                    exe::NativeString_Resize(&string, string3.length, 1);
                    std::memcpy(string.characters.get(), characters, u32(string.length));
                }
                compose = exe::ContentPath_Compose(&string6, string.length, string.characters);
                exe::UnmountNativeVfsName(g_109CEEC, compose, 0);
                string6.destroy();
                string4.destroy();
                if (string2.length != 0) {
                    string5.construct(pointer<char>(game::exe::var::strings::dot));
                    exe::UnmountNativeVfsName(g_109CEEC, &string2, &string5);
                    string5.destroy();
                }
                string2.destroy();
                if (!characters) break;
                sizedStoragePool = pointer<SizedStoragePool>(string3.length + 1);
            }
            singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        } while (false);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->directories20.count; ++j) {
        auto* data = self->directories20.data.get();
        auto* object = as<Object_12>(advance(data, j * 24));
        if (at<u8>(data, j * 24 + 17) != 0) {
            s32 value_C = object->field_C;
            if (value_C == 0) value_C = game::exe::var::data::data_F8A308;
            exe::function_4254B0_2(value_C, kText_Remove_active_content_package_s, value_C);
            exe::VFS_RemoveContentPackageName(g_109CEEC, advance(self->directories20.data.get(), j * 24 + 8));
        }
    }
    auto* p2 = &self->field_2C;
    exe::NativeStringVector_Resize(p2, 0);
    exe::free(*p2);
    auto* p3 = &self->field_20;
    exe::NativeStringVector_Resize(p3, 0);
    exe::free(*p3);
    exe::ContentPackageList_Destruct(self);
}

// 9954E0
s32 DownloadManager_UnmountPackage(DownloadManager* self, Length_error_std* length_error_std) {
    if (self->directories20.count <= 0) return 0;
    s32 value = 0;
    s32 value2 = 0;
    String string{};
    for (;;) {
        const s32 value_20 = self->field_20;
        String* string2 = pointer<String>(value_20 + value * 8);
        string.length = 0;
        string.characters.address = 0;
        s32 length2{};
        char* characters{};
        if (&string == string2) {
            length2 = 0;
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string, string2->length, 1);
            length2 = string.length;
            characters = string.characters.get();
            if (string2->length != 0) std::memcpy(characters, string2->characters.get(), u32(length2));
        }
        if (length2 != 0) {
            auto* data = self->directories20.data.get();
            auto* object = as<Object_8>(advance(data, value2));
            if (at<u8>(data, value2 + 17) != 0) {
                auto* child_4 = length_error_std->field_4.get();
                auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_4, child_4->field_4, &object->field_8);
                exe::NativeAliasList_GrowCount(length_error_std, 1);
                child_4->field_4.address = addressOf(allocateCopy);
                (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
            }
        }
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        value2 += 24;
        ++value;
        if (value >= self->directories20.count) return value;
    }
}

// 9955F0
DownloadManager* DownloadManager_Construct(DownloadManager* self) {
    exe::DownloadManagerBase_Construct(self);
    auto* contentPackageArray = &self->directories20;
    contentPackageArray->data.address = 0;
    contentPackageArray->count = 0;
    contentPackageArray->capacity = 0;
    self->field_10.data.address = 0;
    self->field_10.count = 0;
    self->field_10.capacity = 0;
    self->list = kTable_DownloadManager;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    exe::ContentPackageArray_Resize(contentPackageArray, 0);
    exe::DownloadManager_ResetEnumeration(self);
    self->field_1C = 1;
    return self;
}

// 9968D0
// to polish: block left with break
BotCondition* BotCondition_CreateFromArchive(BotCondition* self) {
    String string{};
    BotCondition* allocate2{};
    do {
        string.length = 0;
        string.characters.address = 0;
        callVirtual(self, 4, {0, kText_type, 0, &string});
        auto* characters = string.characters.get();
        if (characters && exe::stricmp(characters, kText_simpletimed) == 0) {
            allocate2 = as<BotCondition>(allocate(8u));
            if (allocate2) {
                allocate2->table = kTable_BotCondition;
                allocate2->field_4 = g_F876A4 + 0.0f;
                break;
            }
        }
        else if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_timed)) {
            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_entity) && !exe::NativeString_EqualsCStringInsensitive(&string, kText_entityPair)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_turnAway)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_turnTo)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_turnToHdg)) {
                            if (exe::NativeString_EqualsCStringInsensitive(&string, kText_farAway)) {
                                auto* allocate3 = as<BotCondition>(allocate(44u));
                                if (allocate3) {
                                    allocate2 = exe::BotCondition_PointDistance_Construct(allocate3, 0, game::exe::var::nowhere, 0);
                                    break;
                                }
                            }
                        }
                        else {
                            allocate2 = as<BotCondition>(allocate(36u));
                            if (allocate2) {
                                exe::BotCondition_ConstructBase(allocate2, 0);
                                allocate2->table = kTable_BotCondition_;
                                allocate2->field_1C = 0.0f;
                                allocate2->field_20 = 0.0f;
                                break;
                            }
                        }
                    }
                    else {
                        auto* allocate4 = as<BotConditionTurnTo>(allocate(44u));
                        if (allocate4) {
                            allocate2 = exe::BotConditionTurnTo_Construct(allocate4, 0, g_F87574, g_F87578, g_F8757C, 0);
                            break;
                        }
                    }
                }
                else {
                    auto* allocate5 = as<BotCondition>(allocate(40u));
                    if (allocate5) {
                        allocate2 = exe::BotCondition_PointOffNose_Construct(allocate5, 0, g_F87574, g_F87578, g_F8757C);
                        break;
                    }
                }
            }
        }
        else {
            allocate2 = as<BotCondition>(allocate(12u));
            if (allocate2) {
                allocate2->table = kTable_BotConditionTimed;
                allocate2->field_4 = 0.0f;
                allocate2->field_8 = g_F876A4 + 0.0f;
                break;
            }
        }
        allocate2 = nullptr;
    } while (false);
    callVirtual(allocate2, 2, {self});
    string.destroy();
    return allocate2;
}

// A3E540
u8 function_A3E540(Object_18* self) {
    return self->field_120;
}

// BB4610
void PakArchiveRegistryLifetimeBase_Destructor(PakArchiveRegistryLifetimeBase* self) {
    g_10904D8 = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ContentPackageRecord_CopyConstruct), "auto_save", "ContentPackageRecord_CopyConstruct", GAME_MEMBER(ContentPackageRecord_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_Reserve), "auto_save", "ContentPackageArray_Reserve", GAME_MEMBER(ContentPackageArray_Reserve)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_PushBack), "auto_save", "ContentPackageArray_PushBack", GAME_MEMBER(ContentPackageArray_PushBack)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_Resize), "auto_save", "ContentPackageArray_Resize", GAME_MEMBER(ContentPackageArray_Resize)},
    {EXE_ROW(fn::save::DownloadManager_RefreshLicenses), "auto_save", "DownloadManager_RefreshLicenses", GAME_MEMBER(DownloadManager_RefreshLicenses)},
    {EXE_ROW(fn::save::DownloadManager_Destruct), "auto_save", "DownloadManager_Destruct", GAME_MEMBER(DownloadManager_Destruct)},
    {EXE_ROW(fn::save::DownloadManager_UnmountPackage), "auto_save", "DownloadManager_UnmountPackage", GAME_MEMBER(DownloadManager_UnmountPackage)},
    {EXE_ROW(fn::other::BSP_DownloadManager_Construct), "auto_save", "DownloadManager_Construct", GAME_MEMBER(DownloadManager_Construct)},
    {EXE_ROW(fn::files::BSP_BotCondition_CreateFromArchive), "auto_save", "BotCondition_CreateFromArchive", GAME_MEMBER(BotCondition_CreateFromArchive)},
    {EXE_ROW(fn::save::fn_A3E540), "auto_save", "function_A3E540", GAME_MEMBER(function_A3E540)},
    {EXE_ROW(fn::save::PakArchiveRegistryLifetimeBase_Destructor), "auto_save", "PakArchiveRegistryLifetimeBase_Destructor", GAME_MEMBER(PakArchiveRegistryLifetimeBase_Destructor)},
};
extern "C" const x32::Fn k3a_00994850 = GAME_MEMBER(ContentPackageRecord_CopyConstruct); extern "C" void k3_00994850(x32::Cpu& c) { k3a_00994850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994920 = GAME_MEMBER(ContentPackageArray_Reserve); extern "C" void k3_00994920(x32::Cpu& c) { k3a_00994920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994A00 = GAME_MEMBER(ContentPackageArray_PushBack); extern "C" void k3_00994A00(x32::Cpu& c) { k3a_00994A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994A80 = GAME_MEMBER(ContentPackageArray_Resize); extern "C" void k3_00994A80(x32::Cpu& c) { k3a_00994A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009955F0 = GAME_MEMBER(DownloadManager_Construct); extern "C" void k3_009955F0(x32::Cpu& c) { k3a_009955F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009968D0 = GAME_MEMBER(BotCondition_CreateFromArchive); extern "C" void k3_009968D0(x32::Cpu& c) { k3a_009968D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E540 = GAME_MEMBER(function_A3E540); extern "C" void k3_00A3E540(x32::Cpu& c) { k3a_00A3E540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
