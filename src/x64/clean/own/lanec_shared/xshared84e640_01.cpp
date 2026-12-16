// xshared84e640_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared84e640_calls.h"

namespace game::xshared84e640 {
namespace {
// 84E640
bool function_84E640() {
    return true;
}

// 852200
bool ShipClass_DeriveTurnFieldsThunk(VehicleClass* self) {
    return exe::ShipClass_DeriveTurnFields(self);
}

// 852FB0
s32 function_852FB0() {
    return 13;
}

// 852FF0
s32 SubmarineUnit_GetNavigationGroupAtDepth(SubmarineUnit* self) {
    return exe::ShipClass_NavigationGroupAtDepth(self->shipClass_538, self->field_1268);
}

// 8559D0
s32 TorpedoProjectile_ForwardSlot198To194(TorpedoProjectile* self, float x1) {
    return callVirtual<s32>(self, 101 /* ExtrapolatePosition */, {x1});
}

// 8561E0
s32 function_8561E0() {
    return 1;
}

// 8561F0
u8 function_8561F0(TorpedoProjectile* self) {
    return self->field_148;
}

// 856200
void function_856200(u32) {

}

// 856210
void function_856210(u32) {

}

// 857780
Vector3* TorpedoProjectile_Activate(TorpedoProjectile* self) {
    auto* activate = exe::BombProjectile_Activate(self);
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, activate);
    const s32 value = addressOf(&self->field_48C);
    pointer<Vector3>(value)->field_0 = self->field_FC;
    OnGameStack<Object_6, 20> local_;
    Object_6& local = *local_.get();
    local.field_10 = value;
    pointer<Vector3>(value)->field_4 = self->field_100;
    pointer<Vector3>(value)->field_8 = self->field_104;
    local.field_10 = bitsOf(5e+04f);
    const s32 value2 = exe::Vector3_AllAbsLessThan(value, local.field_10);
    const bool yes = 1.7e+03f > std::fabs(self->field_48C.field_4);
    if (!(u8(value2) & yes)) exe::BombProjectile_Activate(self);
    const s32 value_354 = self->field_354;
    auto* p = &self->field_474;
    const float x = at<float>(pointer<u8>(bitsOf(self->field_310.field_4)), 228);
    *p = 0.5999994f;
    auto* p2 = &self->field_478;
    *p2 = 3.0000007f;
    self->field_470 = x * 0.5999994f;
    self->field_480 = 15.0f;
    self->field_484 = 15.0f;
    self->field_4A0 = 0;
    if (value_354 == 0) {
        const s32 value3 = at<s32>(pointer<u8>(bitsOf(self->field_310.field_0)), 32);
        const s32 value4 = addressOf(&self->field_310);
        local.field_10 = value4;
        local.field_10 = bitsOf(0.25f);
        call(u32(value3), value4, {local.field_10});
    }
    else {
        self->field_49C = 1;
    }
    auto* child_C0 = self->field_C0.get();
    LuaReader luaReader{};
    if (child_C0) {
        const s32 value_4 = child_C0->field_4;
        const s32 value5 = value_4 - 2;
        if (value_4 == 2) {
            self->field_47C = child_C0->field_8->field_124;
        }
        else if (value5 == 1) {
            exe::SEntity_GetSavedEntityLuaData(self, &local);
            exe::LuaReader_Construct_placed(&luaReader, &local);
            exe::LuaReader_EnterKey(&luaReader, 0, kText_torpedo);
            exe::LuaReader_ReadField(&luaReader, 0, kText_heading, 2, &self->field_46C);
            auto* p3 = &self->field_47C;
            exe::LuaReader_ReadField(&luaReader, 0, kText_swimdepth, 2, p3);
            exe::LuaReader_ReadField(&luaReader, 0, kText_accel, 2, &self->field_470);
            exe::LuaReader_ReadField(&luaReader, 0, kText_dragfront, 2, p);
            exe::LuaReader_ReadField(&luaReader, 0, kText_dragside, 2, p2);
            exe::LuaReader_ReadField(&luaReader, 0, kText_swimdepth, 2, p3);
            exe::LuaReader_ReadField(&luaReader, 0, kText_depthsmoothrate, 2, &self->field_480);
            exe::LuaReader_ReadField(&luaReader, 0, kText_waverate, 2, &self->field_484);
            exe::LuaReader_LeaveKeyThunk(&luaReader);
            exe::LuaReader_DestroyStackInstance(&luaReader);
        }
    }
    luaReader.field_18 = 15u;
    luaReader.field_14 = 0;
    luaReader.field_4 = 0;
    exe::CharacterString_AssignCounted(&luaReader, kText_bubor, 5);
    auto* namedPointGroup = exe::GameResource_LookupNamedPointGroup(at<s32>(pointer<u8>(bitsOf(self->field_310.field_4)), 168), &luaReader, 0);
    Object_8* free{};
    if (luaReader.field_18 < 16u) {
        free = namedPointGroup;
    }
    else {
        free = exe::free(at<s32>(&luaReader, 4));
    }
    luaReader.field_18 = 15u;
    luaReader.field_14 = 0;
    luaReader.field_4 = 0;
    if (namedPointGroup) {
        free = namedPointGroup->field_48.get();
        if (free) {
            Object_8* object = pointer<Object_8>((namedPointGroup->field_4C - s32(addressOf(free))) / 12);
            free = object;
            if (s32(addressOf(free)) > 0) {
                free = namedPointGroup->field_48.get();
                if (free) {
                    Object_8* object2 = pointer<Object_8>((namedPointGroup->field_4C - s32(addressOf(free))) / 12);
                    free = object2;
                }
                auto* child_48 = namedPointGroup->field_48.get();
                self->field_33C = child_48->field_0;
                self->field_340 = child_48->field_4;
                self->field_344 = child_48->field_8;
            }
        }
    }
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, free);
    auto* vector3 = &self->field_48C;
    vector3->field_0 = self->field_FC;
    vector3->field_4 = self->field_100;
    vector3->field_8 = self->field_104;
    vector3->field_0 = vector3->field_0;
    vector3->field_4 = vector3->field_4;
    vector3->field_8 = vector3->field_8;
    return vector3;
}

