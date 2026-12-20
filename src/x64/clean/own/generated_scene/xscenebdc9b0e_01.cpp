// xscenebdc9b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebdc9b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebdc9b0e {
namespace {
// BDC9B0
void VFS_LeaveFileBlock(VFS* self, Object_5* object) {
    if (self->field_78 != 0) {
        auto* child_88 = self->field_88.get();
        if (object->field_0 == 0) {
            callVirtual(child_88, 3, {&self->field_C});
        }
        else {
            callVirtual(child_88, 3, {object});
        }
    }
    auto* string = &self->field_C;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    --self->field_14;
    if (self->field_79 != 0) {
        s32 value_4 = object->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_109CEF0;
        exe::function_4254B0(value_4, kText_FileBlock_s, value_4);
    }
    auto* child_4 = self->field_7C.field_4.get();
    auto* child_42 = child_4->field_4.get();
    auto* object2 = &self->field_7C;
    if (addressOf(child_42) == addressOf(child_4)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(child_42) == addressOf(object2->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
    self->field_79 = child_42->field_8;
    auto* child_43 = object2->field_4.get();
    auto* child_44 = child_43->field_4.get();
    if (addressOf(child_44) == addressOf(child_43)) call(::game::exe::fn::crt::invalidParameter, 0);
    u32 local[2]{};
    exe::STL_list_EraseNode(object2, local, object2, child_44);
}

// BDCBB0
VfsExtensionPrefixPair* VfsExtensionPrefixPair_Construct(VfsExtensionPrefixPair* self, String* string, String* string2) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string3 = &self->field_8;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string2);
    return self;
}

// BDCC60
// to polish: 2 places without a name
String* NativeVfsStringPair_CopyConstruct(String* self, String* source) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*source);
    auto* string = advance(source, 8);
    auto* string2 = advance(self, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// BDCD10
void NativeVfsPairVector_Reserve(Object_10* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    const s32 new_ = exe::operator_new(capacity * 16);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 16;
        String* string = pointer<String>(value + new_);
        if (string) exe::NativeVfsStringPair_CopyConstruct(string, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::NativeVfsStringPair_Destroy(self->field_0 + j * 16);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = capacity;
}

// BDCE40
// to polish: 4 places without a name
s32* NativeVfsMountRecord_CopyConstruct(s32* self, s32* to) {
    auto* string = as<String>(self + 1);
    auto* string2 = as<String>(to + 1);
    *self = *to;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    at<s32>(string, 8) = at<s32>(string2, 8);
    at<u8>(string, 12) = at<u8>(string2, 12);
    return self;
}

// BDCEA0
VfsExtensionPrefixPair* VfsExtensionPrefixPair_CopyConstruct(VfsExtensionPrefixPair* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = advance(string, 8);
    auto* string3 = &self->field_8;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string2);
    return self;
}

// BDD020
// to polish: 2 places without a name, block left with break
void VFS_RemoveContentPackageName(VFS* self, Object_11* name) {
    auto* child_0 = self->field_48.field_0.get();
    auto* object = &self->field_48;
    auto* object2 = advance(child_0, self->field_48.field_4 * 8);
    Ref<Object_12> local{};
    local.address = addressOf(child_0);
    if (child_0 != object2) {
        s32 value_0{};
        s32 stricmp{};
        s32 value_02{};
        do {
            do {
                value_02 = child_0->field_0;
                value_0 = name->field_0;
                if (value_02 == value_0) {
                    if (value_02 == 0) {
                        stricmp = value_0 != 0 ? -1 : 0;
                    }
                    else if (value_0 == 0) {
                        stricmp = 1;
                    }
                    else {
                        stricmp = exe::stricmp(child_0->field_4, name->field_4);
                    }
                    if (stricmp == 0) {
                        exe::NativeStringVector_EraseUnordered(object, &local);
                        break;
                    }
                }
                child_0 = advance(child_0, 8);
                local.address = addressOf(child_0);
            } while (false);
        } while (child_0 != advance(object->field_0.get(), object->field_4 * 8));
    }
}

// BDD340
Object_13* VFS_GetFileDate(VFS* self, Object_13* object, String* string) {
    VfsNameProbeVisitor vfsNameProbeVisitor{};
    vfsNameProbeVisitor.field_0 = kTable_VFS;
    vfsNameProbeVisitor.field_14 = 0;
    vfsNameProbeVisitor.field_10 = 0;
    vfsNameProbeVisitor.field_8.characters.address = 0;
    vfsNameProbeVisitor.field_8.length = 0;
    at<s32>(&vfsNameProbeVisitor, 4) = 0;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    exe::Path_NormalizeResourceName(&string2, self);
    exe::VFS_VisitMatchingMounts(self, &string2, &vfsNameProbeVisitor);
    const s32 length2 = vfsNameProbeVisitor.field_8.length;
    auto* characters = vfsNameProbeVisitor.field_8.characters.get();
    object->field_0 = at<s32>(&vfsNameProbeVisitor, 4);
    const s32 value_10 = vfsNameProbeVisitor.field_10;
    object->field_4 = length2;
    const s32 value_14 = vfsNameProbeVisitor.field_14;
    object->sizedStoragePool_8.address = addressOf(characters);
    object->field_C = value_10;
    object->field_10 = value_14;
    string2.destroy();
    return object;
}

// BDD520
u8 VFS_ExistsInFlaggedMounts(VFS* self, String* string) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    exe::Path_NormalizeResourceName(&string2, self);
    VfsNameProbeVisitor vfsNameProbeVisitor{};
    vfsNameProbeVisitor.field_0 = kTable_VFS_;
    vfsNameProbeVisitor.field_4 = 0;
    exe::VFS_VisitMatchingMounts(self, &string2, &vfsNameProbeVisitor);
    auto* characters = string2.characters.get();
    const s32 value_4 = vfsNameProbeVisitor.field_4;
    vfsNameProbeVisitor.field_0 = kTable_VFS__;
    if (characters) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    return u8(value_4);
}

