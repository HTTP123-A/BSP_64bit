// xshared952950_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared952950_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared952950 {
namespace {
// 952950
Matrix* matrix_scale(Matrix* self, float x1, float x2, float x3) {
    Object_2 local{};
    local.field_0 = x1;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = x2;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_28 = x3;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(self, &local);
    return self;
}

// 953030
PlaneUnitInstance* function_953030(PlaneTorpedoBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 953040
PlaneUnitInstance* function_953040(PlaneTorpedoBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 953050
PlaneUnitInstance* function_953050(PlaneTorpedoBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 953060
PlaneUnitInstance* function_953060(PlaneDiveBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 953070
PlaneUnitInstance* function_953070(PlaneDiveBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 953080
PlaneUnitInstance* function_953080(PlaneTorpedoBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 953090
PlaneUnitInstance* function_953090(PlaneDiveBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 9530A0
PlaneUnitInstance* function_9530A0(PlaneKamikazeUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 9530B0
PlaneUnitInstance* function_9530B0(PlaneKamikazeUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 9530C0
PlaneUnitInstance* function_9530C0(PlaneKamikazeUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 9530D0
PlaneUnitInstance* function_9530D0(PlaneDiveBomberUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 9530E0
PlaneUnitInstance* function_9530E0(PlaneKamikazeUnit* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 9533E0
SessionScalar98Message7D* function_9533E0(SessionScalar98Message7D* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 953400
Unit* function_953400(Unit* self, u32 arg1) {
    part<s32>(self->vtable, 0) = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 953700
s32 function_953700() {
    return 21;
}

// 953710
s32 function_953710() {
    return 11;
}

// 953790
s32 function_953790() {
    return 22;
}

// 9537A0
s32 function_9537A0() {
    return 11;
}

// 956EE0
void Plane_SetGunFireEffect(DummyTargetVehicle* self, Object_12* object) {
    PointEffect pointEffect{};
    pointEffect.field_0.address = addressOf(object);
    if (part<u8>(pointEffect.field_0, 0) == 0) {
        auto* pointEffect_0 = self->field_670.pointEffect_0.get();
        auto* effectReference = &self->field_670;
        if (pointEffect_0) {
            exe::PointEffect_StopChildren(pointEffect_0);
            pointEffect_0->field_9 = 1;
            exe::EffectReference_AdoptWithoutRetain(effectReference, 0);
        }
    }
    else {
        auto* child_538 = self->field_538.get();
        if (child_538->dummyTargetVehicle_EC) {
            auto* effectReference2 = &self->field_670;
            if (!self->field_670.pointEffect_0) {
                const s32 value_4A4 = self->field_4A4;
                Object_12 local{};
                local.field_10 = 0;
                local.field_C = 0;
                local.field_8 = 1;
                Object_13 local2{};
                local.field_4.address = addressOf(&local2);
                local.table = addressOf(self);
                local2.field_0 = 1.0f;
                local2.field_4 = 0.0f;
                local2.field_8 = 0.0f;
                local2.field_C = 0.0f;
                local2.field_10 = 0.0f;
                local2.field_14 = 1.0f;
                local2.field_18 = 0.0f;
                local2.field_1C = 0.0f;
                local2.field_20 = 0.0f;
                local2.field_24 = 0.0f;
                local2.field_28 = 1.0f;
                local2.field_2C = 0.0f;
                local2.field_30 = 0.0f;
                local2.field_34 = 0.0f;
                local2.field_38 = 0.0f;
                local2.field_3C = 1.0f;
                pointEffect.field_0.address = addressOf(&local);
                local.table = 0u;
                auto* dummyTargetVehicle_EC = child_538->dummyTargetVehicle_EC.get();
                if (dummyTargetVehicle_EC) {
                    local.table = addressOf(dummyTargetVehicle_EC);
                    hold(dummyTargetVehicle_EC);
                }
                exe::RetainedReference_Assign(effectReference2, exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local.table, local.field_4, local.field_8, local.field_C, local.field_10));
                auto* child_0 = pointEffect.field_0.get();
                if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
            }
        }
    }
}

// 957080
void thunk_BSP_GunCategoryList_Clear(GunCategoryList* self) {
    exe::GunCategoryList_Clear(self);
}

// 95CF80
// to polish: 12 places without a name
Object_17* ammo_record_assign(Object_17* self, Object_19* object) {
    const s32 global_CE221C = g_CE221C;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    auto* child_C = object->field_C.get();
    auto* child_C2 = self->field_C.get();
    if (child_C2 != child_C) {
        self->field_C.address = addressOf(child_C);
        if (child_C) call(u32(global_CE221C), 0, {advance(child_C, 4)});
        if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_C2, 4)}) == 0) callVirtual(child_C2, 0);
    }
    auto* child_10 = object->field_10.get();
    auto* child_102 = self->field_10.get();
    if (child_102 != child_10) {
        self->field_10.address = addressOf(child_10);
        if (child_10) call(u32(global_CE221C), 0, {advance(child_10, 4)});
        if (child_102 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_102, 4)}) == 0) callVirtual(child_102, 0);
    }
    auto* child_14 = object->field_14.get();
    auto* child_142 = self->field_14.get();
    if (child_142 != child_14) {
        self->field_14.address = addressOf(child_14);
        if (child_14) call(u32(global_CE221C), 0, {advance(child_14, 4)});
        if (child_142 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_142, 4)}) == 0) callVirtual(child_142, 0);
    }
    auto* child_18 = object->field_18.get();
    auto* child_182 = self->field_18.get();
    if (child_182 != child_18) {
        self->field_18.address = addressOf(child_18);
        if (child_18) call(u32(global_CE221C), 0, {advance(child_18, 4)});
        if (child_182 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_182, 4)}) == 0) callVirtual(child_182, 0);
    }
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    auto* weapon_34 = object->weapon_34.get();
    auto* weapon_342 = self->weapon_34.get();
    if (weapon_342 != weapon_34) {
        self->weapon_34.address = addressOf(weapon_34);
        if (weapon_34) call(u32(global_CE221C), 0, {advance(weapon_34, 4)});
        if (weapon_342 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(weapon_342, 4)}) == 0) callVirtual(weapon_342, 0);
    }
    auto* child_38 = object->field_38.get();
    auto* child_382 = self->field_38.get();
    if (child_382 != child_38) {
        self->field_38.address = addressOf(child_38);
        if (child_38) call(u32(global_CE221C), 0, {advance(child_38, 4)});
        if (child_382 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_382, 4)}) == 0) callVirtual(child_382, 0);
    }
    auto* object2 = &object->field_3C;
    auto* object3 = &self->field_3C;
    if (object3 != object2) {
        auto* child_4 = object3->field_4.get();
        u32 local[2]{};
        exe::function_441E50(object3, local, object3, *child_4, object3, child_4);
        exe::function_440D90(object3, object2);
    }
    return self;
}

