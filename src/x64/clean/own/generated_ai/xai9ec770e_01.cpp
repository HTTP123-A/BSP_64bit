// xai9ec770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ec770e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ec770e {
namespace {
// 9EC770
bool ShipAi_ObstacleSideAccepted(ShipAi* self, Recon* recon) {
    if (s32(self->recon_3F0.address) < 0) return false;
    auto* unitInstance_3FC = self->unitInstance_3FC.get();
    auto* weaponDirectorDirect = exe::UnitInstance_WeaponDirectorDirect(unitInstance_3FC);
    if (weaponDirectorDirect->field_241 == 0) return false;
    const s32 singleton = exe::GameSettings_GetSingleton(unitInstance_3FC);
    if (pointer<Entity>(singleton)->next == 0) return false;
    if (recon != pointer<Recon>(0x3)) {
        auto* recon_3F0 = self->recon_3F0.get();
        if (recon_3F0 != pointer<Recon>(0x3) && recon != recon_3F0) return false;
    }
    return true;
}

// 9EC7C0
// to polish: block left with break
float UnitBot_ComputeThrottleCeiling(UnitBot* self, float x1, float x2, float x3) {
    const s32 singleton = exe::GameSettings_GetSingleton(self);
    float x = exe::Math_InterpolateClamped(0, 1.0f, 1.0f, pointer<Entity>(singleton)->field_6EC, x2) * x1;
    const float x4 = !(x > 0.0f) ? -0.0f - x : x;
    const s32 singleton2 = exe::GameSettings_GetSingleton(0);
    const s32 singleton3 = exe::GameSettings_GetSingleton(0);
    const float interpolateClamped = exe::Math_InterpolateClamped(pointer<Entity>(singleton3)->field_6CC, 1.0f, pointer<Entity>(singleton2)->field_6D0, 0, x4);
    if (!(x > 0.0f)) x = -0.0f - x;
    const s32 singleton4 = exe::GameSettings_GetSingleton(0);
    const s32 singleton5 = exe::GameSettings_GetSingleton(0);
    const float interpolateClamped2 = exe::Math_InterpolateClamped(pointer<Entity>(singleton5)->field_6E0, 1.0f, pointer<Entity>(singleton4)->field_6E4, 0, x);
    const s32 singleton6 = exe::GameSettings_GetSingleton(0);
    const float interpolateClamped3 = exe::Math_InterpolateClamped(1.0f, x3, 0, pointer<Entity>(singleton6)->field_6D4, interpolateClamped);
    const s32 singleton7 = exe::GameSettings_GetSingleton(0);
    float interpolateClamped4 = exe::Math_InterpolateClamped(1.0f, x3, 0, pointer<Entity>(singleton7)->field_6E8, interpolateClamped2);
    auto* child_3FC = self->field_3FC.get();
    float x_980 = child_3FC->field_980;
    if (!(x_980 > 0.0f)) x_980 = -0.0f - x_980;
    if (interpolateClamped3 > x_980) {
        interpolateClamped4 = interpolateClamped3;
    }
    else if (!(x_980 > interpolateClamped4)) interpolateClamped4 = x_980;
    float x5{};
    do {
        auto* child_73C = child_3FC->field_73C.get();
        if (child_73C->field_28 >= 0.0f) {
            x5 = child_73C->field_24 / self->field_3C4;
            if (interpolateClamped4 > x5) break;
        }
        x5 = interpolateClamped4;
    } while (false);
    if (self->field_364 != 0) return x5;
    const float x6 = -x5;
    if (!(-0.625f > x6)) return x6;
    return -0.625f;
}

// 9ECA20
// to polish: block left with break, long
void ShipAi_SelectNavigationLayer(ShipAi* self, float x1) {
    auto* unitInstance_3FC = self->unitInstance_3FC.get();
    if (!unitInstance_3FC) return;
    GameSettings* result{};
    if (!exe::UnitInstance_IsOccupantOwner(unitInstance_3FC)) {
        result = callVirtual<GameSettings*>(self->unitInstance_3FC.get(), 133);
    }
    else {
        result = exe::ShipGroup_ControllerAreaKey(self->unitInstance_3FC->shipGroup_284);
    }
    self->gameSettings_308.address = addressOf(result);
    if (callVirtual<bool>(self->unitInstance_3FC.get(), 23 /* IsKindOf */, {12}) && callVirtual<bool>(self->unitInstance_3FC.get(), 67)) {
        self->gameSettings_16C.address = 0;
    }
    else {
        auto* unitInstance_3FC2 = self->unitInstance_3FC.get();
        self->gameSettings_16C.address = unitInstance_3FC2->vehicleClass_538->gameSettings_560.address;
    }
    auto* singleton = exe::AvoidZoneManager_GetSingleton(0);
    auto* firstLayer = exe::AvoidZoneManager_FirstLayer(singleton);
    auto* lastLayer = exe::AvoidZoneManager_LastLayer(exe::AvoidZoneManager_GetSingleton(singleton));
    auto* gameSettings_308 = self->gameSettings_308.get();
    if (s32(addressOf(gameSettings_308)) >= s32(addressOf(firstLayer))) {
        if (s32(addressOf(gameSettings_308)) <= s32(addressOf(lastLayer))) lastLayer = gameSettings_308;
    }
    else {
        lastLayer = firstLayer;
    }
    Object_15 local{};
    Vector2f vector2f{};
    Vector2f vector2f2{};
    do {
        self->gameSettings_308.address = addressOf(lastLayer);
        local.field_0 = float(double(self->field_148) - x1);
        const double value_0 = local.field_0;
        self->field_148 = float(value_0);
        self->field_170 = float(double(self->field_170) - x1);
        local.field_0 = float(double(self->field_314) - x1);
        self->field_314 = local.field_0;
        if (0.0 >= value_0) {
            auto* gameSettings_164 = self->gameSettings_164.get();
            const s32 singleton2 = exe::GameSettings_GetSingleton(lastLayer);
            const s32 singleton3 = exe::GameSettings_GetSingleton(0);
            const double uniformFloatRange = exe::Random_UniformFloatRange(1, pointer<Entity>(singleton3)->field_1FC, pointer<Entity>(singleton2)->field_200);
            self->field_148 = float(uniformFloatRange + self->field_148);
            local.field_0 = exe::UnitController_GetBodyAxisSpeed(self->unitInstance_3FC->unitController_1018);
            auto* unitInstance_3FC3 = self->unitInstance_3FC.get();
            at<double>(&vector2f2, 0) = local.field_0;
            const double referenceSpeed = exe::UnitInstance_GetReferenceSpeed(unitInstance_3FC3);
            local.field_0 = float(at<double>(&vector2f2, 0) / referenceSpeed);
            local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
            const double interpolateClamped = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), 2.0f, s32(floatBits(0.6f)), 1.0f, local.field_0);
            auto* unitInstance_3FC4 = self->unitInstance_3FC.get();
            self->field_148 = float(interpolateClamped * self->field_148);
            vector2f.field_0 = self->field_184.field_0;
            vector2f.field_4 = self->field_184.field_4;
            local.field_0 = exe::UnitController_GetBodyAxisSpeed(unitInstance_3FC4->unitController_1018);
            const double value_02 = local.field_0;
            double value_178{};
            if (value_02 >= 0.0) {
                local.field_0 = float(value_02 / self->field_3C4);
                local.field_0 = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), 0, 0.5f, 1.5f, local.field_0);
                vector2f2.field_0 = float(double(self->field_174) - self->field_184.field_0);
                value_178 = self->field_178;
            }
            else {
                local.field_0 = float(-value_02 / self->field_3C4);
                local.field_0 = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), 0, s32(floatBits(0.4f)), 1.0f, local.field_0);
                vector2f2.field_0 = float(double(self->field_17C) - self->field_184.field_0);
                value_178 = self->field_180;
            }
            vector2f2.field_4 = float(value_178 - self->field_184.field_4);
            const double value_03 = local.field_0;
            local.field_0 = float(vector2f2.field_0 * value_03);
            local.field_4 = float(value_03 * vector2f2.field_4);
            vector2f.field_0 = float(double(local.field_0) + vector2f.field_0);
            vector2f.field_4 = float(double(local.field_4) + vector2f.field_4);
            vector2f2.field_0 = float(double(vector2f.field_0) - self->field_158);
            vector2f2.field_4 = float(double(vector2f.field_4) - self->field_15C);
            const double value_4 = vector2f2.field_4;
            const double value_04 = vector2f2.field_0;
            local.field_0 = float(value_4 * value_4 + value_04 * value_04);
            if (local.field_0 > 1.0) {
                self->field_158 = vector2f.field_0;
                self->field_15C = vector2f.field_4;
                auto* singleton4 = exe::AvoidZoneManager_GetSingleton(0);
                auto* firstLayer2 = exe::AvoidZoneManager_FirstLayer(singleton4);
                auto* lastLayer2 = exe::AvoidZoneManager_LastLayer(exe::AvoidZoneManager_GetSingleton(singleton4));
                auto* gameSettings_1642 = self->gameSettings_164.get();
                if (s32(addressOf(gameSettings_1642)) >= s32(addressOf(firstLayer2))) {
                    if (s32(addressOf(gameSettings_1642)) <= s32(addressOf(lastLayer2))) lastLayer2 = gameSettings_1642;
                }
                else {
                    lastLayer2 = firstLayer2;
                }
                self->gameSettings_164.address = addressOf(lastLayer2);
                auto* singleton5 = exe::AvoidZoneManager_GetSingleton(lastLayer2);
                if (exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(singleton5, self->gameSettings_164), &vector2f) == 0) {
                    if (s32(self->gameSettings_164.address) < s32(self->gameSettings_308.address)) {
                        for (;;) {
                            auto* singleton6 = exe::AvoidZoneManager_GetSingleton(0);
                            auto* nextLayerOrLast = exe::AvoidZoneManager_NextLayerOrLast(singleton6, self->gameSettings_164);
                            if (s32(addressOf(nextLayerOrLast)) <= s32(self->gameSettings_164.address) || exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(exe::AvoidZoneManager_GetSingleton(singleton6), nextLayerOrLast), &vector2f) != 0) {
                                break;
                            }
                            self->gameSettings_164.address = addressOf(nextLayerOrLast);
                        }
                    }
                }
                else {
                    GameSettings* gameSettings_1643{};
                    GameSettings* previousLayerOrFirst{};
                    AvoidZoneManager* singleton7{};
                    do {
                        singleton7 = exe::AvoidZoneManager_GetSingleton(0);
                        previousLayerOrFirst = exe::AvoidZoneManager_PreviousLayerOrFirst(singleton7, self->gameSettings_164);
                        gameSettings_1643 = self->gameSettings_164.get();
                        self->gameSettings_164.address = addressOf(previousLayerOrFirst);
                    } while (s32(addressOf(previousLayerOrFirst)) < s32(addressOf(gameSettings_1643)) && exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(exe::AvoidZoneManager_GetSingleton(singleton7), previousLayerOrFirst), &vector2f) != 0);
                }
                if (gameSettings_164 != self->gameSettings_164.get()) break;
            }
        }
        else if (0.0 >= local.field_0) {
            const s32 value_1C4 = self->field_1C4;
            if (value_1C4 != 3 && value_1C4 != 2) {
                self->gameSettings_310.address = self->gameSettings_164.address;
                self->field_320 = float(10000000000.0);
                self->field_31C = float(10000000000.0);
            }
            else {
                s32 value{};
                do {
                    auto* gameSettings_310 = self->gameSettings_310.get();
                    const s32 singleton8 = exe::GameSettings_GetSingleton(lastLayer);
                    const s32 singleton9 = exe::GameSettings_GetSingleton(0);
                    const double uniformFloatRange2 = exe::Random_UniformFloatRange(1, pointer<Entity>(singleton9)->field_1F4, pointer<Entity>(singleton8)->field_1F8);
                    self->field_314 = float(uniformFloatRange2 + self->field_314);
                    vector2f2.field_0 = self->field_1DC.field_0;
                    vector2f2.field_4 = self->field_1DC.field_4;
                    vector2f.field_0 = float(double(vector2f2.field_0) - self->field_31C);
                    vector2f.field_4 = float(double(vector2f2.field_4) - self->field_320);
                    const double value_42 = vector2f.field_4;
                    const double value_05 = vector2f.field_0;
                    local.field_0 = float(value_42 * value_42 + value_05 * value_05);
                    if (local.field_0 > 1.0) {
                        self->field_31C = vector2f2.field_0;
                        self->field_320 = vector2f2.field_4;
                        auto* gameSettings_3082 = self->gameSettings_308.get();
                        self->gameSettings_310.address = addressOf(gameSettings_3082);
                        auto* singleton10 = exe::AvoidZoneManager_GetSingleton(gameSettings_3082);
                        if (exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(singleton10, self->gameSettings_310), &vector2f2) != 0) {
                            AvoidZoneManager* singleton11{};
                            do {
                                auto* singleton12 = exe::AvoidZoneManager_GetSingleton(0);
                                auto* previousLayerOrFirst2 = exe::AvoidZoneManager_PreviousLayerOrFirst(singleton12, self->gameSettings_310);
                                if (s32(addressOf(previousLayerOrFirst2)) >= s32(self->gameSettings_310.address)) break;
                                self->gameSettings_310.address = addressOf(previousLayerOrFirst2);
                                singleton11 = exe::AvoidZoneManager_GetSingleton(singleton12);
                            } while (exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(singleton11, self->gameSettings_310), &vector2f2) != 0);
                        }
                        if (gameSettings_310 != self->gameSettings_310.get()) {
                            value = 1;
                            break;
                        }
                    }
                    value = 0;
                } while (false);
                auto* gameSettings_16C = self->gameSettings_16C.get();
                if (s32(addressOf(gameSettings_16C)) > s32(self->gameSettings_310.address)) {
                    self->gameSettings_310.address = addressOf(gameSettings_16C);
                }
                if (u8(value) != 0) break;
            }
        }
        if (!(0.0 > self->field_170)) return;
    } while (false);
    const s32 singleton13 = exe::GameSettings_GetSingleton(0);
    vector2f.field_0 = pointer<Entity>(singleton13)->field_204;
    const s32 singleton14 = exe::GameSettings_GetSingleton(0);
    local.field_0 = pointer<Entity>(singleton14)->field_208;
    self->field_170 = exe::Random_UniformFloatRange(1, vector2f.field_0, local.field_0);
    self->field_160 = 0;
    self->gameSettings_30C.address = self->gameSettings_308.address;
    exe::AvoidZoneManager_GetSingleton(0);
    exe::TRIV_body(self->gameSettings_30C);
    auto* gameSettings_3102 = self->gameSettings_310.get();
    if (s32(addressOf(gameSettings_3102)) < s32(self->gameSettings_30C.address)) {
        auto* vector2f3 = &self->field_1DC;
        local.field_0 = self->field_318;
        const double value_06 = local.field_0;
        local.field_0 = float(value_06 * value_06);
        vector2f2.field_0 = float(double(self->field_184.field_0) - vector2f3->field_0);
        vector2f2.field_4 = float(double(self->field_184.field_4) - vector2f3->field_4);
        const double value_43 = vector2f2.field_4;
        const double value_07 = vector2f2.field_0;
        vector2f.field_0 = float(value_43 * value_43 + value_07 * value_07);
        if (local.field_0 > vector2f.field_0) {
            self->gameSettings_30C.address = addressOf(gameSettings_3102);
            exe::AvoidZoneManager_GetSingleton(gameSettings_3102);
            exe::TRIV_body(self->gameSettings_30C);
        }
        else {
            auto* singleton15 = exe::AvoidZoneManager_GetSingleton(gameSettings_3102);
            exe::TRIV_body(self->gameSettings_30C);
            auto* singleton16 = exe::AvoidZoneManager_GetSingleton(singleton15);
            exe::AvoidZoneGroup_OffsetPointSequential(exe::AvoidZoneManager_GroupForLayerOrBelow(singleton16, self->gameSettings_30C), &vector2f2, vector2f3, 3.0f, 1);
            vector2f2.field_0 = float(double(vector2f2.field_0) - self->field_184.field_0);
            vector2f2.field_4 = float(double(vector2f2.field_4) - self->field_184.field_4);
            const double value_44 = vector2f2.field_4;
            const double value_08 = vector2f2.field_0;
            const double value_09 = local.field_0;
            at<double>(&local, 0) = value_09;
            vector2f.field_0 = float(value_08 * value_08 + value_44 * value_44);
            if (value_09 > vector2f.field_0) {
                do {
                    auto* singleton17 = exe::AvoidZoneManager_GetSingleton(0);
                    auto* previousLayerOrFirst3 = exe::AvoidZoneManager_PreviousLayerOrFirst(singleton17, self->gameSettings_30C);
                    self->gameSettings_30C.address = addressOf(previousLayerOrFirst3);
                    if (s32(addressOf(previousLayerOrFirst3)) <= s32(self->gameSettings_310.address)) break;
                    auto* singleton18 = exe::AvoidZoneManager_GetSingleton(singleton17);
                    exe::TRIV_body(self->gameSettings_30C);
                    auto* singleton19 = exe::AvoidZoneManager_GetSingleton(singleton18);
                    exe::AvoidZoneGroup_OffsetPointSequential(exe::AvoidZoneManager_GroupForLayerOrBelow(singleton19, self->gameSettings_30C), &vector2f2, vector2f3, 3.0f, 1);
                    vector2f2.field_0 = float(double(vector2f2.field_0) - self->field_184.field_0);
                    vector2f2.field_4 = float(double(vector2f2.field_4) - self->field_184.field_4);
                    const double value_45 = vector2f2.field_4;
                    const double value_010 = vector2f2.field_0;
                    vector2f.field_0 = float(value_45 * value_45 + value_010 * value_010);
                } while (at<double>(&local, 0) > vector2f.field_0);
            }
        }
    }
    if (s32(self->gameSettings_164.address) >= s32(self->gameSettings_30C.address)) return;
    auto* vector2f4 = &self->field_184;
    bool leave{};
    GameSettings* nextLayerOrLast2{};
    for (;;) {
        auto* singleton20 = exe::AvoidZoneManager_GetSingleton(0);
        nextLayerOrLast2 = exe::AvoidZoneManager_NextLayerOrLast(singleton20, self->gameSettings_164);
        leave = false;
        if (exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(exe::AvoidZoneManager_GetSingleton(singleton20), nextLayerOrLast2), vector2f4) != 0) {
            break;
        }
        self->gameSettings_164.address = addressOf(nextLayerOrLast2);
        if (s32(addressOf(nextLayerOrLast2)) >= s32(self->gameSettings_30C.address)) {
            leave = true;
            break;
        }
    }
    if (!leave) {
        self->field_160 = 1;
        exe::AvoidZoneGroup_OffsetPointSequential(exe::AvoidZoneManager_GroupForLayerOrBelow(exe::AvoidZoneManager_GetSingleton(0), nextLayerOrLast2), &vector2f2, vector2f4, 3.0f, 1);
        vector2f2.field_0 = float(double(vector2f2.field_0) - vector2f4->field_0);
        vector2f2.field_4 = float(double(vector2f2.field_4) - vector2f4->field_4);
        vector2f.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f2);
        const double value_011 = vector2f.field_0;
        self->field_14C = float(value_011);
        if (1.0 > value_011) {
            self->field_14C = float(1.0);
            self->field_150 = float(0.0);
            self->field_154 = float(0.0);
        }
        else {
            vector2f.field_0 = float(value_011);
            const double value_012 = vector2f.field_0;
            vector2f.field_0 = float(vector2f2.field_0 / value_012);
            vector2f.field_4 = float(vector2f2.field_4 / value_012);
            self->field_150 = vector2f.field_0;
            self->field_154 = vector2f.field_4;
        }
        if (s32(addressOf(nextLayerOrLast2)) < s32(self->gameSettings_30C.address) || self->field_14C > self->field_3C8) {
            self->field_14C = self->field_3C8;
        }
    }
    auto* gameSettings_3083 = self->gameSettings_308.get();
    auto* singleton21 = exe::AvoidZoneManager_GetSingleton(0);
    auto* groupForLayerOrBelow = exe::AvoidZoneManager_GroupForLayerOrBelow(singleton21, self->gameSettings_308);
    GameSettings* gameSettings_10{};
    if (!groupForLayerOrBelow) {
        gameSettings_10 = gameSettings_3083;
    }
    else {
        gameSettings_10 = groupForLayerOrBelow->gameSettings_10.get();
        if (s32(addressOf(gameSettings_10)) < s32(addressOf(gameSettings_3083))) {
            singleton21 = exe::AvoidZoneManager_GetSingleton(singleton21);
            gameSettings_10 = exe::AvoidZoneManager_NextLayerOrLast(singleton21, groupForLayerOrBelow->gameSettings_10);
        }
    }
    auto* gameSettings_1644 = self->gameSettings_164.get();
    if (s32(addressOf(gameSettings_1644)) < s32(addressOf(gameSettings_10))) gameSettings_10 = gameSettings_1644;
    self->gameSettings_30C.address = addressOf(gameSettings_10);
    exe::AvoidZoneManager_GetSingleton(singleton21);
    exe::TRIV_body(self->gameSettings_30C);
}