// BDD600
bool VFS_ProbeAndReplaceFileName(VFS* self, Path* path) {
    exe::Path_NormalizeResourceName(path, self);
    VfsNameProbeVisitor vfsNameProbeVisitor{};
    vfsNameProbeVisitor.field_0 = kTable_VFS___;
    vfsNameProbeVisitor.field_4 = 0;
    vfsNameProbeVisitor.field_8.length = 0;
    vfsNameProbeVisitor.field_8.characters.address = 0;
    exe::VFS_VisitMatchingMounts(self, path, &vfsNameProbeVisitor);
    if (vfsNameProbeVisitor.field_4 == 0) {
        exe::VfsNameProbeVisitor_Destruct(&vfsNameProbeVisitor);
        return false;
    }
    as<String>(path)->assign(vfsNameProbeVisitor.field_8);
    exe::VfsNameProbeVisitor_Destruct(&vfsNameProbeVisitor);
    return true;
}

// BDD850
s32 VFS_SelectDeviceInMounts(VFS* self, String* string, u32) {
    VfsNameProbeVisitor vfsNameProbeVisitor{};
    vfsNameProbeVisitor.field_0 = kTable_VFS____;
    vfsNameProbeVisitor.field_4 = 0;
    vfsNameProbeVisitor.field_8.length = 0;
    vfsNameProbeVisitor.field_8.characters.address = 0;
    vfsNameProbeVisitor.field_10 = -1;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    exe::Path_NormalizeResourceName(&string2, self);
    exe::VFS_VisitMatchingMounts(self, &string2, &vfsNameProbeVisitor);
    auto* characters = string2.characters.get();
    if (vfsNameProbeVisitor.field_4 == 0) {
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
        exe::VfsDeviceRouteVisitor_Destroy(&vfsNameProbeVisitor);
        return -1;
    }
    const s32 value_10 = vfsNameProbeVisitor.field_10;
    if (characters) {
        const s32 value2 = string2.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
    }
    exe::VfsDeviceRouteVisitor_Destroy(&vfsNameProbeVisitor);
    return value_10;
}

