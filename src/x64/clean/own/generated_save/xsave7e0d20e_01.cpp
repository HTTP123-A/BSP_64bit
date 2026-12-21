#include "own/planes/squadron_record.h"
#include "own/script/lua_handles.h"
#include "own/planes/engine_power.h"
// xsave7e0d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsave7e0d20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave7e0d20e {
namespace {
// 7E0D20
void PlaneStateBlock_SaveToArchive(PlaneStateBlock* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_running, 3, self->field_14});
    Object_5 local{};
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_flying);
    game::planes::publishEngineDelay(self);
    exe::PlaneTimedFlag_SaveToArchive(&self->field_24, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_RPM, 2, self->field_30});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_startStopTimer, 2, self->field_40});
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_runningSound);
    exe::PlaneLerpPair_SaveToArchive(&self->field_48, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_deadmeatSound);
    exe::PlaneLerpPair_SaveToArchive(&self->field_74, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_windSound);
    exe::PlaneLerpPair_SaveToArchive(&self->field_A0, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_fallSound);
    exe::PlaneLerpPair_SaveToArchive(&self->field_CC, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveWriterRef.field_8.get(), 1, {0, kText_engines});
    callVirtual(archiveWriterRef.field_8.get(), 2);
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 7F0DC0
// to polish: 3 places without a name
void PilotBotSettings_LoadFromArchive(PilotBotSettings* self, Object_8* object) {
    callVirtual(object, 1, {0, kText_PilotBotSettings});
    callVirtual(object, 4, {0, kText_maxattackalt, 2, &self->field_1C});
    callVirtual(object, 4, {0, kText_maxtravelalt, 2, &self->field_18});
    callVirtual(object, 4, {0, kText_maxreleasealt, 2, &self->field_20});
    callVirtual(object, 4, {0, kText_travelspeed, 2, &self->field_24});
    callVirtual(object, 4, {0, kText_newattackalt, 3, advance(&self->field_2D, 1)});
    callVirtual(object, 4, {0, kText_newtravelalt, 3, &self->field_2D});
    callVirtual(object, 4, {0, kText_newreleasealt, 3, advance(&self->field_2D, 2)});
    callVirtual(object, 4, {0, kText_newtravelspd, 3, advance(&self->field_2D, 3)});
    callVirtual(object, 4, {0, kText_enablealtrnd, 3, &self->field_31});
    callVirtual(object, 2);
}

// 7F1160
s32 PlaneSquadron_SaveToArchive(PlaneSquadron* self, Object_10* object) {
    exe::NetEntity_WriteReplicationState(self, object);
    callVirtual(object, 1, {0, kText_planeSquadron});
    callVirtual(object, 1, {0, kText_planes});
    const auto& squad = planes::recordOf(as<planes::Squadron>(self));
    for (s32 i = 0; i < squad.roster.count; ++i)
        callVirtual(object, 3, {1, i, 4, script::unitOnly(squad.roster.items[i])});
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_attackRun, 1, self->field_370});
    callVirtual(object, 3, {0, kText_numFollowers, 1, self->field_3BC});
    callVirtual(object, 3, {0, kText_initialSize, 1, squad.fullCount});
    callVirtual(object, 3, {0, kText_psFormation, 1, squad.roster.formation()});
    callVirtual(object, 3, {0, kText_homeBase, 4, script::unitOnly(squad.home)});
    callVirtual(object, 3, {0, kText_collectedDamage, 2, self->field_40C});
    callVirtual(object, 3, {0, kText_pCollectedDamage, 2, self->field_410});
    callVirtual(object, 3, {0, kText_retreatInProgress, 3, self->field_361});
    callVirtual(object, 3, {0, kText_avoidGridTanClimbAngle, 2, self->field_34C->field_14});
    callVirtual(object, 1, {0, kText_gameUnit});
    exe::function_71BDD0(object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_isInsideHomeBase, 3, self->field_408});
    callVirtual(object, 3, {0, kText_classIndex, 1, exe::VehicleClass_GetRegistryId(self->vehicleClass_35C)});
    callVirtual(object, 3, {0, kText_climbAngleTangent, 2, self->field_350->field_14});
    exe::PilotBotSettings_SaveToArchive(as<PilotBotSettings>(self->items_37C), object);
    callVirtual(object, 3, {0, kText_EQper, 2, self->field_374});
    callVirtual(object, 3, {0, kText_EnableLAutDrop, 3, self->field_378});
    return callVirtual<s32>(object, 2);
}