// 9ED3E0
void ShipAi_RefreshPathPlan(ShipAi* self, float x1) {
    float x{};
    float x2{};
    if (!exe::UnitInstance_IsOccupantOwner(self->unitInstance_3FC)) {
        x = 2e+01f;
        x2 = 2e+01f;
    }
    else {
        x2 = exe::ShipGroup_StationExtent(self->unitInstance_3FC->shipGroup_284) + 2e+01f;
        if (x2 > 6e+02f) x2 = 6e+02f;
        x = exe::ShipGroup_StationExtent_70D5D0(self->unitInstance_3FC->shipGroup_284) + 2e+01f;
        if (x > 6e+02f) x = 6e+02f;
    }
    s32 value_2FC = self->field_2FC;
    if (exe::ShipAiPathPlan_CorridorWidthChanged(self->shipAiPathPlan_2F4, x2, x)) value_2FC = 1;
    if (exe::ShipAiPathPlan_CorridorWidthChanged(self->shipAiPathPlan_2F8, x2, x)) value_2FC = 1;
    self->field_2FC = u8(value_2FC);
    if (u8(value_2FC) == 0 && self->shipAiPathPlan_2F4->state == 0) {
        auto* shipAiPathPlan_2F8 = self->shipAiPathPlan_2F8.get();
        if (shipAiPathPlan_2F8->state == 0) {
            auto* vector2f = &self->field_184;
            exe::ShipAi_RequestPathPlan(shipAiPathPlan_2F8, vector2f, &self->field_1DC, self->gameSettings_30C, self->unitInstance_3FC->field_9C8);
            self->field_2FC = 1;
        }
    }
    if (self->field_2FC != 0) {
        auto* shipAiPathPlan_2F82 = self->shipAiPathPlan_2F8.get();
        const s32 state = shipAiPathPlan_2F82->state;
        if (state != 1 && state <= 3) {
            if (state == 2) exe::ShipAiPathPlan_Reset(shipAiPathPlan_2F82);
            auto* shipAiPathPlan_2F83 = self->shipAiPathPlan_2F8.get();
            auto* vector2f2 = &self->field_184;
            exe::ShipAi_RequestPathPlan(shipAiPathPlan_2F83, vector2f2, &self->field_1DC, self->gameSettings_30C, self->unitInstance_3FC->field_9C8);
        }
        exe::ShipAiPathSearch_Tick(self->shipAiPathPlan_2F8, x1);
        auto* shipAiPathPlan_2F84 = self->shipAiPathPlan_2F8.get();
        if (shipAiPathPlan_2F84->state > 3) {
            auto* shipAiPathPlan_2F4 = self->shipAiPathPlan_2F4.get();
            self->field_2FC = 0;
            self->shipAiPathPlan_2F4.address = addressOf(shipAiPathPlan_2F84);
            self->shipAiPathPlan_2F8.address = addressOf(shipAiPathPlan_2F4);
        }
        return;
    }
    const s32 value_9C8 = self->unitInstance_3FC->field_9C8;
    auto* vector2f3 = &self->field_1DC;
    if (exe::ShipAi_RequestPathPlan(self->shipAiPathPlan_2F4, &self->field_184, vector2f3, self->gameSettings_30C, value_9C8)) {
        exe::ShipAiPathSearch_Tick(self->shipAiPathPlan_2F4, x1);
        return;
    }
    auto* shipAiPathPlan_2F42 = self->shipAiPathPlan_2F4.get();
    if (shipAiPathPlan_2F42->state != 0) shipAiPathPlan_2F42->state = 2;
    auto* shipAiPathPlan_2F85 = self->shipAiPathPlan_2F8.get();
    self->field_2FC = 1;
    auto* first = shipAiPathPlan_2F85->first.get();
    if (first) callVirtual(first, 0, {1});
    shipAiPathPlan_2F85->current = 0;
    shipAiPathPlan_2F85->first.address = 0;
    shipAiPathPlan_2F85->value2c4 = 0;
    shipAiPathPlan_2F85->field_38 = 0;
    shipAiPathPlan_2F85->best = 1e+07f;
    shipAiPathPlan_2F85->state = 0;
    auto* shipAiPathPlan_2F86 = self->shipAiPathPlan_2F8.get();
    exe::ShipAi_RequestPathPlan(shipAiPathPlan_2F86, &self->field_184, vector2f3, self->gameSettings_30C, self->unitInstance_3FC->field_9C8);
}

