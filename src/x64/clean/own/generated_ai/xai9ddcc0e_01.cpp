// xai9ddcc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/driver_state.h"
#include "own/ai/ranges.h"
#include "own/ai/neighbour.h"
#include "own/ai/ship_navigation.h"
#include "own/ai/zone_search.h"
#include "xai9ddcc0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ddcc0e {
namespace {
// 9DDCC0
void ShipAiDebug_Draw(ShipAiDebug* self) {
    DebugDraw debugDraw2{};
    debugDraw2.field_0 = 1.0f;
    debugDraw2.field_4 = 1.0f;
    debugDraw2.field_8 = 1.0f;
    debugDraw2.field_C = 1.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    DebugDraw debugDraw{};
    debugDraw.field_0 = self->field_18C;
    const float x_190 = self->field_190;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_190;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 5.0f, &debugDraw2, 1);
    debugDraw2.field_0 = 1.0f;
    debugDraw2.field_4 = 1.0f;
    debugDraw2.field_8 = 1.0f;
    debugDraw2.field_C = 1.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    debugDraw.field_0 = self->field_194;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = self->field_198;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 5.0f, &debugDraw2, 1);
    auto* child_3FC = self->field_3FC.get();
    if (child_3FC) {
        const s32 global_E0E300 = g_E0E300;
        if (global_E0E300 < 0 || child_3FC->field_174 == global_E0E300) {
            const auto& plans = game::ai::planChoiceOf(self);
            game::ai::drawPlan(self->field_2FC == 0 ? plans.followed : plans.worked);
            if (!(g_F8A6EC & 1)) {
                global<u32>(game::exe::var::data::data_F8A6EC) |= 1;
                g_F8A6DC = 0.0f;
                g_F8A6E0 = 1.0f;
                g_F8A6E4 = 1.0f;
                g_F8A6E8 = 1.0f;
            }
            const float x_3C8 = self->field_3C8;
            debugDraw.field_4 = 1.0f;
            debugDraw2.field_0 = self->field_18C;
            debugDraw2.field_4 = 5.0f;
            const float x_1902 = self->field_190;
            debugDraw.field_0 = 0.0f;
            debugDraw.field_8 = 0.0f;
            debugDraw2.field_8 = x_1902;
            exe::DebugDraw_CircleAroundAxis(&debugDraw2, &debugDraw, x_3C8, game::exe::var::data::data_F8A6DC, 64);
            if (!(g_F8A6EC & 1)) {
                global<u32>(game::exe::var::data::data_F8A6EC) |= 1;
                g_F8A6DC = 0.0f;
                g_F8A6E0 = 1.0f;
                g_F8A6E4 = 1.0f;
                g_F8A6E8 = 1.0f;
            }
            const float x_3C82 = self->field_3C8;
            debugDraw2.field_4 = 1.0f;
            debugDraw.field_0 = self->field_194;
            debugDraw.field_4 = 5.0f;
            const float x_198 = self->field_198;
            debugDraw2.field_0 = 0.0f;
            debugDraw2.field_8 = 0.0f;
            debugDraw.field_8 = x_198;
            exe::DebugDraw_CircleAroundAxis(&debugDraw, &debugDraw2, x_3C82, game::exe::var::data::data_F8A6DC, 64);
            if (!(g_F8A6B0 & 1)) {
                global<u32>(game::exe::var::data::data_F8A6B0) |= 1;
                g_F8A6A0 = 1.0f;
                g_F8A6A4 = 0.0f;
                g_F8A6A8 = 0.0f;
                g_F8A6AC = 1.0f;
            }
            exe::AvoidZoneDebug_DrawSelectedSegments(&self->field_A3C, game::exe::var::data::data_F8A6A0);
            if (!(g_F8A700 & 1)) {
                global<u32>(game::exe::var::data::data_F8A700) |= 1;
                g_F8A6F0 = 1.0f;
                g_F8A6F4 = 1.0f;
                g_F8A6F8 = 0.0f;
                g_F8A6FC = 1.0f;
            }
            exe::AvoidZoneDebug_DrawSelectedSegments(&self->field_A5C, game::exe::var::data::data_F8A6F0);
            if (self->field_A90 != 0) {
                auto* colourRecordA = exe::ShipAiDebug_ColourRecordA();
                exe::DebugDraw_WireSphereMarker(&self->field_A94, exe::ShipAiDebug_ColourRecordB(), 5.0f, colourRecordA, 1);
            }
            for (const game::ai::Neighbour* one : game::ai::neighboursOf(self)) exe::ShipAiDebug_DrawBoxLines(game::ai::shellOf(one));
        }
    }
}

