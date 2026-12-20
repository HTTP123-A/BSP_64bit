// xscenebdb680e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebdb680e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscenebdb680e {
namespace {
// BDB680
// to be polished: plain form, because: a value that is never set
void enter_BDB680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_VfsDeviceRouteVisitor_Destroy;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    esi = ecx;
    word10 = esi;
    ecx = memory<u32>(esi + 0xC);
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0;
    if (zero) goto atBDB6C2;
    eax = memory<u32>(esi + 8);
    word18 = 1;
    eax += 1;
    word1C = eax;
    word20 = ecx;
    enter(c, entry - 0x20, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_VfsDeviceRouteVisitor_Destroy + 0x3B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_VfsDeviceRouteVisitor_Destroy + 0x42);  // SizedStoragePool_ReturnBlock
atBDB6C2:
    ecx = wordC;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D68380;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// BDB6E0
void VfsEnumerationVisitor_Destroy(VfsEnumerationVisitor* self) {
    self->field_4.destroy();
    self->field_0 = kTable_VFS;
}

// BDB740
void VFS_OverlappedVisitor_Destroy(VFS* self) {
    self->field_C.destroy();
    self->field_4.destroy();
    self->table = kTable_VFS;
}

// BDB970
void Path_CanonicalizeAndDiscard(s32 arg1) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    struct { Path part; u8 rest[4]; } path_{};
    Path& path = path_.part;
    exe::Path_CanonicalizeMountName(&path, &string);
    string.destroy();
    as<String>(&path)->destroy();
}

// BDBE20
VfsEnumerationVisitor* VfsEnumerationVisitor_Construct(VfsEnumerationVisitor* self, String* string, s32 arg2, s32 arg3, u32) {
    auto* string2 = &self->field_4;
    self->field_0 = kTable_VfsEnumerationVisitor;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_C = u8(arg2);
    self->field_10 = arg3;
    return self;
}

// BDBFD0
NameList* NameList_FindInsensitive(NameList* self, Object_8* object, s32 arg1, Object_9* child_02, u32, Object_9* object2) {
    for (; child_02 != object2; child_02 = child_02->field_0.get()) {
        const s32 value_8 = child_02->field_8;
        const s32 value_0 = object->field_0;
        if (value_8 == value_0) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_02->field_C, object->field_4);
            }
            if (stricmp == 0) break;
        }
    }
    self->head.address = addressOf(child_02);
    self->words = arg1;
    return self;
}

// BDC100
VFS* VFS_OverlappedVisitor_Construct(VFS* self, String* string, String* string2, s32 arg3, s32 arg4) {
    auto* string3 = &self->field_4;
    self->table = kTable_VFS_;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string);
    auto* string4 = &self->field_C;
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string2);
    self->field_18 = arg4;
    self->field_14 = 0;
    self->field_1C = arg3;
    return self;
}

// BDC1D0
u8 VFS_OverlappedVisitor_IsAccepted(VFS* self) {
    return self->field_14;
}

// BDC1E0
s32 VFS_OverlappedVisitor_VisitMount(VFS* self, Object_10* object, u32) {
    auto* string = &self->field_4;
    const s32 result = callVirtual<s32>(object->field_8.get(), 3, {string, &self->field_C, self->field_1C, self->field_18});
    self->field_14 = u8(result);
    return result;
}