// 9EF230
void ShipAi_RefreshObstacleSectors(ShipAi* self) {
    const float bodyAxisSpeed = exe::UnitController_GetBodyAxisSpeed(self->unitInstance_3FC->unitController_1018);
    auto* unitInstance_3FC = self->unitInstance_3FC.get();
    auto* vehicleClass_538 = unitInstance_3FC->vehicleClass_538.get();
    float x = vehicleClass_538->shipSpeed * 0.1f;
    if (bodyAxisSpeed > x) x = bodyAxisSpeed;
    const float x2 = x + 3.0f;
    const s32 value_A18 = self->field_A18;
    const bool yes = value_A18 >= 2;
    s32 value = value_A18 & 0x80000001u;
    const float x3 = x2 * x2 / vehicleClass_538->field_508 * 0.55f + floatOf(unitInstance_3FC->field_9C8) * 0.6f;
    if (value < 0) value = ((value - 1) | 0xFFFFFFFEu) + 1;
    const bool yes2 = value != 0;
    if (value_A18 < 3) {
        self->field_A18 = value_A18 + 1;
    }
    else {
        self->field_A18 = 0;
    }
    if (yes2 < 6) {
        auto* shipAi = advance(self, (yes2 + yes * 6) * 44 + 2056);
        s32 value2 = (u32(5 - yes2) >> 1) + 1;
        for (;;) {
            shipAi->navigation = x3;
            exe::ShipAi_ScanObstacleSector(shipAi, self);
            shipAi = advance(shipAi, 88);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
}

// 9F0100
// to polish: block left with break, long
void ShipAi_OrderTailNeighbourPass(ShipAi* self, float x1) {
    Object_22 local{};
    if (self->field_35C == 0) {
        local.field_28 = bitsOf(exe::UnitController_GetBodyAxisSpeed(self->unitInstance_3FC->unitController_1018));
        local.field_28 &= 0x7FFFFFFFu;
        if (1.0f > floatOf(local.field_28)) {
            if (self->field_604 <= 0) return;
            auto* object = &self->field_608;
            s32 value = 0;
            for (;;) {
                if (exe::ShipAi_NeighbourPassSideGate(object->shipAi_0, self->unitInstance_3FC, x1)) {
                    auto* shipAi_0 = object->shipAi_0.get();
                    shipAi_0->field_88 = 0;
                    shipAi_0->field_75 = 0;
                }
                ++value;
                object = advance(object, 4);
                if (value >= self->field_604) return;
            }
        }
    }
    if (self->field_604 <= 0) return;
    auto* object2 = &self->field_608;
    s32 value2 = 0;
    s32 value3 = 0;
    do {
        if (exe::ShipAi_NeighbourPassSideGate(object2->shipAi_0, self->unitInstance_3FC, x1)) value2 = 1;
        ++value3;
        object2 = advance(object2, 4);
    } while (value3 < self->field_604);
    if (u8(value2) == 0) return;
    auto* unitInstance_3FC = self->unitInstance_3FC.get();
    Object_22 local2{};
    local2.field_10 = self->field_184.field_0;
    local2.field_14 = self->field_184.field_4;
    float result = callVirtualFloat(unitInstance_3FC, 20 /* GetHullHeading */);
    const s32 value_35C = self->field_35C;
    local2.field_0 = self->field_1AC;
    const float x_1B0 = self->field_1B0;
    local.field_27 = 0;
    local2.field_4 = x_1B0;
    if (value_35C == 2) {
        result = exe::Math_AddWrappedAngle(result, 0x40490fdb);
        local2.field_0 = -0.0f - local2.field_0;
        local2.field_4 = -0.0f - local2.field_4;
    }
    u32 value_28{};
    s32 value4{};
    do {
        const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(self->field_324, result);
        const s32 singleton = exe::GameSettings_GetSingleton(0);
        float x = 1.5707964f - self->field_324;
        value_28 = singleton + 384;
        local.field_28 = value_28;
        if (std::fabs(subtractWrappedAngle) > 0.08726647f) {
            local.field_8 = x;
            const float x_8 = local.field_8;
            if (0.0f > x_8) local.field_8 = x_8 + 6.2831855f;
            local.field_18 = float(std::cos(double(local.field_8)));
            const float x_18 = local.field_18;
            const float x2 = float(std::sin(double(local.field_8)));
            const s32 value_35C2 = self->field_35C;
            const float x3 = -0.0f - x_18;
            local2.field_18 = x_18;
            local2.field_1C = x2;
            local2.field_8 = x2;
            local2.field_C = x3;
            local.field_0 = -0.0f - x2;
            local.field_4 = -0.0f - x3;
            local.field_27 = 1;
            if (value_35C2 == 2) {
                if (!(0.0f > subtractWrappedAngle)) {
                    const float x_190 = self->field_190;
                    local.field_1C = self->field_18C;
                    local.field_20 = x_190;
                    const float x_3CC = self->field_3CC;
                    local.field_10 = x_3CC * local.field_0;
                    local.field_14 = x_3CC * local.field_4;
                    local.field_0 = local.field_10 + local.field_1C;
                    local.field_4 = local.field_14 + local.field_20;
                    local.field_2C = local.field_0;
                    local.field_30 = local.field_4;
                    value4 = 0;
                    break;
                }
                const float x_198 = self->field_198;
                local.field_1C = self->field_194;
                local.field_20 = x_198;
                const float x_3CC2 = self->field_3CC;
                local.field_10 = x_3CC2 * x2;
                local.field_14 = x_3CC2 * local2.field_C;
                local.field_0 = local.field_10 + local.field_1C;
                local.field_4 = local.field_14 + local.field_20;
                local.field_2C = local.field_0;
                local.field_30 = local.field_4;
            }
            else {
                if (subtractWrappedAngle > 0.0f) {
                    const float x_1982 = self->field_198;
                    local.field_1C = self->field_194;
                    local.field_20 = x_1982;
                    const float x_3CC3 = self->field_3CC;
                    local.field_10 = x_3CC3 * local.field_0;
                    local.field_14 = x_3CC3 * local.field_4;
                    local.field_0 = local.field_10 + local.field_1C;
                    local.field_4 = local.field_14 + local.field_20;
                    local.field_2C = local.field_0;
                    local.field_30 = local.field_4;
                    value4 = 0;
                    break;
                }
                const float x_1902 = self->field_190;
                local.field_1C = self->field_18C;
                local.field_20 = x_1902;
                const float x_3CC4 = self->field_3CC;
                local.field_10 = x_3CC4 * x2;
                local.field_14 = x_3CC4 * local2.field_C;
                local.field_0 = local.field_10 + local.field_1C;
                local.field_4 = local.field_14 + local.field_20;
                local.field_2C = local.field_0;
                local.field_30 = local.field_4;
            }
        }
        else {
            local.field_2C = local2.field_10;
            local.field_30 = local2.field_14;
            if (0.0f > x) x += 6.2831855f;
            local.field_18 = float(std::cos(double(x)));
            const float x_182 = local.field_18;
            const float x4 = float(std::sin(double(x)));
            local.field_10 = -x4;
            const float x_3CC5 = self->field_3CC;
            local2.field_1C = x4;
            local2.field_8 = x4;
            local2.field_18 = x_182;
            const float x5 = -0.0f - x_182;
            local.field_14 = -0.0f - x5;
            local.field_0 = local.field_10 * x_3CC5;
            local2.field_C = x5;
            local.field_4 = x_3CC5 * local.field_14;
            local.field_10 = local.field_0 + local2.field_10;
            local.field_14 = local.field_4 + local2.field_14;
            local.field_1C = local.field_10;
            local.field_20 = local.field_14;
        }
        value4 = 1;
    } while (false);
    const s32 value_604 = self->field_604;
    local.field_18 = 0.0f;
    Object_22 local3{};
    u32 local4[2]{};
    u32 local5[2]{};
    u32 local6[2]{};
    if (value_604 > 0) {
        auto* object3 = &self->field_608;
        Object_23* result2{};
        UnitInstance* unitInstance_3FC2{};
        Object_23* result3{};
        u32 value_282{};
        Object_23* result4{};
        float x_10{};
        float x_30{};
        float x_14{};
        float x_34{};
        bool leave{};
        float x_20{};
        float x6{};
        float x_38{};
        float x_C{};
        float x_3C{};
        float x7{};
        ShipAi* shipAi_02{};
        float x8{};
        float x9{};
        float x_3CC6{};
        for (;;) {
            if (exe::ShipAi_NeighbourPassSideGate(object3->shipAi_0, self->unitInstance_3FC, 0)) {
                auto* shipAi_03 = object3->shipAi_0.get();
                local2.field_28 = bitsOf(shipAi_03->field_44 - local.field_2C);
                local2.field_2C = shipAi_03->field_48 - local.field_30;
                const float x_28 = floatOf(local2.field_28);
                local.field_0 = x_28;
                const float x_2C = local2.field_2C;
                local.field_4 = x_2C;
                local.field_C = x_2C * local2.field_1C + x_28 * local2.field_18;
                const float x_3E4 = self->field_3E4;
                const float x10 = local.field_27 == 0 ? -(x_3E4 + 2e+02f) : -x_3E4;
                const float x_C2 = local.field_C;
                if (x_C2 >= x10) {
                    if (x_C2 > self->field_32C + pointer<Object_11>(value_28)->field_48) {
                        auto* shipAi_04 = object3->shipAi_0.get();
                        shipAi_04->field_88 = 0;
                        shipAi_04->field_75 = 0;
                        value_28 = local.field_28;
                        object3->shipAi_0->field_7C = 0.9f;
                    }
                    else {
                        auto* shipAi_05 = object3->shipAi_0.get();
                        local.field_8 = x_28 * local2.field_8 + x_2C * local2.field_C;
                        const float x_82 = local.field_8;
                        local.field_C = x_82;
                        local.field_C = floatOf(bitsOf(local.field_C) & 0x7FFFFFFFu);
                        if (local.field_C > shipAi_05->field_5C + pointer<Object_11>(value_28)->field_4C) {
                            shipAi_05->field_88 = 0;
                            shipAi_05->field_75 = 0;
                            value_28 = local.field_28;
                            object3->shipAi_0->field_7C = 0.9f;
                        }
                        else {
                            const s32 value_88 = shipAi_05->field_88;
                            float x11{};
                            if (value_88 == 1) {
                                x11 = -0.0f - self->unitInstance_3FC->field_9CC;
                            }
                            else {
                                x11 = value_88 != 2 ? 0.0f : self->unitInstance_3FC->field_9CC;
                            }
                            if (x_82 >= x11) {
                                exe::ShipAi_NeighbourPostPassSide(shipAi_05, self->unitInstance_3FC, 1);
                                value_28 = local.field_28;
                                object3->shipAi_0->field_7C = 0.9f;
                            }
                            else {
                                exe::ShipAi_NeighbourPostPassSide(shipAi_05, self->unitInstance_3FC, 2);
                                value_28 = local.field_28;
                                object3->shipAi_0->field_7C = 0.9f;
                            }
                        }
                    }
                }
                else {
                    do {
                        shipAi_02 = object3->shipAi_0.get();
                        result2 = exe::ShipAi_ObstacleNodeSupportPoint(shipAi_02, local5, &local2);
                        local.field_34 = result2->field_0;
                        local.field_38 = result2->field_4;
                        local2.field_30 = local.field_34 - local2.field_10;
                        local2.field_34 = local.field_38 - local2.field_14;
                        x_30 = local2.field_30;
                        local.field_0 = x_30;
                        x_34 = local2.field_34;
                        local.field_4 = x_34;
                        local.field_C = x_30 * local2.field_0 + x_34 * local2.field_4;
                        leave = false;
                        if (local.field_C > -(x_3E4 + 2e+02f)) {
                            local.field_10 = local.field_1C - shipAi_02->field_44;
                            local.field_14 = local.field_20 - shipAi_02->field_48;
                            x_10 = local.field_10;
                            local.field_0 = x_10;
                            x_14 = local.field_14;
                            local.field_4 = x_14;
                            local.field_C = x_10 * x_10 + x_14 * x_14;
                            x_C = local.field_C;
                            if (x_C > 1e-10) {
                                local.field_C = std::sqrt(x_C);
                                local.field_8 = local.field_C;
                            }
                            else {
                                local.field_8 = 0.0f;
                            }
                            do {
                                unitInstance_3FC2 = self->unitInstance_3FC.get();
                                if (u8(value4) == 0) {
                                    if (shipAi_02->field_88 != 1) {
                                        x7 = unitInstance_3FC2->field_9CC + local.field_8;
                                        break;
                                    }
                                }
                                else if (shipAi_02->field_88 != 2) {
                                    x7 = unitInstance_3FC2->field_9CC + local.field_8;
                                    break;
                                }
                                x7 = local.field_8 - unitInstance_3FC2->field_9CC;
                            } while (false);
                            local.field_8 = x7;
                            x_3CC6 = self->field_3CC;
                            if (x_3CC6 >= local.field_8) {
                                local3.field_0 = -0.0f - local.field_10;
                                local3.field_4 = -0.0f - local.field_14;
                                result3 = exe::ShipAi_ObstacleNodeSupportPoint(shipAi_02, local4, &local3);
                                local.field_34 = result3->field_0;
                                value_282 = local.field_28;
                                local.field_38 = result3->field_4;
                                local2.field_20 = local.field_1C - local.field_34;
                                at<float>(&local2, 36) = local.field_20 - local.field_38;
                                x_20 = local2.field_20;
                                local.field_0 = x_20;
                                x6 = at<float>(&local2, 36);
                                local.field_4 = x6;
                                if (x_3CC6 > pointer<Object_11>(value_282)->field_4C) {
                                    x8 = self->field_3CC - pointer<Object_11>(value_282)->field_4C;
                                    local.field_C = x6 * x6 + x_20 * x_20;
                                    if (x8 * x8 > local.field_C) break;
                                }
                                exe::ShipAi_NeighbourPostPassSide(shipAi_02, unitInstance_3FC2, (u8(value4) != 0) + 1);
                                value_28 = local.field_28;
                                object3->shipAi_0->field_7C = 0.9f;
                                leave = true;
                            }
                            else {
                                result4 = exe::ShipAi_ObstacleNodeSupportPoint(shipAi_02, local6, &local);
                                local.field_34 = result4->field_0;
                                local.field_38 = result4->field_4;
                                local2.field_38 = local.field_1C - local.field_34;
                                local2.field_3C = local.field_20 - local.field_38;
                                x_38 = local2.field_38;
                                local.field_0 = x_38;
                                x_3C = local2.field_3C;
                                local.field_4 = x_3C;
                                x9 = self->field_3CC + at<float>(pointer<u8>(local.field_28), 76);
                                local.field_C = x_3C * x_3C + x_38 * x_38;
                                if (!(local.field_C > x9 * x9)) {
                                    exe::ShipAi_NeighbourPostPassSide(shipAi_02, unitInstance_3FC2, (u8(value4) != 0 ? -1 : 0) + 2);
                                    value_28 = local.field_28;
                                    object3->shipAi_0->field_7C = 0.9f;
                                    leave = true;
                                }
                            }
                        }
                    } while (false);
                    if (!leave) {
                        shipAi_02->field_75 = 0;
                        shipAi_02->field_88 = 0;
                        value_28 = local.field_28;
                        object3->shipAi_0->field_7C = 0.9f;
                    }
                }
            }
            const s32 value5 = s32(bitsOf(local.field_18)) + 1;
            object3 = advance(object3, 4);
            const s32 value_6042 = self->field_604;
            local.field_18 = floatOf(value5);
            if (value5 >= value_6042) return;
        }
    }
}

// 9F0AD0
// to polish: 12 places without a name
void ShipAi_AdmitTorpedoContactTrack_Provisional(ShipAi* self, s32 arg1) {
    const s32 value_400 = self->field_400;
    if (value_400 >= 128) return;
    if (value_400 > 0) {
        auto* object = &self->field_404;
        s32 value = 0;
        do {
            auto* gameSettings_0 = object->gameSettings_0.get();
            if (gameSettings_0->field_48 == arg1) {
                const s32 singleton = exe::GameSettings_GetSingleton(gameSettings_0);
                at<float>(pointer<u8>(at<s32>(&self->field_404, value * 4)), 20) = pointer<Entity>(singleton)->field_1F0 + 1.0f;
                return;
            }
            ++value;
            object = advance(object, 4);
        } while (value < self->field_400);
    }
    auto* object_24 = g_F8A688.get();
    const s32 value2 = self->unitInstance_3FC->field_390 * 36;
    float uniformFloatRange = exe::Random_UniformFloatRange(1, at<s32>(&object_24->items_0, value2 + 16), at<s32>(&object_24->items_0, value2 + 20));
    auto* object_242 = g_F8A688.get();
    const float x = at<float>(&object_242->items_0, value2 + 24);
    const float x_9C8 = floatOf(self->unitInstance_3FC->field_9C8);
    if (x_9C8 > x) uniformFloatRange = x_9C8 / x * uniformFloatRange;
    float uniformFloatRange2 = exe::Random_UniformFloatRange(1, at<s32>(&object_242->items_0, value2 + 28), at<s32>(&object_242->items_0, value2 + 32));
    auto* object_243 = g_F8A688.get();
    if (pointer<EntityPose>(arg1)->field_49C != 0) uniformFloatRange2 = at<float>(object_243, value2 + 36) + uniformFloatRange2;
    const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, at<s32>(object_243, value2 + 40), at<s32>(object_243, value2 + 44));
    if (pointer<EntityPose>(arg1)->recon_54.get() == self->unitInstance_3FC->recon_54.get()) {
        if (uniformFloatRange > 25.0f) {
            uniformFloatRange2 = 0.0f;
        }
        else {
            uniformFloatRange2 = 0.0f;
            uniformFloatRange = 25.0f;
        }
    }
    auto* allocate2 = as<ShipAi>(allocate(104u));
    Object_27* provisional{};
    if (!allocate2) {
        provisional = nullptr;
    }
    else {
        provisional = exe::ShipAi_ContactTrackConstruct_Provisional(allocate2, 5.0f, 12.0f, (uniformFloatRange3 + pointer<EntityPose>(arg1)->field_314->field_E4) * uniformFloatRange, arg1, uniformFloatRange2, uniformFloatRange3, 1);
    }
    at<s32>(&self->field_404, self->field_400 * 4) = addressOf(provisional);
    ++self->field_400;
}

// 9F0D20
void ShipAi_NeighbourListAdd(ShipAi* self, s32 arg1) {
    if (self->field_604 >= 128 || (self->unitInstance_3FC->field_6B8 >= 0 && arg1 != 0 && callVirtual<bool>(pointer<void>(arg1), 23, {8}))) {
        return;
    }
    if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(self->unitInstance_3FC->vehicleClass_538) && !callVirtual<bool>(self->unitInstance_3FC.get(), 23 /* IsKindOf */, {8})) {
        auto* recon_54 = pointer<EntityPose>(arg1)->recon_54.get();
        auto* unitInstance_3FC = self->unitInstance_3FC.get();
        if (unitInstance_3FC->recon_54.get() != recon_54 && recon_54 != pointer<Recon>(0x2) && callVirtual<bool>(pointer<void>(arg1), 23, {8})) {
            return;
        }
    }
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    const float x = pointer<Entity>(singleton)->field_180.field_14 + 1.2f;
    if (self->field_604 > 0) {
        auto* object = &self->field_608;
        s32 value = 1;
        s32 value2 = 0;
        do {
            auto* shipAi_0 = object->shipAi_0.get();
            if (shipAi_0->deadline158 == arg1) {
                if (x > shipAi_0->field_78) shipAi_0->field_78 = x;
                value = 0;
            }
            ++value2;
            object = advance(object, 4);
        } while (value2 < self->field_604);
        if (u8(value) == 0) return;
    }
    auto* allocate2 = as<ShipAi>(allocate(144u));
    ShipAi* obstacleNodeConstruct{};
    if (!allocate2) {
        obstacleNodeConstruct = nullptr;
    }
    else {
        obstacleNodeConstruct = exe::ShipAi_ObstacleNodeConstruct(allocate2, arg1, self, x);
    }
    at<s32>(&self->field_608, self->field_604 * 4) = addressOf(obstacleNodeConstruct);
    ++self->field_604;
}