// 7F8980
Object_14* function_7F8980(ProfileCheckpointMap* self, Object_14* object, s32 arg2) {
    const s32 lowerBound = exe::STL_Tree_LowerBound(self, arg2);
    Object_15 local{};
    local.field_4 = lowerBound;
    const s32 value_4 = self->field_4;
    local.profileCheckpointMap_0.address = addressOf(self);
    Object_15 local2{};
    Object_15* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.profileCheckpointMap_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->profileCheckpointMap_0.address = object2->profileCheckpointMap_0.address;
    object->field_4 = value_42;
    return object;
}

// 7F8B40
ProfileBonusRecord* ProfileBonusRecord_Construct(ProfileBonusRecord* self, s32 arg1, char* to, s32 arg3, char* to2, s32 arg5, char* to3, s32 arg7) {
    String& string = argumentObject<String>(1);
    String& string2 = argumentObject<String>(3);
    String& string3 = argumentObject<String>(5);
    self->field_0 = 0;
    self->field_4 = 0;
    auto* string4 = &self->field_8;
    string4->length = 0;
    string4->characters.address = 0;
    auto* string5 = &self->field_10;
    string5->length = 0;
    string5->characters.address = 0;
    as<String>(self)->assign(string);
    string4->assign(string2);
    const s32 length2 = string3.length;
    if (string5 != &string3) {
        exe::NativeString_Resize(string5, length2, 1);
        if (length2 != 0) std::memcpy(string5->characters.get(), string3.characters.get(), u32(string5->length));
    }
    auto* characters = string.characters.get();
    self->field_18 = at<s32>(&string3, 8);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string2.destroy();
    auto* characters2 = string3.characters.get();
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length2 + 1, 1);
    }
    return self;
}

// 7F9020
// to polish: 3 places without a name
ProfileBonusRecord* ProfileBonusRecord_CopyConstruct(ProfileBonusRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->field_8;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    auto* string4 = &self->field_10;
    auto* string5 = advance(string, 16);
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string5);
    self->field_18 = at<s32>(string, 24);
    return self;
}

// 7FA450
void function_7FA450() {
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

// 7FB340
void ProfileBonusVector_DestroyStorage(ProfileBonusVector* self) {
    auto* profileBonusRecord_4 = self->profileBonusRecord_4.get();
    if (profileBonusRecord_4) {
        auto* profileBonusRecord_8 = self->profileBonusRecord_8.get();
        for (; profileBonusRecord_4 != profileBonusRecord_8; profileBonusRecord_4 = advance(profileBonusRecord_4, 28)) {
            exe::ProfileBonusRecord_DestroyStrings(profileBonusRecord_4);
        }
        exe::free(self->profileBonusRecord_4);
    }
    self->profileBonusRecord_4.address = 0;
    self->profileBonusRecord_8.address = 0;
    self->field_C = 0;
}

// 7FC370
u8 PlayerProfile_CheckpointVehicleClassValid(PlayerProfile* self, s32 arg1) {
    const s32 value_4 = self->field_94.field_4;
    auto* profileCheckpointMap = &self->field_94;
    Object_14 local{};
    auto* result = exe::function_7F8980(profileCheckpointMap, &local, arg1);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    s32 value{};
    if (result->field_4 == value_4) {
        value = 0;
    }
    else {
        auto* orInsert = exe::ProfileCheckpointMap_FindOrInsert(profileCheckpointMap, arg1);
        if (orInsert->field_8 == -1) return 1;
        exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3), &luaObject2, kText_VehicleClass));
        auto* orInsert2 = exe::ProfileCheckpointMap_FindOrInsert(profileCheckpointMap, arg1);
        exe::LuaObject_GetByIndex(&luaObject2, &luaObject, orInsert2->field_8);
        const bool isTable = exe::LuaObject_IsTable(&luaObject);
        value = isTable;
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isTable));
    }
    return u8(value);
}

