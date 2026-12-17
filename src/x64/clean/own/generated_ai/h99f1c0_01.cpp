// by hand: fix_network, 15.12.2026; the judge: proven
#include "h99f1c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h99f1c0 {
namespace {
// 99F1C0
// to polish: long
void PilotBot_AvoidTerrain(PilotBot* self) {
    struct { Object_3 part; u8 rest[4]; } local_{};
    Object_3& local = local_.part;
    struct { Math part; u8 rest[8]; } math_{};
    Math& math = math_.part;
    if (!callVirtual<bool>(advance(self->entityPose_2F4.get(), 1836), 14)) {
        if (self->entityPose_2F4->field_900 == 6) {
            auto* singleton = exe::GameTuning_GetSingleton(0);
            auto* singleton2 = exe::GameTuning_GetSingleton(0);
            const double result = callVirtualFloat(self->entityPose_2F4.get(), 14);
            const s32 value_2F8 = singleton->field_2F8;
            const double minControlSpeed = exe::PlaneClass_MinControlSpeed(self->planeClass_2F8);
            const double interpolateClamped = exe::Math_InterpolateClamped(0, singleton2->field_2F4, minControlSpeed, value_2F8, result);
            auto* entityPose_2F4 = self->entityPose_2F4.get();
            if (entityPose_2F4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F4);
            auto* entityPose_2F42 = self->entityPose_2F4.get();
            local.field_34 = entityPose_2F4->field_FC;
            local.field_38 = entityPose_2F4->field_100;
            local.field_3C = entityPose_2F4->field_104;
            local.field_14 = bitsOf(callVirtualFloat(entityPose_2F42, 20));
            double value{};
            if (self->field_3F0 == 0) {
                self->field_3F0 = 1;
                value = -0.5235987901687622;
            }
            else {
                self->field_3F0 = 0;
                value = 0.5235987901687622;
            }
            local.field_14 = bitsOf(exe::Math_AddWrappedAngle(local.field_14, value));
            auto* headingToDirectionXZ = exe::Math_HeadingToDirectionXZ(&math, local.field_14);
            local.field_0 = headingToDirectionXZ->x;
            local.field_4 = headingToDirectionXZ->y;
            local.field_8 = headingToDirectionXZ->z;
            local.field_4 = float(0.10000000149011612);
            local.field_38 = float(0.10000000149011612);
            local.field_A0 = float(interpolateClamped * local.field_0);
            local.field_A8 = float(interpolateClamped * local.field_8);
            local.field_AC = float(double(local.field_A0) + local.field_34);
            local.field_B4 = float(double(local.field_A8) + local.field_3C);
            local.field_0 = local.field_AC;
            local.field_8 = local.field_B4;
            if (exe::World_SegmentBlockedByGround(g_E188A8->world_19CC, &local.field_34, &local)) {
                self->field_3F0 = self->field_3F0 == 0;
                local.field_E0 = callVirtualFloat(self->entityPose_2F4.get(), 20);
                local.field_A4 = float(interpolateClamped * 0.0);
                s32 value2 = 0;
                s32 value3 = -3;
                s32 value4 = 3;
                bool leave = false;
                do {
                    s32 value5{};
                    if (value2 <= 1) {
                        value5 = value2 != 0 ? value3 : value4;
                    }
                    else {
                        value5 = value4 + 1;
                        --value3;
                        value2 = 0;
                        value4 = value5;
                    }
                    local.field_30 = float(1.5707963705062866 - exe::Math_AddWrappedAngle(local.field_E0, float(double(value5) / 12.0 * 3.1415927410125732)));
                    const double value_30 = local.field_30;
                    if (0.0 > value_30) local.field_30 = float(value_30 + 6.2831854820251465);
                    local.field_140 = float(std::cos(double(local.field_30)));
                    local.field_54 = float(std::sin(double(local.field_30)));
                    local.field_A0 = float(interpolateClamped * local.field_140);
                    local.field_A8 = float(interpolateClamped * local.field_54);
                    local.field_AC = float(double(local.field_A0) + local.field_34);
                    local.field_B0 = float(double(local.field_A4) + local.field_38);
                    local.field_B4 = float(double(local.field_A8) + local.field_3C);
                    local.field_0 = local.field_AC;
                    local.field_4 = local.field_B0;
                    local.field_8 = local.field_B4;
                    if (!exe::World_SegmentBlockedByGround(g_E188A8->world_19CC, &local.field_34, &local)) {
                        leave = true;
                        break;
                    }
                    ++value2;
                } while (value3 >= -12);
                s32 value6{};
                double value7{};
                if (!leave) {
                    value7 = -0.8999999761581421;
                    value6 = floatBits(1.1f);
                }
                else if (1 - value2 * 2 <= 0) {
                    value7 = -0.8999999761581421;
                    value6 = floatBits(1.1f);
                }
                else {
                    value7 = -1.100000023841858;
                    value6 = floatBits(0.9f);
                }
                exe::PilotAvoidBands_Insert(&self->field_4, value7, value6);
                self->field_25C = exe::Math_InterpolateClamped(1.0f, 1.0f, 8.0f, -1.0f, exe::PlaneFlight_ForwardSpeed(&self->entityPose_2F4->field_AB0));
            }
        }
    }
    else {
        auto* child_9D4 = self->entityPose_2F4->field_9D4.get();
        if (child_9D4) {
            const u32 value_34C = child_9D4->field_34C;
            local.field_14 = value_34C;
            if (value_34C != 0u) {
                auto* planeClass_2F8 = self->planeClass_2F8.get();
                double value8 = float(1.5 / planeClass_2F8->pitchRate);
                if (3.0 > value8) value8 = 3.0;
                const double value_A4 = planeClass_2F8->field_A4;
                local.field_2C = float(value8);
                local.field_F = 0;
                Vec3 place{};
                place.y = float(value_A4 / 5.0);
                local.field_94 = exe::PlaneClass_StallRangeSpeed(planeClass_2F8);
                double result2 = callVirtualFloat(self->entityPose_2F4.get(), 129);
                if (!(result2 > local.field_94)) result2 = local.field_94;
                auto* entityPose_2F43 = self->entityPose_2F4.get();
                const double value_C7C = entityPose_2F43->field_C7C;
                const double value_C68 = entityPose_2F43->field_C68;
                local.field_E0 = float(value_C68);
                local.field_50 = float(value_C7C);
                if (value_C68 > 0.0) {
                    local.field_44 = float(value_C68);
                }
                else {
                    local.field_44 = float(-0.0 - value_C68);
                }
                const double value_44 = local.field_44;
                double value9{};
                if (value_44 > 1.5707963705062866) {
                    local.field_F = 1;
                    local.field_44 = float(3.1415927410125732 - value_44);
                    value9 = place.y * 8.0;
                }
                else {
                    const double interpolateClamped2 = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), 1.0f, s32(floatBits(1.2f)), 8.0f, value_44);
                    value9 = interpolateClamped2 * place.y;
                }
                place.y = float(value9);
                if (0.0 > local.field_50) {
                    const double value10 = place.y - double(self->planeClass_2F8->field_A4) * local.field_50 * 4.0;
                    place.y = float(value10);
                }
                const double value_A42 = self->planeClass_2F8->field_A4;
                const double interpolateClamped3 = exe::Math_InterpolateClamped(8e+01f, 0, 4.6e+02f, float(value_A42 + value_A42), entityPose_2F43->field_9B4);
                auto* planeClass_2F82 = self->planeClass_2F8.get();
                place.y = float(interpolateClamped3 + place.y);
                local.field_54 = planeClass_2F82->topSpeed;
                const double forwardSpeed = exe::PlaneFlight_ForwardSpeed(&entityPose_2F43->field_AB0);
                const double value_54 = local.field_54;
                const double interpolateClamped4 = exe::Math_InterpolateClamped(float(value_54 * 1.399999976158142), 0, float(2.5 * value_54), float(planeClass_2F82->field_A4 * 3.0), forwardSpeed);
                place.y = float(interpolateClamped4 + place.y);
                if (!(place.y > 10.0)) place.y = float(10.0);
                u32 value_14 = local.field_14;
                local.field_90 = 0;
                s32 value_90 = local.field_90;
                local.field_41C = result2 * local.field_2C;
                struct { Vector3f part; u8 rest[8]; } vector3f_{};
                Vector3f& vector3f = vector3f_.part;
                struct { Vector3f part; u8 rest[8]; } vector3f2_{};
                Vector3f& vector3f2 = vector3f2_.part;
                double value_174{};
                double value_170{};
                double value_178{};
                double value11{};
                double z{};
                double value_36C{};
                double value_14C{};
                double value_368{};
                double value_370{};
                double value_154{};
                double value12{};
                double value_28{};
                double z2{};
                double value13{};
                double value14{};
                double value15{};
                s32 value16{};
                double value_9C{};
                double value_234{};
                double value_230{};
                double value_238{};
                double z3{};
                double value_C8{};
                double value_1D4{};
                double value_1D0{};
                s32 value17{};
                double value_40{};
                double value_1D8{};
                double value_9C2{};
                double value_268{};
                double value18{};
                double value19{};
                double value_E4{};
                double value20{};
                double value21{};
                double value_302{};
                double value_E8{};
                double value22{};
                double z4{};
                s32 value23{};
                double value_E42{};
                double value_EC{};
                double value24{};
                double value_E82{};
                double value_9C3{};
                double value_EC2{};
                double value25{};
                u32 value26{};
                double value_158{};
                s32 value27{};
                double value_A43{};
                s32 value28{};
                double value_A0{};
                double value_160{};
                double value_A8{};
                double value29{};
                double value_2682{};
                double value_303{};
                double value_9C4{};
                double value30{};
                double value_8C{};
                double value31{};
                double value32{};
                double value33{};
                double value34{};
                double value_B0{};
                double value_AC{};
                double value_B4{};
                do {
                    auto* entityPose_2F44 = self->entityPose_2F4.get();
                    double value_60{};
                    if (value_90 == 0) {
                        if (entityPose_2F44->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F44);
                        auto* object = &entityPose_2F44->world;
                        auto* entityPose_2F45 = self->entityPose_2F4.get();
                        const s32 worldValid = entityPose_2F45->worldValid;
                        local.field_D4 = float(-0.0 - object->field_0);
                        local.field_D8 = float(-0.0 - object->field_4);
                        local.field_DC = float(-0.0 - object->field_8);
                        if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F45);
                        auto* object2 = &entityPose_2F45->world;
                        local.field_18 = entityPose_2F45->world.field_20;
                        local.field_1C = object2->field_24;
                        local.field_20 = object2->field_28;
                        local.field_CC = float(std::sin(double(local.field_E0)));
                        const double value_CC = local.field_CC;
                        local.field_12C = float(std::cos(double(local.field_50)));
                        auto* planeClass_2F83 = self->planeClass_2F8.get();
                        const double interpolateClamped5 = exe::Math_InterpolateClamped(-0x41E66666, 0, s32(floatBits(0.2f)), 2.5f, float(-0.0 - local.field_50));
                        const double value35 = float(interpolateClamped5 * value_CC * local.field_12C * planeClass_2F83->yawByRoll * planeClass_2F83->yawRate);
                        local.field_3B0 = float(local.field_D4 * value35);
                        local.field_3B4 = float(local.field_D8 * value35);
                        local.field_3B8 = float(value35 * local.field_DC);
                        local.field_18 = float(double(local.field_3B0) + local.field_18);
                        local.field_1C = float(double(local.field_3B4) + local.field_1C);
                        local.field_20 = float(double(local.field_3B8) + local.field_20);
                        exe::Vector3f_Normalize(&vector3f2, &local.field_18);
                        const double value_442 = local.field_44;
                        if (value_442 > 0.0) {
                            local.field_134 = float(value_442);
                        }
                        else {
                            local.field_134 = float(-0.0 - value_442);
                        }
                        const double interpolateClamped6 = exe::Math_InterpolateClamped(s32(floatBits(0.3f)), s32(floatBits(0.6f)), s32(floatBits(1.2f)), s32(floatBits(1.2f)), local.field_134);
                        auto* entityPose_2F46 = self->entityPose_2F4.get();
                        const s32 worldValid2 = entityPose_2F46->worldValid;
                        local.field_24 = float(interpolateClamped6 * local.field_41C);
                        double value_18 = local.field_18;
                        local.field_3C8 = float(value_18 * 10.0);
                        double value_1C = local.field_1C;
                        local.field_3CC = float(value_1C * 10.0);
                        local.field_3D0 = float(10.0 * local.field_20);
                        if (worldValid2 == 0) {
                            exe::EntityPose_RefreshWorld(entityPose_2F46);
                            value_18 = local.field_18;
                            value_1C = local.field_1C;
                        }
                        local.field_164 = float(double(entityPose_2F46->field_FC) - local.field_3C8);
                        local.field_168 = float(double(entityPose_2F46->field_100) - local.field_3CC);
                        local.field_16C = float(double(entityPose_2F46->field_104) - local.field_3D0);
                        const double value_164 = local.field_164;
                        local.field_5C = float(value_164);
                        const double value_168 = local.field_168;
                        local.field_60 = float(value_168);
                        const double value_16C = local.field_16C;
                        local.field_64 = float(value_16C);
                        local.field_3EC = float(value_18 + local.field_D4);
                        local.field_3F0 = float(local.field_D8 + value_1C);
                        local.field_3F4 = float(double(local.field_20) + local.field_DC);
                        const double value_24 = local.field_24;
                        local.field_17C = float(local.field_3EC * value_24);
                        local.field_180 = float(local.field_3F0 * value_24);
                        local.field_184 = float(value_24 * local.field_3F4);
                        local.field_2E4 = float(local.field_17C * 0.800000011920929);
                        local.field_2E8 = float(local.field_180 * 0.800000011920929);
                        local.field_2EC = float(local.field_184 * 0.800000011920929);
                        local.field_194 = float(local.field_2E4 + value_164);
                        local.field_198 = float(local.field_2E8 + value_168);
                        local.field_19C = float(local.field_2EC + value_16C);
                        local.field_68 = local.field_194;
                        local.field_6C = local.field_198;
                        local.field_70 = local.field_19C;
                        local.field_410 = float(value_18 * local.field_24);
                        local.field_414 = float(value_1C * local.field_24);
                        local.field_418 = float(double(local.field_20) * local.field_24);
                        local.field_1AC = float(local.field_410 + value_164);
                        local.field_1B0 = float(local.field_414 + value_168);
                        local.field_1B4 = float(local.field_418 + value_16C);
                        local.field_74 = local.field_1AC;
                        const double value_2683 = self->field_268;
                        local.field_78 = local.field_1B0;
                        local.field_7C = local.field_1B4;
                        local.field_2FC = float(value_18 - local.field_D4);
                        local.field_300 = float(value_1C - local.field_D8);
                        local.field_304 = float(double(local.field_20) - local.field_DC);
                        const double value_242 = local.field_24;
                        local.field_1C4 = float(local.field_2FC * value_242);
                        local.field_1C8 = float(local.field_300 * value_242);
                        local.field_1CC = float(value_242 * local.field_304);
                        local.field_3A4 = float(local.field_1C4 * 0.800000011920929);
                        local.field_3A8 = float(local.field_1C8 * 0.800000011920929);
                        local.field_3AC = float(0.800000011920929 * local.field_1CC);
                        local.field_1DC = float(local.field_3A4 + value_164);
                        local.field_1E0 = float(value_168 + local.field_3A8);
                        local.field_1E4 = float(local.field_3AC + value_16C);
                        local.field_80 = local.field_1DC;
                        local.field_84 = local.field_1E0;
                        local.field_88 = local.field_1E4;
                        if (1.0 > value_2683) local.field_10 = exe::AvoidZoneLayer_SampleBilinear(value_14, value_164, value_16C);
                        if (self->field_268 > 0.0) {
                            if (!exe::World_GroundHeightAt(g_E188A8->world_19CC, &local.field_5C, &place)) place.x = float(10.0);
                            local.field_10 = exe::Math_InterpolateClamped(0, local.field_10, 1.0f, place.x, self->field_268);
                        }
                        value_60 = local.field_60;
                        local.field_30 = float(value_60 - (local.field_10 + 10.0));
                        if (0.10000000149011612 > local.field_30) local.field_30 = float(0.10000000149011612);
                    }
                    else {
                        if (entityPose_2F44->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F44);
                        auto* object3 = &entityPose_2F44->world;
                        auto* entityPose_2F47 = self->entityPose_2F4.get();
                        const s32 worldValid3 = entityPose_2F47->worldValid;
                        local.field_18 = entityPose_2F44->world.field_20;
                        local.field_1C = object3->field_24;
                        local.field_20 = object3->field_28;
                        if (worldValid3 == 0) exe::EntityPose_RefreshWorld(entityPose_2F47);
                        auto* object4 = &entityPose_2F47->world;
                        local.field_F0 = float(entityPose_2F47->world.field_10 * 1.25);
                        local.field_F4 = float(object4->field_14 * 1.25);
                        local.field_F8 = float(1.25 * object4->field_18);
                        if (local.field_F == 0) {
                            if (0.0 > local.field_50) {
                                const double interpolateClamped7 = exe::Math_InterpolateClamped(1e+01f, 0, 5e+01f, 1.0f, self->entityPose_2F4->field_9B4);
                                const double value36 = float(exe::Math_InterpolateClamped(-0x41333333, 0, -0x41E66666, 1.0f, local.field_50) * interpolateClamped7);
                                if (value36 > 0.0) {
                                    local.field_1C = float((1.0 - value36) * local.field_1C);
                                    exe::Vector3f_Normalize(&math, &local.field_18);
                                }
                            }
                        }
                        else {
                            local.field_B8 = float(std::cos(double(local.field_44)));
                            local.field_10C = float(std::cos(double(local.field_50)));
                            const double value37 = float(double(local.field_10C) * local.field_B8 * 0.15000000596046448);
                            local.field_314 = float(local.field_F0 * value37);
                            local.field_318 = float(local.field_F4 * value37);
                            local.field_31C = float(value37 * local.field_F8);
                            local.field_18 = float(double(local.field_314) + local.field_18);
                            local.field_1C = float(double(local.field_318) + local.field_1C);
                            local.field_20 = float(double(local.field_31C) + local.field_20);
                            exe::Vector3f_Normalize(&vector3f, &local.field_18);
                        }
                        local.field_24 = float(local.field_41C * 1.100000023841858);
                        const double value_182 = local.field_18;
                        local.field_1F4 = float(value_182 - local.field_F0);
                        const double value_1C2 = local.field_1C;
                        local.field_1F8 = float(value_1C2 - local.field_F4);
                        const double value_20 = local.field_20;
                        local.field_1FC = float(value_20 - local.field_F8);
                        const double value_243 = local.field_24;
                        local.field_404 = float(local.field_1F4 * value_243);
                        local.field_408 = float(local.field_1F8 * value_243);
                        local.field_40C = float(local.field_1FC * value_243);
                        local.field_20C = float(local.field_404 * 0.75);
                        local.field_210 = float(local.field_408 * 0.75);
                        local.field_214 = float(local.field_40C * 0.75);
                        local.field_32C = float(double(local.field_20C) + local.field_5C);
                        value_60 = local.field_60;
                        local.field_330 = float(local.field_210 + value_60);
                        local.field_334 = float(double(local.field_214) + local.field_64);
                        local.field_68 = local.field_32C;
                        local.field_6C = local.field_330;
                        local.field_70 = local.field_334;
                        local.field_224 = float(value_182 * value_243);
                        local.field_228 = float(value_1C2 * value_243);
                        local.field_22C = float(value_20 * value_243);
                        local.field_3BC = float(double(local.field_224) + local.field_5C);
                        local.field_3C0 = float(local.field_228 + value_60);
                        local.field_3C4 = float(double(local.field_22C) + local.field_64);
                        local.field_74 = local.field_3BC;
                        local.field_78 = local.field_3C0;
                        local.field_7C = local.field_3C4;
                        local.field_23C = float(value_182 + local.field_F0);
                        local.field_240 = float(value_1C2 + local.field_F4);
                        local.field_244 = float(value_20 + local.field_F8);
                        local.field_344 = float(local.field_23C * value_243);
                        local.field_348 = float(local.field_240 * value_243);
                        local.field_34C = float(value_243 * local.field_244);
                        local.field_254 = float(local.field_344 * 0.75);
                        local.field_258 = float(local.field_348 * 0.75);
                        local.field_25C = float(0.75 * local.field_34C);
                        local.field_3E0 = float(double(local.field_254) + local.field_5C);
                        local.field_3E4 = float(local.field_258 + value_60);
                        local.field_3E8 = float(double(local.field_25C) + local.field_64);
                        local.field_80 = local.field_3E0;
                        local.field_84 = local.field_3E4;
                        local.field_88 = local.field_3E8;
                    }
                    const double value_64 = local.field_64;
                    double value38 = float(value_64 - local.field_70);
                    if (!(value38 > 0.0)) value38 = -0.0 - value38;
                    double value_5C = local.field_5C;
                    local.field_114 = float(value38);
                    double value39 = float(value_5C - local.field_68);
                    if (!(value39 > 0.0)) value39 = -0.0 - value39;
                    local.field_FC = float(value39);
                    if (local.field_FC > local.field_114) {
                        local.field_48 = float(value39);
                    }
                    else {
                        local.field_48 = float(value38);
                    }
                    double value_7C = local.field_7C;
                    double value40 = float(value_64 - value_7C);
                    if (!(value40 > 0.0)) value40 = -0.0 - value40;
                    local.field_11C = float(value40);
                    double value_74 = local.field_74;
                    double value41 = float(value_5C - value_74);
                    if (!(value41 > 0.0)) value41 = -0.0 - value41;
                    local.field_13C = float(value41);
                    if (local.field_13C > local.field_11C) value40 = value41;
                    local.field_120 = float(value40);
                    if (!(local.field_48 > local.field_120)) local.field_48 = float(value40);
                    double value42 = float(value_64 - local.field_88);
                    if (!(value42 > 0.0)) value42 = -0.0 - value42;
                    local.field_100 = float(value42);
                    double value43 = float(value_5C - local.field_80);
                    if (!(value43 > 0.0)) value43 = -0.0 - value43;
                    local.field_128 = float(value43);
                    if (local.field_128 > local.field_100) value42 = value43;
                    local.field_108 = float(value42);
                    if (!(local.field_48 > local.field_108)) local.field_48 = float(value42);
                    double value_C = pointer<AvoidZoneLayer>(value_14)->field_C;
                    if (value_C > 120.0) value_C = 120.0;
                    local.field_110 = float(value_C);
                    const s32 value44 = s32(double(local.field_48) / local.field_110) + 1;
                    local.field_118 = float(double(value44));
                    local.field_94 = float(1.0 / local.field_118);
                    const double value45 = !(local.field_94 > 1.0) ? local.field_94 : 1.0;
                    local.field_40 = float(value45);
                    if (value44 >= 1) {
                        double value_78 = local.field_78;
                        s32 value46 = 1;
                        for (;;) {
                            local.field_8C = float(double(value46) / local.field_118);
                            local.field_26C = float(local.field_68 - value_74);
                            local.field_270 = float(local.field_6C - value_78);
                            local.field_274 = float(local.field_70 - value_7C);
                            value_40 = local.field_40;
                            local.field_35C = float(local.field_26C * value_40);
                            local.field_360 = float(local.field_270 * value_40);
                            local.field_364 = float(value_40 * local.field_274);
                            local.field_284 = float(value_74 + local.field_35C);
                            local.field_288 = float(value_78 + local.field_360);
                            local.field_28C = float(local.field_364 + value_7C);
                            local.field_3D4 = float(local.field_284 - value_5C);
                            local.field_3D8 = float(local.field_288 - value_60);
                            local.field_3DC = float(double(local.field_28C) - local.field_64);
                            value_8C = local.field_8C;
                            local.field_29C = float(value_8C * local.field_3D4);
                            local.field_2A0 = float(local.field_3D8 * value_8C);
                            local.field_2A4 = float(local.field_3DC * value_8C);
                            local.field_BC = float(value_5C + local.field_29C);
                            local.field_C0 = float(local.field_2A0 + value_60);
                            local.field_C4 = float(double(local.field_2A4) + local.field_64);
                            local.field_374 = float(value_74 - value_5C);
                            local.field_378 = float(value_78 - value_60);
                            local.field_37C = float(value_7C - local.field_64);
                            local.field_2B4 = float(value_8C * local.field_374);
                            local.field_2B8 = float(local.field_378 * value_8C);
                            local.field_2BC = float(local.field_37C * value_8C);
                            local.field_3F8 = float(value_5C + local.field_2B4);
                            local.field_4C = float(-1.100000023841858);
                            value_14 &= 0xFFFFFF00u;
                            local.field_3FC = float(local.field_2B8 + value_60);
                            local.field_400 = float(double(local.field_2BC) + local.field_64);
                            value14 = float(double(local.field_400) - local.field_C4);
                            value15 = !(value14 > 0.0) ? -0.0 - value14 : value14;
                            local.field_138 = float(value15);
                            local.field_C8 = float(double(local.field_3F8) - local.field_BC);
                            value_C8 = local.field_C8;
                            if (!(value_C8 > 0.0)) value_C8 = -0.0 - value_C8;
                            local.field_130 = float(value_C8);
                            if (local.field_130 > local.field_138) {
                                local.field_124 = float(value_C8);
                            }
                            else {
                                local.field_124 = float(value15);
                            }
                            local.field_48 = float(local.field_124 * 1.2000000476837158);
                            local.field_2C = at<float>(pointer<u8>(local.field_14), 12);
                            value20 = !(local.field_2C > 120.0) ? local.field_2C : 120.0;
                            local.field_104 = float(value20);
                            value23 = s32(double(local.field_48) / local.field_104) + 1;
                            if (value23 >= 0) {
                                local.field_58 = float(double(value23));
                                local.field_2C = float(double(local.field_3FC) - local.field_C0);
                                value27 = 0;
                                do {
                                    value_2682 = self->field_268;
                                    place.z = float(double(value27) / local.field_58);
                                    local.field_2CC = local.field_C8;
                                    local.field_2D0 = local.field_2C;
                                    local.field_2D4 = float(value14);
                                    z = place.z;
                                    local.field_38C = float(z * local.field_2CC);
                                    local.field_390 = float(local.field_2D0 * z);
                                    local.field_394 = float(local.field_2D4 * z);
                                    local.field_14C = float(double(local.field_38C) + local.field_BC);
                                    local.field_150 = float(double(local.field_390) + local.field_C0);
                                    local.field_154 = float(double(local.field_394) + local.field_C4);
                                    value_14C = local.field_14C;
                                    local.field_0 = float(value_14C);
                                    local.field_4 = local.field_150;
                                    value_154 = local.field_154;
                                    local.field_8 = float(value_154);
                                    if (1.0 > value_2682) {
                                        local.field_10 = exe::AvoidZoneLayer_SampleBilinear(local.field_14, value_14C, value_154);
                                        value_8C = local.field_8C;
                                        z = place.z;
                                    }
                                    if (self->field_268 > 0.0) {
                                        if (!exe::World_GroundHeightAt(g_E188A8->world_19CC, &local, &place)) place.x = float(10.0);
                                        local.field_10 = exe::Math_InterpolateClamped(0, local.field_10, 1.0f, place.x, self->field_268);
                                        value_8C = local.field_8C;
                                        z = place.z;
                                    }
                                    value26 = (value26 & 0xFFFFFFu) | 0x1000000u;
                                    place.z = float(double(local.field_150) - float(double(local.field_10) + place.y));
                                    z4 = place.z;
                                    if (!(0.0 > z4)) value26 &= 0xFFFFFFu;
                                    if (u8(value_14) == 0) {
                                        value28 = value26 >> 24;
                                        value_14 = ((value_14 & 0xFFFFFF00u) | (u8(value28) == 0)) * 2 - 1;
                                        if (u8(value28) != 0) {
                                            value_303 = local.field_30;
                                            value31 = float(value_303 / (value_303 - z4));
                                            local.field_170 = float(double(local.field_0) - local.field_5C);
                                            local.field_174 = float(double(local.field_4) - local.field_60);
                                            local.field_178 = float(double(local.field_8) - local.field_64);
                                            value_174 = local.field_174;
                                            value_170 = local.field_170;
                                            value_178 = local.field_178;
                                            local.field_28 = float(value_174 * value_174 + value_170 * value_170 + value_178 * value_178);
                                            value_28 = local.field_28;
                                            if (value_28 > 1e-10) {
                                                local.field_D0 = float(std::sqrt(value_28));
                                                local.field_D0 = local.field_D0;
                                                value_8C = local.field_8C;
                                                local.field_28 = float(value31 * local.field_D0);
                                            }
                                            else {
                                                local.field_D0 = float(0.0);
                                                local.field_28 = float(value31 * local.field_D0);
                                            }
                                        }
                                    }
                                    else if (s8(value_14) <= 0) {
                                        if (value26 >> 24 == 0u) {
                                            value_9C3 = local.field_9C;
                                            value30 = float(z + float((value_9C3 / (value_9C3 - z4) - 1.0) / local.field_58 - 1.0));
                                            local.field_1E8 = local.field_C8;
                                            local.field_1EC = local.field_2C;
                                            local.field_1F0 = float(value14);
                                            value34 = float(1.0 + value30);
                                            local.field_200 = float(local.field_1E8 * value34);
                                            local.field_204 = float(local.field_1EC * value34);
                                            local.field_208 = float(value34 * local.field_1F0);
                                            local.field_218 = float(double(local.field_200) + local.field_BC);
                                            local.field_21C = float(double(local.field_204) + local.field_C0);
                                            local.field_220 = float(double(local.field_208) + local.field_C4);
                                            local.field_230 = float(double(local.field_218) - local.field_5C);
                                            local.field_234 = float(double(local.field_21C) - local.field_60);
                                            local.field_238 = float(double(local.field_220) - local.field_64);
                                            value_234 = local.field_234;
                                            value_230 = local.field_230;
                                            value_238 = local.field_238;
                                            value18 = float(value_234 * value_234 + value_230 * value_230 + value_238 * value_238);
                                            if (value18 > 1e-10) {
                                                local.field_98 = float(std::sqrt(value18));
                                            }
                                            else {
                                                local.field_98 = float(0.0);
                                            }
                                            exe::PilotBot_ShapeTerrainBand(self, local.field_90, local.field_4C, value30, local.field_28, local.field_98, local.field_24, local.field_44);
                                            value_8C = local.field_8C;
                                            value_14 = (value_14 & 0xFFFFFF00u) | 1;
                                        }
                                    }
                                    else if (value26 >> 24 != 0u) {
                                        value_9C4 = local.field_9C;
                                        value33 = z + float((value_9C4 / (value_9C4 - z4) - 1.0) / local.field_58 - 1.0);
                                        local.field_4C = float(value33);
                                        local.field_188 = local.field_C8;
                                        local.field_18C = local.field_2C;
                                        local.field_190 = float(value14);
                                        value11 = float(1.0 + local.field_4C);
                                        local.field_1A0 = float(value11 * local.field_188);
                                        local.field_1A4 = float(value11 * local.field_18C);
                                        local.field_1A8 = float(value11 * local.field_190);
                                        local.field_1B8 = float(double(local.field_1A0) + local.field_BC);
                                        local.field_1BC = float(double(local.field_1A4) + local.field_C0);
                                        local.field_1C0 = float(double(local.field_1A8) + local.field_C4);
                                        local.field_1D0 = float(double(local.field_1B8) - local.field_5C);
                                        local.field_1D4 = float(double(local.field_1BC) - local.field_60);
                                        local.field_1D8 = float(double(local.field_1C0) - local.field_64);
                                        value_1D4 = local.field_1D4;
                                        value_1D0 = local.field_1D0;
                                        value_1D8 = local.field_1D8;
                                        value21 = float(value_1D4 * value_1D4 + value_1D0 * value_1D0 + value_1D8 * value_1D8);
                                        if (value21 > 1e-10) {
                                            value_14 = (value_14 & 0xFFFFFF00u) | (u8(value_14) | 0xFFu);
                                            local.field_28 = float(std::sqrt(value21));
                                            value_8C = local.field_8C;
                                        }
                                        else {
                                            local.field_28 = float(0.0);
                                            value_14 = (value_14 & 0xFFFFFF00u) | (u8(value_14) | 0xFFu);
                                        }
                                    }
                                    ++value27;
                                    local.field_9C = place.z;
                                } while (value27 <= value23);
                                value_7C = local.field_7C;
                                value_78 = local.field_78;
                                value_74 = local.field_74;
                                value_5C = local.field_5C;
                                value_60 = local.field_60;
                            }
                            local.field_248 = float(local.field_80 - value_74);
                            local.field_24C = float(local.field_84 - value_78);
                            local.field_250 = float(local.field_88 - value_7C);
                            local.field_260 = float(double(local.field_40) * local.field_248);
                            local.field_264 = float(double(local.field_24C) * local.field_40);
                            local.field_268 = float(double(local.field_250) * local.field_40);
                            local.field_278 = float(local.field_260 + value_74);
                            local.field_27C = float(value_78 + local.field_264);
                            local.field_280 = float(local.field_268 + value_7C);
                            local.field_290 = float(local.field_278 - value_5C);
                            local.field_294 = float(local.field_27C - value_60);
                            local.field_298 = float(double(local.field_280) - local.field_64);
                            local.field_2A8 = float(local.field_290 * value_8C);
                            local.field_2AC = float(local.field_294 * value_8C);
                            local.field_2B0 = float(local.field_298 * value_8C);
                            local.field_E4 = float(local.field_2A8 + value_5C);
                            local.field_E8 = float(local.field_2AC + value_60);
                            local.field_EC = float(double(local.field_2B0) + local.field_64);
                            local.field_2C0 = float(value_74 - value_5C);
                            local.field_2C4 = float(value_78 - value_60);
                            local.field_2C8 = float(value_7C - local.field_64);
                            local.field_2D8 = float(local.field_2C0 * value_8C);
                            local.field_2DC = float(local.field_2C4 * value_8C);
                            local.field_2E0 = float(value_8C * local.field_2C8);
                            local.field_34 = float(local.field_2D8 + value_5C);
                            local.field_38 = float(local.field_2DC + value_60);
                            local.field_3C = float(double(local.field_2E0) + local.field_64);
                            if (value23 >= 1) {
                                local.field_58 = float(double(value23));
                                local.field_2F0 = float(double(local.field_E4) - local.field_34);
                                local.field_2F4 = float(double(local.field_E8) - local.field_38);
                                local.field_2F8 = float(double(local.field_EC) - local.field_3C);
                                value17 = 1;
                                do {
                                    value_268 = self->field_268;
                                    place.z = float(double(value17) / local.field_58);
                                    z3 = place.z;
                                    local.field_308 = float(local.field_2F0 * z3);
                                    local.field_30C = float(local.field_2F4 * z3);
                                    local.field_310 = float(local.field_2F8 * z3);
                                    local.field_158 = float(double(local.field_308) + local.field_34);
                                    local.field_15C = float(double(local.field_30C) + local.field_38);
                                    local.field_160 = float(double(local.field_310) + local.field_3C);
                                    value_158 = local.field_158;
                                    local.field_0 = float(value_158);
                                    local.field_4 = local.field_15C;
                                    value_160 = local.field_160;
                                    local.field_8 = float(value_160);
                                    if (1.0 > value_268) {
                                        local.field_10 = exe::AvoidZoneLayer_SampleBilinear(local.field_14, value_158, value_160);
                                        z3 = place.z;
                                    }
                                    if (self->field_268 > 0.0) {
                                        if (!exe::World_GroundHeightAt(g_E188A8->world_19CC, &local, &place)) place.x = float(10.0);
                                        local.field_10 = exe::Math_InterpolateClamped(0, local.field_10, 1.0f, place.x, self->field_268);
                                        z3 = place.z;
                                    }
                                    place.z = float(double(local.field_15C) - float(double(local.field_10) + place.y));
                                    z2 = place.z;
                                    if (0.0 > z2) {
                                        value26 = (value26 & 0xFFFFFFu) | 0x1000000u;
                                        value16 = 1;
                                    }
                                    else {
                                        value26 &= 0xFFFFFFu;
                                        value16 = value26 >> 24;
                                    }
                                    if (s8(value_14) <= 0) {
                                        if (u8(value16) == 0) {
                                            value_9C = local.field_9C;
                                            value19 = float(z3 + float((value_9C / (value_9C - z2) - 1.0) / local.field_58));
                                            value_E4 = local.field_E4;
                                            local.field_380 = float(local.field_34 - value_E4);
                                            value_E8 = local.field_E8;
                                            local.field_384 = float(local.field_38 - value_E8);
                                            value_EC = local.field_EC;
                                            local.field_388 = float(local.field_3C - value_EC);
                                            value25 = float(1.0 - value19);
                                            local.field_398 = float(local.field_380 * value25);
                                            local.field_39C = float(local.field_384 * value25);
                                            local.field_3A0 = float(value25 * local.field_388);
                                            local.field_140 = float(value_E4 + local.field_398);
                                            local.field_144 = float(value_E8 + local.field_39C);
                                            local.field_148 = float(value_EC + local.field_3A0);
                                            local.field_AC = float(double(local.field_140) - local.field_5C);
                                            local.field_B0 = float(double(local.field_144) - local.field_60);
                                            local.field_B4 = float(double(local.field_148) - local.field_64);
                                            value_B0 = local.field_B0;
                                            value_AC = local.field_AC;
                                            value_B4 = local.field_B4;
                                            value12 = float(value_B0 * value_B0 + value_AC * value_AC + value_B4 * value_B4);
                                            if (value12 > 1e-10) {
                                                local.field_98 = float(std::sqrt(value12));
                                            }
                                            else {
                                                local.field_98 = float(0.0);
                                            }
                                            exe::PilotBot_ShapeTerrainBand(self, local.field_90, local.field_4C, value19, local.field_28, local.field_98, local.field_24, local.field_44);
                                            value_14 = (value_14 & 0xFFFFFF00u) | 1;
                                        }
                                    }
                                    else if (u8(value16) != 0) {
                                        value_9C2 = local.field_9C;
                                        value22 = z3 + float((value_9C2 / (value_9C2 - z2) - 1.0) / local.field_58);
                                        local.field_4C = float(value22);
                                        value_E42 = local.field_E4;
                                        local.field_320 = float(local.field_34 - value_E42);
                                        value_E82 = local.field_E8;
                                        local.field_324 = float(local.field_38 - value_E82);
                                        value_EC2 = local.field_EC;
                                        local.field_328 = float(local.field_3C - value_EC2);
                                        value29 = float(1.0 - local.field_4C);
                                        local.field_338 = float(local.field_320 * value29);
                                        local.field_33C = float(local.field_324 * value29);
                                        local.field_340 = float(value29 * local.field_328);
                                        local.field_350 = float(value_E42 + local.field_338);
                                        local.field_354 = float(value_E82 + local.field_33C);
                                        local.field_358 = float(value_EC2 + local.field_340);
                                        local.field_368 = float(double(local.field_350) - local.field_5C);
                                        local.field_36C = float(double(local.field_354) - local.field_60);
                                        local.field_370 = float(double(local.field_358) - local.field_64);
                                        value_36C = local.field_36C;
                                        value_368 = local.field_368;
                                        value_370 = local.field_370;
                                        value13 = float(value_36C * value_36C + value_368 * value_368 + value_370 * value_370);
                                        if (value13 > 1e-10) {
                                            value_14 = (value_14 & 0xFFFFFF00u) | (u8(value_14) | 0xFFu);
                                            local.field_28 = float(std::sqrt(value13));
                                        }
                                        else {
                                            local.field_28 = float(0.0);
                                            value_14 = (value_14 & 0xFFFFFF00u) | (u8(value_14) | 0xFFu);
                                        }
                                    }
                                    ++value17;
                                    local.field_9C = place.z;
                                } while (value17 <= value23);
                                value_7C = local.field_7C;
                                value_78 = local.field_78;
                                value_74 = local.field_74;
                                value_5C = local.field_5C;
                                value_60 = local.field_60;
                            }
                            if (value26 >> 24 != 0u) {
                                value_302 = local.field_30;
                                value24 = float(value_302 / (value_302 - place.z));
                                local.field_A0 = float(local.field_0 - value_5C);
                                local.field_A4 = float(local.field_4 - value_60);
                                local.field_A8 = float(double(local.field_8) - local.field_64);
                                value_A43 = local.field_A4;
                                value_A0 = local.field_A0;
                                value_A8 = local.field_A8;
                                value32 = float(value_A8 * value_A8 + value_A0 * value_A0 + value_A43 * value_A43);
                                if (value32 > 1e-10) {
                                    local.field_54 = float(std::sqrt(value32));
                                }
                                else {
                                    local.field_54 = float(0.0);
                                }
                                exe::PilotBot_ShapeTerrainBand(self, local.field_90, local.field_4C, s32(floatBits(1.1f)), local.field_28, float(value24 * local.field_54), local.field_24, local.field_44);
                                value_7C = local.field_7C;
                                value_78 = local.field_78;
                                value_74 = local.field_74;
                            }
                            local.field_40 = float(double(local.field_40) + local.field_94);
                            if (local.field_40 > 1.0) local.field_40 = float(1.0);
                            ++value46;
                            if (value46 > value44) break;
                            value_5C = local.field_5C;
                            value_60 = local.field_60;
                        }
                        value_90 = local.field_90;
                        value_14 = local.field_14;
                    }
                    ++value_90;
                    local.field_90 = value_90;
                } while (value_90 < 2);
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PilotBot_AvoidTerrain), "auto_ai", "PilotBot_AvoidTerrain", GAME_MEMBER(PilotBot_AvoidTerrain)},
};
// k3_0099F1C0 moved to ai/ship_avoidance.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
const bool installed = install(rows);
}  // namespace
}