// 95EB40
// to polish: block left with break, long
float Unit_RateExpectedWeaponDamage(Unit* self, Object_26* host) {
    host->field_28 = float(0.0);
    host->field_2C = float(0.0);
    host->field_30 = float(0.0);
    host->field_34 = float(0.0);
    const double longestRange = self->longestRange;
    const double value_0 = host->field_0;
    Object_30 local4{};
    local4.unit_4.address = addressOf(self);
    if (value_0 >= longestRange) return float(0.0);
    exe::Math_WrapAngleInPlace_Provisional(&host->field_14);
    s32 value = 0;
    double value2 = 0.0;
    double value3 = 0.0;
    double value4 = 0.0;
    double value5 = 0.0;
    double value6 = 0.0;
    Math math{};
    struct { Object_28 part; u8 rest[4]; } local_{};
    Object_28& local = local_.part;
    Object_29 local2{};
    Object_29 local3{};
    Object_31* singleton{};
    float x{};
    double minFloatByRef{};
    double value7{};
    double value_2C{};
    double value8{};
    s32 value_8{};
    double value9{};
    Weapon* weapon_34{};
    double value_02{};
    double value10{};
    double value11{};
    s32 value12{};
    float x_398{};
    Object_31* singleton2{};
    s32 barrelCount{};
    Math* math2{};
    Gun* gun{};
    double minFloatByRef2{};
    Object_9* object{};
    double value13{};
    double value14{};
    double value15{};
    double value16{};
    Object_17* child_74{};
    double value_03{};
    do {
        do {
            value12 = value * 3;
            object = as<Object_9>(advance(self, value12 * 4));
            if (at<s32>(self, value12 * 4 + 916) != 0 && !(host->field_0 > at<float>(self, value * 4 + 1072))) {
                if (value == 1) {
                    if (host->field_3C == 0) break;
                }
                else if (((value != 2 && value != 3 && value != 4 && value != 6) || host->field_3D == 0) && ((value != 8 && value != 9) || host->field_3F == 0) && (value != 7 || host->field_3E == 0)) {
                    break;
                }
                x_398 = object->field_398;
                math.field_4 = x_398;
                if (bitsOf(x_398) != 0u) {
                    do {
                        do {
                            gun = pointer<Gun>(at<s32>(pointer<u8>(bitsOf(math.field_4)), 8));
                            if (callVirtual<bool>(gun, 23 /* IsKindOf */, {34}) && exe::Gun_IsOperational(gun)) {
                                if (host->field_41 == 0) {
                                    if (gun->destroyed != 0) break;
                                    barrelCount = gun->barrelCount;
                                }
                                else {
                                    value8 = value != 7 ? host->field_14.field_8 : 0.0;
                                    math.field_8 = float(value8);
                                    barrelCount = exe::Gun_CountReadyBarrels(gun, math.field_8);
                                }
                                local3.field_0 = floatOf(barrelCount);
                                if (barrelCount != 0) {
                                    child_74 = gun->field_354->field_74.get();
                                    if (gun->gunClass->field_80 == 6 && host->field_3D == 0 && host->field_3C != 0) {
                                        exe::ammo_record_assign(child_74, &child_74->field_48);
                                    }
                                    weapon_34 = child_74->weapon_34.get();
                                    local2.field_0 = host->field_0;
                                    if (!(local2.field_0 > weapon_34->field_60)) {
                                        value15 = weapon_34->field_8 != 10 ? host->field_C : host->field_10;
                                        local.field_0 = weapon_34->field_B4;
                                        math.field_0 = weapon_34->field_AC;
                                        value9 = !(math.field_0 > local.field_0) ? local.field_0 : math.field_0;
                                        math.field_0 = weapon_34->field_B8;
                                        local.field_0 = weapon_34->field_B0;
                                        value16 = !(local.field_0 > math.field_0) ? math.field_0 : local.field_0;
                                        local.field_0 = exe::Math_InterpolateClamped(value9, 1.0f, value16, 0, value15);
                                        if (!(0.0 >= local.field_0)) {
                                            local2.field_0 = exe::Weapon_HitProbabilityForRange(weapon_34, local2.field_0, host->field_4);
                                            if (!(0.0 >= local2.field_0) && (host->field_40 == 0 || exe::Gun_CanBearAtRange(gun, weapon_34, host->field_14.field_0, host->field_0))) {
                                                value_2C = child_74->field_2C;
                                                local3.field_4 = float(value_2C);
                                                value10 = !(value_2C > 0.0) ? 1.0 : double(host->field_14.field_4) / local3.field_4;
                                                math.field_0 = float(value10);
                                                local3.field_0 = float(double(math.field_0) * local2.field_0 * double(s32(bitsOf(local3.field_0))) * local.field_0);
                                                if (value9 > value15) {
                                                    value13 = (value9 + value16) * 0.5 - value15;
                                                }
                                                else {
                                                    value13 = (value16 - value15) * 0.5;
                                                }
                                                math.field_0 = float(value13);
                                                local4.field_0 = float(0.0);
                                                exe::Math_ClampInPlace(&math, &local4, &host->field_8);
                                                value_03 = local3.field_0;
                                                local3.field_0 = float(weapon_34->field_BC * value_03);
                                                value7 = value_03 * math.field_0;
                                                at<double>(&local, 0) = value7;
                                                value11 = value7 * weapon_34->field_C4 * weapon_34->field_C0 / at<float>(host, 32);
                                                local2.field_0 = float(value11);
                                                singleton2 = exe::GameSettings_GetSingleton(&math);
                                                math2 = as<Math>(&host->field_14.field_4);
                                                minFloatByRef2 = exe::Math_MinFloatByRef(math2, &local3);
                                                value14 = minFloatByRef2 * singleton2->field_3B0;
                                                local3.field_0 = float(at<double>(&local, 0));
                                                math.field_0 = float(value14 + local3.field_0);
                                                singleton = exe::GameSettings_GetSingleton(math2);
                                                minFloatByRef = exe::Math_MinFloatByRef(math2, &local2);
                                                value_8 = weapon_34->field_8;
                                                math.field_0 = float(minFloatByRef * singleton->field_3AC + math.field_0);
                                                value_02 = math.field_0;
                                                value6 = float(value_02 + value6);
                                                if (value_8 == 10) {
                                                    value5 = float(value_02 + value5);
                                                }
                                                else if (value_8 == 11) {
                                                    value4 = float(value_02 + value4);
                                                }
                                                else if (value_8 != 4 && value_8 != 5 && value_8 != 6 && value_8 != 7) {
                                                    if (value_8 == 1 || value_8 == 2 || value_8 == 3 || value_8 == 16) value2 = float(value_02 + value2);
                                                }
                                                else {
                                                    value3 = float(value_02 + value3);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } while (false);
                        x = floatOf(at<s32>(pointer<u8>(bitsOf(math.field_4)), 4));
                        math.field_4 = x;
                    } while (bitsOf(x) != 0u);
                    self = local4.unit_4.get();
                }
            }
        } while (false);
        ++value;
    } while (value < 12);
    double value17 = float(host->field_14.field_4 / 5.0);
    if (1.0 > value17) value17 = 1.0;
    const double value18 = float(host->field_8 * value17);
    if (!(value18 > value2)) value2 = value18;
    host->field_2C = float(value2);
    if (!(value18 > value3)) value3 = value18;
    host->field_28 = float(value3);
    if (!(value18 > value4)) value4 = value18;
    host->field_34 = float(value4);
    if (!(value18 > value5)) value5 = value18;
    host->field_30 = float(value5);
    if (!(value18 > value6)) return float(value18);
    return float(value6);
}

// 95FF00
s32 function_95FF00() {
    return 69;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::matrix_scale), "lanec_shared", "matrix_scale", GAME_MEMBER(matrix_scale)},
    {EXE_ROW(fn::shared::function_953030), "lanec_shared", "function_953030", GAME_MEMBER(function_953030)},
    {EXE_ROW(fn::shared::function_953040), "lanec_shared", "function_953040", GAME_MEMBER(function_953040)},
    {EXE_ROW(fn::shared::function_953050), "lanec_shared", "function_953050", GAME_MEMBER(function_953050)},
    {EXE_ROW(fn::shared::function_953060), "lanec_shared", "function_953060", GAME_MEMBER(function_953060)},
    {EXE_ROW(fn::shared::function_953070), "lanec_shared", "function_953070", GAME_MEMBER(function_953070)},
    {EXE_ROW(fn::shared::function_953080), "lanec_shared", "function_953080", GAME_MEMBER(function_953080)},
    {EXE_ROW(fn::shared::function_953090), "lanec_shared", "function_953090", GAME_MEMBER(function_953090)},
    {EXE_ROW(fn::shared::function_9530A0), "lanec_shared", "function_9530A0", GAME_MEMBER(function_9530A0)},
    {EXE_ROW(fn::shared::function_9530B0), "lanec_shared", "function_9530B0", GAME_MEMBER(function_9530B0)},
    {EXE_ROW(fn::shared::function_9530C0), "lanec_shared", "function_9530C0", GAME_MEMBER(function_9530C0)},
    {EXE_ROW(fn::shared::function_9530D0), "lanec_shared", "function_9530D0", GAME_MEMBER(function_9530D0)},
    {EXE_ROW(fn::shared::function_9530E0), "lanec_shared", "function_9530E0", GAME_MEMBER(function_9530E0)},
    {EXE_ROW(fn::shared::function_9533E0), "lanec_shared", "function_9533E0", GAME_MEMBER(function_9533E0)},
    {EXE_ROW(fn::shared::function_953400), "lanec_shared", "function_953400", GAME_MEMBER(function_953400)},
    {EXE_ROW(fn::shared::function_953700), "lanec_shared", "function_953700", GAME_STDCALL(function_953700)},
    {EXE_ROW(fn::shared::function_953710), "lanec_shared", "function_953710", GAME_STDCALL(function_953710)},
    {EXE_ROW(fn::shared::function_953790), "lanec_shared", "function_953790", GAME_STDCALL(function_953790)},
    {EXE_ROW(fn::shared::function_9537A0), "lanec_shared", "function_9537A0", GAME_STDCALL(function_9537A0)},
    {EXE_ROW(fn::weapons::BSP_Plane_SetGunFireEffect), "lanec_shared", "Plane_SetGunFireEffect", GAME_MEMBER(Plane_SetGunFireEffect)},
    {EXE_ROW(fn::weapons::thunk_BSP_GunCategoryList_Clear), "lanec_shared", "thunk_BSP_GunCategoryList_Clear", GAME_MEMBER(thunk_BSP_GunCategoryList_Clear)},
    {EXE_ROW(fn::weapons::ammo_record_assign_0095cf80), "lanec_shared", "ammo_record_assign", GAME_MEMBER(ammo_record_assign)},
    {EXE_ROW(fn::unit::expectedDamage), "lanec_shared", "Unit_RateExpectedWeaponDamage", GAME_MEMBER(Unit_RateExpectedWeaponDamage)},
    {EXE_ROW(fn::shared::function_95FF00), "lanec_shared", "function_95FF00", GAME_STDCALL(function_95FF00)},
};
const bool installed = install(rows);
}  // namespace
}