// 9F0EA0
// to polish: block left with break
void ShipAi_NeighbourListRefresh(ShipAi* self, s32 extra, float x1) {
    auto* unitInstance_3FC = self->unitInstance_3FC.get();
    if (unitInstance_3FC->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unitInstance_3FC, extra);
    const s32 place = unitInstance_3FC->place;
    const s32 value_104 = unitInstance_3FC->field_104;
    struct { Object_29 part; u8 rest[4]; } local_{};
    Object_29& local = local_.part;
    auto* result = callVirtual<Vec3*>(self->unitInstance_3FC.get(), 13 /* GetVelocityVector */, {&local});
    const float z = result->z;
    const float x = result->x;
    u32 value = bitsOf(z);
    const float x2 = floatOf(value);
    local.field_0 = x;
    local.field_4 = z;
    const float x3 = x2 * x2 + x * x;
    const float x4 = !(x3 > 1e-10) ? 0.0f : std::sqrt(x3);
    auto* unitInstance_3FC2 = self->unitInstance_3FC.get();
    auto* vehicleClass_538 = unitInstance_3FC2->vehicleClass_538.get();
    const s32 singleton = exe::GameSettings_GetSingleton(unitInstance_3FC2);
    const float x5 = vehicleClass_538->shipSpeed * pointer<Entity>(singleton)->field_180.field_38;
    if (0.001f > x4) {
        local.field_0 = 0.0f;
        local.field_4 = 0.0f;
    }
    else if (x5 > x4) {
        const float x6 = x5 / x4;
        local.field_0 = x6 * x;
        local.field_4 = x6 * floatOf(value);
    }
    auto* unitInstance_3FC3 = self->unitInstance_3FC.get();
    const float x7 = floatOf(unitInstance_3FC3->field_9C8) * 0.55f;
    const float x8 = unitInstance_3FC3->field_9CC * 0.75f;
    if (self->field_604 > 0) {
        auto* object = &self->field_608;
        s32 value2 = 0;
        s32 value3 = 0;
        s32 value4 = 0;
        Recon* recon_3F0{};
        Object_9* weaponDirectorDirect{};
        s32 singleton2{};
        Recon* recon{};
        UnitInstance* unitInstance_3FC4{};
        do {
            auto* shipAi_0 = object->shipAi_0.get();
            const float x9 = shipAi_0->field_78 - x1;
            shipAi_0->field_78 = x9;
            if (x9 > 0.0f) {
                const s32 deadline158 = shipAi_0->deadline158;
                if (deadline158 != 0 && pointer<EntityPose>(deadline158)->field_5E == 0) {
                    do {
                        exe::ShipAi_NeighbourNearBoxRefresh(shipAi_0, &local);
                        recon = pointer<Recon>(at<s32>(pointer<u8>(shipAi_0->deadline158), 84));
                        if (s32(self->recon_3F0.address) < 0) {
                            value &= 0xFFFFFF00u;
                        }
                        else {
                            unitInstance_3FC4 = self->unitInstance_3FC.get();
                            weaponDirectorDirect = exe::UnitInstance_WeaponDirectorDirect(unitInstance_3FC4);
                            if (weaponDirectorDirect->field_241 == 0) {
                                value &= 0xFFFFFF00u;
                            }
                            else {
                                singleton2 = exe::GameSettings_GetSingleton(unitInstance_3FC4);
                                if (pointer<Entity>(singleton2)->next == 0) {
                                    value &= 0xFFFFFF00u;
                                }
                                else {
                                    if (recon != pointer<Recon>(0x3)) {
                                        recon_3F0 = self->recon_3F0.get();
                                        if (recon_3F0 != pointer<Recon>(0x3) && recon != recon_3F0) {
                                            value &= 0xFFFFFF00u;
                                            break;
                                        }
                                    }
                                    value = (value & 0xFFFFFF00u) | 1;
                                }
                            }
                        }
                    } while (false);
                    const s32 value_1BC = self->field_1BC;
                    exe::ShipAi_NeighbourAvoidBoxRefresh(shipAi_0, place, value_104, local.field_0, local.field_4, x7, x8, value_1BC, self->field_1C0, value);
                    value2 = value4;
                }
                else {
                    shipAi_0->field_68 = 1;
                }
                if (value2 > 0) at<s32>(&self->field_608, (value3 - value2) * 4) = addressOf(shipAi_0);
            }
            else {
                exe::ObservedOwnerBase_Destroy(shipAi_0);
                exe::free(shipAi_0);
                ++value2;
                value4 = value2;
            }
            object = advance(object, 4);
            ++value3;
        } while (value3 < self->field_604);
        if (value2 > 0) self->field_604 -= value2;
    }
}

