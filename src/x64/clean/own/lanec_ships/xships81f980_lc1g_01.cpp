// xships81f980_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships81f980_lc1g_calls.h"

namespace game::xships81f980_lc1g {
namespace {
// 81F980
// to polish: block left with break, long
void ShipUnit_BindSectionPoints_Provisional(ShipUnit* self) {
    exe::Unit_ReadCommonLuaProperties(self);
    self->field_9F8 = 1.0f;
    self->field_9FC = 1.0f;
    auto* child_50 = self->field_538->field_50.get();
    struct { Object_10 part; u8 rest[4]; } local3_{};
    Object_10& local3 = local3_.part;
    local3.field_0 = -child_50->field_28;
    local3.field_18.length = bitsOf(child_50->field_34);
    const float x = !(floatOf(local3.field_18.length) > local3.field_0) ? local3.field_0 : floatOf(local3.field_18.length);
    local3.field_0 = x;
    self->field_9CC = local3.field_0 * 2.0f;
    local3.field_18.length = bitsOf(-child_50->field_30);
    local3.field_0 = child_50->field_3C;
    const float x2 = !(local3.field_0 > floatOf(local3.field_18.length)) ? floatOf(local3.field_18.length) : local3.field_0;
    Object_9 local{};
    Object_9 local2{};
    String string{};
    do {
        auto* child_C0 = self->field_C0.get();
        local3.field_0 = x2;
        self->field_9C8 = 2.0f * local3.field_0;
        if (child_C0) {
            if (child_C0->field_4 == 3) {
                local3.field_18.characters.address = addressOf(&local2);
                exe::SEntity_GetSavedEntityLuaData(self, &local2);
                exe::LuaReader_Construct(&local3.field_4, local2.field_0, local2.field_4, local2.field_8, local2.field_C, local2.field_10);
                exe::LuaReader_EnterKey(&local3.field_4, 0, kText_ship);
                exe::LuaReader_ReadFieldOrDefault(&local3.field_4, 0, kText_sinkTime, 2, &self->field_828, 2, 0);
                exe::LuaReader_ReadFieldOrDefault(&local3.field_4, 0, kText_steeringJam, 3, &self->field_9E4, 3, 0);
                exe::LuaReader_ReadFieldOrDefault(&local3.field_4, 0, kText_engineJam, 3, advance(&self->field_9E4, 1), 3, 0);
                exe::LuaReader_ReadFieldOrDefault(&local3.field_4, 0, kText_turnEfficiency, 2, &self->field_9DC, 2, 1.0f);
                local3.field_0 = floatOf(addressOf(&local));
                exe::LuaReader_ReadFieldOrDefault(&local3.field_4, 0, kText_thrustMod, 2, &self->field_9D8, 2, 1.0f);
                callVirtual(&local3.field_4, 4, {0, kText_camoColor, 1, &local3});
                self->field_115C = bitsOf(local3.field_0);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_camoColorGun, 8, &self->field_1160);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_torpedoStock, 1, &self->field_104C);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_thrust, 2, &local3.field_18);
                auto* unitOrderRing = &self->field_838;
                exe::UnitOrderRing_SetThrottleImmediate(unitOrderRing, local3.field_18.length);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_spd, 2, &string);
                exe::UnitController_SetAxialSpeed(self->unitController_1018, string.length);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_toTurn, 2, &local3.field_18.characters);
                exe::UnitOrderRing_SetRudderImmediate(unitOrderRing, local3.field_18.characters);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_maxSpeed, 2, &self->field_9C0);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_shipYardLaunch, 1, &self->field_1130);
                exe::LuaReader_EnterKey(&local3.field_4, 0, kText_repairPreferences);
                auto* string2 = as<String>(&self->field_1130.characters);
                s32 value = 0;
                do {
                    exe::LuaReader_ReadField(&local3.field_4, 1, value, 1, string2);
                    ++value;
                    string2 = advance(string2, 4);
                } while (value < 6);
                exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                exe::LuaReader_ReadField(&local3.field_4, 0, kText_repairTimer, 2, &self->field_114C);
                callVirtual(&local3.field_4, 1, {0, kText_helmsmanControl});
                exe::HelmCommand_WriteThrustAndTurn(&self->field_9A0, &local3.field_4);
                callVirtual(&local3.field_4, 2);
                if (exe::LuaReader_HasKey(&local3.field_4, 0, kText_formaciosGenya)) {
                    exe::LuaReader_EnterKey(&local3.field_4, 0, kText_formaciosGenya);
                    exe::LuaReader_EnterKey(&local3.field_4, 0, kText_pathstuff);
                    auto* string3 = &self->field_BE8;
                    s32 value2 = 0;
                    do {
                        exe::LuaReader_EnterKey(&local3.field_4, 1, value2);
                        exe::LuaReader_ReadField(&local3.field_4, 0, kText_point, 5, advance(string3, -16));
                        exe::LuaReader_ReadField(&local3.field_4, 0, kText_dist, 2, string3);
                        exe::LuaReader_ReadField(&local3.field_4, 0, kText_dir, 2, advance(string3, -4));
                        exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                        ++value2;
                        string3 += 3;
                    } while (value2 < 40);
                    exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                    exe::LuaReader_ReadField(&local3.field_4, 0, kText_actpoint, 1, &self->field_F98);
                    exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                }
                auto* weaponDirector_738 = self->weaponDirector_738.get();
                callVirtual(&local3.field_4, 1, {0, kText_gameUnit});
                exe::WeaponDirector_VisitState(weaponDirector_738, &local3.field_4);
                callVirtual(&local3.field_4, 2);
                callVirtual(&local3.field_4, 1, {0, kText_navigatorParams});
                exe::function_9D5DF0(&local3.field_4);
                callVirtual(&local3.field_4, 2);
                callVirtual(&local3.field_4, 1, {0, kText_leakManager});
                exe::LeakManager_ReadZones(&self->field_10D4, &local3.field_4);
                callVirtual(&local3.field_4, 2);
                s32 leaveKeyThunk = exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                local3.field_4.vtable = 1.8942859e-38f;
                s32 value_C = local3.field_C;
                if (value_C != 0) {
                    const s32 value_10 = bitsOf(local3.field_10);
                    if (value_C != value_10) {
                        do {
                            leaveKeyThunk = exe::LuaObject_Destruct(value_C, leaveKeyThunk);
                            value_C += 20;
                        } while (value_C != value_10);
                        value_C = local3.field_C;
                    }
                    exe::free(value_C);
                }
            }
            else {
                if (child_C0->field_4 == 1) {
                    auto* find = exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_StartThrust);
                    if (find) {
                        const float x3 = find->field_4 != 0 ? find->field_C : float(s32(bitsOf(find->field_C)));
                        local3.field_0 = x3;
                        exe::UnitOrderRing_SetThrottleImmediate(&self->field_838, local3.field_0);
                    }
                }
                else {
                    if (child_C0->field_4 != 2) break;
                    auto* scenePropertyBag_8 = child_C0->scenePropertyBag_8.get();
                    if (callVirtual<bool>(self, 23, {8})) exe::SubmarineUnit_SetDepthLevel(self, scenePropertyBag_8->field_124);
                    const s32 value_120 = scenePropertyBag_8->field_120;
                    if (value_120 >= 0) callVirtual(self, 111, {value_120});
                }
                exe::UnitInstance_SetTorpedoStock(self, self->field_538->field_7A0);
            }
        }
    } while (false);
    self->field_103C = exe::Unit_TotalArtilleryBarrels(self);
    self->field_1040 = exe::Unit_TotalAaBarrels(self);
    self->field_1044 = exe::Unit_TotalTorpedoBarrels(self);
    self->field_1048 = exe::Unit_TotalDepthChargeBarrels(self);
    as<String>(&local3.field_18.characters)->construct(pointer<char>(kText_gun));
    auto* child_360 = self->field_360.get();
    local3.field_4.vtable = 0.5f;
    local3.field_8 = 0.5f;
    local3.field_C = bitsOf(0.5f);
    local3.field_10 = 1.0f;
    auto* object = !child_360 ? nullptr : child_360->field_160.get();
    exe::Model_GetDiffuseColorByEffect_Provisional(object->model_C, &local3.field_18.characters, &local3.field_4);
    as<String>(&local3.field_18.characters)->destroy();
    const s32 value_115C = self->field_115C;
    if (value_115C != 0) exe::UnitInstance_ApplyCamo(self, value_115C);
    s32 refreshFirepowerRatios = exe::Unit_RefreshFirepowerRatios(self);
    u32 local5[16]{};
    Matrix* matrix{};
    if (self->field_C8 == 0) {
        auto* entityPose_3C = self->entityPose_3C.get();
        if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, refreshFirepowerRatios);
        auto* entityPose_3C2 = self->entityPose_3C.get();
        Matrix* multiply4x4{};
        if (!entityPose_3C2) {
            multiply4x4 = &self->field_74;
        }
        else {
            multiply4x4 = exe::Matrix_Multiply4x4(&self->field_74, local5, &entityPose_3C2->world);
        }
        matrix = &self->field_CC;
        refreshFirepowerRatios = exe::Matrix_Copy4x4X87(matrix, multiply4x4);
        self->field_C8 = 1;
        self->field_10C = 0;
    }
    else {
        matrix = &self->field_CC;
    }
    u32 local4[16]{};
    if (self->field_C8 == 0) {
        auto* entityPose_3C3 = self->entityPose_3C.get();
        if (entityPose_3C3) exe::EntityPose_RefreshWorld(entityPose_3C3, refreshFirepowerRatios);
        auto* entityPose_3C4 = self->entityPose_3C.get();
        Matrix* multiply4x42{};
        if (!entityPose_3C4) {
            multiply4x42 = &self->field_74;
        }
        else {
            multiply4x42 = exe::Matrix_Multiply4x4(&self->field_74, local4, &entityPose_3C4->world);
        }
        exe::Matrix_Copy4x4X87(matrix, multiply4x42);
        self->field_C8 = 1;
        self->field_10C = 0;
    }
    local3.field_18.characters.address = bitsOf(float(std::atan2(double(matrix->forward), double(matrix->field_28))));
    self->field_104C.characters.address = local3.field_18.characters.address;
    const s32 load = exe::UnitRepairZoneSlot_Load(&self->field_72C, self, self->field_30, self->field_C0);
    if (self->field_C8 == 0) {
        auto* entityPose_3C5 = self->entityPose_3C.get();
        if (entityPose_3C5) exe::EntityPose_RefreshWorld(entityPose_3C5, load);
        auto* entityPose_3C6 = self->entityPose_3C.get();
        Matrix* multiply4x43{};
        if (!entityPose_3C6) {
            multiply4x43 = &self->field_74;
        }
        else {
            multiply4x43 = exe::Matrix_Multiply4x4(&self->field_74, local4, &entityPose_3C6->world);
        }
        exe::Matrix_Copy4x4X87(matrix, multiply4x43);
        self->field_C8 = 1;
        self->field_10C = 0;
    }
    exe::UnitPoseHistoryRing_Fill(&self->field_BD0, &self->field_FC, self->field_104C.characters);
    self->field_A68 = local3.field_24.vtable;
    self->field_A6C = local3.field_28;
    self->field_A70 = local3.field_2C;
    const float vtable = local3.field_24.vtable;
    self->field_A74 = 0;
    self->field_A78 = vtable;
    self->field_A7C = local3.field_28;
    self->field_A80 = local3.field_2C;
    const float vtable2 = local3.field_24.vtable;
    self->field_A84 = 0;
    self->field_A88 = vtable2;
    self->field_A8C = local3.field_28;
    self->field_A90 = local3.field_2C;
    self->field_A94 = 0;
    auto* child_3602 = self->field_360.get();
    if (child_3602) {
        auto* child_160 = child_3602->field_160.get();
        if (child_160) {
            s32 value_4 = child_160->field_3C.field_4;
            s32 length2 = addressOf(&child_160->field_3C);
            local3.field_18.length = length2;
            checked::checkIteratorRange(value_4, child_160->field_3C.field_8);
            struct { LuaReader part; u8 rest[8]; } luaReader_{};
            LuaReader& luaReader = luaReader_.part;
            Object_21* child_C{};
            Vec3* rootBoxCentre{};
            Vec3* rootBoxCentre2{};
            float y{};
            Vec3* rootBoxCentre3{};
            u32 value3{};
            float z{};
            Object_21* child_C2{};
            float y2{};
            float y3{};
            float z2{};
            s32 value5{};
            float z3{};
            for (;;) {
                const s32 length3 = local3.field_18.length;
                const s32 value_8 = pointer<Object_9>(length3)->field_8;
                at<s32>(&local3, 32) = value_4;
                checked::checkIteratorRange(at<u32>(u32(length3), 4), value_8);
                checked::checkIteratorOwner(length2, length3);
                if (value_4 == value_8) break;
                checked::checkIterator(length2 != 0);
                checked::checkIterator(u32(value_4) < at<u32>(u32(length2), 8));
                Object_23* object2 = pointer<Object_23>(at<s32>(pointer<char>(value_4), 0));
                if (object2) {
                    u32 value6 = 0u;
                    s32 value4 = 0;
                    for (;;) {
                        child_C = object2->field_C.get();
                        if (!child_C) break;
                        value3 = (object2->field_10 - s32(addressOf(child_C))) / 44;
                        if (value6 >= value3) break;
                        checked::checkIndex<44>(advance(object2, 8), value6);
                        child_C2 = object2->field_C.get();
                        value5 = at<s32>(child_C2, value4 + 4);
                        if (value5 == 8) {
                            checked::checkIndex<44>(advance(object2, 8), value6);
                            rootBoxCentre3 = exe::GeomMeshElement_RootBoxCentre(advance(object2->field_C.get(), value4), &luaReader);
                            y3 = rootBoxCentre3->y;
                            z3 = rootBoxCentre3->z;
                            ++value6;
                            self->field_A68 = rootBoxCentre3->x;
                            self->field_A6C = y3;
                            self->field_A70 = z3;
                            self->field_A74 = 1;
                            value4 += 44;
                        }
                        else if (value5 == 5) {
                            checked::checkIndex<44>(advance(object2, 8), value6);
                            rootBoxCentre2 = exe::GeomMeshElement_RootBoxCentre(advance(object2->field_C.get(), value4), &local3.field_4);
                            y2 = rootBoxCentre2->y;
                            z2 = rootBoxCentre2->z;
                            ++value6;
                            self->field_A88 = rootBoxCentre2->x;
                            self->field_A8C = y2;
                            self->field_A90 = z2;
                            self->field_A94 = 1;
                            value4 += 44;
                        }
                        else {
                            if (value5 == 6) {
                                checked::checkIndex<44>(advance(object2, 8), value6);
                                rootBoxCentre = exe::GeomMeshElement_RootBoxCentre(advance(object2->field_C.get(), value4), &local3.field_24);
                                y = rootBoxCentre->y;
                                z = rootBoxCentre->z;
                                self->field_A78 = rootBoxCentre->x;
                                self->field_A7C = y;
                                self->field_A80 = z;
                                self->field_A84 = 1;
                            }
                            ++value6;
                            value4 += 44;
                        }
                    }
                    value_4 = at<s32>(&local3, 32);
                }
                length2 = local3.field_18.length;
                checked::checkIterator(u32(value_4) < at<u32>(u32(length2), 8));
                value_4 += 8;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ship::bindSectionPoints), "lanec_ships", "ShipUnit_BindSectionPoints_Provisional", GAME_MEMBER(ShipUnit_BindSectionPoints_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
