// xscript8bbe00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8bbe00e_calls.h"

namespace game::xscript8bbe00e {
namespace {
// 8BBE00
EntityPose* LuaBinding_ScoringSetConditionMessage(LuaBinding* self) {
    String string3{};
    string3.construct(pointer<char>(kText_luaMW_Scoring_SetConditionMessage_failed));
    string3.destroy();
    String string2{};
    if (!(g_F8852C & 1)) {
        global<u32>(game::exe::var::data::data_F8852C) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        const s32 characters = string2.characters.address;
        g_F88528 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string2.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    auto* missionScoring = g_E188A8.get();
    auto* child_18CC = as<EntityPose>(missionScoring->items_18CC[8].get());
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    s32 value{};
    if (missionScoring->field_1FE4 == 0) {
        value = 0;
    }
    else {
        child_18CC = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
        exe::LuaObject_Destruct(&luaObject2, child_18CC);
        value = 1;
    }
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject3, exe::NativeString_Assign(&string2, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, value))));
    const s32 value_50 = g_E188A8->items_18CC[s32(addressOf(child_18CC))]->field_50;
    const s32 characters2 = string2.characters.address;
    if (value_50 != 0) {
        struct { SessionMessage part; u8 rest[92]; } sessionMessage_{};
        SessionMessage& sessionMessage = sessionMessage_.part;
        exe::SessionMessage_ConstructBase(&sessionMessage, 21);
        sessionMessage.field_4 = 1;
        sessionMessage.vtable = kTable_LuaBinding;
        sessionMessage.name = 21;
        sessionMessage.direction.address = addressOf(child_18CC);
        s32 value2 = characters2 != 0 ? characters2 : s32(game::exe::var::data::data_F8790C);
        struct { Object_5 part; u8 rest[268]; } local_{};
        Object_5& local = local_.part;
        auto* object2 = &local;
        s32 value3{};
        do {
            value3 = *pointer<char>(value2);
            object2->field_0 = u8(value3);
            ++value2;
            object2 = advance(object2, 1);
        } while (u8(value3) != 0);
        auto* missionScoring2 = g_E188A8.get();
        if (missionScoring2->items_18CC[s32(addressOf(child_18CC))]->field_B == 0) {
            String string{};
            exe::NativeString_CopyConstruct(&string, &string2);
            auto* commitRecord = exe::MissionScoring_GetCommitRecord(g_E188A8);
            exe::MissionScoreRecord_SetConditionMessage(commitRecord, string.length, string.characters);
        }
        else {
            exe::Session_SendMessageToNonlocalPeer(&missionScoring2->field_1EF0, value_50, &sessionMessage);
        }
        sessionMessage.vtable = kTable_SessionMessageRoot;
    }
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    EntityPose* returnBlock{};
    if (characters2 == 0) {
        returnBlock = resultCount;
    }
    else {
        Object_9* object3 = pointer<Object_9>(string2.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, object3, 1);
    }
    exe::LuaObject_Destruct(&luaObject, returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BC9B0
// to polish: 21 places without a name, block left with break
EntityPose* LuaBinding_ScoringGetPlayerShotDown(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Scoring_GetPlayerShotDown_failed));
    string.destroy();
    String string2{};
    if (!(g_F8854C & 1)) {
        global<u32>(game::exe::var::data::data_F8854C) |= 1;
        exe::NativeString_Assign(&string2, kText_luakod);
        const s32 characters = string2.characters.address;
        g_F88548 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string2.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    s32 value{};
    EntityPose* dword0C{};
    u32 value2{};
    do {
        exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
        exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
        dword0C = exe::NativeTaggedB6_ReadDword0C(&luaObject);
        if (dword0C == pointer<EntityPose>(0x1)) {
            dword0C = pointer<EntityPose>(exe::LuaObject_IsInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0)));
            if (u8(addressOf(dword0C)) != 0) {
                value2 = 1u;
                value = 1;
                break;
            }
            value2 = 1u;
        }
        else {
            value2 = 0u;
        }
        value = 0;
    } while (false);
    if (value2 & 1) exe::LuaObject_Destruct(&luaObject2, dword0C);
    EntityPose* integerOrDefault{};
    if (u8(value) == 0) {
        integerOrDefault = nullptr;
    }
    else {
        integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0), 0);
        exe::LuaObject_Destruct(&luaObject2, integerOrDefault);
    }
    Object_15* object2 = pointer<Object_15>(g_E188A8->field_21A0 + 4);
    s32 value_8 = s32(addressOf(integerOrDefault)) * 644;
    s32 characters2 = at<s32>(pointer<u8>(at<s32>(object2, value_8 + 184)), 0);
    s32 length2 = addressOf(&object2->items_B4[value_8]);
    Object_14 local{};
    local.field_8 = value_8;
    string.length = length2;
    string.characters.address = characters2;
    s32 value3 = 0;
    s32 value4{};
    Object_17* child_4{};
    s32 characters3{};
    s32 value5{};
    Object_17* object3{};
    for (;;) {
        Object_18* object4 = pointer<Object_18>(g_E188A8->field_21A0 + 4);
        const s32 value6 = at<s32>(object4, value_8 + 184);
        if (characters2 == value6) break;
        if (at<s32>(pointer<char>(characters2), 12) == 1) {
            s32* child_0 = pointer<s32>(characters2 + 16);
            local.field_4.address = at<s32>(pointer<u8>(at<s32>(pointer<char>(characters2), 20)), 0);
            local.field_0.address = addressOf(child_0);
            for (;;) {
                object3 = pointer<Object_17>(at<s32>(pointer<char>(characters2), 20));
                child_4 = local.field_4.get();
                if (child_4 == object3) break;
                characters3 = at<s32>(pointer<u8>(part<s32>(child_4->field_10.items_1, 3)), 0);
                value4 = addressOf(&child_4->field_10);
                string2.characters.address = characters3;
                string2.length = value4;
                for (;;) {
                    value5 = part<s32>(pointer<Object_16>(value4)->items_1, 3);
                    if (characters3 == value5) break;
                    if (at<s32>(pointer<char>(characters3), 12) == 7 || at<s32>(pointer<char>(characters3), 12) == 9 || at<s32>(pointer<char>(characters3), 12) == 8 || at<s32>(pointer<char>(characters3), 12) == 10 || at<s32>(pointer<char>(characters3), 12) == 11 || at<s32>(pointer<char>(characters3), 12) == 12) {
                        value3 = value3 + at<s32>(pointer<char>(characters3), 16);
                    }
                    exe::function_57F4A0(&string2);
                    characters3 = string2.characters.address;
                    child_0 = local.field_0.get();
                }
                exe::function_57F920(&local);
                characters2 = string.characters.address;
                child_0 = local.field_0.get();
                length2 = string.length;
            }
            value_8 = local.field_8;
        }
        exe::function_57F3C0(&string);
        characters2 = string.characters.address;
        length2 = string.length;
    }
    exe::LuaObject_PushInteger(&luaObject, value3);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BCD80
