// xai9e9eb0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9e9eb0y_calls.h"

namespace game::xai9e9eb0y {
namespace {
// 9E9EB0
// to polish: block left with break, long
void ShipAiSubAttack_FireStep(ShipAiSubAttack* self, float x1) {
    auto* shipAi = &self->countdownCc;
    if (self->countdownCc.turnBudget08->entityPose_B20) {
        Math math{};
        do {
            exe::ShipAiSubAttack_RefreshTubeReadiness(self);
            self->seeded.field_1C += x1;
            math.field_0 = exe::ShipAiSubAttack_RangeToTarget(self);
            math.field_8 = exe::Math_InterpolateClamped(self->seeded.field_4C, 0, self->seeded.field_50, 1.0f, math.field_0);
            if (self->seeded.field_38 == 0.0f) {
                if (!(5e+01f > math.field_0)) break;
                self->seeded.field_38 = 1.0f;
                self->seeded.field_40 = 0;
            }
            else {
                if (!(math.field_0 > 8e+01f)) {
                    self->seeded.field_3C += x1;
                    break;
                }
                self->seeded.field_38 = 0.0f;
                self->seeded.field_40 = 1;
            }
            self->seeded.field_3C = 0.0f;
        } while (false);
        const float x = x1 + self->seeded.field_2C;
        math.field_4 = 0.0f;
        Geometry geometry{};
        geometry.field_0 = x;
        const float x_0 = geometry.field_0;
        self->seeded.field_2C = x_0;
        Geometry geometry2{};
        Vector3f vector3f{};
        if (x_0 > 5.0f) {
            bool leave{};
            do {
                leave = false;
                bool yes{};
                if (self->seeded.field_38 == 0.0f) {
                    if (self->seeded.field_28 == 0) {
                        if (self->seeded.field_48 == 0 && self->seeded.field_1C > 3.0f && self->seeded.field_24 > self->seeded.field_20) break;
                        if (self->seeded.field_44 == 0) {
                            leave = true;
                            break;
                        }
                        math.field_C = callVirtualFloat(shipAi->turnBudget08->entityPose_AB4.get(), 20);
                        auto* turnBudget08 = shipAi->turnBudget08.get();
                        auto* entityPose_B20 = turnBudget08->entityPose_B20.get();
                        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(turnBudget08->entityPose_AB4);
                        auto* subtractTo = exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(entityPose_B20), &vector3f, worldPositionRefreshed);
                        geometry2.field_0 = subtractTo->x;
                        geometry2.field_4 = subtractTo->z;
                        const float x_4 = geometry2.field_4;
                        const float x_02 = geometry2.field_0;
                        geometry.field_0 = x_4 * x_4 + x_02 * x_02;
                        if (!(geometry.field_0 > 1.0f)) {
                            leave = true;
                            break;
                        }
                        const float headingAngle = exe::Geometry_HeadingAngle(&geometry2);
                        geometry.field_0 = exe::Math_SubtractWrappedAngle(math.field_C, headingAngle);
                        geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
                        yes = !(1.0471976f > geometry.field_0);
                    }
                    else {
                        if (self->seeded.field_44 == 0 && self->seeded.field_1C > 3.0f && self->seeded.field_20 > self->seeded.field_24) break;
                        if (self->seeded.field_48 == 0) {
                            leave = true;
                            break;
                        }
                        math.field_C = callVirtualFloat(shipAi->turnBudget08->entityPose_AB4.get(), 20);
                        auto* turnBudget082 = shipAi->turnBudget08.get();
                        auto* entityPose_B202 = turnBudget082->entityPose_B20.get();
                        auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(turnBudget082->entityPose_AB4);
                        auto* subtractTo2 = exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(entityPose_B202), &vector3f, worldPositionRefreshed2);
                        geometry2.field_0 = subtractTo2->x;
                        geometry2.field_4 = subtractTo2->z;
                        const float x_42 = geometry2.field_4;
                        const float x_03 = geometry2.field_0;
                        geometry.field_0 = x_42 * x_42 + x_03 * x_03;
                        if (!(geometry.field_0 > 1.0f)) {
                            leave = true;
                            break;
                        }
                        const float headingAngle2 = exe::Geometry_HeadingAngle(&geometry2);
                        geometry.field_0 = exe::Math_SubtractWrappedAngle(math.field_C, headingAngle2);
                        geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
                        yes = !(geometry.field_0 > 2.0943952f);
                    }
                }
                else {
                    if (!(x_0 > self->seeded.field_58 * 0.6f)) {
                        leave = true;
                        break;
                    }
                    math.field_C = callVirtualFloat(shipAi->turnBudget08->entityPose_AB4.get(), 20);
                    if (self->seeded.field_28 == 0) math.field_C = exe::Math_AddWrappedAngle(math.field_C, 0x40490fdb);
                    auto* entityPose_AB4 = shipAi->turnBudget08->entityPose_AB4.get();
                    ShipAiSubAttack* refreshWorld{};
                    if (entityPose_AB4->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_AB4, 0);
                    auto* entityPose_B203 = shipAi->turnBudget08->entityPose_B20.get();
                    if (entityPose_B203->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_B203, refreshWorld);
                    vector3f.field_0 = entityPose_B203->field_FC - entityPose_AB4->field_FC;
                    vector3f.field_8 = entityPose_B203->field_104 - entityPose_AB4->field_104;
                    const float x_04 = vector3f.field_0;
                    geometry2.field_0 = x_04;
                    const float x_8 = vector3f.field_8;
                    geometry2.field_4 = x_8;
                    geometry.field_0 = x_04 * x_04 + x_8 * x_8;
                    if (!(geometry.field_0 > 1.0f)) {
                        leave = true;
                        break;
                    }
                    const float headingAngle3 = exe::Geometry_HeadingAngle(&geometry2);
                    geometry.field_0 = exe::Math_SubtractWrappedAngle(math.field_C, headingAngle3);
                    const u32 value = bitsOf(geometry.field_0) & 0x7FFFFFFFu;
                    geometry.field_0 = floatOf(value);
                    yes = !(geometry.field_0 > 2.3561945f);
                }
                if (yes) leave = true;
            } while (false);
            if (!leave) {
                do {
                    self->seeded.field_2C = 0.0f;
                    if (5.0f > self->seeded.field_1C) {
                        const s32 value_28 = self->seeded.field_28;
                        if (u8(value_28) == 0) {
                            if (self->seeded.field_30 != 0) break;
                        }
                        else if (self->seeded.field_30 == 0) break;
                        math.field_4 = 1e-45f;
                    }
                } while (false);
                const bool yes2 = self->seeded.field_28 == 0;
                self->seeded.field_28 = yes2;
            }
        }
        geometry.field_0 = x1 + self->seeded.field_34;
        const float x_05 = geometry.field_0;
        self->seeded.field_34 = x_05;
        if (x_05 > 3.0f || bitsOf(math.field_4) != 0u) {
            const s32 value_30 = self->seeded.field_30;
            float x_50{};
            float x_06{};
            if (u8(value_30) == 0) {
                x_50 = self->seeded.field_50;
                x_06 = math.field_0;
            }
            else {
                x_50 = math.field_0;
                x_06 = self->seeded.field_4C;
            }
            if (x_06 > x_50 || bitsOf(math.field_4) != 0u) {
                self->seeded.field_30 = u8(value_30) == 0;
                exe::ShipAiSubAttack_RedrawFireBand(self);
            }
        }
        auto* entityPose_B204 = shipAi->turnBudget08->entityPose_B20.get();
        if (entityPose_B204->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_B204, 0);
        auto* entityPose_B205 = shipAi->turnBudget08->entityPose_B20.get();
        vector3f.field_0 = entityPose_B204->field_FC;
        vector3f.field_8 = entityPose_B204->field_104;
        Object_7 local{};
        callVirtual(entityPose_B205, 13, {&local});
        local.field_4 = 0.0f;
        if (math.field_0 > 5e+01f) {
            auto* turnBudget083 = shipAi->turnBudget08.get();
            exe::ShipAiSubAttack_CollectTubes(turnBudget083);
            geometry.field_0 = (math.field_0 - 5e+01f) / turnBudget083->field_AEC;
            const float x2 = !(12.0f > geometry.field_0) ? 12.0f : geometry.field_0;
            geometry.field_0 = x2;
            const float x_07 = geometry.field_0;
            geometry2.field_0 = local.field_0 * x_07;
            geometry2.field_8 = x_07 * local.field_8;
            vector3f.field_0 = geometry2.field_0 + vector3f.field_0;
            vector3f.field_8 = geometry2.field_8 + vector3f.field_8;
        }
        auto* turnBudget084 = shipAi->turnBudget08.get();
        auto* entityPose_AB42 = turnBudget084->entityPose_AB4.get();
        if (entityPose_AB42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_AB42, turnBudget084);
        const float x3 = vector3f.field_0 - entityPose_AB42->field_FC;
        geometry2.field_4 = 0.0f;
        geometry2.field_0 = x3;
        geometry2.field_8 = vector3f.field_8 - entityPose_AB42->field_104;
        auto* normalize = exe::Vector3f_Normalize(&vector3f, &geometry2);
        const float y = normalize->y;
        geometry2.field_0 = normalize->x;
        geometry2.field_4 = y;
        geometry2.field_8 = normalize->z;
        geometry.field_0 = float(std::atan2(double(geometry2.field_8), double(geometry2.field_0)));
        math.field_4 = 1.5707964f - geometry.field_0;
        float x_43 = math.field_4;
        if (0.0f > x_43) {
            math.field_4 = x_43 + 6.2831855f;
            x_43 = math.field_4;
        }
        const s32 value_282 = self->seeded.field_28;
        math.field_4 = math.field_4;
        if (value_282 == 0) math.field_4 = exe::Math_SubtractWrappedAngle(x_43, 0x40490fdb);
        const s32 value_4 = bitsOf(math.field_4);
        math.field_C = exe::Math_SubtractWrappedAngle(callVirtualFloat(shipAi->turnBudget08->entityPose_AB4.get(), 20), value_4);
        const u32 value_0 = bitsOf(math.field_0);
        s32 value2{};
        u32 value_4C{};
        s32 value3{};
        float x_502{};
        if (self->seeded.field_30 == 0) {
            value_4C = bitsOf(self->seeded.field_4C);
            x_502 = self->seeded.field_50;
            value3 = -0x41800000;
            value2 = -0x3FC00000;
        }
        else {
            value_4C = bitsOf(self->seeded.field_50);
            x_502 = self->seeded.field_4C;
            value3 = floatBits(0.25f);
            value2 = floatBits(3.0f);
        }
        do {
            const float interpolateClamped = exe::Math_InterpolateClamped(x_502, value3, value_4C, value2, value_0);
            auto* turnBudget085 = shipAi->turnBudget08.get();
            math.field_0 = interpolateClamped;
            callVirtual(turnBudget085->entityPose_B20.get(), 13, {&local.field_C});
            auto* turnBudget086 = shipAi->turnBudget08.get();
            local.field_10 = 0.0f;
            auto* child_AAC = turnBudget086->field_AAC.get();
            const float x4 = local.field_C * geometry2.field_0 + geometry2.field_4 * 0.0f + local.field_14 * geometry2.field_8;
            geometry.field_0 = x4;
            geometry.field_0 = -geometry.field_0 / child_AAC->field_500;
            float x_08{};
            if (-2.0f > geometry.field_0) {
                x_08 = -2.0f;
            }
            else {
                x_08 = geometry.field_0;
                if (x_08 > 2.0f) {
                    geometry.field_0 = 2.0f;
                    break;
                }
            }
            geometry.field_0 = x_08;
        } while (false);
        const s32 value_283 = self->seeded.field_28;
        math.field_0 -= geometry.field_0;
        float x_09{};
        if (value_283 == 0) {
            x_09 = -0.0f - math.field_0;
            math.field_0 = x_09;
        }
        else {
            x_09 = math.field_0;
        }
        if (0.0f > x_09) {
            geometry.field_0 = -0.25f;
            geometry2.field_0 = -0.5f;
            exe::Math_ClampInPlace(&math, &geometry2, &geometry);
            math.field_4 = exe::Math_SubtractWrappedAngle(math.field_4, 0x40490fdb);
        }
        else {
            geometry2.field_0 = 1.0f;
            geometry.field_0 = 0.25f;
            exe::Math_ClampInPlace(&math, &geometry, &geometry2);
        }
        float x_010{};
        float x_011{};
        do {
            geometry2.field_0 = math.field_C;
            geometry2.field_0 = floatOf(bitsOf(geometry2.field_0) & 0x7FFFFFFFu);
            geometry.field_0 = exe::Math_InterpolateClamped(0x3edf66f3, 1.0f, 0x3f860a92, 0.5f, geometry2.field_0);
            geometry2.field_0 = math.field_C;
            x_010 = math.field_0;
            geometry2.field_0 = floatOf(bitsOf(geometry2.field_0) & 0x7FFFFFFFu);
            x_011 = math.field_0;
            if (geometry2.field_0 > 1.6f) {
                float x_82 = math.field_8;
                float x5{};
                if (self->seeded.field_28 == 0) {
                    if (x_010 > 0.0f) {
                        const float x6 = x_011 + 0.1f;
                        x5 = x_82;
                        x_82 = x6;
                    }
                    else {
                        x5 = x_011 + 0.8f;
                    }
                }
                else if (x_010 > 0.0f) {
                    x5 = 0.8f - x_011;
                }
                else {
                    const float x7 = 0.1f - x_011;
                    x5 = x_82;
                    x_82 = x7;
                }
                if (x_82 > x5) {
                    self->seeded.field_5C = 3.0f;
                    break;
                }
            }
            self->seeded.field_5C -= x1;
        } while (false);
        if (self->seeded.field_5C > 0.0f) {
            const float x8 = !(x_010 > 0.0f) ? 0.5f : -0.5f;
            math.field_0 = x8;
            const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(math.field_4, 0x40490fdb);
            x_010 = math.field_0;
            math.field_4 = subtractWrappedAngle;
            x_011 = math.field_0;
        }
        const float x_012 = geometry.field_0;
        const float x9 = -x_012;
        if (x9 > x_011) {
            x_010 = x9;
        }
        else if (x_011 > x_012) x_010 = geometry.field_0;
        float x_013{};
        do {
            math.field_0 = x_010;
            exe::ShipAi_SetDesiredHeading(shipAi, math.field_4);
            geometry.field_0 = self->seeded.field_60;
            if (0.0f > geometry.field_0 * x_010) {
                --self->seeded.field_64;
                if (self->seeded.field_64 > 0) {
                    x_013 = geometry.field_0;
                    break;
                }
            }
            else {
                self->seeded.field_64 = 3;
            }
            x_013 = math.field_0;
        } while (false);
        auto* object = &shipAi->turnBudget08->seeded;
        object->field_1C8 = 0;
        const float x10 = -1.0f > x_013 ? -1.0f : (x_013 > 1.0f ? 1.0f : x_013);
        object->field_1D0 = x10;
        object->field_1CC = 0;
        self->seeded.field_60 = x_013;
        if (self->seeded.field_38 == 0.0f) {
            if (self->seeded.field_28 == 0) {
                if (self->seeded.field_48 <= 0 || !(1.2f > std::fabs(math.field_C))) {
                    exe::SubmarineUnit_SetDepthLevel(shipAi->turnBudget08->entityPose_AB4, 2);
                    return;
                }
            }
            else if (self->seeded.field_44 <= 0 || !(1.2f > std::fabs(math.field_C))) {
                exe::SubmarineUnit_SetDepthLevel(shipAi->turnBudget08->entityPose_AB4, 2);
                return;
            }
            exe::ShipAiSubAttack_UpdatePeriscopeDepth(self);
            exe::ShipAiSubAttack_RaisePeriscope(self, 1);
        }
        else {
            do {
                auto* entityPose_B206 = shipAi->turnBudget08->entityPose_B20.get();
                if (entityPose_B206) {
                    auto* result = callVirtual<ShipAiSubAttack*>(entityPose_B206, 23, {8});
                    if (u8(addressOf(result)) != 0) {
                        if (entityPose_B206->worldValid == 0) result = exe::EntityPose_RefreshWorld(entityPose_B206, result);
                        auto* entityPose_AB43 = shipAi->turnBudget08->entityPose_AB4.get();
                        if (entityPose_AB43->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_AB43, result);
                        if (!(entityPose_B206->field_100 > entityPose_AB43->field_100)) {
                            exe::ShipAiSubAttack_UpdatePeriscopeDepth(self);
                            break;
                        }
                        exe::SubmarineUnit_SetDepthLevelFromFlag(self);
                        break;
                    }
                }
                auto* turnBudget087 = shipAi->turnBudget08.get();
                auto* entityPose_AB44 = turnBudget087->entityPose_AB4.get();
                const s32 value4 = turnBudget087->field_AB0->field_20 == 0 ? 2 : 3;
                exe::SubmarineUnit_SetDepthLevel(entityPose_AB44, value4);
            } while (false);
            auto* entityPose_AB45 = shipAi->turnBudget08->entityPose_AB4.get();
            if (entityPose_AB45->field_122C != 2) entityPose_AB45->field_122C = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAiSubAttack_FireStep), "auto_ai", "ShipAiSubAttack_FireStep", GAME_MEMBER(ShipAiSubAttack_FireStep)},
};
const bool installed = install(rows);
}  // namespace
}
