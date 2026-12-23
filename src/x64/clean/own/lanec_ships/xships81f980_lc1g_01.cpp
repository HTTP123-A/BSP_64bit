// xships81f980_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/wake.h"
#include "own/auto/checked_iterators.h"
#include "own/ships/repair_orders.h"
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
    OnGameStack<Object_9, 20> local2_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
    Object_9& local2 = *local2_.get();
    String string{};
    do {
        auto* child_C0 = self->field_C0.get();
        local3.field_0 = x2;
        self->field_9C8 = 2.0f * local3.field_0;
        if (child_C0) {
            if (child_C0->field_4 == 3) {
                local3.field_18.characters.address = addressOf(&local2);
                exe::SEntity_GetSavedEntityLuaData(self, &local2);
                exe::LuaReader_Construct_placed(&local3.field_4, &local2);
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
                    auto& wake = ::ships::vehicleWake(self);
                    for (int i = 0; i < 40; ++i) {
                        exe::LuaReader_EnterKey(&local3.field_4, 1, i);
                        auto sample = wake.points[i];
                        exe::LuaReader_ReadField(&local3.field_4, 0, kText_point, 5, &sample.x);
                        exe::LuaReader_ReadField(&local3.field_4, 0, kText_dist, 2, &sample.distance);
                        exe::LuaReader_ReadField(&local3.field_4, 0, kText_dir, 2, &sample.heading);
                        wake.points[i] = sample;
                        exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                    }
                    exe::LuaReader_LeaveKeyThunk(&local3.field_4);
                    int current = wake.current;
                    exe::LuaReader_ReadField(&local3.field_4, 0, kText_actpoint, 1, &current);
                    wake.current = current;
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
    auto& crew = ::ships::vehicleRepair(self);
    crew.resetSpots(local3.field_24.vtable, local3.field_28, local3.field_2C);
    auto* node = self->field_360.get();
    if (!node || !node->field_160) return;
    auto& meshes = node->field_160->field_3C;
    const u32 owner = addressOf(&meshes);
    u32 cursor = meshes.field_4;
    checked::checkIteratorRange(cursor, meshes.field_8);
    for (;;) {
        const u32 end = meshes.field_8;
        checked::checkIteratorRange(meshes.field_4, end);
        checked::checkIteratorOwner(owner, addressOf(&meshes));
        if (cursor == end) break;
        checked::checkIterator(owner != 0);
        checked::checkIterator(cursor < u32(meshes.field_8));
        auto* mesh = pointer<Object_23>(*pointer<u32>(cursor));
        if (mesh) {
            for (u32 i = 0; mesh->field_C; ++i) {
                const u32 bytes = u32(mesh->field_10) - mesh->field_C.address;
                if (i >= u32(s32(bytes) / 44)) break;
                checked::checkIndex<44>(advance(mesh, 8), i);
                const int kind = at<s32>(mesh->field_C.get(), i * 44 + 4);
                auto* spot = crew.spotFor(kind);
                if (!spot) continue;
                checked::checkIndex<44>(advance(mesh, 8), i);
                Vec3 centre{};
                const auto* point = exe::GeomMeshElement_RootBoxCentre(advance(mesh->field_C.get(), i * 44), &centre);
                *spot = {point->x, point->y, point->z, 1};
            }
        }
        checked::checkIterator(cursor < u32(meshes.field_8));
        cursor += 8;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ship::bindSectionPoints), "lanec_ships", "ShipUnit_BindSectionPoints_Provisional", GAME_MEMBER(ShipUnit_BindSectionPoints_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