// to polish: 2 places without a name
EntityPose* LuaBinding_Multi_GetPlayers(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Multi_GetPlayers_failed));
    string.destroy();
    if (!(g_F88554 & 1)) {
        global<u32>(game::exe::var::data::data_F88554) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F88550 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_NewTable(&luaObject, &luaObject2);
    s32 value = 6348;
    s32 value2 = 0;
    do {
        Object_19* object2 = pointer<Object_19>(at<s32>(g_E188A8, value));
        if (object2->field_9 == 0) exe::LuaObject_SetIntegerAtIndex(&luaObject2, value2, object2->field_28);
        value += 4;
        ++value2;
    } while (value < 6380);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, resultCount));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BF460
EntityPose* LuaBinding_GetCameraRelPosL(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_luaMW_GetCameraRelPosL_failed));
    string.destroy();
    if (!(g_F885D4 & 1)) {
        global<u32>(game::exe::var::data::data_F885D4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F885D0 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0));
    exe::LuaObject_Destruct(&luaObject3, fromLuaTable);
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_NewTable(&luaObject, &luaObject2);
    auto* missionScoring = g_E188A8.get();
    auto* child_18CC = as<Transform>(missionScoring->items_18CC[76].get());
    if (!(child_18CC->flags & 2)) missionScoring = exe::Transform_RefreshWorldMatrix(child_18CC);
    const s32 clearedOnRefresh = fromLuaTable->clearedOnRefresh;
    const float x_124 = child_18CC->field_124;
    const float x_128 = child_18CC->field_128;
    string.length = bitsOf(child_18CC->field_120);
    string.characters.address = bitsOf(x_124);
    at<float>(&string, 8) = x_128;
    if (clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(fromLuaTable, missionScoring);
        fromLuaTable->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&fromLuaTable->field_110, &fromLuaTable->world);
    }
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&string, &place, &fromLuaTable->field_110);
    string.length = bitsOf(place.x);
    string.characters.address = bitsOf(place.y);
    at<float>(&string, 8) = place.z;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_SetVector3Fields(&luaObject2, &string));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8BFD50
EntityPose* LuaBinding_GetInputOn(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GetInputOn_failed));
    string.destroy();
    if (!(g_F885EC & 1)) {
        global<u32>(game::exe::var::data::data_F885EC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        const s32 characters = string.characters.address;
        g_F885E8 = 0;
        if (characters != 0) {
            Object_9* object = pointer<Object_9>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    auto* singleton2 = exe::InputManager_GetSingleton(0);
    Object_22* object2 = pointer<Object_22>(s32(addressOf(integer)) * 48 + singleton2->field_4);
    const bool yes = object2->field_28 != 0 && object2->field_24 > 0.0f;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_PushBoolean(&luaObject, yes));
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C2970
EntityPose* LuaBinding_InsertFishSchool(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_InsertFishSchool_failed));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, integer);
    struct { LuaObject part; u8 rest[8]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_ReadVector3(&luaObject3, exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1)));
    exe::FishSchool_CreateFromDesc(integer, &luaObject3);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_ScoringSetConditionMessage), "auto_script", "LuaBinding_ScoringSetConditionMessage", GAME_MEMBER(LuaBinding_ScoringSetConditionMessage)},
    {EXE_ROW(fn::script::LuaBinding_ScoringGetPlayerShotDown), "auto_script", "LuaBinding_ScoringGetPlayerShotDown", GAME_MEMBER(LuaBinding_ScoringGetPlayerShotDown)},
    {EXE_ROW(fn::script::LuaBinding_Multi_GetPlayers), "auto_script", "LuaBinding_Multi_GetPlayers", GAME_MEMBER(LuaBinding_Multi_GetPlayers)},
    {EXE_ROW(fn::script::LuaBinding_GetCameraRelPosL), "auto_script", "LuaBinding_GetCameraRelPosL", GAME_MEMBER(LuaBinding_GetCameraRelPosL)},
    {EXE_ROW(fn::script::LuaBinding_GetInputOn), "auto_script", "LuaBinding_GetInputOn", GAME_MEMBER(LuaBinding_GetInputOn)},
    {EXE_ROW(fn::script::LuaBinding_InsertFishSchool), "auto_script", "LuaBinding_InsertFishSchool", GAME_MEMBER(LuaBinding_InsertFishSchool)},
};
const bool installed = install(rows);
}  // namespace
}
