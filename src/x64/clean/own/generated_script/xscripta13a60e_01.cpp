// xscripta13a60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
#include "xscripta13a60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscripta13a60e {
namespace {
// A13A60
void AiCommandAttack_DescribeLua(AiCommandAttack* self, LuaObject* luaObject) {
    const s32 result = callVirtual<s32>(self, 1);
    exe::LuaObject_SetCString(luaObject, kText_commandType, *advance(table_E0E308, s32(u32(result) << 2)));
    String string{};
    string.construct(pointer<char>(kText_target));
    auto* child_5640 = self->field_1C->field_5640.get();
    auto* child_56402 = (*child_5640).get();
    checked::checkIterator(addressOf(child_56402) != addressOf(child_5640));
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_SetObject(luaObject, &string, exe::MissionEntity_LuaSelfObject(child_56402->missionEntity_8, &luaObject2)));
    string.destroy();
}

// A16EF0
// to polish: 3 places without a name
void AiGroup_CreateFromScript(AiGroup* self, Object_10* members) {
    auto* unit_4 = members->unit_4.get();
    auto* unit_8 = members->unit_8.get();
    String string{};
    string.length = addressOf(self);
    checked::checkIteratorRange(addressOf(unit_4), addressOf(unit_8));
    checked::checkIterator(addressOf(unit_4) < members->unit_8.address);
    const s32 lossCountingSlot = exe::Unit_LossCountingSlot(at<s32>(unit_4, 0));
    auto* entry_F8A89C = advance(table_F8A89C, s32(u32(lossCountingSlot) << 2))->get();
    if (entry_F8A89C) {
        auto* allocate2 = as<AiGroup>(allocate(22112u));
        String string2{};
        string2.length = addressOf(allocate2);
        AiGroup* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            auto* unit_42 = members->unit_4.get();
            auto* unit_82 = members->unit_8.get();
            checked::checkIteratorRange(addressOf(unit_42), addressOf(unit_82));
            checked::checkIterator(addressOf(unit_42) < members->unit_8.address);
            construct = exe::AiGroup_Construct(allocate2, at<s32>(unit_42, 0));
        }
        auto* unit_43 = members->unit_4.get();
        checked::checkIteratorRange(addressOf(unit_43), members->unit_8.address);
        checked::checkIterator(addressOf(unit_43) < members->unit_8.address);
        string2.characters.address = addressOf(unit_43);
        for (;;) {
            auto* unit_83 = members->unit_8.get();
            unit_43 = advance(unit_43, 4);
            checked::checkIteratorRange(members->unit_4.address, addressOf(unit_83));
            checked::checkIterator(addressOf(members) == addressOf(members));
            if (unit_43 == unit_83) break;
            checked::checkIterator(addressOf(unit_43) < members->unit_8.address);
            exe::AiGroup_AddEntity(construct, at<s32>(unit_43, 0));
            checked::checkIterator(addressOf(unit_43) < members->unit_8.address);
        }
        const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
        if (effectiveGameMode == 4) {
            exe::AiPlanner_ClaimGroup(entry_F8A89C->aiPlanner_10, construct);
        }
        else if (effectiveGameMode == 5) {
            exe::AiPlanner_ClaimGroup(entry_F8A89C->aiPlanner_14, construct);
        }
        else if (effectiveGameMode == 6) {
            exe::AiPlanner_ClaimGroup(entry_F8A89C->aiPlanner_18, construct);
        }
        else if (effectiveGameMode == 7) {
            exe::AiPlanner_ClaimGroup(entry_F8A89C->aiPlanner_1C, construct);
        }
        else {
            exe::AiGroup_IssueDefendPosition(construct);
            AiGroup* length2 = pointer<AiGroup>(string.length);
            const s32 value = exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Substring(length2, &string2, 0, 9), kText_capture);
            string2.destroy();
            if (u8(value) == 0) {
                const s32 value2 = exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Substring(length2, &string2, 0, 8), kText_defend);
                string2.destroy();
                if (u8(value2) != 0) {
                    exe::AiPlanner_ClaimGroup(entry_F8A89C->aiPlanner_0, construct);
                    exe::AiPlanner_OrderDefendGroup(construct, exe::EntityHandleTable_Resolve(exe::NativeString_ToLong(exe::NativeString_Substring(length2, &string, 8, 0x7fffffff))));
                    exe::NativeString_DestroyStorage(&string);
                }
            }
            else {
                exe::AiPlanner_ClaimGroup(entry_F8A89C->aiPlanner_C, construct);
                auto* substring = exe::NativeString_Substring(length2, &string2, 9, 0x7fffffff);
                auto* characters = substring->characters.get();
                if (!characters) characters = pointer<char>(game::exe::var::data::data_F8A9BC);
                const s32 resolve = exe::EntityHandleTable_Resolve(exe::function_BF8417(characters));
                exe::AiPlanner_OrderCaptureGroup(entry_F8A89C->aiPlanner_C, construct, resolve);
                string2.destroy();
            }
        }
    }
}

