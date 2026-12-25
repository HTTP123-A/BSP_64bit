#include "own/planes/squadron_record.h"
#include "own/script/dead_unit.h"
// xscript7aaf50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript7aaf50e_calls.h"

namespace game::xscript7aaf50e {
namespace {
// 7AAF50
void LuaObject_GetFloatField(LuaObject* self, float* to, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char* to2) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    *to = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject, self));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, 0));
}

// 7AC780
void MParatrooperClass_ReadLuaFields(ParatrooperClass* self, LuaObject* host) {
    exe::BombClass_ReadLuaFields(self, host);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_GetFloatField_placed(kText_SlowFactorClosed, &self->field_DC, &luaObject);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_GetFloatField_placed(kText_SlowFactorOpened, &self->field_E0, &luaObject);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_GetFloatField_placed_7AAED0(kText_OpenDuration, &self->field_E4, &luaObject);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_ReadNumberField_placed(kText_CloseDuration, &self->field_E8, &luaObject);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_GetFloatField_placed_7AAF50(kText_CaptureDuration, &self->field_F8, &luaObject);
    String string{};
    LuaObject luaObject2{};
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(host, &luaObject2, kText_SoldierClass)));
    self->field_EC = exe::SoldierClass_GetOrLoad(&string);
    auto* characters = string.characters.get();
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, characters);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_ReadStringField_placed(kText_SoldierAnim, &self->field_F0, &luaObject);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_GetFloatField_placed_7AAFD0(kText_Damage, &self->field_FC, &luaObject);
    exe::LuaObject_CopyConstruct(&luaObject, host);
    exe::LuaObject_GetFloatField_placed_7AAED0(kText_CapturePower, &self->field_D8, &luaObject);
}

