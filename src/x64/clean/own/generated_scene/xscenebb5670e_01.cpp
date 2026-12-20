// xscenebb5670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb5670e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebb5670e {
namespace {
// BB5670
// to polish: block left with break
PakRegistry* PakRegistry_ConstructBlockPackageName(PakRegistry* self, String* string) {
    String string2{};
    s32 value{};
    do {
        string2.length = 0;
        auto* characters = string->characters.get();
        if (characters) {
            const s32 strstr = exe::strstr(characters, kText_mpak);
            if (strstr != 0) {
                value = strstr - s32(string->characters.address);
                break;
            }
        }
        value = -1;
    } while (false);
    if (value == string->length - 5) {
        self->field_0 = 0;
        self->field_4 = 0;
        as<String>(self)->assign(*string);
    }
    else {
        exe::NativeString_Concat(string, self, exe::NativeString_Assign(&string2, kText_mpak));
        string2.destroy();
    }
    return self;
}

// BB5770
void PakRegistry_EnterFileBlock(PakArchiveRegistry* self, s32 extra, String* string) {
    PakRegistry pakRegistry{};
    exe::PakRegistry_ConstructBlockPackageName(&pakRegistry, string, extra);
    exe::VfsProviderManager_SetBlockActiveByte(g_109CEEC, 0);
    if (exe::VFS_ResolveExistingName(g_109CEEC, &pakRegistry) != 0) {
        String string2{};
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, pakRegistry.field_0, 1);
        if (pakRegistry.field_0 != 0) std::memcpy(string2.characters.get(), pointer<void>(pakRegistry.field_4), u32(string2.length));
        const s32 selectDeviceInMounts = exe::VFS_SelectDeviceInMounts(g_109CEEC, &string2, &string2);
        ++self->list14;
        const s32 list14 = self->list14;
        exe::NativeString_Assign(&pakRegistry.field_8, s32(game::exe::var::strings::dot));
        const s32 mountSystemPath = exe::VFS_MountSystemPath(g_109CEEC, &pakRegistry, &pakRegistry.field_8, list14, 0, selectDeviceInMounts);
        auto* pakArchiveRegistrySlots = &self->list18;
        const s32 value_8 = pakArchiveRegistrySlots->field_8;
        if (pakArchiveRegistrySlots->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::PakArchiveRegistrySlots_Reserve(pakArchiveRegistrySlots, value);
        }
        s32* p = pointer<s32>(pakArchiveRegistrySlots->field_0 + pakArchiveRegistrySlots->field_4 * 4);
        if (p) *p = mountSystemPath;
        auto* characters = pakRegistry.field_8.characters.get();
        ++pakArchiveRegistrySlots->field_4;
        if (characters) {
            const s32 value2 = pakRegistry.field_8.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
        exe::VfsProviderManager_IncrementBlockCount(g_109CEEC);
        string2.destroy();
    }
    exe::VfsProviderManager_RecomputeBlockActiveByte(g_109CEEC);
    as<String>(&pakRegistry)->destroy();
}

// BB5AC0
void Scene_ResolvePreloadAliases(s32 extra) {
    auto* child_0 = g_10904E8->field_0.get();
    PakRegistry pakRegistry{};
    for (;;) {
        if (child_0 == g_10904E8.get()) return;
        auto* string = &child_0->field_8;
        exe::PakRegistry_ConstructBlockPackageName(&pakRegistry, string, extra);
        exe::VFS_ResolveExistingName(g_109CEEC, &pakRegistry);
        if (addressOf(child_0) == addressOf(g_10904E8.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        string->assign(*as<String>(&pakRegistry));
        as<String>(&pakRegistry)->destroy();
        if (addressOf(child_0) == addressOf(g_10904E8.get())) call(::game::exe::fn::crt::invalidParameter, 0);
        child_0 = child_0->field_0.get();
    }
}

// BB5BB0
s32 MpakProvider_OpenFile(MpakProvider* self, Object_7* object, u32 arg2) {
    if (arg2 & 1) return 0;
    const s32 value_4 = object->field_4;
    s32 value_10 = self->field_10;
    String string{};
    if (value_4 != 0) {
        const s32 strstr = exe::strstr(value_4, kText__0000);
        if (strstr != 0 && strstr - object->field_4 != -1 && value_10 == -1) {
            exe::NativeString_CopyConstruct(&string, object);
            value_10 = exe::VFS_SelectDeviceInMounts(g_109CEEC, &string, &string);
            string.destroy();
        }
    }
    g_109CEEC->field_18 = value_10;
    s32 value_42 = object->field_4;
    if (value_42 == 0) value_42 = game::exe::var::data::data_10904F0;
    exe::function_4254B0(value_42, kText_PAK_open_s_deviceid_d, value_42, value_10);
    const s32 value_40 = self->field_40;
    s32 value_402{};
    if (value_40 > 0 && exe::NativeString_EqualsInsensitive(exe::STL_MpakFileVector_At(&self->field_1C, value_40), object)) {
        value_402 = self->field_40;
    }
    else {
        value_402 = exe::MpakProvider_FindFileIndex(self, object);
    }
    return exe::MpakProvider_MaterializeEntry(self, value_402);
}

// BB5D20
void function_BB5D20() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// BB5D90
void function_BB5D90() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// BB6280
// to polish: 7 places without a name
void function_BB6280(String* string, String* string2, String* string3) {
    auto* object = as<Object_11>(advance(string, 8));
    s32 i{};
    for (; string != string2; string = advance(string, 20)) {
        if (string != string3) {
            exe::NativeString_Resize(string, string3->length, 1);
            if (string3->length != 0) std::memcpy(pointer<void>(at<s32>(object, -4)), string3->characters.get(), u32(string->length));
        }
        exe::NativeStringVector_Resize(object, 0);
        exe::NativeStringVector_Reserve(object, at<s32>(string3, 12));
        for (i = 0; i < at<s32>(string3, 12); ++i) exe::NativeStringVector_Append(object, at<s32>(string3, 8) + i * 8);
        object = advance(object, 20);
    }
}

// BB6310
Object_12* function_BB6310(Object_12* self, Object_12* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_A3F750(value2, value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const u32 value5 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                    const s32 value6 = value_4 + s32(value5 * 4);
                    exe::function_A3F750(value5, value_4, value6, value_42);
                    self->field_8 = exe::function_BB4D60(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 2 : 0;
                if (exe::function_A40B40(self, value7)) {
                    self->field_8 = exe::function_BB4D60(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_A3FD20(self);
    }
    return self;
}

// BB6500
void MpakDirectoryRecord_Destroy(MpakDirectoryRecord* self) {
    auto* object = &self->field_8;
    exe::NativeStringVector_Resize(object, 0);
    exe::free_BF6989(object->field_0);
    as<String>(self)->destroy();
}

// BB65A0
// to polish: 4 places without a name
MpakFileRecord* MpakFileRecord_CopyConstruct(MpakFileRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    self->field_C = at<s32>(string, 12);
    self->field_10 = at<u8>(string, 16);
    exe::STL_DwordVector_CopyConstruct(&self->field_14, advance(string, 20));
    return self;
}

// BB6630
MpakDirectoryRecord* MpakDirectoryRecord_CopyConstruct(MpakDirectoryRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* object = &self->field_8;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    exe::NativeStringVector_CopyContents(object, advance(string, 8));
    return self;
}

// BB6870
MpakFileRecord* MpakFileRecord_Construct(MpakFileRecord* self, String* string, s32 arg2, s32 arg3, s32 arg4) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_C = arg3;
    self->field_10 = u8(arg4);
    self->field_8 = arg2;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    return self;
}

// ---- functions whose arguments come in registers
void enter_BB5770(Cpu& c) { enterPrivate(c, 1, [&] { return PakRegistry_EnterFileBlock(incoming<PakArchiveRegistry*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0)); }); }
void enter_BB5AC0(Cpu& c) { enterPrivate(c, 0, [&] { return Scene_ResolvePreloadAliases(incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_PakRegistry_ConstructBlockPackageName), "auto_scene", "PakRegistry_ConstructBlockPackageName", GAME_REGISTERS(PakRegistry_ConstructBlockPackageName)},
    {s32(game::exe::fn::files::BSP_PakRegistry_EnterFileBlock), "auto_scene", "PakRegistry_EnterFileBlock", enter_BB5770},
    {s32(game::exe::fn::other::BSP_Scene_ResolvePreloadAliases), "auto_scene", "Scene_ResolvePreloadAliases", enter_BB5AC0},
    {EXE_ROW(fn::scene::MpakProvider_OpenFile), "auto_scene", "MpakProvider_OpenFile", GAME_MEMBER(MpakProvider_OpenFile)},
    {EXE_ROW(fn::scene::fn_BB5D20), "auto_scene", "function_BB5D20", GAME_STDCALL(function_BB5D20)},
    {EXE_ROW(fn::scene::fn_BB5D90), "auto_scene", "function_BB5D90", GAME_STDCALL(function_BB5D90)},
    {EXE_ROW(fn::scene::fn_BB6280), "auto_scene", "function_BB6280", GAME_CDECL(function_BB6280)},
    {EXE_ROW(fn::scene::fn_BB6310), "auto_scene", "function_BB6310", GAME_MEMBER(function_BB6310)},
    {EXE_ROW(fn::files::BSP_MpakDirectoryRecord_Destroy), "auto_scene", "MpakDirectoryRecord_Destroy", GAME_MEMBER(MpakDirectoryRecord_Destroy)},
    {EXE_ROW(fn::files::BSP_MpakFileRecord_CopyConstruct), "auto_scene", "MpakFileRecord_CopyConstruct", GAME_MEMBER(MpakFileRecord_CopyConstruct)},
    {EXE_ROW(fn::files::BSP_MpakDirectoryRecord_CopyConstruct), "auto_scene", "MpakDirectoryRecord_CopyConstruct", GAME_MEMBER(MpakDirectoryRecord_CopyConstruct)},
    {EXE_ROW(fn::scene::MpakFileRecord_Construct), "auto_scene", "MpakFileRecord_Construct", GAME_MEMBER(MpakFileRecord_Construct)},
};
extern "C" const x32::Fn k3a_00BB5D20 = GAME_STDCALL(function_BB5D20); extern "C" void k3_00BB5D20(x32::Cpu& c) { k3a_00BB5D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB5D90 = GAME_STDCALL(function_BB5D90); extern "C" void k3_00BB5D90(x32::Cpu& c) { k3a_00BB5D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB6280 = GAME_CDECL(function_BB6280); extern "C" void k3_00BB6280(x32::Cpu& c) { k3a_00BB6280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB6310 = GAME_MEMBER(function_BB6310); extern "C" void k3_00BB6310(x32::Cpu& c) { k3a_00BB6310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB65A0 = GAME_MEMBER(MpakFileRecord_CopyConstruct); extern "C" void k3_00BB65A0(x32::Cpu& c) { k3a_00BB65A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB6630 = GAME_MEMBER(MpakDirectoryRecord_CopyConstruct); extern "C" void k3_00BB6630(x32::Cpu& c) { k3a_00BB6630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