// A2EEE0
// to polish: 11 places without a name
void AiGroup_FillLuaInfo(AiGroup* self, LuaObject* luaObject) {
    const s32 value_5644 = self->field_5644;
    AiGroup aiGroup{};
    aiGroup.aiGroup_18.address = addressOf(self);
    if (value_5644 == 0) return;
    String string2{};
    exe::NativeString_Assign(&string2, kText_leader);
    auto* child_4 = self->field_563C.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &self->field_563C;
    checked::checkIterator(child_0 != child_4);
    exe::LuaObject_Destruct(&aiGroup.field_1C, exe::LuaObject_SetObject(luaObject, &string2, exe::MissionEntity_LuaSelfObject(child_0->missionEntity_8, &aiGroup.field_1C)));
    string2.destroy();
    exe::NativeString_Assign(&string2, kText_members);
    exe::LuaObject_SetNewTable(luaObject, &string2);
    string2.destroy();
    exe::LuaObject_GetByName(luaObject, &aiGroup.field_44, kText_members);
    auto* child_02 = object->field_4->field_0.get();
    s32 value = 1;
    for (;;) {
        auto* child_42 = object->field_4.get();
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_02 == child_42) break;
        checked::checkIteratorNode(addressOf(object), addressOf(child_02));
        exe::LuaObject_Destruct(&aiGroup.field_1C, exe::LuaObject_SetObjectAtIndex(&aiGroup.field_44, value, exe::MissionEntity_LuaSelfObject(child_02->missionEntity_8, &aiGroup.field_1C)));
        checked::checkIterator(addressOf(child_02) != object->field_4.address);
        child_02 = child_02->field_0.get();
        ++value;
    }
    String string{};
    string.construct(pointer<char>(kText_autoGrouping));
    auto* aiGroup_18 = aiGroup.aiGroup_18.get();
    exe::LuaObject_SetBoolean(luaObject, &string, aiGroup_18->field_5648);
    string.destroy();
    string.construct(pointer<char>(kText_party));
    exe::LuaObject_SetNativeStringInteger(luaObject, &string, aiGroup_18->field_5638);
    string.destroy();
    string.construct(pointer<char>(kText_playerIndex));
    exe::LuaObject_SetNativeStringInteger(luaObject, &string, aiGroup_18->field_5634);
    string.destroy();
    string.construct(pointer<char>(kText_reconRatio));
    exe::LuaObject_SetNativeStringInteger(luaObject, &string, s32(exe::AiGroup_ReconRatio(aiGroup_18)));
    string.destroy();
    string.construct(pointer<char>(kText_objectiveMembers));
    exe::LuaObject_SetNewTable(luaObject, &string);
    string.destroy();
    exe::LuaObject_GetByName(luaObject, &aiGroup.field_58, kText_objectiveMembers);
    aiGroup.field_10.address = addressOf(exe::function_4C1630());
    aiGroup.context = 0;
    exe::AiGroup_CollectMembersInWorldSet(aiGroup_18, aiGroup_18->field_5638, &aiGroup.field_C);
    auto* child_03 = aiGroup.field_10->field_0.get();
    s32 value2 = 1;
    for (;;) {
        auto* child_10 = aiGroup.field_10.get();
        checked::checkIteratorOwner(addressOf(&aiGroup.field_C), addressOf(&aiGroup.field_C));
        if (child_03 == child_10) break;
        checked::checkIteratorNode(addressOf(&aiGroup.field_C), addressOf(child_03));
        exe::LuaObject_Destruct(&aiGroup.field_1C, exe::LuaObject_SetObjectAtIndex(&aiGroup.field_58, value2, exe::MissionEntity_LuaSelfObject(child_03->missionEntity_8, &aiGroup.field_1C)));
        checked::checkIterator(addressOf(child_03) != aiGroup.field_10.address);
        child_03 = child_03->field_0.get();
        ++value2;
    }
    string.construct(pointer<char>(kText_unitTypes));
    exe::LuaObject_SetNewTable(luaObject, &string);
    string.destroy();
    exe::LuaObject_GetByName(luaObject, &aiGroup.field_30, kText_unitTypes);
    auto* result = exe::function_5827F0();
    part<s32>(aiGroup.items_1, 3) = addressOf(result);
    result[21] = 1;
    char* p = pointer<char>(part<s32>(aiGroup.items_1, 3));
    at<s32>(p, 4) = addressOf(p);
    char* p2 = pointer<char>(part<s32>(aiGroup.items_1, 3));
    at<s32>(p2, 0) = addressOf(p2);
    char* p3 = pointer<char>(part<s32>(aiGroup.items_1, 3));
    at<s32>(p3, 8) = addressOf(p3);
    aiGroup.place = 0;
    exe::AiGroup_CountUnitTypes(aiGroup.aiGroup_18, &aiGroup);
    char* characters = pointer<char>(at<s32>(pointer<u8>(part<s32>(aiGroup.items_1, 3)), 0));
    string2.length = addressOf(&aiGroup);
    string2.characters.address = addressOf(characters);
    for (;;) {
        char* p4 = pointer<char>(part<s32>(aiGroup.items_1, 3));
        checked::checkIteratorOwner(u32(string2.length), addressOf(&aiGroup));
        if (characters == p4) break;
        checked::checkIteratorNode(u32(string2.length), addressOf(characters));
        const s32 entry_E0B590 = *advance(table_E0B590, s32(at<u32>(characters, 12) << 2));
        checked::checkIterator(addressOf(characters) != at<u32>(&aiGroup, 4));
        string.construct(pointer<char>(entry_E0B590));
        exe::LuaObject_SetNativeStringInteger(&aiGroup.field_30, &string, at<s32>(characters, 16));
        string.destroy();
        exe::function_57F4A0(&string2);
        characters = string2.characters.get();
    }
    string.construct(pointer<char>(kText_command));
    exe::LuaObject_SetNewTable(luaObject, &string);
    string.destroy();
    exe::LuaObject_GetByName(luaObject, &aiGroup.field_6C, kText_command);
    exe::LuaObject_Destruct(&aiGroup.field_6C, callVirtual<Object_6*>(aiGroup.aiGroup_18->field_564C.get(), 6, {&aiGroup.field_6C}));
    char* p5 = pointer<char>(part<s32>(aiGroup.items_1, 3));
    exe::STL_MissionScalarTree_EraseRange(&aiGroup, &string2, &aiGroup, at<s32>(p5, 0), &aiGroup, p5);
    auto* free = exe::free(part<s32>(aiGroup.items_1, 3));
    part<s32>(aiGroup.items_1, 3) = 0;
    aiGroup.place = 0;
    exe::LuaObject_Destruct(&aiGroup.field_30, free);
    auto* child_102 = aiGroup.field_10.get();
    auto* child_04 = child_102->field_0.get();
    child_102->field_0.address = addressOf(child_102);
    auto* child_103 = aiGroup.field_10.get();
    child_103->field_4.address = addressOf(child_103);
    auto* child_104 = aiGroup.field_10.get();
    aiGroup.context = 0;
    if (child_04 != child_104) {
        for (;;) {
            auto* child_05 = child_04->field_0.get();
            exe::free(child_04);
            child_104 = aiGroup.field_10.get();
            if (child_05 == child_104) break;
            child_04 = child_05;
        }
    }
    auto* free2 = exe::free(child_104);
    aiGroup.field_10.address = 0;
    exe::LuaObject_Destruct(&aiGroup.field_44, exe::LuaObject_Destruct(&aiGroup.field_58, free2));
}