// 7F4580
// to polish: block left with break, long
s32 PlaneSquadron_AttachLuaSelfAndSpawnPlanes(PlaneSquadron* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    const s32 scene = self->scene;
    const s32 value_4 = pointer<VehicleClass>(scene)->field_4;
    const s32 value = value_4 - 1;
    OnGameStack<VehicleClass, 20> vehicleClass_;
    VehicleClass& vehicleClass = *vehicleClass_.get();
    Object_7 local{};
    Object_7 local2{};
    struct { LuaReader part; u8 rest[4]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    if (value_4 != 1) {
        const s32 value2 = value - 1;
        if (value == 1) {
            auto* scenePropertyBag_8 = pointer<VehicleClass>(scene)->scenePropertyBag_8.get();
            self->field_35C = exe::VehicleClass_GetOrCreateThunk(scenePropertyBag_8->field_110);
            vehicleClass.field_C = bitsOf(scenePropertyBag_8->field_11C);
            exe::PlaneSquadron_SelectAvoidZoneLayers(self, vehicleClass.field_C, 0);
            const s32 value_120 = scenePropertyBag_8->field_120;
            self->field_364 = value_120;
            return value_120;
        }
        if (value2 != 1) return scene;
        local2.field_0 = addressOf(&vehicleClass);
        exe::SEntity_GetSavedEntityLuaData(self, &vehicleClass);
        exe::LuaReader_Construct_placed(&luaReader, &vehicleClass);
        exe::LuaReader_EnterKey(&luaReader, 0, kText_planeSquadron);
        exe::LuaReader_ReadField(&luaReader, 0, kText_classIndex, 1, &local);
        self->field_35C = exe::VehicleClass_GetOrCreateThunk(local.field_0);
        exe::LuaReader_ReadField(&luaReader, 0, kText_climbAngleTangent, 2, &local2);
        vehicleClass.field_C = local2.field_0;
        exe::PlaneSquadron_SelectAvoidZoneLayers(self, vehicleClass.field_C, 0);
        exe::LuaReader_LeaveKeyThunk(&luaReader);
        return exe::LuaReader_DestroyStackInstance(&luaReader);
    }
    auto* find = exe::ScenePropertyBag_Find(pointer<VehicleClass>(scene)->scenePropertyBag_8, kText_Type);
    ScenePropertyBag* scenePropertyBag = pointer<ScenePropertyBag>(at<s32>(pointer<u8>(self->scene), 8));
    const s32 value_C = find->field_C;
    local.field_4 = 3;
    if (exe::ScenePropertyBag_Find(scenePropertyBag, kText_WingCount)) {
        auto* find2 = exe::ScenePropertyBag_Find(at<s32>(pointer<u8>(self->scene), 8), kText_WingCount);
        const s32 value_C2 = find2->field_C;
        local.field_4 = 1;
        if (value_C2 >= 1) local.field_4 = value_C2;
        if (value_C2 > game::planes::kMostInFormation) {                  // memreview: SpawnNew, GenerateObject, LaunchSquadron, a preset or a scene may ask for more
            x32::glog("a squadron of %d planes is asked for, it gets %d", value_C2, game::planes::kMostInFormation);
            local.field_4 = game::planes::kMostInFormation;
        }
    }
    const s32 value_42 = local.field_4;
    auto* squadron = as<game::planes::Squadron>(self);
    game::planes::setInitialSize(squadron, value_42);
    self->field_35C = exe::VehicleClass_GetOrCreateThunk(value_C);
    auto* find3 = exe::ScenePropertyBag_Find(at<s32>(pointer<u8>(self->scene), 8), kText_PlaneParentID);
    s32 resolve{};
    if (find3 && find3->field_4 == 0) {
        resolve = exe::EntityHandleTable_Resolve(find3->field_C);
    }
    else {
        resolve = 0;
    }
    auto* find4 = exe::ScenePropertyBag_Find(at<s32>(pointer<u8>(self->scene), 8), kText_Behaviour);
    if (find4 && find4->field_4 == 0) self->field_364 = find4->field_C;
    s32 orCreateThunk = exe::VehicleClass_GetOrCreateThunk(value_C);
    local2.field_0 = orCreateThunk;
    local.field_0 = 0;
    if (value_42 <= 0 || ::script::gone(pointer<void>(orCreateThunk), "squadron", "its Type is no class")) return orCreateThunk;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    struct { LandConvoy part; u8 rest[4]; } landConvoy_{};
    LandConvoy& landConvoy = landConvoy_.part;
    String string5{};
    String* string6{};
    s32 value3{};
    s32 value4{};
    char* characters{};
    SizedStoragePool* singleton{};
    s32 value_43{};
    char* characters2{};
    String* concat{};
    char* characters3{};
    s32 value5{};
    String* buildMemberName{};
    String* string7{};
    char* characters4{};
    String* concat2{};
    char* characters5{};
    for (;;) {
        auto* result = callVirtual<Object_12*>(pointer<void>(orCreateThunk), 10, {0});
        if (resolve == 0) {
            callVirtual(result, 38, {0, self->descriptor, &self->localPose});
        }
        else {
            const s32 descriptor = self->descriptor;
            luaReader.field_14 = 1.0f;
            luaReader.field_18 = 0.0f;
            luaReader.field_1C = 0.0f;
            luaReader.field_20 = 0.0f;
            luaReader.field_24 = 0.0f;
            luaReader.field_28 = 1.0f;
            luaReader.field_2C = 0.0f;
            luaReader.field_30 = 0.0f;
            luaReader.field_34 = 0.0f;
            luaReader.field_38 = 0.0f;
            luaReader.field_3C = 1.0f;
            luaReader.field_40 = 0.0f;
            luaReader.field_44 = 0.0f;
            luaReader.field_48 = 0.0f;
            luaReader.field_4C = 0.0f;
            luaReader.field_50 = 1.0f;
            callVirtual(result, 38, {resolve, descriptor, &luaReader.field_14});
        }
        auto* allocate2 = as<BSP>(allocate(12u));
        luaReader.bsp_54.address = addressOf(allocate2);
        s32 spawnDescriptorCopy{};
        if (!allocate2) {
            spawnDescriptorCopy = 0;
        }
        else {
            spawnDescriptorCopy = exe::SpawnDescriptorCopy(allocate2, self->scene);
        }
        do {
            value_43 = local.field_4;
            result->field_C0 = spawnDescriptorCopy;
            if (value_43 == 1) {
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CF100C));
                concat = exe::NativeString_Concat(&self->name, &string5, &string2);
                characters3 = concat->characters.get();
                if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_F87445);
                string7 = &result->field_154;
                if (!characters3) {
                    value4 = 0;
                }
                else {
                    value4 = s32(std::strlen(as<char>(characters3)));
                }
                exe::NativeString_Resize(string7, value4, 0);
                characters2 = string7->characters.get();
                if (characters2) std::memcpy(characters2, characters3, u32(string7->length));
                string5.destroy();
                characters = string2.characters.get();
                if (!characters) break;
                vehicleClass.field_10 = 1;
                value3 = string2.length + 1;
                vehicleClass.field_C = value3;
            }
            else {
                exe::NativeString_Assign(&string, kText_x);
                buildMemberName = exe::LandConvoy_BuildMemberName(&landConvoy, local.field_0 + 1);
                concat2 = exe::NativeString_Concat(exe::NativeString_Concat(&self->name, &string4, &string), &string3, buildMemberName);
                characters5 = concat2->characters.get();
                if (!characters5) characters5 = pointer<char>(game::exe::var::data::data_F87445);
                string6 = &result->field_154;
                if (!characters5) {
                    value5 = 0;
                }
                else {
                    value5 = s32(std::strlen(as<char>(characters5)));
                }
                exe::NativeString_Resize(string6, value5, 0);
                characters4 = string6->characters.get();
                if (characters4) std::memcpy(characters4, characters5, u32(string6->length));
                string3.destroy();
                string4.destroy();
                as<String>(&landConvoy)->destroy();
                characters = string.characters.get();
                if (!characters) break;
                vehicleClass.field_10 = 1;
                vehicleClass.field_C = string.length + 1;
            }
            singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, vehicleClass.field_C, vehicleClass.field_10);
        } while (false);
        result->field_9D8 = game::planes::rosterOf(squadron).count;
        result->planeSquadron_9D4.address = addressOf(self);
        game::planes::appendMember(squadron, as<game::planes::Plane>(result));
        const s32 value_0 = local.field_0;
        const s32 value6 = value_0 + 1;
        const s32 value_44 = local.field_4;
        self->field_3EC = 1;
        local.field_0 = value6;
        if (value6 >= value_44) return value6;
        orCreateThunk = local2.field_0;
    }
}