// 9DE2F0
void ShipAi_RebuildHullGeometry(ShipAi* self, s32 extra) {
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const s32 worldValid = entityPose_3FC->worldValid;
    Vector3f vector3f{};
    vector3f.field_0 = 0.0f;
    vector3f.field_4 = 0.0f;
    vector3f.field_8 = bitsOf(self->field_3E4);
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC, extra);
    Vec3 place{};
    const s32 transformAffinePoint = exe::Vector3f_TransformAffinePoint(&vector3f, &place, &entityPose_3FC->world);
    self->field_174 = place.x;
    self->field_178 = place.z;
    auto* entityPose_3FC2 = self->entityPose_3FC.get();
    const s32 worldValid2 = entityPose_3FC2->worldValid;
    vector3f.field_8 = bitsOf(-0.0f - self->field_3E4);
    if (worldValid2 == 0) exe::EntityPose_RefreshWorld(entityPose_3FC2, transformAffinePoint);
    const s32 transformAffinePoint2 = exe::Vector3f_TransformAffinePoint(&vector3f, &place, &entityPose_3FC2->world);
    self->field_17C = place.x;
    self->field_180 = place.z;
    auto* entityPose_3FC3 = self->entityPose_3FC.get();
    if (entityPose_3FC3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC3, transformAffinePoint2);
    const float x_104 = entityPose_3FC3->field_104;
    self->field_184 = entityPose_3FC3->field_FC;
    self->field_188 = x_104;
    auto* vector2f = &self->field_1AC;
    vector3f.field_0 = self->field_174 - self->field_184;
    vector3f.field_4 = self->field_178 - self->field_188;
    vector2f->field_0 = vector3f.field_0;
    vector2f->field_4 = vector3f.field_4;
    vector3f.field_0 = exe::Vector2f_ReciprocalLength(vector2f);
    const float x_0 = vector3f.field_0;
    vector3f.field_0 = vector2f->field_0 * x_0;
    vector3f.field_4 = x_0 * vector2f->field_4;
    vector2f->field_0 = vector3f.field_0;
    vector2f->field_4 = vector3f.field_4;
    const float x_02 = vector2f->field_0;
    self->field_19C = -0.0f - self->field_1AC.field_4;
    self->field_1A0 = x_02;
    self->field_1A4 = -0.0f - self->field_19C;
    self->field_1A8 = -0.0f - self->field_1A0;
    vector3f.field_0 = floatOf(self->field_1AC.field_C);
    const float x_03 = vector3f.field_0;
    vector3f.field_0 = self->field_19C * x_03;
    vector3f.field_4 = x_03 * self->field_1A0;
    self->field_18C = vector3f.field_0;
    self->field_190 = vector3f.field_4;
    vector3f.field_0 = self->field_184 - self->field_18C;
    vector3f.field_4 = self->field_188 - self->field_190;
    self->field_194 = vector3f.field_0;
    self->field_198 = vector3f.field_4;
    self->field_18C += self->field_184;
    self->field_190 = self->field_188 + self->field_190;
    if (callVirtual<s32>(self->entityPose_3FC.get(), 8) == 0) {
        self->field_1AC.field_10 = 5e+01f;
        self->field_1AC.field_14 = -1e+01f;
        return;
    }
    exe::CollisionNode_CopyCachedWorldBounds(callVirtual<CollisionNode*>(self->entityPose_3FC.get(), 8), &vector3f, &place);
    self->field_1AC.field_10 = place.y;
    self->field_1AC.field_14 = vector3f.field_4;
}




