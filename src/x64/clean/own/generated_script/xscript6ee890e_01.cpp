// xscript6ee890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6ee890e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6ee890e {
namespace {
// 6EE890
void MissionLuaVariantMap_DestroySubtree(MissionLuaVariantMap* self, Object_2* object) {
    if (object->field_31 == 0) {
        for (;;) {
            exe::MissionLuaVariantMap_DestroySubtree(self, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_C;
            exe::variant_destruct(&object2->field_10);
            object2->field_4.destroy();
            exe::free(object);
            if (child_0->field_31 != 0) break;
            object = child_0;
        }
    }
}

// 6EEAF0
MissionLuaVariant* MissionLuaVariant_InitializeHeader(MissionLuaVariant* self) {
    auto* allocateLinkRecord = exe::MissionLuaVariant_AllocateLinkRecord();
    self->field_4.address = addressOf(allocateLinkRecord);
    allocateLinkRecord->field_31 = 1;
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_8 = 0;
    return self;
}

// 6F4360
s32 CommandBuildingClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    String string{};
    string.length = 0;
    exe::StructureClass_ReadLuaFields(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const s32 integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_RepairTime), 200);
    self->field_180 = float(integerOrDefault);
    exe::LuaObject_Destruct(&luaObject3, integerOrDefault);
    auto* gameSingleton = g_E188A8.get();
    const bool yes = gameSingleton->field_1FE4 == 0;
    auto* orCreate = exe::GameSingleton_00e19a64_GetOrCreate(gameSingleton);
    const float x = !yes ? orCreate->field_48 : orCreate->field_4C;
    self->field_190 = x;
    const s32 integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_InferiorRepairTime), 200);
    const float x2 = float(integerOrDefault2);
    self->field_184 = x2;
    self->field_18C = x2;
    self->planeSpeed = x2;
    exe::LuaObject_Destruct(&luaObject3, integerOrDefault2);
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject3, kText_InferiorRepairTimeSingle);
    string.length = 1;
    const bool isNumber = exe::LuaObject_IsNumber(byName);
    const bool yes2 = isNumber && g_E188A8->field_1FE4 == 0;
    exe::LuaObject_Destruct(&luaObject3, isNumber);
    if (yes2) {
        self->field_184 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_InferiorRepairTimeSingle), 2e+02f);
        exe::LuaObject_Destruct(&luaObject3, 0);
    }
    const bool isNumber2 = exe::LuaObject_IsNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_AirFieldRepairTime));
    exe::LuaObject_Destruct(&luaObject3, isNumber2);
    if (isNumber2) {
        self->planeSpeed = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_AirFieldRepairTime));
        exe::LuaObject_Destruct(&luaObject3, 0);
    }
    const bool isNumber3 = exe::LuaObject_IsNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_ShipYardRepairTime));
    exe::LuaObject_Destruct(&luaObject3, isNumber3);
    if (isNumber3) {
        self->field_18C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_ShipYardRepairTime));
        exe::LuaObject_Destruct(&luaObject3, 0);
    }
    const s32 integerOrDefault3 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_CapturePostDamage), 1000);
    self->field_194 = float(integerOrDefault3);
    exe::LuaObject_Destruct(&luaObject3, integerOrDefault3);
    self->field_198 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_CameraDistance), 1.5e+02f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_19C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_MinCameraAngle), -3e+01f) / 3.6e+02f * 6.2831855f;
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_1A0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_MaxCameraAngle), 89.0f) / 3.6e+02f * 6.2831855f;
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_1A8 = 0;
    self->field_1A7 = 0;
    self->field_1A6 = 0;
    self->field_1A4 = 0;
    self->field_1A5 = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SubType);
    s32 isString = exe::LuaObject_IsString(&luaObject2);
    if (u8(isString) == 0) {
        self->field_1A6 = 1;
    }
    else {
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject2));
        isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_CB0);
        if (u8(isString) == 0) {
            isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_RadarStation);
            if (u8(isString) == 0) {
                isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_CB3);
                if (u8(isString) == 0) {
                    isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_CB2);
                    if (u8(isString) == 0) {
                        self->field_1A6 = 1;
                    }
                    else {
                        self->field_1A7 = 1;
                    }
                }
                else {
                    self->field_1A8 = 1;
                }
            }
            else {
                self->field_1A4 = 1;
            }
        }
        else {
            self->field_1A5 = 1;
        }
        string.destroy();
    }
    return exe::LuaObject_Destruct(&luaObject2, isString);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLuaVariantMap_DestroySubtree), "auto_script", "MissionLuaVariantMap_DestroySubtree", GAME_MEMBER(MissionLuaVariantMap_DestroySubtree)},
    {EXE_ROW(fn::script::BSP_MissionLuaVariant_InitializeHeader), "auto_script", "MissionLuaVariant_InitializeHeader", GAME_MEMBER(MissionLuaVariant_InitializeHeader)},
    {EXE_ROW(fn::script::CommandBuildingClass_ReadLuaFields), "auto_script", "CommandBuildingClass_ReadLuaFields", GAME_MEMBER(CommandBuildingClass_ReadLuaFields)},
};
extern "C" const x32::Fn k3a_006EE890 = GAME_MEMBER(MissionLuaVariantMap_DestroySubtree); extern "C" void k3_006EE890(x32::Cpu& c) { k3a_006EE890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006EEAF0 = GAME_MEMBER(MissionLuaVariant_InitializeHeader); extern "C" void k3_006EEAF0(x32::Cpu& c) { k3a_006EEAF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