// 9F1160
// to polish: block left with break
ShipAi* ShipAi_BrainRecordConstruct(ShipAi* self, s32 arg1) {
    ShipAi* allocate2{};
    do {
        self->turnBudget08 = kTable_ShipAi;
        exe::ShipAi_NavigationBlockConstruct(&self->navigation, arg1);
        self->ship = arg1;
        self->type.address = pointer<EntityPose>(arg1)->field_538.address;
        self->skill = pointer<EntityPose>(arg1)->field_73C;
        const s32 value = callVirtual<bool>(pointer<void>(arg1), 23, {8}) ? arg1 : 0;
        self->submarine = value;
        self->director.address = pointer<EntityPose>(arg1)->entityCommand_738.address;
        if (value != 0) {
            allocate2 = as<ShipAi>(allocate(4u));
            if (allocate2) {
                allocate2->turnBudget08 = self->submarine;
                break;
            }
        }
        allocate2 = nullptr;
    } while (false);
    self->shipAi_AC4.address = addressOf(allocate2);
    self->knowsTubes = 0;
    self->field_AD0 = 0;
    self->field_AD4 = 0;
    self->field_AD8 = 0;
    self->field_AE0 = 0;
    self->field_AE4 = 0;
    self->field_AE8 = 0;
    self->mostThrottle = 1.0f;
    self->field_AF4 = 3;
    self->field_AFC = 0;
    self->field_B00 = 0;
    self->field_B04 = 0;
    self->field_B0C = 0;
    self->field_B08 = 1;
    self->field_AF8 = kTable_ShipAi_;
    self->target = 0;
    self->field_B24 = 0;
    self->knowsGoal = 1;
    self->goal = g_F87574;
    self->field_B30 = g_F87578;
    self->field_B34 = g_F8757C;
    self->field_B38 = 0;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 1.0f, 2.0f);
    self->warningInterval = uniformFloatRange;
    self->warningLeft = -exe::Random_UniformFloatRange(1, 0, uniformFloatRange);
    self->field_B44 = 1.0f;
    self->field_B48 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_B4C = 1.0f;
    self->field_B50 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_B54 = 2.0f;
    self->field_B58 = -exe::Random_UniformFloatRange(1, 0, 2.0f);
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    const s32 singleton2 = exe::GameSettings_GetSingleton(0);
    self->field_B44 = exe::Random_UniformFloatRange(1, pointer<Entity>(singleton2)->field_1EC, pointer<Entity>(singleton)->field_1F0);
    const s32 singleton3 = exe::GameSettings_GetSingleton(0);
    const s32 singleton4 = exe::GameSettings_GetSingleton(0);
    self->field_B4C = exe::Random_UniformFloatRange(1, pointer<Entity>(singleton4)->field_180.field_10, pointer<Entity>(singleton3)->field_180.field_14);
    self->shipAi_4.address = addressOf(exe::CriticalSection_Create());
    return self;
}

