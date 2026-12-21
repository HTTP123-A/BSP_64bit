// xai9ec770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/driver_state.h"
#include "own/ai/tube_cache.h"
#include "own/ships/lever_rates.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai9ec770e_calls.h"
#include "own/weapons/director/state/settings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ec770e {
namespace {
// 9EC770
bool ShipAi_ObstacleSideAccepted(ShipAi* self, Recon* recon) {
    if (s32(self->recon_3F0.address) < 0) return false;
    auto* unitInstance_3FC = self->unitInstance_3FC.get();
    auto* weaponDirectorDirect = exe::UnitInstance_WeaponDirectorDirect(unitInstance_3FC);
    if (::weapons::director::shipSettingsOf(weaponDirectorDirect).avoidsShips == 0) return false;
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
    float x_980 = ::ships::controlsOf(child_3FC).throttle;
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
        result = exe::ShipGroup_ControllerAreaKey(pointer<ShipGroup>(::units::roleOf(self->unitInstance_3FC.get()).group));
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
            const s32 mode = game::ai::steeringOf(self).mode;
            if (mode != game::ai::kGoToPointDirectly && mode != game::ai::kGoToPoint) {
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
                    const game::ai::Point goal = game::ai::steeringOf(self).goal;
                    vector2f2.field_0 = goal.x;
                    vector2f2.field_4 = goal.y;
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
        const game::ai::Point goal = game::ai::steeringOf(self).goal;
        auto* vector2f3 = &goal;
        local.field_0 = self->field_318;
        const double value_06 = local.field_0;
        local.field_0 = float(value_06 * value_06);
        vector2f2.field_0 = float(double(self->field_184.field_0) - vector2f3->x);
        vector2f2.field_4 = float(double(self->field_184.field_4) - vector2f3->y);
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

// Hand-written lifetime rows for the captain and its embedded records.
ShipAi* constructBrain(ShipAi* self, s32 shipAddress) {
    self->turnBudget08 = kTable_ShipAi;
    exe::ShipAi_NavigationBlockConstruct(&self->navigation, shipAddress);
    self->ship = shipAddress;
    auto* ship = pointer<EntityPose>(shipAddress);
    self->type.address = ship->field_538.address;
    self->skill = ship->field_73C;
    self->submarine = callVirtual<bool>(ship, 23, {8}) ? shipAddress : 0;
    self->director.address = ship->entityCommand_738.address;
    auto* link = self->submarine ? as<ShipAi>(allocate(4u)) : nullptr;
    if (link) link->turnBudget08 = self->submarine;
    self->shipAi_AC4.address = addressOf(link);

    // The two tube lists are filled on first use.
    game::ai::startTubes(self);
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

    // Keep the random draws in the original order.
    const float interval = exe::Random_UniformFloatRange(1, 1.0f, 2.0f);
    auto& warnings = game::ai::startWarnings(self, interval);
    warnings.left = -exe::Random_UniformFloatRange(1, 0, interval);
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

x32::Rep lifetimeRows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_BrainRecordConstruct), "ai_ships", "constructBrain", GAME_MEMBER(constructBrain)},
};
extern "C" const x32::Fn k3a_009F1160 = GAME_MEMBER(constructBrain); extern "C" void k3_009F1160(x32::Cpu& c) { k3a_009F1160(c); }   // K3 direct target
const bool lifetimeInstalled = install(lifetimeRows);

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleSideAccepted), "auto_ai", "ShipAi_ObstacleSideAccepted", GAME_MEMBER(ShipAi_ObstacleSideAccepted)},
    {EXE_ROW(fn::planes::BSP_UnitBot_ComputeThrottleCeiling), "auto_ai", "UnitBot_ComputeThrottleCeiling", GAME_MEMBER(UnitBot_ComputeThrottleCeiling)},
    {EXE_ROW(fn::ships::BSP_ShipAi_SelectNavigationLayer), "auto_ai", "ShipAi_SelectNavigationLayer", GAME_MEMBER(ShipAi_SelectNavigationLayer)},
    {EXE_ROW(fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional), "auto_ai", "ShipAi_AdmitTorpedoContactTrack_Provisional", GAME_MEMBER(ShipAi_AdmitTorpedoContactTrack_Provisional)},
    {EXE_ROW(fn::ships::BSP_ShipAi_BrainConstruct), "auto_ai", "ShipAi_BrainConstruct", GAME_MEMBER(ShipAi_BrainConstruct)},
};
extern "C" const x32::Fn k3a_009ECA20 = GAME_MEMBER(ShipAi_SelectNavigationLayer); extern "C" void k3_009ECA20(x32::Cpu& c) { k3a_009ECA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F39C0 = GAME_MEMBER(ShipAi_BrainConstruct); extern "C" void k3_009F39C0(x32::Cpu& c) { k3a_009F39C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC770 = GAME_MEMBER(ShipAi_ObstacleSideAccepted); extern "C" void k3_009EC770(x32::Cpu& c) { k3a_009EC770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC7C0 = GAME_MEMBER(UnitBot_ComputeThrottleCeiling); extern "C" void k3_009EC7C0(x32::Cpu& c) { k3a_009EC7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0AD0 = GAME_MEMBER(ShipAi_AdmitTorpedoContactTrack_Provisional); extern "C" void k3_009F0AD0(x32::Cpu& c) { k3a_009F0AD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
