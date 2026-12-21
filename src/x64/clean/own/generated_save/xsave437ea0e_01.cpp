// xsave437ea0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/script/lua_handles.h"
#include "xsave437ea0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave437ea0e {
namespace {
// 437EA0
void VehicleClassRegistry_Destruct(VehicleClassRegistry* self) {
    self->slots = kTable_VehicleClassRegistry;
    auto* vehicleClassPartyRows = &self->field_4010;
    exe::VehicleClassPartyRows_Resize(vehicleClassPartyRows, 0);
    exe::free(vehicleClassPartyRows->field_0);
    auto* vehicleClassRegistry = advance(self, 4);
    exe::VehicleClassRegistry_ResizeCache(vehicleClassRegistry, 0);
    exe::free(vehicleClassRegistry->slots);
    g_F8A0B8 = 0;
    self->slots = kText_A;
}

// 43EA80
// to polish: block left with break
void DownloadManager_FilterKnownNames(DownloadManager* self, Object_4* object) {
    auto* child_0 = object->field_0.get();
    if (child_0 != child_0 + object->field_4) {
        Object_6* object2{};
        String* string{};
        bool leave{};
        String* string2{};
        char* characters{};
        s32 characters2{};
        s32 value_4{};
        s32 value{};
        s32 packages2c{};
        String* child_02{};
        s32 value_0{};
        Object_7* child_03{};
        do {
            do {
                packages2c = self->packages2c;
                if (packages2c > 0) {
                    object2 = pointer<Object_6>(self->directories20 + 4);
                    value = 0;
                    leave = false;
                    for (;;) {
                        characters = child_0->characters.get();
                        if (!characters) characters = pointer<char>(game::exe::var::data::data_E17BF0);
                        child_03 = object2->field_0.get();
                        if (child_03 && characters) {
                            value_0 = child_03->field_0;
                            while (u8(value_0) != 0) {
                                characters2 = *characters;
                                if (u8(characters2) == 0 || u8(value_0) != u8(characters2)) break;
                                value_0 = child_03->field_1;
                                child_03 = advance(child_03, 1);
                                ++characters;
                            }
                            if (*characters == 0) break;
                        }
                        ++value;
                        object2 = advance(object2, 24);
                        if (value >= packages2c) {
                            leave = true;
                            break;
                        }
                    }
                    if (!leave) {
                        ++child_0;
                        break;
                    }
                }
                value_4 = object->field_4;
                child_02 = object->field_0.get();
                if (child_0 != advance(child_02, value_4 * 8 + -8)) {
                    string2 = advance(child_02, value_4 * 8 + -8);
                    child_0->assign(*string2);
                }
                string = advance(object->field_0.get(), object->field_4 * 8 + -8);
                string->destroy();
                --object->field_4;
            } while (false);
        } while (child_0 != object->field_0.get() + object->field_4);
    }
}

// 43FEA0
void DeviceEntity_SaveArchive(GunBase* self, Object_9* archive) {
    exe::UnitTickableEntity_WriteState(self, archive);
    callVirtual(archive, 3, {0, kText_deviceclass, 1, self->field_354->field_6C});
    callVirtual(archive, 1, {0, kText_device});
    callVirtual(archive, 3, {0, kText_platform, 1, self->field_38C});
    callVirtual(archive, 2);
}

// 4B2680
s32 Wreck_SaveArchive(Wreck* self, Object_12* object) {
    exe::EntityWriteArchive(self, object);
    Object_14* object2 = pointer<Object_14>(self->field_188 + 4);
    Object_13 local{};
    local.field_0 = 0;
    s32 value_4 = object2->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_E187FC;
    local.field_4 = value_4;
    callVirtual(object, 3, {0, kText_wreckclass, local.field_0, local.field_4});
    callVirtual(object, 1, {0, kText_wreck});
    callVirtual(object, 3, {0, kText_state, 1, self->field_194});
    callVirtual(object, 3, {0, kText_timeLeft, 2, self->field_198});
    return callVirtual<s32>(object, 2);
}

// 57BDA0
void StorageOperation_BeginUpdateGuard() {
    if (g_E194B8 == 0) g_E194B8 = 1;
}

// 57BDC0
void StorageOperation_EndUpdateGuard() {
    if (g_E194B8 != 0) g_E194B8 = 0;
}

// 586150
String* PlayerProfile_CopyMissionId68(PlayerProfile* self, String* string) {
    auto* string2 = &self->field_68;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return string;
}

// 61F630
void ProfileBonusRecord_DestroyStrings(ProfileBonusRecord* self) {
    self->field_10.destroy();
    self->field_8.destroy();
    as<String>(self)->destroy();
}

// 6AD3C0
void StorageOperation_RespondPrompt(StorageOperation* self) {
    if (self != pointer<StorageOperation>(0x1)) self = pointer<StorageOperation>((self != nullptr) + 2);
    exe::StorageOperation_SetResponse(g_109CECC, self);
    exe::StorageOperation_RunContinuation(g_E198F8);
}

// 6AD3F0
void SingletonBase_Destruct(SingletonBase* self) {
    g_E198F0 = 0;
    self->vtable = kText_A;
}

// 6AD8D0
// to polish: 2 places without a name
void MissionSave_EmitLuaGlobal(MissionSave* self) {
    auto* storageOperation = g_109CECC.get();
    struct { LuaObject part; u8 rest[20]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_GetByNativeString(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 20)), &luaObject, self));
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    struct { LuaValue part; u8 rest[4]; } luaValue_{};
    LuaValue& luaValue = luaValue_.part;
    char* characters{};
    if (!exe::LuaObject_IsTable(&luaObject)) {
        exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE4390));
        exe::NativeString_Assign(&string, kText_x);
        auto* formatSourceText = exe::LuaValue_FormatSourceText(&luaValue, &luaObject);
        exe::SaveStorage_AppendArchiveBytes(storageOperation, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(self, &string5, &string), &string4, formatSourceText), &string3, &string2));
        characters = string3.characters.get();
        if (characters) {
            char* p = pointer<char>(string3.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
        string4.destroy();
        string5.destroy();
        as<String>(&luaValue)->destroy();
        string.destroy();
        string2.destroy();
    }
    else {
        exe::NativeString_Assign(&string, kText_x_);
        exe::SaveStorage_AppendArchiveBytes(storageOperation, exe::NativeString_Concat(self, &string2, &string));
        string2.destroy();
        string.destroy();
        characters = exe::LuaTable_DumpSourceText(&luaObject, 0, 16, 1);
    }
    exe::LuaObject_Destruct(&luaObject, characters);
}