// 7FFC00
char* RaceRecord_ReadLua(RaceRecord* self, LuaObject* luaObject) {
    LuaObject luaObject3{};
    const s32 string = exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_Name));
    auto* string2 = &self->field_8;
    s32 value{};
    if (string == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(string))));
    }
    exe::NativeString_Resize(string2, value, 0);
    auto* characters = string2->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string), u32(string2->length)));
    exe::LuaObject_Destruct(&luaObject3, characters);
    LuaObject luaObject2{};
    exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Color);
    self->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject2, &luaObject3, 1));
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject2, &luaObject3, 2));
    exe::LuaObject_Destruct(&luaObject3, 0);
    LuaObject luaObject4{};
    self->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject2, &luaObject4, 3));
    auto* destruct = exe::LuaObject_Destruct(&luaObject4, 0);
    self->field_1C = 1.0f;
    return exe::LuaObject_Destruct(&luaObject2, destruct);
}

// 8082A0
// to polish: 14 places without a name, block left with break, long
void SensorClassTable_LoadFromLua(SensorClassTable* self, LuaObject* luaObject) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = addressOf(self);
    if (exe::LuaObject_IsTable(luaObject)) {
        struct { Object_18 part; u8 rest[16]; } local_{};
        Object_18& local = local_.part;
        exe::LuaObject_GetByName(luaObject, &local.field_8C, kText_Details);
        char* isTable = pointer<char>(exe::LuaObject_IsTable(&local.field_8C));
        String string{};
        LuaObject luaObject2{};
        LuaObject luaObject3{};
        if (u8(addressOf(isTable)) != 0) {
            exe::LuaObject_Construct(&local.field_78);
            exe::LuaObject_Construct(&local.field_50);
            exe::LuaObject_IterateFirst(&local.field_8C, &local.field_78, &local.field_50);
            char* isUnbound = pointer<char>(exe::LuaObject_IsUnbound(&local.field_78));
            char* integerOrDefault{};
            char* isUnbound2{};
            float words{};
            char* isUnbound3{};
            char* child_4{};
            SensorGuiRangeList* sensorGuiRangeList{};
            LuaObject* luaObject4{};
            s32 value{};
            char* destruct{};
            char* integer{};
            bool leave{};
            char* characters{};
            s32 string3{};
            char* integer2{};
            s32 value2{};
            s32 value3{};
            Object_19* float4{};
            s32 value4{};
            s32 value_4{};
            char* child_8{};
            SizedStoragePool* singleton{};
            s32 value_8{};
            char* p{};
            SensorEntryList* sensorEntryList{};
            char* child_C{};
            float x{};
            s32 value5{};
            while (u8(addressOf(isUnbound)) == 0) {
                const s32 string4 = exe::LuaObject_GetString(&local.field_78);
                string.construct(pointer<char>(string4));
                auto* characters2 = string.characters.get();
                do {
                    if (characters2) {
                        if (exe::stricmp(characters2, kText_ObserverAir) == 0) {
                            value2 = 0;
                            break;
                        }
                        if (exe::stricmp(characters2, kText_ObserverSurface) == 0) {
                            value2 = 1;
                            break;
                        }
                    }
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_ObserverPeriscopeIn)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_ObserverPeriscopeOut)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_ObserverUnderwater)) {
                                if (exe::NativeString_EqualsCStringInsensitive(&string, kText_ObserverDeepUnderwater)) value2 = 5;
                            }
                            else {
                                value2 = 4;
                            }
                        }
                        else {
                            value2 = 3;
                        }
                    }
                    else {
                        value2 = 2;
                    }
                } while (false);
                exe::LuaObject_Construct(&local.field_A0);
                exe::LuaObject_Construct(&luaObject2);
                exe::LuaObject_IterateFirst(&local.field_50, &local.field_A0, &luaObject2);
                char* isUnbound4 = pointer<char>(exe::LuaObject_IsUnbound(&local.field_A0));
                if (u8(addressOf(isUnbound4)) == 0) {
                    do {
                        string3 = exe::LuaObject_GetString(&local.field_A0);
                        string2.construct(pointer<char>(string3));
                        characters = string2.characters.get();
                        leave = false;
                        do {
                            if (characters) {
                                if (exe::stricmp(characters, kText_SubjectAir) == 0) {
                                    value3 = 0;
                                    break;
                                }
                                if (exe::stricmp(characters, kText_SubjectSurface) == 0) {
                                    value3 = 1;
                                    break;
                                }
                                if (exe::stricmp(characters, kText_SubjectPeriscopeIn) == 0) {
                                    value3 = 2;
                                    break;
                                }
                                if (exe::stricmp(characters, kText_SubjectPeriscopeOut) == 0) {
                                    value3 = 3;
                                    break;
                                }
                            }
                            if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_SubjectUnderwater)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_SubjectDeepUnderwater)) {
                                    if (exe::NativeString_EqualsCStringInsensitive(&string2, kText_GUIRange)) {
                                        exe::LuaObject_Construct(&local.field_C8);
                                        exe::LuaObject_Construct(&local.field_64);
                                        exe::LuaObject_IterateFirst(&luaObject2, &local.field_C8, &local.field_64);
                                        isUnbound2 = pointer<char>(exe::LuaObject_IsUnbound(&local.field_C8));
                                        if (u8(addressOf(isUnbound2)) == 0) {
                                            sensorGuiRangeList = pointer<SensorGuiRangeList>(value2 * 96 + at<s32>(&string2, 8) + 92);
                                            do {
                                                local.field_0.address = 0;
                                                at<s32>(&local, 4) = 0;
                                                local.field_8 = 0.0f;
                                                local.field_C = 0.0f;
                                                local.field_10 = 0;
                                                local.field_14 = 0;
                                                local.field_18 = 0;
                                                local.field_1C.address = 0;
                                                local.field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&local.field_64, &luaObject3, kText_Range));
                                                exe::LuaObject_Destruct(&luaObject3, 0);
                                                float4 = exe::LuaObject_GetFloat4(exe::LuaObject_GetByName(&local.field_64, &luaObject3, kText_Color), &local.field_104);
                                                value_4 = float4->field_4;
                                                local.field_10 = float4->field_0;
                                                value_8 = float4->field_8;
                                                child_C = float4->field_C.get();
                                                local.field_14 = value_4;
                                                local.field_18 = value_8;
                                                local.field_1C.address = addressOf(child_C);
                                                exe::LuaObject_Destruct(&luaObject3, child_C);
                                                exe::LuaObject_GetByName(&local.field_64, &local.field_20, kText_Angle);
                                                if (!exe::LuaObject_IsNil(&local.field_20)) {
                                                    local.field_C = exe::LuaObject_GetNumber(&local.field_20);
                                                    local.field_4 = 1;
                                                }
                                                else {
                                                    local.field_C = 0.0f;
                                                    local.field_4 = 0;
                                                }
                                                integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&local.field_64, &luaObject3, kText_RawType));
                                                local.field_0.address = addressOf(integer);
                                                exe::LuaObject_Destruct(&luaObject3, integer);
                                                exe::LuaObject_Destruct(&local.field_20, exe::SensorGuiRangeList_PushBack(sensorGuiRangeList, &local));
                                                exe::LuaObject_IterateNext(&luaObject2, &local.field_C8, &local.field_64);
                                                isUnbound2 = pointer<char>(exe::LuaObject_IsUnbound(&local.field_C8));
                                            } while (u8(addressOf(isUnbound2)) == 0);
                                        }
                                        destruct = exe::LuaObject_Destruct(&local.field_64, isUnbound2);
                                        luaObject4 = &local.field_C8;
                                        leave = true;
                                        break;
                                    }
                                }
                                else {
                                    value3 = 5;
                                }
                            }
                            else {
                                value3 = 4;
                            }
                        } while (false);
                        if (!leave) {
                            exe::LuaObject_Construct(&local.field_B4);
                            exe::LuaObject_Construct(&local.field_3C);
                            exe::LuaObject_IterateFirst(&luaObject2, &local.field_B4, &local.field_3C);
                            isUnbound3 = pointer<char>(exe::LuaObject_IsUnbound(&local.field_B4));
                            if (u8(addressOf(isUnbound3)) == 0) {
                                sensorEntryList = pointer<SensorEntryList>(at<s32>(&string2, 8) + (value3 + value2 * 8) * 12 + 8);
                                do {
                                    local.field_20.words = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&local.field_3C, &luaObject3, kText_Dist)));
                                    words = floatOf(local.field_20.words);
                                    local.field_20.kind = bitsOf(words * words);
                                    exe::LuaObject_Destruct(&luaObject3, 0);
                                    local.field_20.index = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&local.field_3C, &luaObject3, kText_Gain)) * 0.5f);
                                    exe::LuaObject_Destruct(&luaObject3, 0);
                                    integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&local.field_3C, &luaObject3, kText_MaxLevel), 2);
                                    if (!integerOrDefault) {
                                        x = 0.0f;
                                    }
                                    else {
                                        p = integerOrDefault - 1;
                                        if (integerOrDefault == pointer<char>(0x1)) {
                                            x = 0.25f;
                                            integerOrDefault = p;
                                        }
                                        else {
                                            x = 1.0f;
                                            integerOrDefault = p;
                                        }
                                    }
                                    local.field_20.accuracy20percentRange = bitsOf(x);
                                    exe::LuaObject_Destruct(&luaObject3, integerOrDefault);
                                    exe::LuaObject_GetByName(&local.field_3C, &local.field_DC, kText_Angle);
                                    if (!exe::LuaObject_IsNil(&local.field_DC)) {
                                        local.field_34 = exe::LuaObject_GetNumber(&local.field_DC);
                                        local.field_38 = 1;
                                    }
                                    else {
                                        local.field_34 = 0.0f;
                                        local.field_38 = 0;
                                    }
                                    integer2 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&local.field_3C, &local.field_F0, kText_RawType));
                                    local.field_20.tracked.address = addressOf(integer2);
                                    exe::LuaObject_Destruct(&local.field_F0, integer2);
                                    child_8 = sensorEntryList->field_8.get();
                                    if (sensorEntryList->field_4.get() == child_8) {
                                        value5 = s32(addressOf(child_8)) * 2;
                                        if (value5 <= 1) value5 = 1;
                                        exe::SensorEntryList_Reserve(sensorEntryList, value5);
                                    }
                                    child_4 = sensorEntryList->field_4.get();
                                    value = sensorEntryList->field_0 + s32(addressOf(child_4)) * 28;
                                    if (value != 0) {
                                        std::memcpy(pointer<void>(value), &local.field_20, 28u);
                                        characters = string2.characters.get();
                                    }
                                    sensorEntryList->field_4.address = addressOf(sensorEntryList->field_4.get() + 1);
                                    exe::LuaObject_Destruct(&local.field_DC, child_4);
                                    exe::LuaObject_IterateNext(&luaObject2, &local.field_B4, &local.field_3C);
                                    isUnbound3 = pointer<char>(exe::LuaObject_IsUnbound(&local.field_B4));
                                } while (u8(addressOf(isUnbound3)) == 0);
                            }
                            destruct = exe::LuaObject_Destruct(&local.field_3C, isUnbound3);
                            luaObject4 = &local.field_B4;
                        }
                        exe::LuaObject_Destruct(luaObject4, destruct);
                        if (characters) {
                            value4 = string2.length + 1;
                            singleton = exe::SizedStoragePool_GetSingleton(0);
                            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value4, 1);
                        }
                        exe::LuaObject_IterateNext(&local.field_50, &local.field_A0, &luaObject2);
                        isUnbound4 = pointer<char>(exe::LuaObject_IsUnbound(&local.field_A0));
                    } while (u8(addressOf(isUnbound4)) == 0);
                    characters2 = string.characters.get();
                }
                exe::LuaObject_Destruct(&local.field_A0, exe::LuaObject_Destruct(&luaObject2, isUnbound4));
                if (characters2) {
                    const s32 value6 = string.length + 1;
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value6, 1);
                }
                exe::LuaObject_IterateNext(&local.field_8C, &local.field_78, &local.field_50);
                isUnbound = pointer<char>(exe::LuaObject_IsUnbound(&local.field_78));
            }
            isTable = exe::LuaObject_Destruct(&local.field_78, exe::LuaObject_Destruct(&local.field_50, isUnbound));
        }
        exe::LuaObject_Destruct(&local.field_8C, isTable);
    }
}