// 9E04E0
// to polish: block left with break, long
void ShipAi_BuildThrottleCostProfile(ShipAi* self, float x1) {
    callVirtualFloat(self->entityPose_3FC.get(), 20);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const float x = entityPose_3FC->field_9CC / 1.5f;
    auto* unitController_1018 = entityPose_3FC->unitController_1018.get();
    Object_19 local2{};
    local2.field_0 = self->field_3C4;
    local2.field_64 = x;
    local2.field_20 = exe::UnitController_GetBodyAxisSpeed(unitController_1018);
    local2.field_2C = self->entityPose_3FC->shipClass_538->field_504;
    self->field_34C = 0.0f;
    self->field_350 = 0.0f;
    const float x_354 = self->field_354;
    local2.field_8 = 0;
    local2.field_14 = 0;
    local2.field_4 = 0;
    Object_18 local{};
    local.field_0 = x_354;
    if (x_354 >= 0.0f) self->field_354 = local.field_0 - x1;
    const s32 value_400 = self->items_400[0];
    local.field_C = 0.0f;
    if (value_400 > 0) {
        s32 value = 0;
        float x_14{};
        float x_2C{};
        EntityPose* entityPose_3FC2{};
        float x2{};
        float x_8{};
        float x_C{};
        float x_0{};
        float x_4{};
        float x_142{};
        float x3{};
        float x_34{};
        float x_82{};
        float x_143{};
        float x4{};
        float x5{};
        float x6{};
        float x_C2{};
        float x_20{};
        float x_83{};
        float x_202{};
        s32 value2{};
        EntityPose* entityPose_3FC3{};
        float x_2C2{};
        float x_02{};
        float x7{};
        float x_84{};
        float x_144{};
        ShipClass* shipClass_538{};
        float result{};
        float x_203{};
        s32 value_C{};
        float x_10{};
        bool leave{};
        s32 value_4002{};
        float x8{};
        float x_03{};
        float x9{};
        float x_145{};
        EntityPose* entityPose_3FC4{};
        float x_04{};
        float x_85{};
        float x_C3{};
        float x_42{};
        float x_C4{};
        float x_43{};
        float x10{};
        float x_44{};
        float x_204{};
        float x_18{};
        float x11{};
        bool leave2{};
        float x_45{};
        do {
            const u32 value_404 = self->items_404[value];
            pointer<ShipAi>(value_404)->deadline158.field_0 -= x1;
            const u32 value_4042 = self->items_404[value];
            if (!(0.0f > pointer<ShipAi>(value_4042)->deadline158.field_0) && s32(pointer<ShipAi>(value_4042)->items_46[30]) == 0 && (part<s32>(pointer<ShipAi>(value_4042)->items_46, 26) != 0 || part<s32>(pointer<ShipAi>(value_4042)->items_46, 2) != 0)) {
                Object_21* object = pointer<Object_21>(part<s32>(pointer<ShipAi>(value_4042)->items_46, 2));
                if ((!object || object->field_488 >= pointer<ShipAi>(value_4042)->value170) && exe::ShipAi_TorpedoAvoidanceAllowed(self)) {
                    const u32 value_4043 = self->items_404[value];
                    exe::ShipAi_RefreshContactTrack_Provisional(value_4043);
                    const s32 value3 = at<s32>(pointer<ShipAi>(value_4043), 32);
                    local.field_24 = exe::Math_SubtractWrappedAngle(callVirtualFloat(self->entityPose_3FC.get(), 20), value3);
                    const float x_24 = local.field_24;
                    const float x12 = -0.0f - pointer<ShipAi>(value_4043)->flag3e8;
                    local.field_0 = x_24;
                    const float classReference168 = pointer<ShipAi>(value_4043)->classReference168;
                    local.field_18 = x12;
                    local.field_1C = classReference168;
                    const float x_242 = local.field_24;
                    const float x13 = pointer<ShipAi>(value_4043)->sectors - self->field_184;
                    local2.field_C = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                    local2.field_24 = x13;
                    local2.field_28 = pointer<ShipAi>(value_4043)->field_30 - self->field_188;
                    local.field_4 = local2.field_28 * local.field_1C + local2.field_24 * local.field_18;
                    float x_05{};
                    if (x_242 > 1.0f) {
                        x_05 = 0.0f;
                    }
                    else if (-1.0f > x_242) {
                        x_05 = 3.1415927f;
                    }
                    else {
                        local.field_0 = std::acos(x_24);
                        local.field_0 = local.field_0;
                        x_05 = local.field_0;
                    }
                    do {
                        local2.field_38 = x_05;
                        entityPose_3FC3 = self->entityPose_3FC.get();
                        local.field_0 = floatOf(bitsOf(local2.field_38) & 0x7FFFFFFFu);
                        result = exe::Unit_TurnCircleRadiusAtThrottle(entityPose_3FC3, 0.75f);
                        entityPose_3FC4 = self->entityPose_3FC.get();
                        x_C3 = local2.field_C;
                        x_43 = local.field_4;
                        local.field_20 = result * (1.0f - local.field_0);
                        local2.field_10 = entityPose_3FC4->field_9CC + 2e+01f;
                        x_10 = local2.field_10;
                        leave = false;
                        if (x_C3 > 0.13962634f && 3.0019665f > x_C3) {
                            x9 = self->field_1A0 * local2.field_28 + local2.field_24 * self->field_19C;
                            local.field_C = x9;
                            if (!(local.field_C > 0.0f) || !(local.field_24 > 0.0f)) {
                                x_C = local.field_C;
                                if (!(0.0f > x_C) || !(0.0f > local.field_24)) {
                                    local2.field_18 = float(std::sin(double(local.field_24)));
                                    local2.field_58 = x_C;
                                    local.field_0 = floatOf(bitsOf(local2.field_58) & 0x7FFFFFFFu);
                                    local2.field_4C = local2.field_18;
                                    local.field_0 -= local2.field_64;
                                    local.field_10 = floatOf(bitsOf(local2.field_4C) & 0x7FFFFFFFu);
                                    local.field_0 /= local.field_10;
                                    local.field_8 = local.field_0 - pointer<ShipAi>(value_4043)->field_4;
                                    x_84 = local.field_8;
                                    if (0.0f > x_84) {
                                        local.field_8 = 0.0f;
                                        x_84 = local.field_8;
                                    }
                                    if (!(pointer<ShipAi>(value_4043)->value14c > x_84)) {
                                        leave = true;
                                        break;
                                    }
                                    x8 = x_84 / pointer<ShipAi>(value_4043)->deadline158.field_4;
                                    local2.field_70.field_0 = 1.0f;
                                    local.field_0 = x8;
                                    local2.field_34 = exe::Math_MaxFloatByRef(&local2.field_70, &local);
                                    local2.field_30 = float(std::cos(double(local.field_24)));
                                    x_18 = local2.field_18;
                                    entityPose_3FC2 = self->entityPose_3FC.get();
                                    local.field_0 = local.field_C / x_18;
                                    x5 = self->field_1AC.field_4 * local2.field_28;
                                    x7 = local2.field_24 * self->field_1AC.field_0;
                                    local.field_10 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                                    shipClass_538 = entityPose_3FC2->shipClass_538.get();
                                    local.field_0 = x5 + x7;
                                    local.field_10 = local.field_0 + local.field_10 * local2.field_30;
                                    local.field_0 = floatOf(pointer<ShipAi>(value_4043)->turnBudget08) / x_18;
                                    x3 = shipClass_538->length * 0.6f;
                                    local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                                    local.field_0 = x3 + local.field_0 + 1e+01f;
                                    local.field_14 = local.field_0 + local.field_10;
                                    x_145 = local.field_14;
                                    x_34 = local2.field_34;
                                    local.field_C = x_145 / x_34;
                                    x_C4 = local.field_C;
                                    if (x_C4 > 0.0f) {
                                        x_204 = local2.field_20;
                                        if (x_C4 > x_204) {
                                            x_2C = local2.field_2C;
                                            local.field_14 = (x_34 * x_2C + x_204) * -2.0f;
                                            x_143 = local.field_14;
                                            local.field_8 = x_204 * x_204 + x_2C * (x_145 + x_145);
                                            local.field_8 = x_143 * x_143 - local.field_8 * 4.0f;
                                            x_85 = local.field_8;
                                            if (!(0.0f > x_85)) {
                                                local.field_8 = std::sqrt(x_85);
                                                local.field_8 = local.field_8;
                                                local.field_14 = -local.field_14;
                                                x_14 = local.field_14;
                                                x_8 = local.field_8;
                                                local.field_14 = (x_14 - x_8) * 0.5f;
                                                local.field_8 = (x_14 + x_8) * 0.5f;
                                                if (local.field_14 > local.field_C) {
                                                    local.field_C = local.field_14;
                                                    x_C4 = local.field_C;
                                                    x_34 = local2.field_34;
                                                }
                                                else {
                                                    local.field_C = local.field_8;
                                                    x_C4 = local.field_C;
                                                    x_34 = local2.field_34;
                                                }
                                            }
                                        }
                                    }
                                    local.field_C = x_C4 / local2.field_0;
                                    local.field_0 = local.field_10 - local.field_0;
                                    x_0 = local.field_0;
                                    local.field_8 = x_0 / x_34;
                                    x_82 = local.field_8;
                                    if (0.0f > x_82) {
                                        x_20 = local2.field_20;
                                        if (x_20 > x_82) {
                                            x_2C2 = local2.field_2C;
                                            local.field_0 = (x_34 * x_2C2 - x_20) * -2.0f;
                                            x_04 = local.field_0;
                                            local.field_10 = x_20 * x_20 - x_2C2 * (x_0 + x_0);
                                            local.field_14 = x_04 * x_04 - local.field_10 * 4.0f;
                                            x_142 = local.field_14;
                                            if (!(0.0f > x_142)) {
                                                local.field_10 = std::sqrt(x_142);
                                                local.field_14 = local.field_10;
                                                local.field_0 = -local.field_0;
                                                x_02 = local.field_0;
                                                x_144 = local.field_14;
                                                local.field_0 = (x_02 - x_144) * -0.5f;
                                                local.field_10 = (x_02 + x_144) * -0.5f;
                                                if (local.field_8 > local.field_0) {
                                                    local.field_8 = local.field_0;
                                                    x_82 = local.field_8;
                                                }
                                                else {
                                                    local.field_8 = local.field_10;
                                                    x_82 = local.field_8;
                                                }
                                            }
                                        }
                                    }
                                    x_C2 = local.field_C;
                                    local.field_8 = x_82 / local2.field_0;
                                    if (!(x_C2 > -2.0f)) {
                                        leave = true;
                                        break;
                                    }
                                    x_83 = local.field_8;
                                    if (!(2.0f > x_83)) {
                                        leave = true;
                                        break;
                                    }
                                    if (!(x_C2 > 1.0f)) {
                                        ++local2.field_4;
                                        value_C = bitsOf(local.field_C);
                                        if (!(-0.5f > x_83)) {
                                            exe::ShipAi_MarkThrottleBandBlocked(self, local.field_8, value_C);
                                            leave = true;
                                            break;
                                        }
                                        exe::ShipAi_MarkThrottleBandBlocked(self, -2.0f, value_C);
                                        if (!(local.field_C > 0.85f)) {
                                            leave = true;
                                            break;
                                        }
                                        x_43 = local.field_4;
                                        x_10 = local2.field_10;
                                        value2 = 1;
                                        break;
                                    }
                                    if (!(-0.5f > x_83)) {
                                        ++local2.field_4;
                                        exe::ShipAi_MarkThrottleBandBlocked(self, local.field_8, 2.0f);
                                        leave = true;
                                        break;
                                    }
                                    x_43 = local.field_4;
                                    local.field_0 = local.field_C - 1.0f;
                                    x_03 = local.field_0;
                                    local.field_0 = (local.field_8 + 0.5f) * -2.0f;
                                    x_10 = local2.field_10;
                                    if (!(local.field_0 > x_03)) {
                                        ++local2.field_14;
                                        value2 = 1;
                                        break;
                                    }
                                    ++local2.field_8;
                                    value2 = 0;
                                    break;
                                }
                            }
                            pointer<ShipAi>(value_4043)->items_46[30] = 1;
                            leave = true;
                        }
                        else {
                            local2.field_1C = bitsOf(x_43);
                            local.field_0 = floatOf(local2.field_1C & 0x7FFFFFFFu);
                            if (2e+01f + x_10 > local.field_0) {
                                value2 = 0;
                            }
                            else {
                                leave = true;
                            }
                        }
                    } while (false);
                    if (!leave) {
                        do {
                            leave2 = false;
                            if (local2.field_C > 1.5707964f) {
                                if (local2.field_C > 3.0019665f) {
                                    if (!(x_43 >= 0.0f)) {
                                        self->field_34C = local.field_18 + self->field_34C;
                                        self->field_350 += local.field_1C;
                                        leave2 = true;
                                        break;
                                    }
                                    local2.field_3C = -local.field_18;
                                    local2.field_40 = -local.field_1C;
                                    self->field_34C = local2.field_3C + self->field_34C;
                                    self->field_350 += local2.field_40;
                                    leave2 = true;
                                    break;
                                }
                                x_203 = local.field_20;
                                if (!(0.0f > local.field_24)) {
                                    local.field_4 = x_203 + local.field_4;
                                    x11 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                    x_44 = local.field_4;
                                    if (!(x11 > x_44) && x_10 + 3e+01f > x_44) {
                                        x6 = self->field_34C + local.field_18;
                                        break;
                                    }
                                    local2.field_50 = pointer<ShipAi>(value_4043)->classReference168 * -2.0f;
                                    local2.field_54 = -2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                    self->field_34C += local2.field_50;
                                    self->field_350 = local2.field_54 + self->field_350;
                                    leave2 = true;
                                    break;
                                }
                                local.field_4 = x_203 - local.field_4;
                                x4 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                x_4 = local.field_4;
                                if (x4 > x_4 || !(x_10 + 3e+01f > x_4)) {
                                    local2.field_44 = pointer<ShipAi>(value_4043)->classReference168 * -2.0f;
                                    local2.field_48 = -2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                    self->field_34C = local2.field_44 + self->field_34C;
                                    self->field_350 = local2.field_48 + self->field_350;
                                    leave2 = true;
                                    break;
                                }
                            }
                            else if (0.13962634f > local2.field_C) {
                                if (x_43 >= 0.0f) {
                                    local2.field_5C = -local.field_18;
                                    local2.field_60 = -local.field_1C;
                                    self->field_34C = local2.field_5C + self->field_34C;
                                    self->field_350 = local2.field_60 + self->field_350;
                                    leave2 = true;
                                    break;
                                }
                            }
                            else {
                                x_202 = local.field_20;
                                if (0.0f > local.field_24) {
                                    local.field_4 = x_202 - local.field_4;
                                    x2 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                    x_45 = local.field_4;
                                    if (x2 > x_45 || !(x_10 + 3e+01f > x_45)) {
                                        local2.field_68 = pointer<ShipAi>(value_4043)->classReference168 * 2.0f;
                                        local2.field_6C = 2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                        self->field_34C = local2.field_68 + self->field_34C;
                                        self->field_350 = local2.field_6C + self->field_350;
                                        leave2 = true;
                                        break;
                                    }
                                }
                                else {
                                    local.field_4 = x_202 + local.field_4;
                                    x10 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                    x_42 = local.field_4;
                                    if (x10 > x_42 || !(x_10 + 3e+01f > x_42)) {
                                        local2.field_70.field_4 = pointer<ShipAi>(value_4043)->classReference168 * 2.0f;
                                        local2.field_78 = 2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                        self->field_34C += local2.field_70.field_4;
                                        self->field_350 = local2.field_78 + self->field_350;
                                        leave2 = true;
                                        break;
                                    }
                                }
                            }
                            x6 = local.field_18 + self->field_34C;
                        } while (false);
                        if (!leave2) {
                            self->field_34C = x6;
                            self->field_350 = local.field_1C + self->field_350;
                        }
                    }
                }
            }
            else {
                local.field_0 = floatOf(value_4042);
                if (value_4042 != 0u) {
                    const s32 value4 = value_4042 + 76;
                    local.field_10 = floatOf(value4);
                    pointer<CallbackOwner>(value4)->field_0 = kTable_ObservedOwnerBase;
                    const s32 value_14 = pointer<CallbackOwner>(value4)->field_14;
                    if (value_14 != 0) exe::Observer_UnregisterPair(value_14, value4);
                    exe::CallbackOwner_Destroy(value4);
                    const u32 value5 = value_4042 + 52;
                    local.field_0 = floatOf(value5);
                    pointer<ShipAi>(value5)->turnBudget08 = kTable_ShipAiPathNode;
                    const s32 value_0 = bitsOf(pointer<ShipAi>(value5)->deadline158.field_0);
                    if (value_0 != 0) exe::Observer_UnregisterPair(value_0, value5);
                    exe::CallbackOwner_Destroy(value5);
                    exe::free(value_4042);
                }
                const s32 value_4003 = self->items_400[0];
                const s32 value_C2 = bitsOf(local.field_C);
                if (value_C2 >= value_4003 - 1) {
                    self->items_404[value_C2] = 0u;
                }
                else {
                    self->items_404[value_C2] = at<s32>(self, value_4003 * 4 + 1024);
                }
                --self->items_400[0];
                value = value_C2 - 1;
                local.field_C = floatOf(value);
            }
            ++value;
            value_4002 = self->items_400[0];
            local.field_C = floatOf(value);
        } while (value < value_4002);
        const s32 value_142 = local2.field_14;
        const s32 value_8 = local2.field_8;
        if (value_142 != 0 || value_8 != 0) {
            s32 value6{};
            ShipAi* shipAi{};
            float x14{};
            do {
                local2.field_0 = local2.field_20 / local2.field_0;
                if (local2.field_4 == 0) {
                    local2.field_1C = value_8 - value_142;
                    shipAi = as<ShipAi>(&self->field_4);
                    if (!(local2.field_0 >= float(local2.field_1C) * 0.25f)) break;
                }
                else {
                    shipAi = as<ShipAi>(&self->field_4);
                    exe::ShipAi_SnapThrottleToProfile(shipAi, value_8, &local2, -1.0f, 1.0f);
                    if (!(local2.field_0 >= 0.0f)) break;
                }
                x14 = -2.0f;
                value6 = floatBits(0.98f);
                exe::ShipAi_AddThrottleProfileBand(shipAi, x14, value6, 10);
                return;
            } while (false);
            x14 = -0.48f;
            value6 = 0x40000000;
            exe::ShipAi_AddThrottleProfileBand(shipAi, x14, value6, 10);
        }
    }
}