// 7FC880
// to polish: 2 places without a name
Object_24* function_7FC880(ProfileBonusVector* self, Object_24* object, ProfileBonusVector* profileBonusVector, ProfileBonusRecord* profileBonusRecord, s32 arg4) {
    auto* profileBonusRecord_4 = self->profileBonusRecord_4.get();
    ProfileBonusRecord* profileBonusRecord_42{};
    s32 value{};
    s32 value2{};
    if (profileBonusRecord_4) {
        auto* profileBonusRecord_8 = self->profileBonusRecord_8.get();
        const s32 value3 = s32(addressOf(profileBonusRecord_8) - addressOf(profileBonusRecord_4));
        const s32 value4 = value3 / 28;
        if (value4 != 0) {
            checked::checkIteratorRange(addressOf(profileBonusRecord_4), addressOf(profileBonusRecord_8));
            checked::checkIteratorOwner(addressOf(profileBonusVector), addressOf(self));
            const s32 value5 = s32(addressOf(profileBonusRecord) - addressOf(profileBonusRecord_4));
            const s32 value6 = value5 / 28;
            value2 = value6;
            exe::STL_Vector_InsertN(self, profileBonusVector, profileBonusRecord, 1, arg4);
            profileBonusRecord_42 = self->profileBonusRecord_4.get();
            checked::checkIteratorRange(addressOf(profileBonusRecord_42), self->profileBonusRecord_8.address);
            value = addressOf(advance(profileBonusRecord_42, value2 * 28));
            checked::checkIteratorPoint(self, value);
            object->field_4 = value;
            object->profileBonusVector_0.address = addressOf(self);
            return object;
        }
    }
    value2 = 0;
    exe::STL_Vector_InsertN(self, profileBonusVector, profileBonusRecord, 1, arg4);
    profileBonusRecord_42 = self->profileBonusRecord_4.get();
    checked::checkIteratorRange(addressOf(profileBonusRecord_42), self->profileBonusRecord_8.address);
    value = addressOf(advance(profileBonusRecord_42, value2 * 28));
    checked::checkIteratorPoint(self, value);
    object->field_4 = value;
    object->profileBonusVector_0.address = addressOf(self);
    return object;
}

// 7FC940
void ProfileBonusVector_PushBack(ProfileBonusVector* self, s32 arg1) {
    auto* profileBonusRecord_4 = self->profileBonusRecord_4.get();
    u32 value{};
    if (!profileBonusRecord_4) {
        value = 0u;
    }
    else {
        const s32 value2 = s32(self->profileBonusRecord_8.address - addressOf(profileBonusRecord_4));
        const u32 value3 = value2 / 28;
        value = value3;
    }
    Object_24 local{};
    if (profileBonusRecord_4) {
        const s32 value4 = self->field_C - s32(addressOf(profileBonusRecord_4));
        const u32 value5 = value4 / 28;
        if (value < value5) {
            auto* profileBonusRecord_8 = self->profileBonusRecord_8.get();
            part<u8>(local.profileBonusVector_0, 0) = 0;
            exe::STL_ProfileBonusRange_UninitFillN(profileBonusRecord_8, 1, arg1, self, arg1, local.profileBonusVector_0);
            self->profileBonusRecord_8.address = addressOf(&profileBonusRecord_8->field_1C);
            return;
        }
    }
    auto* profileBonusRecord_82 = self->profileBonusRecord_8.get();
    checked::checkIteratorRange(addressOf(profileBonusRecord_4), addressOf(profileBonusRecord_82));
    exe::function_7FC880(self, &local, self, profileBonusRecord_82, arg1);
}