// 9F39C0
// to polish: 4 places without a name
ShipAi* ShipAi_BrainConstruct(ShipAi* self, s32 arg1) {
    exe::ShipAi_BrainRecordConstruct(self, arg1);
    auto* botStateRegistry = &self->field_B5C;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* shipAi = advance(self, 2928);
    self->turnBudget08 = kTable_ShipAi__;
    botStateRegistry->profileWord00 = kTable_ShipAi___;
    shipAi->shipAi_4.address = addressOf(self);
    shipAi->turnBudget08 = kTable_ShipAi____;
    shipAi->navigation = -99.0f;
    shipAi->value14c = -99.0f;
    self->shipAi_B84.address = addressOf(self);
    self->field_B80 = kTable_ShipAi_____;
    self->shipAi_B90.address = addressOf(self);
    self->field_B8C = kTable_ShipAi______;
    self->field_BB8 = 1;
    self->field_B94 = 0;
    auto* shipAi2 = advance(self, 3040);
    shipAi2->shipAi_4.address = addressOf(self);
    shipAi2->turnBudget08 = kTable_ShipAi_______;
    shipAi2->value14c = 1.0f;
    shipAi2->value170 = 0;
    shipAi2->field_11 = 0;
    self->shipAi_C08.address = addressOf(self);
    self->field_C04 = kTable_ShipAi________;
    self->shipAi_C10.address = addressOf(self);
    self->field_C0C = kTable_ShipAi_________;
    self->field_C14 = 0;
    exe::ShipAi_AttackMoveConstruct(advance(self, 3096), self);
    exe::ShipAiSubAttack_Construct(&self->field_2124, self);
    self->shipAi_2200.address = addressOf(self);
    self->field_21FC = kTable_ShipAi__________;
    self->field_2204 = 0;
    exe::BotStateRegistry_Add(botStateRegistry, kText_cruise, shipAi);
    exe::BotStateRegistry_Add(botStateRegistry, kText_stop, &self->field_B80);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow, &self->field_B8C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land, shipAi2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_movetopos, &self->field_C04);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveonpath, &self->field_C0C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_attackmove, advance(self, 3096));
    exe::BotStateRegistry_Add(botStateRegistry, kText_sub_attack, &self->field_2124);
    exe::BotStateRegistry_Add(botStateRegistry, kText_kamikaze_attack, &self->field_21FC);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9F0EA0(Cpu& c) { enterPrivate(c, 1, [&] { return ShipAi_NeighbourListRefresh(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleSideAccepted), "auto_ai", "ShipAi_ObstacleSideAccepted", GAME_MEMBER(ShipAi_ObstacleSideAccepted)},
    {EXE_ROW(fn::planes::BSP_UnitBot_ComputeThrottleCeiling), "auto_ai", "UnitBot_ComputeThrottleCeiling", GAME_MEMBER(UnitBot_ComputeThrottleCeiling)},
    {EXE_ROW(fn::ships::BSP_ShipAi_SelectNavigationLayer), "auto_ai", "ShipAi_SelectNavigationLayer", GAME_MEMBER(ShipAi_SelectNavigationLayer)},
    {EXE_ROW(fn::ships::BSP_ShipAi_RefreshPathPlan), "auto_ai", "ShipAi_RefreshPathPlan", GAME_MEMBER(ShipAi_RefreshPathPlan)},
    {EXE_ROW(fn::ships::BSP_ShipAi_RefreshObstacleSectors), "auto_ai", "ShipAi_RefreshObstacleSectors", GAME_MEMBER(ShipAi_RefreshObstacleSectors)},
    {EXE_ROW(fn::ships::BSP_ShipAi_OrderTailNeighbourPass), "auto_ai", "ShipAi_OrderTailNeighbourPass", GAME_MEMBER(ShipAi_OrderTailNeighbourPass)},
    {EXE_ROW(fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional), "auto_ai", "ShipAi_AdmitTorpedoContactTrack_Provisional", GAME_MEMBER(ShipAi_AdmitTorpedoContactTrack_Provisional)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourListAdd), "auto_ai", "ShipAi_NeighbourListAdd", GAME_MEMBER(ShipAi_NeighbourListAdd)},
    {s32(game::exe::fn::ships::BSP_ShipAi_NeighbourListRefresh), "auto_ai", "ShipAi_NeighbourListRefresh", enter_9F0EA0},
    {EXE_ROW(fn::ships::BSP_ShipAi_BrainRecordConstruct), "auto_ai", "ShipAi_BrainRecordConstruct", GAME_MEMBER(ShipAi_BrainRecordConstruct)},
    {EXE_ROW(fn::ships::BSP_ShipAi_BrainConstruct), "auto_ai", "ShipAi_BrainConstruct", GAME_MEMBER(ShipAi_BrainConstruct)},
};
extern "C" const x32::Fn k3a_009ECA20 = GAME_MEMBER(ShipAi_SelectNavigationLayer); extern "C" void k3_009ECA20(x32::Cpu& c) { k3a_009ECA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EF230 = GAME_MEMBER(ShipAi_RefreshObstacleSectors); extern "C" void k3_009EF230(x32::Cpu& c) { k3a_009EF230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0100 = GAME_MEMBER(ShipAi_OrderTailNeighbourPass); extern "C" void k3_009F0100(x32::Cpu& c) { k3a_009F0100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F39C0 = GAME_MEMBER(ShipAi_BrainConstruct); extern "C" void k3_009F39C0(x32::Cpu& c) { k3a_009F39C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC770 = GAME_MEMBER(ShipAi_ObstacleSideAccepted); extern "C" void k3_009EC770(x32::Cpu& c) { k3a_009EC770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC7C0 = GAME_MEMBER(UnitBot_ComputeThrottleCeiling); extern "C" void k3_009EC7C0(x32::Cpu& c) { k3a_009EC7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ED3E0 = GAME_MEMBER(ShipAi_RefreshPathPlan); extern "C" void k3_009ED3E0(x32::Cpu& c) { k3a_009ED3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0AD0 = GAME_MEMBER(ShipAi_AdmitTorpedoContactTrack_Provisional); extern "C" void k3_009F0AD0(x32::Cpu& c) { k3a_009F0AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0D20 = GAME_MEMBER(ShipAi_NeighbourListAdd); extern "C" void k3_009F0D20(x32::Cpu& c) { k3a_009F0D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F1160 = GAME_MEMBER(ShipAi_BrainRecordConstruct); extern "C" void k3_009F1160(x32::Cpu& c) { k3a_009F1160(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