// BDD990
void VFS_EnumerateResources(VFS* self, String* string, s32 arg2, s32 arg3, s32 arg4) {
    struct { VfsEnumerationVisitor part; u8 rest[16]; } vfsEnumerationVisitor_{};
    VfsEnumerationVisitor& vfsEnumerationVisitor = vfsEnumerationVisitor_.part;
    exe::VfsEnumerationVisitor_Construct(&vfsEnumerationVisitor, arg2, arg3, arg4, 0);
    exe::VFS_VisitMatchingMounts(self, string, &vfsEnumerationVisitor);
    exe::VfsEnumerationVisitor_Destroy(&vfsEnumerationVisitor);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_VFS_LeaveFileBlock), "auto_scene", "VFS_LeaveFileBlock", GAME_MEMBER(VFS_LeaveFileBlock)},
    {EXE_ROW(fn::files::BSP_VfsExtensionPrefixPair_Construct), "auto_scene", "VfsExtensionPrefixPair_Construct", GAME_MEMBER(VfsExtensionPrefixPair_Construct)},
    {EXE_ROW(fn::files::BSP_NativeVfsStringPair_CopyConstruct), "auto_scene", "NativeVfsStringPair_CopyConstruct", GAME_MEMBER(NativeVfsStringPair_CopyConstruct)},
    {EXE_ROW(fn::files::BSP_NativeVfsPairVector_Reserve), "auto_scene", "NativeVfsPairVector_Reserve", GAME_MEMBER(NativeVfsPairVector_Reserve)},
    {EXE_ROW(fn::files::BSP_NativeVfsMountRecord_CopyConstruct), "auto_scene", "NativeVfsMountRecord_CopyConstruct", GAME_MEMBER(NativeVfsMountRecord_CopyConstruct)},
    {EXE_ROW(fn::files::BSP_VfsExtensionPrefixPair_CopyConstruct), "auto_scene", "VfsExtensionPrefixPair_CopyConstruct", GAME_MEMBER(VfsExtensionPrefixPair_CopyConstruct)},
    {EXE_ROW(fn::files::BSP_VFS_RemoveContentPackageName), "auto_scene", "VFS_RemoveContentPackageName", GAME_MEMBER(VFS_RemoveContentPackageName)},
    {EXE_ROW(fn::effects::fileDate), "auto_scene", "VFS_GetFileDate", GAME_MEMBER(VFS_GetFileDate)},
    {EXE_ROW(fn::scene::VFS_ExistsInFlaggedMounts), "auto_scene", "VFS_ExistsInFlaggedMounts", GAME_MEMBER(VFS_ExistsInFlaggedMounts)},
    {EXE_ROW(fn::files::BSP_VFS_ProbeAndReplaceFileName), "auto_scene", "VFS_ProbeAndReplaceFileName", GAME_MEMBER(VFS_ProbeAndReplaceFileName)},
    {EXE_ROW(fn::files::BSP_VFS_SelectDeviceInMounts), "auto_scene", "VFS_SelectDeviceInMounts", GAME_MEMBER(VFS_SelectDeviceInMounts)},
    {EXE_ROW(fn::files::BSP_VFS_EnumerateResources), "auto_scene", "VFS_EnumerateResources", GAME_MEMBER(VFS_EnumerateResources)},
};
extern "C" const x32::Fn k3a_00BDC9B0 = GAME_MEMBER(VFS_LeaveFileBlock); extern "C" void k3_00BDC9B0(x32::Cpu& c) { k3a_00BDC9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCBB0 = GAME_MEMBER(VfsExtensionPrefixPair_Construct); extern "C" void k3_00BDCBB0(x32::Cpu& c) { k3a_00BDCBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCC60 = GAME_MEMBER(NativeVfsStringPair_CopyConstruct); extern "C" void k3_00BDCC60(x32::Cpu& c) { k3a_00BDCC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCD10 = GAME_MEMBER(NativeVfsPairVector_Reserve); extern "C" void k3_00BDCD10(x32::Cpu& c) { k3a_00BDCD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCE40 = GAME_MEMBER(NativeVfsMountRecord_CopyConstruct); extern "C" void k3_00BDCE40(x32::Cpu& c) { k3a_00BDCE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDCEA0 = GAME_MEMBER(VfsExtensionPrefixPair_CopyConstruct); extern "C" void k3_00BDCEA0(x32::Cpu& c) { k3a_00BDCEA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD020 = GAME_MEMBER(VFS_RemoveContentPackageName); extern "C" void k3_00BDD020(x32::Cpu& c) { k3a_00BDD020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD340 = GAME_MEMBER(VFS_GetFileDate); extern "C" void k3_00BDD340(x32::Cpu& c) { k3a_00BDD340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD600 = GAME_MEMBER(VFS_ProbeAndReplaceFileName); extern "C" void k3_00BDD600(x32::Cpu& c) { k3a_00BDD600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD850 = GAME_MEMBER(VFS_SelectDeviceInMounts); extern "C" void k3_00BDD850(x32::Cpu& c) { k3a_00BDD850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD990 = GAME_MEMBER(VFS_EnumerateResources); extern "C" void k3_00BDD990(x32::Cpu& c) { k3a_00BDD990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
