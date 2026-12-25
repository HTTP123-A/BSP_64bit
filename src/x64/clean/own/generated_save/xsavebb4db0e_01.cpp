// xsavebb4db0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebb4db0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsavebb4db0e {
namespace {
// BB4DB0
void function_BB4DB0() {
    exe::CriticalSection_DestroyOwned(game::exe::var::data::data_10904E0);
}

// BB4FB0
PakArchiveRegistry* PakArchiveRegistry_Ctor(PakArchiveRegistry* self) {
    self->enabled04 = kTable_LogicalTextureBase;
    self->providerLimit0c = 1;
    self->list10 = kTable_PakArchiveRegistry;
    self->enabled04 = kTable_PakArchiveRegistry_;
    self->list10 = kTable_PakArchiveRegistry__;
    self->list14 = 100;
    self->list18 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    return self;
}

// BB4FF0
s32 PakArchiveRegistry_SecondaryDeletingDestructor(PakArchiveRegistry* self, s32 arg1) {
    return exe::PakArchiveRegistry_ScalarDeletingDestructor(advance(self, -8), arg1);
}

// BB5E50
// to polish: 5 places without a name
void ArchiveNameRecord_Destroy(String* string) {
    const s32 value = at<s32>(string, 24);
    if (value != 0) exe::free(value);
    at<s32>(string, 24) = 0;
    at<s32>(string, 28) = 0;
    at<s32>(string, 32) = 0;
    string->destroy();
}

// BB87A0
// to polish: 4 places without a name
void MPKG_FindEndOfCentralDirectory(MPKG* self) {
    u32 result = callVirtual<u32>(self->field_C.get(), 12);
    self->field_10 = result;
    if (result > 65535u) result = 65535u;
    const s32 new_ = exe::operator_new(result);
    callVirtual(self->field_C.get(), 7, {self->field_10 - result, 0, 0});
    callVirtual(self->field_C.get(), 9, {new_, result, 0});
    if (result > 4u) {
        Object_4* object = pointer<Object_4>(new_ + s32(result) - 2);
        u32 value = 4u;
        while (at<u8>(object, -2) != 80 || at<u8>(object, -1) != 75 || at<u8>(object, 0) != 5 || at<u8>(object, 1) != 6) {
            ++value;
            object = advance(object, -1);
            if (value >= result) {
                exe::free(new_);
                return;
            }
        }
        self->field_1C = self->field_10 - value;
    }
    exe::free(new_);
}

// BB9090
String* MPKG_ReadEntryName(MPKG* self, String* string, s32 arg2) {
    string->length = 0;
    string->characters.address = 0;
    exe::NativeString_Resize(string, arg2, 1);
    auto* characters = string->characters.get();
    if (characters) std::memset(characters, 32, u32(string->length));
    for (u32 i = 0u; i < u32(arg2); ++i) string->characters.get()[i] = u8(self->field_8->items_0[i]);
    self->field_8.address = addressOf(&self->field_8->items_0[arg2]);
    return string;
}

// BB9330
// to polish: 7 places without a name
MPKG* MPKG_CopyEntryRecord(MPKG* self, String* string) {
    self->field_0.address = 0;
    self->field_4.address = 0;
    as<String>(self)->assign(*string);
    self->field_8.address = at<s32>(string, 8);
    part<u8>(self->field_C, 0) = at<u8>(string, 12);
    self->field_10 = at<s32>(string, 16);
    self->field_14 = at<u16>(string, 20);
    self->field_18 = at<s32>(string, 24);
    self->field_1C = at<s32>(string, 28);
    self->field_20 = at<s32>(string, 32);
    return self;
}

// BB93A0
// to polish: 2 places without a name
void NativeMpkgEntries_Reserve(MPKG* self, Object_5* object) {
    if (s32(addressOf(object)) < 1) object = pointer<Object_5>(0x1);
    if (s32(self->field_8.address) >= s32(addressOf(object))) return;
    Object_5* new_ = pointer<Object_5>(exe::operator_new(s32(addressOf(object)) * 36));
    for (s32 i = 0; i < s32(self->field_4.address); ++i) {
        const s32 value = i * 36;
        auto* mpkg = as<MPKG>(&new_->items_0[value]);
        if (mpkg) exe::MPKG_CopyEntryRecord(mpkg, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < s32(self->field_4.address); ++j) {
        auto* child_0 = self->field_0.get();
        char* p = pointer<char>(at<s32>(child_0, j * 36 + 4));
        auto* string = as<String>(child_0 + j);
        if (p) {
            char* p2 = pointer<char>(string->length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, p2, 1);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8.address = addressOf(object);
}

// BB94A0
void NativeMpkgEntries_Resize(MPKG* self, Object_5* object) {
    if (s32(addressOf(object)) > s32(self->field_8.address)) exe::NativeMpkgEntries_Reserve(self, object);
    auto* child_4 = self->field_4.get();
    if (s32(addressOf(child_4)) < s32(addressOf(object))) {
        s32 value = s32(addressOf(child_4)) * 36;
        s32 value2 = s32(addressOf(object) - addressOf(child_4));
        for (;;) {
            auto* object2 = as<Object_5>(&self->field_0->items_0[value]);
            if (object2) {
                part<s32>(object2->items_0, 0) = 0;
                part<s32>(object2->items_0, 4) = 0;
            }
            value += 36;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (s32(addressOf(object)) < s32(self->field_4.address)) {
        self->field_4.address = addressOf(advance(self->field_4.get(), -1));
        auto* string = as<String>(self->field_0.get() + s32(self->field_4.address));
        string->destroy();
    }
    self->field_4.address = addressOf(object);
}

// BB9520
void MPKG_AppendEntryRecord(MPKG* self, String* string) {
    auto* child_8 = self->field_8.get();
    if (self->field_4.get() == child_8) {
        Object_5* object = pointer<Object_5>(s32(addressOf(child_8)) * 2);
        if (s32(addressOf(object)) <= 1) object = pointer<Object_5>(0x1);
        exe::NativeMpkgEntries_Reserve(self, object);
    }
    auto* string2 = as<String>(self->field_0.get() + s32(self->field_4.address));
    if (string2) exe::MPKG_CopyEntryRecord(string2, string);
    self->field_4.address = addressOf(advance(self->field_4.get(), 1));
}

// BB95B0
// to polish: 9 places without a name
void MPKG_ParseDirectoryEntry(MPKG* self, MPKG* mpkg) {
    Object_6 local{};
    exe::MPKG_ReadFixedHeaderFields(mpkg, &local, 0);
    struct { String part; u8 rest[28]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    String string{};
    auto* entryName = exe::MPKG_ReadEntryName(mpkg, &string, local.field_20);
    char* characters{};
    if (&string2 == entryName) {
        characters = nullptr;
    }
    else {
        exe::NativeString_Resize(&string2, entryName->length, 1);
        characters = string2.characters.get();
        if (entryName->length != 0) std::memcpy(characters, entryName->characters.get(), u32(string2.length));
    }
    string.destroy();
    const s32 value_18 = self->field_18;
    const s32 value_30 = local.field_30;
    at<s32>(&string2, 8) = value_18 + value_30;
    const s32 value_22 = local.field_22;
    at<u16>(&string2, 20) = local.field_E;
    at<s32>(&string2, 28) = local.field_1C;
    const u32 value = value_22 + value_18 + local.field_20 + value_30 + 30;
    mpkg->field_8.address = addressOf(advance(mpkg->field_8.get(), local.field_24 + value_22));
    at<s32>(&string2, 16) = value;
    at<s32>(&string2, 24) = local.field_18;
    at<u8>(&string2, 12) = 0;
    at<s32>(&string2, 32) = local.field_14;
    exe::MPKG_AppendEntryRecord(advance(self, 40), characters, &string2);
    if (characters) {
        char* p = pointer<char>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
}

// BB9700
constexpr u32 kEntryBytes = 46;                                           // of an entry of the table without its texts (a zip archive)
void MPKG_LoadDirectoryEntries(MPKG* self) {
    const s32 value = s32(self->field_10) - self->field_24;
    // memreview: a .mpkg that is cut, empty or something else: no end record (field_1C), or a table that does not lie inside the file
    if (self->field_1C < 0 || self->field_24 < 0 || value < s32(kEntryBytes)) {
        if (self->field_1C < 0 || at<s32>(self, 20) != 0) x32::glog("\"%s\" is no whole package, it is not used", at<String>(self, 4).text());
        return;
    }
    callVirtual(self->field_C.get(), 7, {self->field_24, 0, 0});
    auto* child_C = self->field_C.get();
    Object_5* new_ = pointer<Object_5>(exe::operator_new(value));
    MPKG mpkg{};
    mpkg.field_0.address = addressOf(new_);
    callVirtual(child_C, 9, {new_, value, &mpkg.field_4});
    mpkg.field_8.address = mpkg.field_0.address;
    const u8* const end = as<u8>(new_) + value;
    for (u32 i = 0u; i < u32(at<s32>(self, 20)); ++i) {
        const u8* const entry = as<u8>(mpkg.field_8.get());
        const auto length = [entry](u32 at) { return u32(entry[at] | entry[at + 1] << 8); };   // name, extra field, comment
        if (end - entry < s32(kEntryBytes) || u32(end - entry) < kEntryBytes + length(28) + length(30) + length(32)) {
            x32::glog("package: its table ends after %u of %u files", i, u32(at<s32>(self, 20)));
            break;
        }
        exe::MPKG_ParseDirectoryEntry(self, &mpkg);
    }
    exe::free(mpkg.field_0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::fn_BB4DB0), "auto_save", "function_BB4DB0", GAME_STDCALL(function_BB4DB0)},
    {EXE_ROW(fn::files::BSP_PakArchiveRegistry_Ctor), "auto_save", "PakArchiveRegistry_Ctor", GAME_MEMBER(PakArchiveRegistry_Ctor)},
    {EXE_ROW(fn::save::PakArchiveRegistry_SecondaryDeletingDestructor), "auto_save", "PakArchiveRegistry_SecondaryDeletingDestructor", GAME_MEMBER(PakArchiveRegistry_SecondaryDeletingDestructor)},
    {EXE_ROW(fn::save::ArchiveNameRecord_Destroy), "auto_save", "ArchiveNameRecord_Destroy", GAME_STDCALL(ArchiveNameRecord_Destroy)},
    {EXE_ROW(fn::other::BSP_MPKG_FindEndOfCentralDirectory), "auto_save", "MPKG_FindEndOfCentralDirectory", GAME_MEMBER(MPKG_FindEndOfCentralDirectory)},
    {EXE_ROW(fn::other::BSP_MPKG_ReadEntryName), "auto_save", "MPKG_ReadEntryName", GAME_MEMBER(MPKG_ReadEntryName)},
    {EXE_ROW(fn::other::BSP_MPKG_CopyEntryRecord), "auto_save", "MPKG_CopyEntryRecord", GAME_MEMBER(MPKG_CopyEntryRecord)},
    {EXE_ROW(fn::other::BSP_NativeMpkgEntries_Reserve), "auto_save", "NativeMpkgEntries_Reserve", GAME_MEMBER(NativeMpkgEntries_Reserve)},
    {EXE_ROW(fn::other::BSP_NativeMpkgEntries_Resize), "auto_save", "NativeMpkgEntries_Resize", GAME_MEMBER(NativeMpkgEntries_Resize)},
    {EXE_ROW(fn::other::BSP_MPKG_AppendEntryRecord), "auto_save", "MPKG_AppendEntryRecord", GAME_MEMBER(MPKG_AppendEntryRecord)},
    {EXE_ROW(fn::other::BSP_MPKG_ParseDirectoryEntry), "auto_save", "MPKG_ParseDirectoryEntry", GAME_MEMBER(MPKG_ParseDirectoryEntry)},
    {EXE_ROW(fn::other::BSP_MPKG_LoadDirectoryEntries), "auto_save", "MPKG_LoadDirectoryEntries", GAME_MEMBER(MPKG_LoadDirectoryEntries)},
};
extern "C" const x32::Fn k3a_00BB4DB0 = GAME_STDCALL(function_BB4DB0); extern "C" void k3_00BB4DB0(x32::Cpu& c) { k3a_00BB4DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB87A0 = GAME_MEMBER(MPKG_FindEndOfCentralDirectory); extern "C" void k3_00BB87A0(x32::Cpu& c) { k3a_00BB87A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB9090 = GAME_MEMBER(MPKG_ReadEntryName); extern "C" void k3_00BB9090(x32::Cpu& c) { k3a_00BB9090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB9330 = GAME_MEMBER(MPKG_CopyEntryRecord); extern "C" void k3_00BB9330(x32::Cpu& c) { k3a_00BB9330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB93A0 = GAME_MEMBER(NativeMpkgEntries_Reserve); extern "C" void k3_00BB93A0(x32::Cpu& c) { k3a_00BB93A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB95B0 = GAME_MEMBER(MPKG_ParseDirectoryEntry); extern "C" void k3_00BB95B0(x32::Cpu& c) { k3a_00BB95B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB9700 = GAME_MEMBER(MPKG_LoadDirectoryEntries); extern "C" void k3_00BB9700(x32::Cpu& c) { k3a_00BB9700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB4FB0 = GAME_MEMBER(PakArchiveRegistry_Ctor); extern "C" void k3_00BB4FB0(x32::Cpu& c) { k3a_00BB4FB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