// 809CB0
char* RocketClass_ReadLuaFields(RocketClass* self, LuaObject* luaObject) {
    exe::BombClass_ReadLuaFields(self, luaObject);
    LuaObject luaObject2{};
    self->field_D8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_VMax));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_DC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Acceleration));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_E0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_IgnitionDelay), 0);
    exe::LuaObject_Destruct(&luaObject2, 0);
    LuaObject luaObject3{};
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_AntiAir), 0);
    self->field_E4 = booleanOrDefault;
    return exe::LuaObject_Destruct(&luaObject3, booleanOrDefault);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaObject_GetFloatField_007aaf50), "auto_script", "LuaObject_GetFloatField", GAME_REGISTERS(LuaObject_GetFloatField)},
    {EXE_ROW(fn::script::MParatrooperClass_ReadLuaFields), "auto_script", "MParatrooperClass_ReadLuaFields", GAME_MEMBER(MParatrooperClass_ReadLuaFields)},
    {EXE_ROW(fn::script::PlaneSquadron_AttachLuaSelfAndSpawnPlanes), "auto_script", "PlaneSquadron_AttachLuaSelfAndSpawnPlanes", GAME_MEMBER(PlaneSquadron_AttachLuaSelfAndSpawnPlanes)},
    {EXE_ROW(fn::script::RaceRecord_ReadLua), "auto_script", "RaceRecord_ReadLua", GAME_MEMBER(RaceRecord_ReadLua)},
    {EXE_ROW(fn::script::SensorClassTable_LoadFromLua), "auto_script", "SensorClassTable_LoadFromLua", GAME_MEMBER(SensorClassTable_LoadFromLua)},
    {EXE_ROW(fn::script::RocketClass_ReadLuaFields), "auto_script", "RocketClass_ReadLuaFields", GAME_MEMBER(RocketClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
