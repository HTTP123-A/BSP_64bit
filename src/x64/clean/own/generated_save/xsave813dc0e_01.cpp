// xsave813dc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave813dc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave813dc0e {
namespace {
// 813DC0
void UnitStateMessage_Serialize(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, s32(floatBits(2.4e+04f)), 22);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_30, 0, 1, s32(floatBits(2.4e+04f)), 22);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->entries, 0, 1, 0x40490fdb, 16);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 1.5f, 10);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_34, 0, 1, 5e+01f, 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_3C, 0, 1, 5e+01f, 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_40, 0, 1, 2.0f, 10);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_44, 0, 1, 2.0f, 10);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_4A);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_48);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_49);
}

// 84C800
void STGun_ReadArchive(SingleTurningGun* self) {
    exe::TurningGun_LoadInstanceState(self);
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 3) return;
    OnGameStack<Object_4, 20> local_;
    Object_4& local = *local_.get();
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    struct { LuaReader part; u8 rest[16]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &local);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_singleTurningGun);
    exe::LuaReader_ReadField(&luaReader, 0, kText_lastFiredBarrel, 1, &self->field_4D0);
    exe::LuaReader_ReadField(&luaReader, 0, kText_singleShot, 3, &self->field_4D4);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    exe::LuaReader_DestroyStackInstance(&luaReader);
}