// 805020
// to polish: 3 places without a name
void ReconDetectionSet_WriteArchive(ReconDetectionSet* self, Object_27* archive) {
    auto* object = &self->field_14;
    s32 value = 0;
    for (;;) {
        if (at<float>(object, -4) != 0.0f || object->field_0 != 0) {
            callVirtual(archive, 1, {1, value});
            callVirtual(archive, 3, {0, kText_value, 2, at<s32>(object, -4)});
            if (object->field_0 != 0) callVirtual(archive, 3, {0, kText_forcedLevel, 1, at<s32>(object, -8)});
            callVirtual(archive, 2);
        }
        ++value;
        object = advance(object, 52);
        if (value >= 3) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneStateBlock_SaveToArchive), "auto_save", "PlaneStateBlock_SaveToArchive", GAME_MEMBER(PlaneStateBlock_SaveToArchive)},
    {EXE_ROW(fn::planes::BSP_PilotBotSettings_LoadFromArchive), "auto_save", "PilotBotSettings_LoadFromArchive", GAME_MEMBER(PilotBotSettings_LoadFromArchive)},
    {EXE_ROW(fn::save::PlaneSquadron_SaveToArchive), "auto_save", "PlaneSquadron_SaveToArchive", GAME_MEMBER(PlaneSquadron_SaveToArchive)},
    {EXE_ROW(fn::save::fn_7F8980), "auto_save", "function_7F8980", GAME_MEMBER(function_7F8980)},
    {EXE_ROW(fn::save::ProfileBonusRecord_Construct), "auto_save", "ProfileBonusRecord_Construct", GAME_MEMBER(ProfileBonusRecord_Construct)},
    {EXE_ROW(fn::other::BSP_ProfileBonusRecord_CopyConstruct), "auto_save", "ProfileBonusRecord_CopyConstruct", GAME_MEMBER(ProfileBonusRecord_CopyConstruct)},
    {EXE_ROW(fn::save::fn_7FA450), "auto_save", "function_7FA450", GAME_STDCALL(function_7FA450)},
    {EXE_ROW(fn::save::ProfileBonusVector_DestroyStorage), "auto_save", "ProfileBonusVector_DestroyStorage", GAME_MEMBER(ProfileBonusVector_DestroyStorage)},
    {EXE_ROW(fn::files::BSP_PlayerProfile_CheckpointVehicleClassValid), "auto_save", "PlayerProfile_CheckpointVehicleClassValid", GAME_MEMBER(PlayerProfile_CheckpointVehicleClassValid)},
    {EXE_ROW(fn::save::fn_7FC880), "auto_save", "function_7FC880", GAME_MEMBER(function_7FC880)},
    {EXE_ROW(fn::save::ProfileBonusVector_PushBack), "auto_save", "ProfileBonusVector_PushBack", GAME_MEMBER(ProfileBonusVector_PushBack)},
    {EXE_ROW(fn::files::BSP_ReconDetectionSet_WriteArchive), "auto_save", "ReconDetectionSet_WriteArchive", GAME_MEMBER(ReconDetectionSet_WriteArchive)},
};
extern "C" const x32::Fn k3a_007F8980 = GAME_MEMBER(function_7F8980); extern "C" void k3_007F8980(x32::Cpu& c) { k3a_007F8980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F9020 = GAME_MEMBER(ProfileBonusRecord_CopyConstruct); extern "C" void k3_007F9020(x32::Cpu& c) { k3a_007F9020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FA450 = GAME_STDCALL(function_7FA450); extern "C" void k3_007FA450(x32::Cpu& c) { k3a_007FA450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FC370 = GAME_MEMBER(PlayerProfile_CheckpointVehicleClassValid); extern "C" void k3_007FC370(x32::Cpu& c) { k3a_007FC370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FC880 = GAME_MEMBER(function_7FC880); extern "C" void k3_007FC880(x32::Cpu& c) { k3a_007FC880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00805020 = GAME_MEMBER(ReconDetectionSet_WriteArchive); extern "C" void k3_00805020(x32::Cpu& c) { k3a_00805020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