// 857D40
s32 TorpedoBoat_IsBodySpeedAbove3(TorpedoBoat* self) {
    if (!(callVirtualFloat(self, 14 /* GetBodyAxisSpeed */) > 3.0f)) return 0;
    return 1;
}

// 857D60
s32 TorpedoBoatClass_ReconCategory2() {
    return 2;
}

// 857D80
UnitVehicleBase* function_857D80(TorpedoBoat* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -36));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 857D90
UnitVehicleBase* function_857D90(TorpedoBoat* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -1836));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 857DA0
UnitVehicleBase* function_857DA0(TorpedoBoat* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -784));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 857DB0
UnitVehicleBase* function_857DB0(TorpedoBoat* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -16));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 857F40
s32 TorpedoBoatClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    exe::ShipClass_ReadLuaFields(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->isHeavyCruiser = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TurboTime), 1e+01f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_80C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TurboStrength), 3.0f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_810 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_TurboRechargingTime), 1e+01f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
    const s32 value_14 = shipTuningBlock->field_14;
    self->field_56C = value_14;
    self->field_568 = value_14;
    self->field_564 = value_14;
    self->field_560 = value_14;
    auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton));
    const s32 value_10 = shipTuningBlock2->field_10;
    self->field_570 = value_10;
    return value_10;
}

// 858170
void function_858170(u32) {

}

// 858180
void NoOpRet4(u32) {

}

// 858190
void unit_empty_one_a(u32) {

}

// 8581A0
void unit_empty_one_b(u32) {

}

// 8581B0
void NoOpRet8(u32, u32) {

}

// 8581C0
void unit_empty_two_a(u32, u32) {

}