// A37250
s32 AiGroup_FromLuaEntityArgument(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ObjectHandle& local = argumentObject<ObjectHandle>(1);
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(&local);
    const s32 value_16C = ::script::gone(fromLuaTable, "AI group") ? 0 : fromLuaTable->field_16C;
    exe::LuaObject_Destruct(&local, fromLuaTable);
    return value_16C;
}

// A37310
Object_6* LuaBinding_AICreate(LuaBinding* self) {
    if (!(g_F8AB70 & 1)) {
        global<u32>(game::exe::var::data::data_F8AB70) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB6C = 0;
        if (characters) {
            Object_8* object = pointer<Object_8>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::AiController_Create();
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// A37400
Object_6* LuaBinding_AIEnable(LuaBinding* self) {
    if (!(g_F8AB78 & 1)) {
        global<u32>(game::exe::var::data::data_F8AB78) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB74 = 0;
        if (characters) {
            Object_8* object = pointer<Object_8>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject2);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 0));
    exe::LuaObject_Destruct(&luaObject, integer);
    if (::script::noPlayer(s32(addressOf(integer)), "AIEnable")) {
        auto* resultCount = exe::LuaObject_ResultCount(&luaObject2);
        exe::LuaObject_Destruct(&luaObject2, resultCount);
        exe::LuaStateOwner_Close(&luaStateOwner);
        return resultCount;
    }
    Object_20* object2 = pointer<Object_20>(s32(addressOf(integer)) * 28 + game::exe::var::ai::slots);
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 1));
    object2->field_0 = boolean;
    exe::LuaObject_Destruct(&luaObject, boolean);
    if (object2->field_0 != 0 && exe::NativeTaggedB6_ReadDword0C(&luaObject2) >= 3) {
        struct { LuaObject part; u8 rest[16]; } luaObject3_{};
        LuaObject& luaObject3 = luaObject3_.part;
        object2->field_4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject3, 2), &luaObject, kText_attackRatio), 0.5f);
        exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject, 0));
        object2->field_8 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(exe::LuaObject_ArgumentAt(&luaObject2, &luaObject, 2), &luaObject3, kText_aggressiveRatio), 0.5f);
        exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, 0));
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject2);
    exe::LuaObject_Destruct(&luaObject2, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::AiCommandAttack_DescribeLua), "auto_script", "AiCommandAttack_DescribeLua", GAME_MEMBER(AiCommandAttack_DescribeLua)},
    {EXE_ROW(fn::script::BSP_AiGroup_CreateFromScript), "auto_script", "AiGroup_CreateFromScript", GAME_REGISTERS(AiGroup_CreateFromScript)},
    {EXE_ROW(fn::script::BSP_AiGroup_FillLuaInfo), "auto_script", "AiGroup_FillLuaInfo", GAME_MEMBER(AiGroup_FillLuaInfo)},
    {EXE_ROW(fn::script::BSP_AiGroup_FromLuaEntityArgument), "auto_script", "AiGroup_FromLuaEntityArgument", GAME_STDCALL(AiGroup_FromLuaEntityArgument)},
    {EXE_ROW(fn::script::LuaBinding_AICreate), "auto_script", "LuaBinding_AICreate", GAME_MEMBER(LuaBinding_AICreate)},
    {EXE_ROW(fn::script::LuaBinding_AIEnable), "auto_script", "LuaBinding_AIEnable", GAME_MEMBER(LuaBinding_AIEnable)},
};
extern "C" const x32::Fn k3a_00A16EF0 = GAME_REGISTERS(AiGroup_CreateFromScript); extern "C" void k3_00A16EF0(x32::Cpu& c) { k3a_00A16EF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