// 8ACA30
// to polish: 2 places without a name
s32 LuaBinding_LoadCheckpoint(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_LoadCheckpoint_failed));
    string.destroy();
    if (!(g_F881CC & 1)) {
        global<u32>(game::exe::var::data::data_F881CC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F881C8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::ProfileManager_LoadCheckpoint(exe::ProfileManager_GetSingleton(0), &luaObject);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8ACB70
s32 LuaBinding_SaveCheckpoint(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SaveCheckpoint_failed));
    string.destroy();
    if (!(g_F881D4 & 1)) {
        global<u32>(game::exe::var::data::data_F881D4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F881D0 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::GamepadForce_SetEnabled(0);
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
    exe::LuaObject_Destruct(&luaObject2, exe::ProfileManager_RequestSaveCheckpoint(exe::ProfileManager_GetSingleton(0), argumentAt));
    exe::LuaObject_PushBoolean(&luaObject, 1);
    exe::GamepadForce_SetEnabled(g_F88980.hasNoRumble == 0);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8D47F0
void LanguageCatalog_DestroyScannerHolder(LanguageCatalog* self) {
    auto* textScanner_0 = self->textScanner_0.get();
    if (textScanner_0) {
        exe::TextScanner_Destruct(textScanner_0);
        exe::free(textScanner_0);
        self->textScanner_0.address = 0;
    }
}

// 8D5030
// to polish: block left with break
void Settings_RefreshDownloadedContent(Settings* self, s32 extra) {
    String string{};
    DownloadManager* downloadManager{};
    do {
        downloadManager = g_F8A304.get();
        if (!downloadManager) {
            auto* xenonSystemManager = g_F8ABE8.get();
            if (xenonSystemManager) {
                if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager)) {
                    auto* allocate2 = as<DownloadManager>(allocate(2116u));
                    string.length = addressOf(allocate2);
                    if (allocate2) exe::DownloadManager_Construct(allocate2);
                }
                downloadManager = g_F8A304.get();
                if (downloadManager) break;
            }
            return;
        }
    } while (false);
    if (downloadManager->field_1C != 0) {
        callVirtual(downloadManager, 9 /* RefreshLicenses */);
        void* p = &self->downloadedContent;
        exe::DownloadManager_FilterKnownNames(g_F8A304, p);
        callVirtual(g_F8A304.get(), 5 /* DisableOnly */, {p});
        callVirtual(g_F8A304.get(), 8 /* ScanContentFolder */);
    }
    exe::NativeString_Assign(&string, kText_globals);
    exe::Localization_RegisterTableName(g_F8BC4C, &string);
    string.destroy();
    exe::Localization_ReloadTables(g_F8BC4C, extra, 1);
}

// 8D79A0
void Settings_CompleteProfileRestore() {
    auto* object_19 = g_109CECC.get();
    if (object_19->field_8 == 0) {
        auto* luaStateOwner = &object_19->field_38;
        OnGameStack<Object_18, 20> local_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
        Object_18& local = *local_.get();
        exe::LuaStateOwner_GetGlobals(luaStateOwner, &local);
        struct { LuaReader part; u8 rest[16]; } luaReader_{};
        LuaReader& luaReader = luaReader_.part;
        exe::LuaReader_Construct_placed(&luaReader, &local);
        exe::Settings_ReadArchive(&g_F88980, &luaReader);
        const s32 value_30 = object_19->field_30;
        if (value_30 != 0) {
            exe::free_BF6989(value_30);
            object_19->field_30 = 0;
        }
        exe::LuaStateOwner_Close_B65E80(luaStateOwner);
        exe::LuaReader_DestroyStackInstance(&luaReader);
    }
    const s32 global_F88958 = g_F88958;
    g_F88958 = 0;
    if (global_F88958 != 0) call(u32(global_F88958), 0);
}

// 903D80
void MatrixInterpolator_WriteArchive(MatrixInterpolator* self, Object_21* object) {
    callVirtual(object, 3, {0, kText_entity, 4, self->entity});
    callVirtual(object, 3, {0, kText_translation, 5, &self->translation});
    callVirtual(object, 3, {0, kText_rotation, 5, &self->rotation});
    callVirtual(object, 3, {0, kText_time, 2, self->duration});
    callVirtual(object, 3, {0, kText_initialMatrix, 7, &self->base});
    callVirtual(object, 3, {0, kText_initialTime, 2, self->startTime});
}

// 904250
Object_22* function_904250(Object_22* object, Object_23* object2) {
    if (!object) return object;
    object->field_0 = object2->field_0;
    object->field_4 = object2->field_4;
    object->field_8 = object2->field_8;
    object->field_C = object2->field_C;
    object->field_10 = object2->field_10;
    object->field_14 = object2->field_14;
    object->field_18 = object2->field_18;
    object->field_1C = object2->field_1C;
    std::memcpy(&object->field_20, &object2->field_20, 64u);
    object->field_60 = object2->field_60;
    return object;
}

// 96B640
Object_24* function_96B640(s32 arg1, s32 arg2, s32 arg3, u8* to, s32 arg5) {
    auto* allocate2 = as<Object_24>(allocate(16u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = *to;
    allocate2->field_D = u8(arg5);
    allocate2->field_E = 0;
    return allocate2;
}

// 96D2F0
s32 EntityWarning_SaveArchive(EntityWarning* self, Object_26* object) {
    exe::Warning_SaveArchive(self, object);
    return callVirtual<s32>(object, 3, {0, kText_entity, 4, self->field_80});
}

// 96D330
s32 StringListWarning_SaveArchive(StringListWarning* self, Object_26* object) {
    exe::Warning_SaveArchive(self, object);
    callVirtual(object, 1, {0, kText_msg});
    u32 value = 0u;
    Object_28 local{};
    for (;;) {
        const s32 value_70 = self->field_70;
        if (value_70 == 0 || value >= u32(s32(u32(self->field_74) - u32(value_70)) >> 3)) return callVirtual<s32>(object, 2);
        const u32 first = self->field_70;
        if (!first || value >= u32(s32(u32(self->field_74) - first) >> 3))
            call(::game::exe::fn::crt::invalidParameter, 0);
        Object_29* object2 = pointer<Object_29>(u32(self->field_70) + value * 8);
        local.field_0 = 0;
        s32 value_4 = object2->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F8A0C8;
        local.field_4 = value_4;
        callVirtual(object, 3, {1, value, local.field_0, local.field_4});
        ++value;
    }
}

// ---- functions whose arguments come in registers
void enter_8D5030(Cpu& c) { enterPrivate(c, 0, [&] { return Settings_RefreshDownloadedContent(incoming<Settings*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::save::UnitStateMessage_Serialize), "auto_save", "UnitStateMessage_Serialize", GAME_MEMBER(UnitStateMessage_Serialize)},
    {EXE_ROW(fn::save::STGun_ReadArchive), "auto_save", "STGun_ReadArchive", GAME_MEMBER(STGun_ReadArchive)},
    {EXE_ROW(fn::save::LuaBinding_LoadCheckpoint), "auto_save", "LuaBinding_LoadCheckpoint", GAME_MEMBER(LuaBinding_LoadCheckpoint)},
    {EXE_ROW(fn::save::LuaBinding_SaveCheckpoint), "auto_save", "LuaBinding_SaveCheckpoint", GAME_MEMBER(LuaBinding_SaveCheckpoint)},
    {EXE_ROW(fn::save::LanguageCatalog_DestroyScannerHolder), "auto_save", "LanguageCatalog_DestroyScannerHolder", GAME_MEMBER(LanguageCatalog_DestroyScannerHolder)},
    {s32(game::exe::fn::other::BSP_Settings_RefreshDownloadedContent), "auto_save", "Settings_RefreshDownloadedContent", enter_8D5030},
    {EXE_ROW(fn::mission::settingsRead), "auto_save", "Settings_CompleteProfileRestore", GAME_STDCALL(Settings_CompleteProfileRestore)},
    {EXE_ROW(fn::save::MatrixInterpolator_WriteArchive), "auto_save", "MatrixInterpolator_WriteArchive", GAME_MEMBER(MatrixInterpolator_WriteArchive)},
    {EXE_ROW(fn::save::fn_904250), "auto_save", "function_904250", GAME_STDCALL(function_904250)},
    {EXE_ROW(fn::save::fn_96B640), "auto_save", "function_96B640", GAME_STDCALL(function_96B640)},
    {EXE_ROW(fn::save::EntityWarning_SaveArchive), "auto_save", "EntityWarning_SaveArchive", GAME_MEMBER(EntityWarning_SaveArchive)},
    {EXE_ROW(fn::save::StringListWarning_SaveArchive), "auto_save", "StringListWarning_SaveArchive", GAME_MEMBER(StringListWarning_SaveArchive)},
};
extern "C" const x32::Fn k3a_0096B640 = GAME_STDCALL(function_96B640); extern "C" void k3_0096B640(x32::Cpu& c) { k3a_0096B640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00904250 = GAME_STDCALL(function_904250); extern "C" void k3_00904250(x32::Cpu& c) { k3a_00904250(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