// 6AEBF0
// to polish: block left with break
void MissionSave_EncodeEntityRefByStringKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    MissionSave& missionSave = argumentObject<MissionSave>(6);
    String string{};
    String string2{};
    String string3{};
    LuaObject luaObject{};
    char* characters{};
    do {
        exe::LuaObject_GetByNativeString(&luaObject2, &luaObject, &missionSave);
        auto* toUserdata = script::unitOnly(exe::LuaObject_ToUserdata(&luaObject));      // the exe took an effect for a unit, too, and saved a wrong number
        char* characters2{};
        s32 length2{};
        if (!toUserdata) {
            exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CEB488));
            exe::LuaObject_SetStringField(&luaObject2, &missionSave, exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_p), &string2, &string));
            characters = string2.characters.get();
            if (characters) {
                char* p = pointer<char>(string2.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(p);
                characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
            }
            string3.destroy();
            characters2 = string.characters.get();
            if (!characters2) break;
            length2 = string.length;
        }
        else {
            auto* assign = exe::NativeString_Assign(&string2, kText_p);
            exe::LuaObject_SetStringField(&luaObject2, &missionSave, exe::NativeString_ConcatInt(assign, &string, toUserdata->field_174));
            characters = string.characters.get();
            if (characters) {
                char* p2 = pointer<char>(string.length + 1);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
                characters = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
            }
            characters2 = string2.characters.get();
            if (!characters2) break;
            length2 = string2.length;
        }
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters2);
        characters = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length2 + 1, 1);
    } while (false);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, characters));
    as<String>(&missionSave)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::VehicleClassRegistry_Destruct), "auto_save", "VehicleClassRegistry_Destruct", GAME_MEMBER(VehicleClassRegistry_Destruct)},
    {EXE_ROW(fn::other::BSP_DownloadManager_FilterKnownNames), "auto_save", "DownloadManager_FilterKnownNames", GAME_MEMBER(DownloadManager_FilterKnownNames)},
    {EXE_ROW(fn::files::BSP_DeviceEntity_SaveArchive), "auto_save", "DeviceEntity_SaveArchive", GAME_MEMBER(DeviceEntity_SaveArchive)},
    {EXE_ROW(fn::save::Wreck_SaveArchive), "auto_save", "Wreck_SaveArchive", GAME_MEMBER(Wreck_SaveArchive)},
    {EXE_ROW(fn::save::StorageOperation_BeginUpdateGuard), "auto_save", "StorageOperation_BeginUpdateGuard", GAME_STDCALL(StorageOperation_BeginUpdateGuard)},
    {EXE_ROW(fn::save::StorageOperation_EndUpdateGuard), "auto_save", "StorageOperation_EndUpdateGuard", GAME_STDCALL(StorageOperation_EndUpdateGuard)},
    {EXE_ROW(fn::script::BSP_PlayerProfile_CopyMissionId68), "auto_save", "PlayerProfile_CopyMissionId68", GAME_MEMBER(PlayerProfile_CopyMissionId68)},
    {EXE_ROW(fn::other::BSP_ProfileBonusRecord_DestroyStrings), "auto_save", "ProfileBonusRecord_DestroyStrings", GAME_MEMBER(ProfileBonusRecord_DestroyStrings)},
    {EXE_ROW(fn::save::StorageOperation_RespondPrompt), "auto_save", "StorageOperation_RespondPrompt", GAME_MEMBER(StorageOperation_RespondPrompt)},
    {EXE_ROW(fn::save::SingletonBase_Destruct), "auto_save", "SingletonBase_Destruct", GAME_MEMBER(SingletonBase_Destruct)},
    {EXE_ROW(fn::save::MissionSave_EmitLuaGlobal), "auto_save", "MissionSave_EmitLuaGlobal", GAME_MEMBER(MissionSave_EmitLuaGlobal)},
    {EXE_ROW(fn::script::BSP_MissionSave_EncodeEntityRefByStringKey), "auto_save", "MissionSave_EncodeEntityRefByStringKey", GAME_STDCALL(MissionSave_EncodeEntityRefByStringKey)},
};
extern "C" const x32::Fn k3a_0043EA80 = GAME_MEMBER(DownloadManager_FilterKnownNames); extern "C" void k3_0043EA80(x32::Cpu& c) { k3a_0043EA80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043FEA0 = GAME_MEMBER(DeviceEntity_SaveArchive); extern "C" void k3_0043FEA0(x32::Cpu& c) { k3a_0043FEA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00586150 = GAME_MEMBER(PlayerProfile_CopyMissionId68); extern "C" void k3_00586150(x32::Cpu& c) { k3a_00586150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F630 = GAME_MEMBER(ProfileBonusRecord_DestroyStrings); extern "C" void k3_0061F630(x32::Cpu& c) { k3a_0061F630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