// BDC230
Object_11* VFS_FindSearchGroup(VFS* self, Object_11* object, String* string) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    char* characters{};
    String* resize{};
    if (&string2 == string) {
        resize = &string2;
        characters = nullptr;
    }
    else {
        resize = exe::NativeString_Resize(&string2, string->length, 1);
        characters = string2.characters.get();
        if (string->length != 0) resize = as<String>(std::memcpy(characters, string->characters.get(), u32(string2.length)));
    }
    exe::String_LowercaseAscii(&string2, resize);
    auto* child_0 = self->field_60.field_4->field_0.get();
    auto* object2 = &self->field_60;
    bool leave = false;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (addressOf(object2) != addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == child_4) {
            leave = true;
            break;
        }
        if (addressOf(child_0) == addressOf(object2->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value_8 = child_0->field_8;
        const s32 length2 = string2.length;
        if (value_8 == length2) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = length2 != 0 ? -1 : 0;
            }
            else if (length2 == 0) {
                stricmp = length2 + 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_C, characters);
            }
            if (stricmp == 0) break;
        }
        if (addressOf(child_0) == addressOf(object2->field_4.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        child_0 = child_0->field_0.get();
    }
    if (!leave) {
        object->field_0.address = addressOf(object2);
        object->field_4.address = addressOf(child_0);
        if (characters) {
            char* p = pointer<char>(string2.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    else {
        object->field_4.address = object2->field_4.address;
        object->field_0.address = addressOf(object2);
        if (characters) {
            char* p2 = pointer<char>(string2.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
        }
    }
    return object;
}

// BDC3F0
Object_13* VFS_FindExtensionPrefixPair(VFS* self, Object_13* object, String* string, String* string2) {
    PhysicalDirectory physicalDirectory{};
    physicalDirectory.vfs_0.address = addressOf(self);
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    char* characters{};
    String* resize{};
    s32 length2{};
    if (&string3 == string2) {
        resize = &string3;
        length2 = 0;
        characters = nullptr;
    }
    else {
        resize = exe::NativeString_Resize(&string3, string2->length, 1);
        if (string2->length != 0) {
            resize = as<String>(std::memcpy(string3.characters.get(), string2->characters.get(), u32(string3.length)));
        }
        length2 = string3.length;
        characters = string3.characters.get();
    }
    struct { String part; u8 rest[8]; } string4_{};
    String& string4 = string4_.part;
    string4.length = 0;
    string4.characters.address = 0;
    if (&string4 != string) {
        resize = exe::NativeString_Resize(&string4, string->length, 1);
        if (string->length != 0) {
            resize = as<String>(std::memcpy(string4.characters.get(), string->characters.get(), u32(string4.length)));
        }
    }
    exe::String_LowercaseAscii(&string3, exe::String_LowercaseAscii(&string4, resize));
    for (s32 i = 0; i < length2; ++i) {
        if (at<char>(characters, i) == 92) at<char>(characters, i) = 47;
    }
    if (!characters) characters = pointer<char>(game::exe::var::data::data_109CEF0);
    if (at<char>(characters, s32(u32(length2) - 1)) != 47) exe::NativeString_AppendByte(&string3, 47);
    auto* vfs = advance(physicalDirectory.vfs_0.get(), 84);
    s32 result = exe::VFS_ExtensionPrefixUpperBound(vfs, &string4);
    at<s32>(&string4, 12) = result;
    if (addressOf(vfs) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    s32 lowerBoundIndexedName = exe::PhysicalDirectory_LowerBoundIndexedName(vfs, &string4);
    if (addressOf(vfs) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(vfs) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (lowerBoundIndexedName != result) {
        physicalDirectory.vfs_0.address = addressOf(vfs);
        physicalDirectory.field_4 = lowerBoundIndexedName;
        auto* vfs_0 = vfs;
        bool leave = false;
        for (;;) {
            if (addressOf(vfs_0) == 0 || addressOf(vfs_0) != addressOf(vfs)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (lowerBoundIndexedName == result) {
                leave = true;
                break;
            }
            const s32 length3 = vfs->field_4.length;
            if (addressOf(vfs_0) == 0 || addressOf(vfs_0) != addressOf(vfs)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (lowerBoundIndexedName == length3) {
                leave = true;
                break;
            }
            if (addressOf(vfs_0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
            if (u32(lowerBoundIndexedName) == at<u32>(addressOf(vfs_0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (exe::NativeString_EqualsInsensitive(lowerBoundIndexedName + 20, &string3)) break;
            exe::PhysicalDirectory_AdvanceIndexIterator(&physicalDirectory);
            lowerBoundIndexedName = physicalDirectory.field_4;
            vfs_0 = physicalDirectory.vfs_0.get();
            result = at<s32>(&string4, 12);
        }
        if (!leave) {
            auto* characters2 = string4.characters.get();
            object->vfs_0.address = addressOf(vfs_0);
            object->field_4 = lowerBoundIndexedName;
            if (characters2) {
                char* p = pointer<char>(string4.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters2);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, p, 1);
            }
            string3.destroy();
            return object;
        }
    }
    auto* characters3 = string4.characters.get();
    object->field_4 = vfs->field_4.length;
    object->vfs_0.address = addressOf(vfs);
    if (characters3) {
        char* p2 = pointer<char>(string4.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters3);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, p2, 1);
    }
    string3.destroy();
    return object;
}

// BDC8B0
s32 VFS_LoadWholeFile_Provisional(VFS* self, String* string, char* to) {
    Object_15& local = argumentObject<Object_15>(1);
    auto* child_0 = local.field_0.get();
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*child_0);
    auto* result = callVirtual<Object_16*>(self, 1 /* OpenResource */, {&string2, 2});
    local.field_0.address = 0;
    const s32 result2 = callVirtual<s32>(result, 11, {&local});
    const s32 new_ = exe::operator_new(result2);
    callVirtual(result, 9, {new_, result2, 0});
    letGo(result);
    auto* characters = string2.characters.get();
    auto* sizedStoragePool_4 = local.sizedStoragePool_4.get();
    at<s32>(sizedStoragePool_4, 0) = result2;
    if (characters) {
        char* p = pointer<char>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
    return new_;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_VfsDeviceRouteVisitor_Destroy), "auto_scene", "VfsDeviceRouteVisitor_Destroy", enter_BDB680},
    {EXE_ROW(fn::files::BSP_VfsEnumerationVisitor_Destroy), "auto_scene", "VfsEnumerationVisitor_Destroy", GAME_MEMBER(VfsEnumerationVisitor_Destroy)},
    {EXE_ROW(fn::files::BSP_VFS_OverlappedVisitor_Destroy), "auto_scene", "VFS_OverlappedVisitor_Destroy", GAME_MEMBER(VFS_OverlappedVisitor_Destroy)},
    {EXE_ROW(fn::other::BSP_Path_CanonicalizeAndDiscard), "auto_scene", "Path_CanonicalizeAndDiscard", GAME_STDCALL(Path_CanonicalizeAndDiscard)},
    {EXE_ROW(fn::files::BSP_VfsEnumerationVisitor_Construct), "auto_scene", "VfsEnumerationVisitor_Construct", GAME_MEMBER(VfsEnumerationVisitor_Construct)},
    {EXE_ROW(fn::scene::NameList_FindInsensitive), "auto_scene", "NameList_FindInsensitive", GAME_REGISTERS(NameList_FindInsensitive)},
    {EXE_ROW(fn::files::BSP_VFS_OverlappedVisitor_Construct), "auto_scene", "VFS_OverlappedVisitor_Construct", GAME_MEMBER(VFS_OverlappedVisitor_Construct)},
    {EXE_ROW(fn::scene::VFS_OverlappedVisitor_IsAccepted), "auto_scene", "VFS_OverlappedVisitor_IsAccepted", GAME_MEMBER(VFS_OverlappedVisitor_IsAccepted)},
    {EXE_ROW(fn::scene::VFS_OverlappedVisitor_VisitMount), "auto_scene", "VFS_OverlappedVisitor_VisitMount", GAME_MEMBER(VFS_OverlappedVisitor_VisitMount)},
    {EXE_ROW(fn::files::BSP_VFS_FindSearchGroup), "auto_scene", "VFS_FindSearchGroup", GAME_MEMBER(VFS_FindSearchGroup)},
    {EXE_ROW(fn::files::BSP_VFS_FindExtensionPrefixPair), "auto_scene", "VFS_FindExtensionPrefixPair", GAME_MEMBER(VFS_FindExtensionPrefixPair)},
    {EXE_ROW(fn::scene::VFS_LoadWholeFile_Provisional), "auto_scene", "VFS_LoadWholeFile_Provisional", GAME_MEMBER(VFS_LoadWholeFile_Provisional)},
};
extern "C" const x32::Fn k3a_00BDB6E0 = GAME_MEMBER(VfsEnumerationVisitor_Destroy); extern "C" void k3_00BDB6E0(x32::Cpu& c) { k3a_00BDB6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB740 = GAME_MEMBER(VFS_OverlappedVisitor_Destroy); extern "C" void k3_00BDB740(x32::Cpu& c) { k3a_00BDB740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDBE20 = GAME_MEMBER(VfsEnumerationVisitor_Construct); extern "C" void k3_00BDBE20(x32::Cpu& c) { k3a_00BDBE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC100 = GAME_MEMBER(VFS_OverlappedVisitor_Construct); extern "C" void k3_00BDC100(x32::Cpu& c) { k3a_00BDC100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC230 = GAME_MEMBER(VFS_FindSearchGroup); extern "C" void k3_00BDC230(x32::Cpu& c) { k3a_00BDC230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC3F0 = GAME_MEMBER(VFS_FindExtensionPrefixPair); extern "C" void k3_00BDC3F0(x32::Cpu& c) { k3a_00BDC3F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BDB680 = &::game::xscenebdb680e::enter_BDB680; extern "C" void k3_00BDB680(x32::Cpu& c) { k3a_00BDB680(c); }   // K3 direct target (batch 6: adapter of this module)