// 8581D0
void unit_empty_one_c(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_84E640), "lanec_shared", "function_84E640", GAME_STDCALL(function_84E640)},
    {EXE_ROW(fn::shared::ShipClass_DeriveTurnFieldsThunk), "lanec_shared", "ShipClass_DeriveTurnFieldsThunk", GAME_MEMBER(ShipClass_DeriveTurnFieldsThunk)},
    {EXE_ROW(fn::shared::function_852FB0), "lanec_shared", "function_852FB0", GAME_STDCALL(function_852FB0)},
    {EXE_ROW(fn::shared::SubmarineUnit_GetNavigationGroupAtDepth), "lanec_shared", "SubmarineUnit_GetNavigationGroupAtDepth", GAME_MEMBER(SubmarineUnit_GetNavigationGroupAtDepth)},
    {EXE_ROW(fn::shared::TorpedoProjectile_ForwardSlot198To194), "lanec_shared", "TorpedoProjectile_ForwardSlot198To194", GAME_MEMBER(TorpedoProjectile_ForwardSlot198To194)},
    {EXE_ROW(fn::shared::function_8561E0), "lanec_shared", "function_8561E0", GAME_STDCALL(function_8561E0)},
    {EXE_ROW(fn::shared::function_8561F0), "lanec_shared", "function_8561F0", GAME_MEMBER(function_8561F0)},
    {EXE_ROW(fn::shared::function_856200), "lanec_shared", "function_856200", GAME_STDCALL(function_856200)},
    {EXE_ROW(fn::shared::function_856210), "lanec_shared", "function_856210", GAME_STDCALL(function_856210)},
    {EXE_ROW(fn::shared::TorpedoProjectile_Activate), "lanec_shared", "TorpedoProjectile_Activate", GAME_MEMBER(TorpedoProjectile_Activate)},
    {EXE_ROW(fn::shared::TorpedoBoat_IsBodySpeedAbove3), "lanec_shared", "TorpedoBoat_IsBodySpeedAbove3", GAME_MEMBER(TorpedoBoat_IsBodySpeedAbove3)},
    {EXE_ROW(fn::shared::TorpedoBoatClass_ReconCategory2), "lanec_shared", "TorpedoBoatClass_ReconCategory2", GAME_STDCALL(TorpedoBoatClass_ReconCategory2)},
    {EXE_ROW(fn::shared::function_857D80), "lanec_shared", "function_857D80", GAME_MEMBER(function_857D80)},
    {EXE_ROW(fn::shared::function_857D90), "lanec_shared", "function_857D90", GAME_MEMBER(function_857D90)},
    {EXE_ROW(fn::shared::function_857DA0), "lanec_shared", "function_857DA0", GAME_MEMBER(function_857DA0)},
    {EXE_ROW(fn::shared::function_857DB0), "lanec_shared", "function_857DB0", GAME_MEMBER(function_857DB0)},
    {EXE_ROW(fn::shared::TorpedoBoatClass_ReadLuaFields), "lanec_shared", "TorpedoBoatClass_ReadLuaFields", GAME_MEMBER(TorpedoBoatClass_ReadLuaFields)},
    {EXE_ROW(fn::shared::function_858170), "lanec_shared", "function_858170", GAME_STDCALL(function_858170)},
    {EXE_ROW(fn::shared::NoOpRet4), "lanec_shared", "NoOpRet4", GAME_STDCALL(NoOpRet4)},
    {EXE_ROW(fn::shared::unit_empty_one_a), "lanec_shared", "unit_empty_one_a", GAME_STDCALL(unit_empty_one_a)},
    {EXE_ROW(fn::shared::unit_empty_one_b), "lanec_shared", "unit_empty_one_b", GAME_STDCALL(unit_empty_one_b)},
    {EXE_ROW(fn::shared::NoOpRet8), "lanec_shared", "NoOpRet8", GAME_STDCALL(NoOpRet8)},
    {EXE_ROW(fn::shared::unit_empty_two_a), "lanec_shared", "unit_empty_two_a", GAME_STDCALL(unit_empty_two_a)},
    {EXE_ROW(fn::shared::unit_empty_one_c), "lanec_shared", "unit_empty_one_c", GAME_STDCALL(unit_empty_one_c)},
};
const bool installed = install(rows);
}  // namespace
}
