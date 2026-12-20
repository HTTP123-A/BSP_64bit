// xsceneb98770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb98770e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb98770e {
namespace {
// B98770
void Vector20_PushBack(Vector20* self, Object_2* v) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::Vector20_Reserve(self, value);
    }
    Object_3* object = pointer<Object_3>(self->field_4 * 32 + self->field_0);
    if (object) {
        object->field_0 = v->field_0;
        object->field_4 = v->field_4;
        object->field_8 = v->field_8;
        object->field_C = v->field_C;
        object->field_10 = v->field_10;
        auto* vector14 = &object->field_14;
        vector14->field_0 = 0;
        vector14->field_4 = 0;
        vector14->field_8 = 0;
        exe::Vector14_Assign(vector14, &v->field_14);
    }
    ++self->field_4;
}

// B98830
Vector20* Vector20_Assign(Vector20* self, Object_5* src) {
    exe::Vector20_Resize(self, 0);
    exe::Vector20_Reserve(self, src->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < src->field_4; ++i) exe::Vector20_PushBack(self, src->field_0 + i * 32);
    return self;
}

// B988F0
void Vector0C_Reserve(Vector0C* self, s32 n) {
    if (n < 1) n = 1;
    if (self->field_8 >= n) return;
    const s32 new_ = exe::operator_new(n * 12);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 12;
        Vector20* vector20 = pointer<Vector20>(new_ + value);
        if (vector20) {
            Object_5* object = pointer<Object_5>(self->field_0 + value);
            vector20->field_0 = 0;
            vector20->field_4 = 0;
            vector20->field_8 = 0;
            exe::Vector20_Assign(vector20, object);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        Vector20* vector202 = pointer<Vector20>(self->field_0 + j * 12);
        exe::Vector20_Resize(vector202, 0);
        exe::free(vector202->field_0);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = n;
}

// B989F0
void Vector0C_Resize(Vector0C* self, s32 n) {
    if (n > self->field_8) exe::Vector0C_Reserve(self, n);
    const s32 value_4 = self->field_4;
    if (value_4 < n) {
        s32 value = value_4 * 12;
        s32 value2 = n - value_4;
        for (;;) {
            Object_7* object = pointer<Object_7>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (n < self->field_4) {
        --self->field_4;
        Vector20* vector20 = pointer<Vector20>(self->field_0 + self->field_4 * 12);
        exe::Vector20_Resize(vector20, 0);
        exe::free(vector20->field_0);
    }
    self->field_4 = n;
}

// BB4A60
// to polish: 2 places without a name
s32 MpakProvider_FindFileIndex(MpakProvider* self, Object_9* object) {
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        auto* child_20 = self->field_20.get();
        if (!child_20) break;
        const u32 value3 = (self->field_24 - s32(addressOf(child_20))) / 36;
        if (u32(value) >= value3) break;
        const u32 first = self->field_20.address;
        if (!first || u32(value) >= u32(s32(self->field_24 - first) / 36)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_203 = self->field_20.get();
        const s32 value4 = at<s32>(child_203, value2);
        const s32 value_0 = object->field_0;
        auto* object2 = as<Object_11>(advance(child_203, value2));
        if (value4 == value_0) {
            s32 stricmp{};
            if (value4 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = value_0 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, object->field_4);
            }
            if (stricmp == 0) return value;
        }
        ++value;
        value2 += 36;
    }
    return -1;
}

// BB4B20
bool MpakProvider_ContainsFile(MpakProvider* self, Object_9* object) {
    return exe::MpakProvider_FindFileIndex(self, object) >= 0;
}

// BB4F40
MpakDirectoryVector* MpakDirectoryVector_FindMember(MpakDirectoryVector* self, MpakDirectoryVector* mpakDirectoryVector, s32 arg1) {
    if (self != mpakDirectoryVector) {
        while (exe::NativeStringVector_FindCaseInsensitive(&self->field_8, arg1) <= -1) {
            self = advance(self, 20);
            if (self == mpakDirectoryVector) break;
        }
    }
    return self;
}

// BB5380
void FileProviderBase_Destroy(FileProviderBase* self) {
    self->field_0 = kTable_FileProviderBase;
    self->field_8.destroy();
    exe::RefCounted_DestroyBase(self);
}

// BB5430
void MpakFileRecord_Destroy(MpakFileRecord* self) {
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free_BF65AC(value_18);
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    as<String>(self)->destroy();
}

// BB5540
String* PackageFile_CopyName(String* string, String* string2) {
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return string;
}

// BB5590
FileProviderBase* FileProviderBase_Construct(FileProviderBase* self, String* string) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    auto* string2 = &self->field_8;
    self->field_0 = kTable_FileProviderBase;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_10 = -1;
    return self;
}

// BB5630
// to polish: 2 places without a name
String* MpakCursor_ReadString(MpakCursor* self, String* string) {
    auto* child_0 = self->field_0.get();
    auto* object = advance(child_0, 1);
    self->field_0.address = addressOf(object);
    const s32 value_0 = child_0->field_0;
    exe::NativeString_Assign(string, object);
    self->field_0.address = addressOf(advance(self->field_0.get(), u8(value_0) + 1));
    return string;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Vector20_PushBack), "auto_scene", "Vector20_PushBack", GAME_MEMBER(Vector20_PushBack)},
    {EXE_ROW(fn::other::BSP_Vector20_Assign), "auto_scene", "Vector20_Assign", GAME_MEMBER(Vector20_Assign)},
    {EXE_ROW(fn::other::BSP_Vector0C_Reserve), "auto_scene", "Vector0C_Reserve", GAME_MEMBER(Vector0C_Reserve)},
    {EXE_ROW(fn::vector0C::resize), "auto_scene", "Vector0C_Resize", GAME_MEMBER(Vector0C_Resize)},
    {EXE_ROW(fn::files::BSP_MpakProvider_FindFileIndex), "auto_scene", "MpakProvider_FindFileIndex", GAME_MEMBER(MpakProvider_FindFileIndex)},
    {EXE_ROW(fn::scene::MpakProvider_ContainsFile), "auto_scene", "MpakProvider_ContainsFile", GAME_MEMBER(MpakProvider_ContainsFile)},
    {EXE_ROW(fn::files::BSP_MpakDirectoryVector_FindMember), "auto_scene", "MpakDirectoryVector_FindMember", GAME_REGISTERS(MpakDirectoryVector_FindMember)},
    {EXE_ROW(fn::other::BSP_FileProviderBase_Destroy), "auto_scene", "FileProviderBase_Destroy", GAME_MEMBER(FileProviderBase_Destroy)},
    {EXE_ROW(fn::scene::MpakFileRecord_Destroy), "auto_scene", "MpakFileRecord_Destroy", GAME_MEMBER(MpakFileRecord_Destroy)},
    {EXE_ROW(fn::scene::PackageFile_CopyName), "auto_scene", "PackageFile_CopyName", GAME_STDCALL(PackageFile_CopyName)},
    {EXE_ROW(fn::other::BSP_FileProviderBase_Construct), "auto_scene", "FileProviderBase_Construct", GAME_MEMBER(FileProviderBase_Construct)},
    {EXE_ROW(fn::files::BSP_MpakCursor_ReadString), "auto_scene", "MpakCursor_ReadString", GAME_MEMBER(MpakCursor_ReadString)},
};
extern "C" const x32::Fn k3a_00B98770 = GAME_MEMBER(Vector20_PushBack); extern "C" void k3_00B98770(x32::Cpu& c) { k3a_00B98770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B98830 = GAME_MEMBER(Vector20_Assign); extern "C" void k3_00B98830(x32::Cpu& c) { k3a_00B98830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B988F0 = GAME_MEMBER(Vector0C_Reserve); extern "C" void k3_00B988F0(x32::Cpu& c) { k3a_00B988F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B989F0 = GAME_MEMBER(Vector0C_Resize); extern "C" void k3_00B989F0(x32::Cpu& c) { k3a_00B989F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB4A60 = GAME_MEMBER(MpakProvider_FindFileIndex); extern "C" void k3_00BB4A60(x32::Cpu& c) { k3a_00BB4A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB5380 = GAME_MEMBER(FileProviderBase_Destroy); extern "C" void k3_00BB5380(x32::Cpu& c) { k3a_00BB5380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB5590 = GAME_MEMBER(FileProviderBase_Construct); extern "C" void k3_00BB5590(x32::Cpu& c) { k3a_00BB5590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB5630 = GAME_MEMBER(MpakCursor_ReadString); extern "C" void k3_00BB5630(x32::Cpu& c) { k3a_00BB5630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
