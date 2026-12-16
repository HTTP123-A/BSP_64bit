// xships825f20z_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships825f20z_calls.h"

namespace game::xships825f20z {
namespace {
// 825F20
// to polish: 89 places without a name, block left with break, long
void UnitInstance_UpdateShipMotion(Battleship* self, float dt) {
    auto* shipUnit = as<ShipUnit>(advance(self, -784));
    Object_6* object = pointer<Object_6>(s32(addressOf(shipUnit)) - self->field_830 * 84);
    auto* p = &object->field_B38;
    if (object->field_B38 != 0) {
        *p = 0;
        const s32 value = 1 - shipUnit->field_B40;
        shipUnit->field_B40 = value;
        const s32 value2 = value * 84;
        exe::UnitAiOrderSlot_Copy(s32(addressOf(shipUnit)) - value2 + 2796, advance(shipUnit, value2 + 2712));
    }
    const float x_8BC = self->field_8BC;
    if (x_8BC > 0.0f) self->field_8BC = x_8BC - dt;
    exe::UnitGameObject_TickAdvance(self, dt);
    const float x_D1C = self->field_D1C;
    if (x_D1C > 0.0f) {
        self->field_D1C = x_D1C - dt;
        float x_D1C2 = self->field_D1C;
        if (0.0f > x_D1C2) {
            x_D1C2 = 0.0f;
        }
        else if (x_D1C2 > 1.0f) x_D1C2 = 1.0f;
        const float x_D20 = self->field_D20;
        if (x_D20 >= x_D1C2) {
            self->field_D20 = x_D1C2;
        }
        else {
            float x = x_D20 + dt * 2.0f;
            if (x > x_D1C2) x = x_D1C2;
            self->field_D20 = x;
        }
    }
    else {
        self->field_D20 = 0.0f;
    }
    const float x_D24 = self->field_D24;
    if (x_D24 > 0.0f) {
        self->field_D24 = x_D24 - dt;
        float x_D242 = self->field_D24;
        if (0.0f > x_D242) {
            x_D242 = 0.0f;
        }
        else if (x_D242 > 1.0f) x_D242 = 1.0f;
        const float x_D28 = self->field_D28;
        if (x_D28 >= x_D242) {
            self->field_D28 = x_D242;
        }
        else {
            float x2 = 2.0f * dt + x_D28;
            if (x2 > x_D242) x2 = x_D242;
            self->field_D28 = x2;
        }
    }
    else {
        self->field_D28 = 0.0f;
    }
    const float x_E18 = self->field_E18;
    if (x_E18 > 0.0f) self->field_E18 = x_E18 - dt;
    auto* unitOrderRing = &self->field_528;
    exe::UnitOrderRing_Tick(unitOrderRing, dt);
    const float x3 = at<float>(self, 48);
    if (x3 > 0.0f) dt = x3 * dt;
    float x4 = self->field_E14 - dt;
    if (0.0f > x4) x4 = 0.0f;
    do {
        self->field_E14 = x4;
        exe::ShipUnit_TickRepairZone(shipUnit, dt);
        if (at<u8>(self, 1300) != 0) {
            at<u8>(self, 1300) = 0;
            if (at<u8>(self, 1112) != 0) {
                const float x5 = at<float>(self, 1116) - dt;
                at<float>(self, 1116) = x5;
                if (0.0f > x5) at<u8>(self, 1112) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1112));
            if (at<u8>(self, 1136) != 0) {
                const float x6 = at<float>(self, 1140) - dt;
                at<float>(self, 1140) = x6;
                if (0.0f > x6) at<u8>(self, 1136) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1136));
            if (at<u8>(self, 1160) != 0) {
                const float x7 = at<float>(self, 1164) - dt;
                at<float>(self, 1164) = x7;
                if (0.0f > x7) at<u8>(self, 1160) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1160));
            if (at<u8>(self, 1184) != 0) {
                const float x8 = at<float>(self, 1188) - dt;
                at<float>(self, 1188) = x8;
                if (0.0f > x8) at<u8>(self, 1184) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1184));
            if (at<u8>(self, 1208) != 0) {
                const float x9 = at<float>(self, 1212) - dt;
                at<float>(self, 1212) = x9;
                if (0.0f > x9) at<u8>(self, 1208) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1208));
            if (at<u8>(self, 1232) != 0) {
                const float x10 = at<float>(self, 1236) - dt;
                at<float>(self, 1236) = x10;
                if (0.0f > x10) at<u8>(self, 1232) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1232));
            if (at<u8>(self, 1256) != 0) {
                const float x11 = at<float>(self, 1260) - dt;
                at<float>(self, 1260) = x11;
                if (0.0f > x11) at<u8>(self, 1256) = 0;
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1256));
            if (at<u8>(self, 1280) != 0) {
                const float x12 = at<float>(self, 1284) - dt;
                at<float>(self, 1284) = x12;
                if (0.0f > x12) {
                    at<u8>(self, 1280) = 0;
                    at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1280));
                    break;
                }
            }
            at<u8>(self, 1300) = u8(at<u8>(self, 1300) | at<u8>(self, 1280));
        }
    } while (false);
    const s32 value_E20 = self->field_E20;
    if (value_E20 != 0) {
        const s32 value3 = value_E20 - 1;
        self->field_E20 = value3;
        if (value3 == 0) exe::UnitInstance_RouteShipyardLaunch(shipUnit);
    }
    u32 local[16]{};
    u32 local2[16]{};
    if (at<u8>(self, -691) == 0) {
        at<float>(self, 1304) = 0.0f;
    }
    else {
        s32 result{};
        do {
            const float x13 = dt + at<float>(self, 1304);
            at<float>(self, 1304) = x13;
            if (!(x13 > 6e+01f)) {
                result = callVirtual<s32>(shipUnit, 23, {14});
                if (u8(result) == 0 || !(at<float>(self, 1304) > 2e+01f)) break;
            }
            auto* result2 = exe::function_C31DC0(self->unitController_D08->field_2C);
            while (result2) {
                if (result2->field_30 & 8) exe::function_C47F60(result2, self, 8);
                result2 = result2->field_208.get();
            }
            result = callVirtual<s32>(shipUnit, 23, {8});
            if (u8(result) != 0) {
                auto* child_1018 = shipUnit->field_1018.get();
                shipUnit->field_1210 = 0;
                child_1018->field_394 = 0;
                result = 0;
            }
        } while (false);
        const float x14 = at<float>(pointer<u8>(at<s32>(self, 552)), 160) * 0.5f;
        Matrix* matrix{};
        if (shipUnit->field_C8 == 0) {
            auto* entityPose_3C = shipUnit->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, result);
            auto* entityPose_3C2 = shipUnit->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &shipUnit->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local2, &entityPose_3C2->world);
            }
            matrix = &shipUnit->field_CC;
            result = exe::Matrix_Copy4x4X87(matrix, multiply4x4);
            shipUnit->field_C8 = 1;
            shipUnit->field_10C = 0;
        }
        else {
            matrix = &shipUnit->field_CC;
        }
        const float x15 = matrix->field_24 * x14;
        if (shipUnit->field_C8 == 0) {
            auto* entityPose_3C3 = shipUnit->entityPose_3C.get();
            if (entityPose_3C3) exe::EntityPose_RefreshWorld(entityPose_3C3, result);
            auto* entityPose_3C4 = shipUnit->entityPose_3C.get();
            Matrix* multiply4x42{};
            if (!entityPose_3C4) {
                multiply4x42 = &shipUnit->field_74;
            }
            else {
                multiply4x42 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local, &entityPose_3C4->world);
            }
            result = exe::Matrix_Copy4x4X87(&shipUnit->field_CC, multiply4x42);
            shipUnit->field_C8 = 1;
            shipUnit->field_10C = 0;
        }
        const float x16 = shipUnit->field_100 + x15;
        Matrix* matrix2{};
        if (shipUnit->field_C8 == 0) {
            auto* entityPose_3C5 = shipUnit->entityPose_3C.get();
            if (entityPose_3C5) exe::EntityPose_RefreshWorld(entityPose_3C5, result);
            auto* entityPose_3C6 = shipUnit->entityPose_3C.get();
            Matrix* multiply4x43{};
            if (!entityPose_3C6) {
                multiply4x43 = &shipUnit->field_74;
            }
            else {
                multiply4x43 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local, &entityPose_3C6->world);
            }
            matrix2 = &shipUnit->field_CC;
            result = exe::Matrix_Copy4x4X87(matrix2, multiply4x43);
            shipUnit->field_C8 = 1;
            shipUnit->field_10C = 0;
        }
        else {
            matrix2 = &shipUnit->field_CC;
        }
        const float x17 = matrix2->field_24 * x14;
        if (shipUnit->field_C8 == 0) {
            auto* entityPose_3C7 = shipUnit->entityPose_3C.get();
            if (entityPose_3C7) exe::EntityPose_RefreshWorld(entityPose_3C7, result);
            auto* entityPose_3C8 = shipUnit->entityPose_3C.get();
            Matrix* multiply4x44{};
            if (!entityPose_3C8) {
                multiply4x44 = &shipUnit->field_74;
            }
            else {
                multiply4x44 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local2, &entityPose_3C8->world);
            }
            exe::Matrix_Copy4x4X87(&shipUnit->field_CC, multiply4x44);
            shipUnit->field_C8 = 1;
            shipUnit->field_10C = 0;
        }
        const float x18 = shipUnit->field_100 - x17;
        auto* singleton = exe::GameSettings_GetSingleton(0);
        if (singleton->field_3F4 > x16) {
            auto* singleton2 = exe::GameSettings_GetSingleton(0);
            if (singleton2->field_3F4 > x18) {
                exe::MissionEntity_Kill(shipUnit, 1);
                exe::UnitController_ClearHullShapeFields(self->unitController_D08);
                return;
            }
        }
        if (0.0f > x16 && 0.0f > x18) {
            at<float>(self, 1308) += dt;
        }
        else {
            at<float>(self, 1308) = 0.0f;
        }
        if (3e+01f > at<float>(self, 1304)) exe::ShipSystems_SinkGridEffects(self->unitController_D08);
        if (4e+01f > at<float>(self, 1308)) exe::ShipSystems_SinkSprayEffect(self->unitController_D08);
    }
    if (at<u8>(self, -687) != 0) {
        s32 readCursor = unitOrderRing->readCursor;
        const float x_CB4 = self->field_CB4;
        while (readCursor != unitOrderRing->writeCursor) {
            const s32 value4 = readCursor + 1;
            at<float>(unitOrderRing, readCursor * 32) = x_CB4;
            readCursor = value4 < 10 ? value4 : 0;
        }
        at<float>(unitOrderRing, readCursor * 32) = x_CB4;
        unitOrderRing->currentParamA = x_CB4;
        s32 readCursor2 = unitOrderRing->readCursor;
        const float x_CCC = self->field_CCC;
        while (readCursor2 != unitOrderRing->writeCursor) {
            const s32 value5 = readCursor2 + 1;
            at<float>(unitOrderRing, readCursor2 * 32 + 4) = x_CCC;
            readCursor2 = value5 < 10 ? value5 : 0;
        }
        at<float>(unitOrderRing, readCursor2 * 32 + 4) = x_CCC;
        unitOrderRing->currentParamB = x_CCC;
    }
    const bool yes = shipUnit->field_9E5 == 0 && shipUnit->field_9D8 != 0.0f;
    Object_12* object2 = pointer<Object_12>(at<s32>(self, 552));
    s32 copy4x4X87 = yes;
    self->field_6C4 = object2->field_B0;
    auto* sceneNode_48 = shipUnit->sceneNode_48.get();
    const float x19 = float(copy4x4X87);
    shipUnit->field_C8 = 0;
    shipUnit->field_10C = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    Matrix* matrix3{};
    if (shipUnit->field_C8 == 0) {
        auto* entityPose_3C9 = shipUnit->entityPose_3C.get();
        if (entityPose_3C9) exe::EntityPose_RefreshWorld(entityPose_3C9, copy4x4X87);
        auto* entityPose_3C10 = shipUnit->entityPose_3C.get();
        Matrix* multiply4x45{};
        if (!entityPose_3C10) {
            multiply4x45 = &shipUnit->field_74;
        }
        else {
            multiply4x45 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local, &entityPose_3C10->world);
        }
        matrix3 = &shipUnit->field_CC;
        copy4x4X87 = exe::Matrix_Copy4x4X87(matrix3, multiply4x45);
        shipUnit->field_C8 = 1;
        shipUnit->field_10C = 0;
    }
    else {
        matrix3 = &shipUnit->field_CC;
    }
    if (shipUnit->field_C8 == 0) {
        auto* entityPose_3C11 = shipUnit->entityPose_3C.get();
        if (entityPose_3C11) exe::EntityPose_RefreshWorld(entityPose_3C11, copy4x4X87);
        auto* entityPose_3C12 = shipUnit->entityPose_3C.get();
        Matrix* multiply4x46{};
        if (!entityPose_3C12) {
            multiply4x46 = &shipUnit->field_74;
        }
        else {
            multiply4x46 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local2, &entityPose_3C12->world);
        }
        copy4x4X87 = exe::Matrix_Copy4x4X87(&shipUnit->field_CC, multiply4x46);
        shipUnit->field_C8 = 1;
        shipUnit->field_10C = 0;
    }
    const float x20 = object2->field_A0 * -0.5f;
    const float x21 = x20 * matrix3->forward + shipUnit->field_FC;
    const float x22 = shipUnit->field_100 + matrix3->field_24 * x20;
    const float x23 = shipUnit->field_104 + x20 * matrix3->field_28;
    Matrix* matrix4{};
    if (shipUnit->field_C8 == 0) {
        auto* entityPose_3C13 = shipUnit->entityPose_3C.get();
        if (entityPose_3C13) exe::EntityPose_RefreshWorld(entityPose_3C13, copy4x4X87);
        auto* entityPose_3C14 = shipUnit->entityPose_3C.get();
        Matrix* multiply4x47{};
        if (!entityPose_3C14) {
            multiply4x47 = &shipUnit->field_74;
        }
        else {
            multiply4x47 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local, &entityPose_3C14->world);
        }
        matrix4 = &shipUnit->field_CC;
        exe::Matrix_Copy4x4X87(matrix4, multiply4x47);
        shipUnit->field_C8 = 1;
        shipUnit->field_10C = 0;
    }
    else {
        matrix4 = &shipUnit->field_CC;
    }
    const float x24 = object2->field_A8 * -0.5f;
    const float x25 = matrix4->field_14 * x24 + x22;
    float currentParamA{};
    s32 value6{};
    if (x25 > exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, matrix4->up * x24 + x21, x24 * matrix4->field_18 + x23) * 0.5f) {
        currentParamA = 0.0f;
        value6 = 0;
    }
    else {
        currentParamA = self->field_528.currentParamA;
        value6 = 1;
    }
    if (at<s32>(self, -588) == 8) {
        if (shipUnit->field_C8 == 0) exe::EntityPose_RefreshWorld(shipUnit, 0);
        if (-3.0f > shipUnit->field_100) {
            auto* singleton3 = exe::GameSettings_GetSingleton(0);
            currentParamA = singleton3->field_4B4 * currentParamA;
        }
    }
    if (at<u8>(self, -691) != 0) currentParamA = 0.0f;
    float productForUnit{};
    do {
        if (g_E0C978 != 0) {
            auto* gameplayModifiers = g_F88C30.get();
            if (gameplayModifiers->field_B8 != 0) {
                productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 4, shipUnit);
                break;
            }
        }
        productForUnit = 1.0f;
    } while (false);
    float x26{};
    do {
        x26 = shipUnit->field_9C0 * productForUnit * currentParamA * x19;
        callVirtual(self->unitController_D08.get(), 0 /* OnCollisionContact */, {dt});
        if (callVirtual<bool>(shipUnit, 23, {14})) {
            const s32 value_678 = self->field_678;
            Object_12* object3 = pointer<Object_12>(at<s32>(self, 552));
            shipUnit->field_118C = u8(value_678);
            float x_808{};
            if (u8(value_678) == 0) {
                const float x27 = dt * object3->field_808 / object3->field_810 + shipUnit->field_1188;
                shipUnit->field_1188 = x27;
                if (!(x27 >= object3->field_808)) break;
                x_808 = object3->field_808;
            }
            else {
                if (!(shipUnit->field_1188 > 0.0f)) break;
                const float referenceSpeed = exe::UnitInstance_GetReferenceSpeed(shipUnit);
                x26 = referenceSpeed * object3->field_80C;
                x_808 = shipUnit->field_1188 - dt;
            }
            shipUnit->field_1188 = x_808;
        }
    } while (false);
    if (u8(value6) != 0) {
        exe::UnitController_ApproachAxialSpeed(self->unitController_D08, x26, dt);
        if (self->field_6D4 == 0) exe::UnitController_ApplySteering(self->unitController_D08, self->field_528.currentParamB, dt);
    }
    exe::UnitController_UpdateStub(dt);
    s32 result3 = callVirtual<s32>(shipUnit, 123, {dt});
    Matrix* matrix5{};
    if (shipUnit->field_C8 == 0) {
        auto* entityPose_3C15 = shipUnit->entityPose_3C.get();
        if (entityPose_3C15) exe::EntityPose_RefreshWorld(entityPose_3C15, result3);
        auto* entityPose_3C16 = shipUnit->entityPose_3C.get();
        Matrix* multiply4x48{};
        if (!entityPose_3C16) {
            multiply4x48 = &shipUnit->field_74;
        }
        else {
            multiply4x48 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local, &entityPose_3C16->world);
        }
        matrix5 = &shipUnit->field_CC;
        result3 = exe::Matrix_Copy4x4X87(matrix5, multiply4x48);
        shipUnit->field_C8 = 1;
        shipUnit->field_10C = 0;
    }
    else {
        matrix5 = &shipUnit->field_CC;
    }
    Matrix* matrix6{};
    if (shipUnit->field_C8 == 0) {
        auto* entityPose_3C17 = shipUnit->entityPose_3C.get();
        if (entityPose_3C17) exe::EntityPose_RefreshWorld(entityPose_3C17, result3);
        auto* entityPose_3C18 = shipUnit->entityPose_3C.get();
        Matrix* multiply4x49{};
        if (!entityPose_3C18) {
            multiply4x49 = &shipUnit->field_74;
        }
        else {
            multiply4x49 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local2, &entityPose_3C18->world);
        }
        matrix6 = &shipUnit->field_CC;
        exe::Matrix_Copy4x4X87(matrix6, multiply4x49);
        shipUnit->field_C8 = 1;
        shipUnit->field_10C = 0;
    }
    else {
        matrix6 = &shipUnit->field_CC;
    }
    self->field_D40 = float(std::atan2(double(matrix6->forward), double(matrix5->field_28)));
    exe::UnitController_ApplyNetworkCorrection(self->unitController_D08, 0);
    const float yawRateFromRudder = exe::UnitInstance_ComputeYawRateFromRudder(shipUnit, shipUnit->field_984);
    if (shipUnit->field_C8 == 0) {
        auto* entityPose_3C19 = shipUnit->entityPose_3C.get();
        if (entityPose_3C19) exe::EntityPose_RefreshWorld(entityPose_3C19, 0);
        auto* entityPose_3C20 = shipUnit->entityPose_3C.get();
        Matrix* multiply4x410{};
        if (!entityPose_3C20) {
            multiply4x410 = &shipUnit->field_74;
        }
        else {
            multiply4x410 = exe::Matrix_Multiply4x4(&shipUnit->field_74, local, &entityPose_3C20->world);
        }
        exe::Matrix_Copy4x4X87(&shipUnit->field_CC, multiply4x410);
        shipUnit->field_C8 = 1;
        shipUnit->field_10C = 0;
    }
    exe::UnitWake_AppendSample(&self->field_8C0, &shipUnit->field_FC, callVirtualFloat(shipUnit, 20), yawRateFromRudder);
    if (exe::UnitInstance_IsOccupantOwner(shipUnit)) {
        const float x28 = self->field_E48 - dt;
        self->field_E48 = x28;
        if (0.0f > x28) {
            auto* singleton4 = exe::GameSettings_GetSingleton(shipUnit);
            self->field_E48 = singleton4->field_430 + self->field_E48;
            exe::UnitGroup_SwapSlotsByDistance(at<s32>(self, -140));
        }
    }
    if (shipUnit->field_308 != 0.0f) exe::UnitInstance_ExpireAtScheduledTime(shipUnit);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::vehicle::move), "auto_ships", "UnitInstance_UpdateShipMotion", GAME_MEMBER(UnitInstance_UpdateShipMotion)},
};
const bool installed = install(rows);
}  // namespace
}
