// by hand: fix_network, 15.12.2026; the judge: proven
#include "h9b1420_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9b1420 {
namespace {
// 9B1420
// to polish: block left with break, long
void BotStateLandBegin_Steer(BotStateLandBegin* self, u32) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    auto* botApproachLand_4 = self->botApproachLand_4.get();
    struct { Object_5 part; u8 rest[60]; } local4_{};
    Object_5& local4 = local4_.part;
    std::memcpy(&local4, advance(singleton, 1248), 80u);
    Object_3 local2{};
    local2.field_C = float(botApproachLand_4->planeClass_8->field_1F0 * 0.5);
    const double value = !(local2.field_C > local4.field_4) ? local2.field_C : local4.field_4;
    local2.field_C = float(value);
    local2.field_0 = exe::Math_TangentX87Float(local2.field_C);
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    local.field_0 = float(local4.field_4 * 0.6000000238418579);
    const double tangentX87Float = exe::Math_TangentX87Float(local.field_0);
    auto* botApproachLand_42 = self->botApproachLand_4.get();
    local.field_0 = float(tangentX87Float);
    auto* entityPose_4 = botApproachLand_42->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
    auto* botApproachLand_43 = self->botApproachLand_4.get();
    const double value_8C = botApproachLand_43->field_8C;
    local2.field_C = botApproachLand_43->field_A8;
    Object_4 local3{};
    local3.field_10 = float(value_8C);
    local3.field_14 = botApproachLand_43->field_90;
    local3.field_18 = botApproachLand_43->field_94;
    local3.field_C = exe::Math_InterpolateClamped(8e+01f, s32(floatBits(0.8f)), 2.6e+02f, 0, local2.field_C);
    const double value_C = local3.field_C;
    if (0.800000011920929 > value_C) local3.field_C = float(value_C * (1.0 - (0.800000011920929 - value_C) * 0.30000001192092896));
    const s32 value2 = at<s32>(botApproachLand_43->entityPose_4->field_DF4, g_F876B8 * 28 + 156);
    const double interpolateClamped = exe::Math_InterpolateClamped(5.0f, s32(floatBits(0.01f)), 1e+01f, 1.0f, value2);
    local3.field_C = float(interpolateClamped * local3.field_C);
    double value3 = float(local3.field_C / 0.64000004529953);
    const double tangentX87Float2 = exe::Math_TangentX87Float(0x3e8efa35);
    const double value_C2 = local2.field_C;
    double value4 = float(tangentX87Float2 * value_C2);
    if (value3 > 1.0) value3 = 1.0;
    local3.field_0 = float(value3);
    if (4.0 > value4) value4 = 4.0;
    const double value_10 = local3.field_10;
    local3.field_8 = float(value_10);
    const double value5 = float(value4 * local3.field_0);
    const double value6 = !(value_10 > 0.0) ? float(-0.0 - value_10) : value_10;
    double value7{};
    do {
        const double value_102 = local3.field_10;
        if (value_10 > 0.0) {
            value7 = float(value_102 - value5);
            if (!(0.0 > value7)) break;
        }
        else {
            value7 = float(value_102 + value5);
            if (!(value7 > 0.0)) break;
        }
        value7 = 0.0;
    } while (false);
    local3.field_10 = float(value7);
    local3.field_0 = floatOf(bitsOf(float(value7)) & 0x7FFFFFFFu);
    if (local3.field_0 > 0.0) {
        auto* botApproachLand_44 = self->botApproachLand_4.get();
        at<double>(&local3, 0) = local3.field_0;
        const double interpolateClamped2 = exe::Math_InterpolateClamped(local4.field_C, 1.0f, float(local4.field_10 * 0.800000011920929), 0, float(value_C2 / botApproachLand_44->field_24));
        double value8 = float(at<double>(&local3, 0) / float((1.100000023841858 - interpolateClamped2 * 0.5) * botApproachLand_44->planeClass_8->field_26C));
        if (value8 > 0.949999988079071) value8 = 0.949999988079071;
        local3.field_0 = float(exe::Geometry_AsinClamped(value8) * 1.25);
        if (local3.field_10 > 0.0) local3.field_0 = float(-0.0 - local3.field_0);
    }
    const double addWrappedAngle = exe::Math_AddWrappedAngle(self->botApproachLand_4->field_A4, local3.field_0);
    exe::Math_SubtractWrappedAngle(callVirtualFloat(self->botApproachLand_4->entityPose_4.get(), 20), addWrappedAngle);
    auto* child_18 = self->botApproachLand_4->field_18.get();
    child_18->field_2C0 = float(addWrappedAngle);
    const s32 value_C3 = bitsOf(local2.field_C);
    child_18->field_2CC = 2;
    const double interpolateClamped3 = exe::Math_InterpolateClamped(6e+01f, s32(floatBits(0.1f)), 1.5e+02f, 1.5f, value_C3);
    self->botApproachLand_4->field_18->field_2C8 = float(interpolateClamped3);
    const double value_18 = local3.field_18;
    double value9 = float(value_18 * 0.5);
    if (100.0 > value9) value9 = 100.0;
    const double value10 = float(value_18 - value9);
    double value_0{};
    double value11{};
    double value12{};
    if (value10 > 100.0) {
        value11 = (value10 - 100.0) * local2.field_0;
        value_0 = local.field_0;
        value12 = 0.5 + 100.0 * value_0;
    }
    else {
        value_0 = local.field_0;
        value11 = value10 * value_0;
        value12 = 0.5;
    }
    local3.field_0 = float(value12 + value11);
    local.field_0 = float(value_0 * (value_18 - 10.0));
    const double value_14 = local3.field_14;
    if (local3.field_18 > 20.0) {
        const double value_02 = local.field_0;
        if (value_02 > value_14) {
            local.field_0 = float(value_18 * 0.25);
            const double value13 = 20.0 > local.field_0 ? 20.0 : local.field_0;
            local.field_0 = float(value13);
            local3.field_0 = float((value_02 - value_14) * value9 / local.field_0 + local3.field_0);
        }
    }
    local.field_0 = float(value_14 - local3.field_0);
    local.field_0 = float(std::atan2(local.field_0, value9));
    auto* botApproachLand_45 = self->botApproachLand_4.get();
    const double value14 = float(-local.field_0);
    local.field_0 = float(-botApproachLand_45->planeClass_8->field_1F0 * 1.7999999523162842);
    const double value15 = !(local.field_0 > -1.0) ? local.field_0 : -1.0;
    local.field_0 = float(value15);
    if (local.field_0 > value14) self->field_18 = 1;
    if (local4.field_C > local3.field_18) {
        const double approachSetback = exe::AirOpsHolder_ApproachSetback(botApproachLand_45->airOpsHolder_34);
        if (local3.field_14 - 0.5 > (approachSetback * 1.399999976158142 + local3.field_18) * local2.field_0 + 2.0) self->field_18 = 1;
    }
    Object_11* child_182{};
    double value_03{};
    s32 value16{};
    do {
        auto* botApproachLand_47 = self->botApproachLand_4.get();
        auto* entityPose_42 = botApproachLand_47->entityPose_4.get();
        auto* planeClass_8 = botApproachLand_47->planeClass_8.get();
        local2.field_0 = at<float>(entityPose_42->field_DF4, g_F876B8 * 28 + 156);
        at<double>(&local, 0) = callVirtualFloat(entityPose_42, 14);
        local2.field_0 = exe::Math_InterpolateClamped(3.0f, s32(floatBits(1.1f)), 6.0f, 2.5f, local2.field_0);
        const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_8);
        if (!(at<double>(&local, 0) > levelFlightSpeed * local2.field_0)) {
            auto* entityPose_43 = self->botApproachLand_4->entityPose_4.get();
            at<double>(&local2, 0) = local3.field_18;
            const double result = callVirtualFloat(entityPose_43, 14);
            if (!(at<double>(&local2, 0) > result * 3.0)) {
                auto* botApproachLand_46 = self->botApproachLand_4.get();
                if (!(local3.field_14 > botApproachLand_46->entityPose_4->field_538->field_A0 * 1.399999976158142)) {
                    child_182 = botApproachLand_46->field_18.get();
                    value_03 = local4.field_0;
                    child_182->field_2D0 = 1;
                    value16 = 1;
                    break;
                }
            }
        }
        BotApproachLand* botApproachLand_48{};
        do {
            botApproachLand_48 = self->botApproachLand_4.get();
            auto* planeClass_82 = botApproachLand_48->planeClass_8.get();
            local2.field_0 = float(-planeClass_82->field_1F0);
            if (!(local2.field_0 > value14)) {
                local2.field_0 = planeClass_82->field_1EC;
                if (!(value14 > local2.field_0)) {
                    value_03 = value14;
                    break;
                }
            }
            value_03 = local2.field_0;
        } while (false);
        child_182 = botApproachLand_48->field_18.get();
        child_182->field_2D0 = 2;
        value16 = 0;
    } while (false);
    const double value_C4 = local3.field_C;
    child_182->field_2BC = float(value_03);
    if (value_C4 > 0.0) {
        local.field_0 = self->botApproachLand_4->field_A4;
        Vec3 place{};
        place.y = float(0.0);
        const double interpolateClamped4 = exe::Math_InterpolateClamped(1.0f, 0, 4.0f, 1.0f, value6);
        place.x = float(interpolateClamped4 * -local3.field_8 * 1.25);
        local2.field_0 = float(value6 + value6);
        const double value17 = !(local3.field_18 > local2.field_0) ? local2.field_0 : local3.field_18;
        place.z = float(value17);
        local3.field_8 = float(std::atan2(place.z, place.x));
        double value18 = float(1.5707963705062866 - local3.field_8);
        if (0.0 > value18) value18 = float(value18 + 6.2831854820251465);
        local3.field_0 = float(1.5707963705062866 - exe::Math_AddWrappedAngle(local.field_0, value18));
        const double value_04 = local3.field_0;
        if (0.0 > value_04) local3.field_0 = float(value_04 + 6.2831854820251465);
        local2.field_0 = float(std::sin(local3.field_0));
        place.x = float(std::cos(local3.field_0));
        place.y = float(0.0);
        place.z = local2.field_0;
        place.y = exe::Math_TangentX87Float(value14);
        exe::Plane_ArmDirectionHoldHeadingScaled(self->botApproachLand_4->entityPose_4, &place, local3.field_C);
    }
    auto* botApproachLand_49 = self->botApproachLand_4.get();
    local3.field_8 = botApproachLand_49->field_24;
    local2.field_0 = botApproachLand_49->field_5C;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    auto* botApproachLand_410 = self->botApproachLand_4.get();
    local3.field_8 = float(double(local2.field_C) / local3.field_8);
    const s32 value_8 = bitsOf(local3.field_8);
    const s32 value_05 = bitsOf(local2.field_0);
    const s32 value_4EC = singleton2->field_4EC;
    const double interpolateClamped5 = exe::Math_InterpolateClamped(3e+01f, exe::BotApproachLand_MinSpeed(botApproachLand_410), value_4EC, value_05, value_8);
    auto* botApproachLand_411 = self->botApproachLand_4.get();
    local3.field_8 = float(interpolateClamped5);
    local2.field_0 = exe::BotApproachLand_MinSpeed(botApproachLand_411);
    const double value_06 = local2.field_0;
    auto* botApproachLand_412 = self->botApproachLand_4.get();
    local.field_0 = float((local3.field_8 - value_06) * botApproachLand_412->field_4C + value_06);
    if (value16 != 0) {
        local2.field_0 = float(callVirtualFloat(botApproachLand_412->entityPose_4.get(), 14) - 0.8333333730697632);
        if (!(local2.field_0 > local.field_0)) local.field_0 = local2.field_0;
    }
    auto* command = self->botApproachLand_4->field_18.get();
    command->field_2B4 = local.field_0;
    exe::landingSpeedLimit(command);
    command->field_2B0 = 1;
    command->field_2D8 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateLandBegin_Steer), "auto_ai", "BotStateLandBegin_Steer", GAME_MEMBER(BotStateLandBegin_Steer)},
};
extern "C" const x32::Fn k3a_009B1420 = GAME_MEMBER(BotStateLandBegin_Steer); extern "C" void k3_009B1420(x32::Cpu& c) { k3a_009B1420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