// 9E2F10
void ShipAiGoalMember_OnObservedReleased(ShipAi* self, s32 extra, Object_22* object) {
    const s32 value_0 = bitsOf(self->deadline158.field_0);
    if (pointer<Observer>(value_0)->field_C8 == 0) exe::EntityPose_RefreshWorld(value_0, extra);
    auto* vector3f = as<Vector3f>(&self->deadline158.field_4);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(vector3f, &place, value_0 + 204);
    vector3f->field_0 = place.x;
    vector3f->field_4 = place.y;
    vector3f->field_8 = bitsOf(place.z);
    part<u8>(self->classReference168, 0) = 1;
    const s32 result = callVirtual<s32>(object, 1);
    if (result == s32(bitsOf(self->deadline158.field_0))) {
        self->deadline158.field_0 = 0.0f;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 9E4920
ShipAiSubAttack* function_9E4920(ShipAiSubAttack* self, u32 arg1) {
    exe::ShipAiObserverMember_DestructBody(&self->seeded);
    self->intervalC8 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9DE2F0(Cpu& c) { enterPrivate(c, 0, [&] { return ShipAi_RebuildHullGeometry(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_9E2F10(Cpu& c) { enterPrivate(c, 1, [&] { return ShipAiGoalMember_OnObservedReleased(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_22*>(c, 0)); }); }

// Hand-written lifetime rows for the captain and its embedded records.
ShipAi* seedSteering(ShipAi* self) {
    game::ai::startSteering(self);
    game::ai::seedBackup(self);
    game::ai::startPlans(pointer<void>(addressOf(self) - u32(offsetof(game::ai::Navigation, shellSteering))));
    self->field_164 = 0.0f;
    self->field_178 = 0.0f;
    self->field_16C = 0.0f;
    self->field_168 = bitsOf(0.0f);
    self->field_160 = 0.0f;
    self->field_170 = 0.0f;
    part<u8>(self->field_174, 0) = 0;
    self->field_184 = 1.0f;
    self->field_180 = 1.0f;
    self->field_17C = game::ai::ranges::approachMetres;
    self->field_188 = 0.0f;
    self->field_18C = 0.0f;
    self->field_190 = -1.0f;
    self->field_1AC.field_14 = -1.0f;
    self->field_1AC.field_10 = -1.0f;
    self->field_1AC.field_4 = 0.0f;
    self->field_1A4 = 0.0f;
    self->field_19C = 0.0f;
    self->field_1AC.field_C = bitsOf(0.0f);
    self->field_198 = 0.0f;
    part<u8>(self->field_1A0, 0) = 1;
    self->field_1AC.field_0 = 0.0f;
    self->field_1AC.field_8 = 0.0f;
    part<u8>(self->field_1A8, 0) = 0;
    self->field_1AC.field_18 = 0;
    self->field_1AC.field_19 = 0;
    self->field_1AC.field_1A = 0;
    game::ai::startStation(self);
    game::ai::seedBackupStation(self);
    self->field_20C = 0.15f;
    self->field_200 = 1e+01f;
    self->field_214 = 1e+02f;
    self->field_210 = 1e+02f;
    self->field_204 = 4e+02f;
    self->field_208 = 4e+02f;
    self->field_220 = 5e+01f;
    self->field_218 = 4e+02f;
    self->field_21C = game::ai::ranges::approachMetres;
    return self;
}

void destroyNavigation(Unknown* self) {
    game::ai::endNavigation(self);
    game::ai::endSectors(self);
    self->vtable = kTable_ShipAi;
    auto* obstacles = &self->field_404;
    for (s32 i = 0; i < self->field_400; ++i) {
        const s32 obstacle = obstacles[i];
        if (obstacle != 0) {
            exe::ObservedOwnerBase_Destroy(obstacle + 76);
            exe::ShipAiPathNode_ObserverDestructBody(obstacle + 52);
            exe::free(obstacle);
            obstacles[i] = 0;
        }
    }
    game::ai::endNeighbours(self);
    game::ai::endZones(self);
    game::ai::endPlans(self);
}

ShipAi* constructNavigation(ShipAi* self, EntityPose* ship) {
    self->turnBudget08 = kTable_ShipAi;
    game::ai::startCosts(&self->field_4);
    auto* profile = as<Object_7>(self->items_46);
    profile->field_100 = 1;
    std::memset(profile, 0, 256u);
    self->field_148 = 0.0f;
    self->field_14C = 0.0f;
    self->field_170 = 0.0f;
    part<u8>(self->field_160, 0) = 0;
    self->field_164 = 0.0f;
    self->field_168 = 0;
    self->field_15C = 1e+11f;
    self->field_158 = 1e+11f;
    exe::ShipAi_NavigationBlockSeedDefaults(&self->field_1AC.field_18);
    self->field_3EA = 0;
    self->field_3E9 = 0;
    self->field_3E8 = 0;
    game::ai::startSectors(self);
    // Three zone searches start without a layer or segments.
    game::ai::startZones(self);
    self->field_A90 = 0;
    self->entityPose_3FC.address = addressOf(ship);
    auto* submarine = ship && callVirtual<bool>(ship, 23, {8}) ? ship : nullptr;
    self->entityPose_3F8.address = addressOf(submarine);
    self->field_168 = ship->shipClass_538->field_570;
    const float fullRadius = exe::ShipClass_TurnCircleRadiusAtThrottle(self->entityPose_3FC->shipClass_538, 1.0f);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    self->field_3C8 = fullRadius;
    self->field_3E4 = entityPose_3FC->field_9C8 * 0.45f;
    float lookAhead = entityPose_3FC->shipClass_538->topSpeed * 1.5f;
    const float minimum = entityPose_3FC->field_9C8 * 0.4f;
    if (minimum > lookAhead) lookAhead = minimum;
    self->field_3D4 = lookAhead;
    self->field_3D8 = 1.5f * lookAhead;
    const float cruiseRadius = exe::ShipClass_TurnCircleRadiusAtThrottle(entityPose_3FC->shipClass_538, s32(floatBits(0.9f)));
    auto* hull = self->entityPose_3FC.get();
    self->field_3CC = cruiseRadius;
    float angle = hull->shipClass_538->field_4F8;
    if (0.06981317f > angle) angle = 0.06981317f;
    const float radius = self->field_3C8;
    self->field_3D0 = angle;
    float diameter = radius + radius;
    self->field_340 = diameter;
    self->field_1AC.field_8 = self->field_3E4 / (cruiseRadius * 1.5f);
    const float length = hull->field_9C8;
    self->field_1AC.field_C = bitsOf(std::sqrt(cruiseRadius * cruiseRadius - length * length * 0.25f));
    for (int i = 0; i < 2; ++i) game::ai::planOfTwo(self, i).ship = pointer<game::ai::Ship>(addressOf(hull));
    if (2.5e+02f > diameter) diameter = 2.5e+02f;
    self->field_318 = diameter;
    self->items_400[0] = 0u;
    game::ai::startNeighbours(self);
    self->field_148 = -exe::Random_UniformFloatRange(0, 0, 1.0f);
    game::ai::startCrowding(self);
    self->field_3F0 = 3;
    self->field_3EC = 1;
    self->field_3F4 = 1;
    self->field_3F5 = 0;
    exe::ShipAi_HullPreStep(self, 1);
    return self;
}

x32::Rep lifetimeRows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_NavigationBlockSeedDefaults), "ai_ships", "seedSteering", GAME_MEMBER(seedSteering)},
    {EXE_ROW(fn::other::Unknown_Dtor_009e0130), "ai_ships", "destroyNavigation", GAME_MEMBER(destroyNavigation)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NavigationBlockConstruct), "ai_ships", "constructNavigation", GAME_MEMBER(constructNavigation)},
};
extern "C" const x32::Fn k3a_009DFCB0 = GAME_MEMBER(seedSteering); extern "C" void k3_009DFCB0(x32::Cpu& c) { k3a_009DFCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E0130 = GAME_MEMBER(destroyNavigation); extern "C" void k3_009E0130(x32::Cpu& c) { k3a_009E0130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4330 = GAME_MEMBER(constructNavigation); extern "C" void k3_009E4330(x32::Cpu& c) { k3a_009E4330(c); }   // K3 direct target
const bool lifetimeInstalled = install(lifetimeRows);

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAiDebug_Draw), "auto_ai", "ShipAiDebug_Draw", GAME_MEMBER(ShipAiDebug_Draw)},
    {s32(game::exe::fn::ships::BSP_ShipAi_RebuildHullGeometry), "auto_ai", "ShipAi_RebuildHullGeometry", enter_9DE2F0},
    {EXE_ROW(fn::planes::BSP_ShipAi_BuildThrottleCostProfile), "auto_ai", "ShipAi_BuildThrottleCostProfile", GAME_MEMBER(ShipAi_BuildThrottleCostProfile)},
    {s32(game::exe::fn::ships::BSP_ShipAiGoalMember_OnObservedReleased), "auto_ai", "ShipAiGoalMember_OnObservedReleased", enter_9E2F10},
    {EXE_ROW(fn::ai::function_9E4920), "auto_ai", "function_9E4920", GAME_MEMBER(function_9E4920)},
};
extern "C" const x32::Fn k3a_009E04E0 = GAME_MEMBER(ShipAi_BuildThrottleCostProfile); extern "C" void k3_009E04E0(x32::Cpu& c) { k3a_009E04E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009DE2F0 = &::game::xai9ddcc0e::enter_9DE2F0; extern "C" void k3_009DE2F0(x32::Cpu& c) { k3a_009DE2F0(c); }   // K3 direct target (batch 6: adapter of this module)
