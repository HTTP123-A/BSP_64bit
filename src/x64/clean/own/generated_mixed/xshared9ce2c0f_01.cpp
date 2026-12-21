#include "own/planes/airframe.h"
// xshared9ce2c0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared9ce2c0f_calls.h"

namespace game::xshared9ce2c0f {
namespace {
// 9CE2C0
// to polish: 72 places without a name, block left with break, long
s32 TakeoffStateTakeoff_Step(TakeoffTask* self, float x1) {
    const s32 value_4 = self->field_4;
    const s32 value_42 = pointer<EntityPose>(value_4)->field_4;
    if (value_42 == 0) return value_4;
    game::planes::statusAt(u32(value_42)).isLanding = pointer<EntityPose>(value_42)->field_904 = 0;
    auto* planeClass_538 = pointer<EntityPose>(value_42)->planeClass_538.get();
    s32 value_BF4{};
    if (!call<bool>(u32(at<s32>(pointer<u8>(pointer<EntityPose>(value_42)->field_72C.table), 56)), value_42 + 1836)) {
        value_BF4 = pointer<EntityPose>(value_42)->field_BF4;
    }
    else {
        value_BF4 = 0;
    }
    Object_2 local{};
    Vector3f vector3f{};
    Vector3 vector3{};
    double value{};
    u32 value2{};
    do {
        local.field_8 = floatOf(value_BF4);
        local.field_0 = callVirtualFloat(pointer<void>(value_42), 14);
        if (value_BF4 != 0) {
            const s32 value_43 = pointer<AirOpsHolder>(value_BF4)->field_4;
            if (value_43 != 0 && pointer<EntityPose>(value_43)->field_7C != 0) {
                value2 = u16(u8(callVirtual<s32>(pointer<void>(pointer<EntityPose>(value_43)->field_7C), 23, {9})) * 256);
                s32 value_44 = pointer<AirOpsHolder>(value_BF4)->field_4;
                const s32 value_7C = pointer<EntityPose>(value_44)->field_7C;
                if (pointer<EntityPose>(value_7C)->worldValid == 0) value_44 = exe::EntityPose_RefreshWorld(value_7C, value_44);
                if (pointer<EntityPose>(value_42)->worldValid == 0) exe::EntityPose_RefreshWorld(value_42, value_44);
                const double value3 = double(pointer<EntityPose>(value_42)->field_FC.field_0) - pointer<EntityPose>(value_7C)->field_FC.field_0;
                vector3.field_4 = float(0.0);
                const double value4 = float(double(pointer<EntityPose>(value_42)->field_FC.field_8) - pointer<EntityPose>(value_7C)->field_FC.field_8);
                vector3.field_0 = float(value3);
                vector3.field_8 = float(value4);
                at<double>(&vector3f, 0) = pointer<AirOpsHolder>(value_BF4)->field_B4 * 0.5;
                const double lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
                value = float(at<double>(&vector3f, 0) - lengthFloatThreshold);
                break;
            }
        }
        value = 150.0;
        value2 = 0u;
    } while (false);
    s32 value_64 = g_E188A8->field_19CC->field_64;
    u32 local2[3]{};
    double value5{};
    if (value_64 == 0) {
        value5 = 0.0;
    }
    else {
        value5 = 0.0;
        s32 value_8{};
        double value_0{};
        s32 value_45{};
        s32 clampPointToHullBox{};
        double value_82{};
        s32 clearedOnRefresh{};
        double value_83{};
        double interpolateClamped{};
        do {
            do {
                value_8 = pointer<EntityPose>(value_64)->field_8;
                if (value_BF4 == 0) {
                    value_45 = value_64;
                }
                else {
                    value_45 = pointer<AirOpsHolder>(value_BF4)->field_4;
                    if (value_45 != 0 && pointer<EntityPose>(value_45)->field_7C != 0 && pointer<EntityPose>(value_45)->field_7C == value_8) break;
                }
                if (pointer<EntityPose>(value_42)->worldValid == 0) exe::EntityPose_RefreshWorld(value_42, value_45);
                clampPointToHullBox = exe::Unit_ClampPointToHullBox(value_8, local2, value_42 + 252);
                clearedOnRefresh = pointer<EntityPose>(value_42)->clearedOnRefresh;
                vector3f.field_0 = pointer<EntityPose>(clampPointToHullBox)->field_0;
                vector3f.field_4 = floatOf(pointer<EntityPose>(clampPointToHullBox)->field_4);
                vector3f.field_8 = floatOf(pointer<EntityPose>(clampPointToHullBox)->field_8);
                if (clearedOnRefresh == 0) {
                    exe::EntityPose_RefreshWorld(value_42, clampPointToHullBox);
                    pointer<EntityPose>(value_42)->clearedOnRefresh = 1;
                    exe::Matrix_BuildOrthogonalScaledAffineInverse(value_42 + 272, value_42 + 204);
                }
                exe::Vector3f_TransformAffinePoint(&vector3f, &vector3, value_42 + 272);
                value_0 = vector3.field_0;
                vector3f.field_4 = vector3.field_4;
                value_82 = vector3.field_8;
                vector3f.field_0 = float(value_0);
                vector3f.field_8 = float(value_82);
                if (value_82 > 5.0) {
                    value_83 = vector3.field_8;
                    if (100.0 > value_83 && 50.0 > std::fabs(value_0)) {
                        interpolateClamped = exe::Math_InterpolateClamped(1e+02f, 0, 4e+01f, 1.0f, value_83);
                        if (interpolateClamped > value5) value5 = interpolateClamped;
                    }
                }
            } while (false);
            value_64 = pointer<EntityPose>(value_64)->field_4;
        } while (value_64 != 0);
    }
    const s32 value6 = planeClass_538->hookOrWheels != 0.0 ? s32(floatBits(0.05f)) : s32(floatBits(0.1f));
    Object_7* object{};
    double interpolateClamped2{};
    do {
        object = pointer<Object_7>(value_42 + 1836);
        if (!call<bool>(u32(at<s32>(pointer<u8>(pointer<EntityPose>(value_42)->field_72C.table), 56)), object)) {
            if (!callVirtual<bool>(pointer<void>(value_42), 23, {16}) && !callVirtual<bool>(pointer<void>(value_42), 23, {22})) {
                at<double>(&vector3f, 0) = local.field_0;
                const double stallRangeSpeed = exe::PlaneClass_StallRangeSpeed(planeClass_538);
                local.field_0 = float(at<double>(&vector3f, 0) / stallRangeSpeed);
                const s32 value_1EC = planeClass_538->field_1EC;
                local.field_0 = exe::Math_InterpolateClamped(s32(floatBits(1.4f)), s32(floatBits(0.05f)), s32(floatBits(1.8f)), value_1EC, local.field_0);
                interpolateClamped2 = exe::Math_InterpolateClamped(8e+01f, s32(floatBits(0.05f)), 3e+01f, value_1EC, value);
                if (!(local.field_0 > interpolateClamped2)) break;
            }
            else {
                const s32 value_1EC2 = planeClass_538->field_1EC;
                at<double>(&vector3f, 0) = local.field_0;
                const double stallRangeSpeed2 = exe::PlaneClass_StallRangeSpeed(planeClass_538);
                local.field_0 = float(at<double>(&vector3f, 0) / stallRangeSpeed2);
                local.field_0 = exe::Math_InterpolateClamped(1.0f, s32(floatBits(0.05f)), 1.5f, value_1EC2, local.field_0);
                const double interpolateClamped3 = exe::Math_InterpolateClamped(1.5e+02f, s32(floatBits(0.05f)), 5e+01f, value_1EC2, float(value5 * 150.0 + value));
                const double value_1EC3 = floatOf(planeClass_538->field_1EC);
                const double value7 = -value_1EC3;
                interpolateClamped2 = exe::Math_InterpolateClamped(0, float(value7 + value7), 7.0f, value_1EC3, self->field_1C);
                if (interpolateClamped3 > interpolateClamped2) interpolateClamped2 = interpolateClamped3;
                if (!(local.field_0 > interpolateClamped2)) break;
            }
            interpolateClamped2 = local.field_0;
        }
        else {
            local.field_0 = float(value5 * 5.0 + pointer<EntityPose>(value_42)->field_908);
            interpolateClamped2 = exe::Math_InterpolateClamped(2.0f, value6, 6.0f, planeClass_538->field_1EC, local.field_0);
        }
    } while (false);
    if (value_BF4 != 0) {
        if (pointer<EntityPose>(value_42)->planeClass_538->hookOrWheels != 0.0) {
            s32 value_46 = pointer<AirOpsHolder>(value_BF4)->field_4;
            local.field_0 = float(0.0);
            if (value_46 != 0) {
                value_46 = pointer<EntityPose>(value_46)->field_7C;
                if (value_46 == 0 || pointer<EntityPose>(value_46)->field_5D != 0) {
                    local.field_0 = float(std::sin(pointer<EntityPose>(value_42)->field_C68));
                    const double value_02 = local.field_0;
                    if (value_02 > 0.0) {
                        local.field_0 = float(value_02);
                    }
                    else {
                        local.field_0 = float(-0.0 - value_02);
                    }
                    value_46 = pointer<EntityPose>(value_42)->planeClass_538.address;
                    local.field_0 = float(double(pointer<EntityPose>(value_46)->field_A4) * local.field_0 * 0.5 + 2.5);
                }
            }
            if (pointer<EntityPose>(value_42)->worldValid == 0) value_46 = exe::EntityPose_RefreshWorld(value_42, value_46);
            if (local.field_0 > pointer<EntityPose>(value_42)->field_FC.field_4) {
                exe::function_7B9010(value_42);
                return value_46;
            }
        }
        if (pointer<EntityPose>(value_42)->field_BF8 == 0 || pointer<EntityPose>(value_42)->field_BF4 == 0) {
            const s32 value_47 = pointer<AirOpsHolder>(value_BF4)->field_4;
            if (value_47 != 0 && callVirtual<bool>(pointer<EntityPose>(value_47)->parent.get(), 7)) {
                return exe::PilotPlan_SetDirectThrottle(at<s32>(pointer<u8>(self->field_4), 24), -1.0f);
            }
        }
    }
    if (callVirtual<bool>(object, 14)) {
        local.field_0 = pointer<EntityPose>(value_42)->field_C64;
        const double value8 = local.field_0 - 0.05235987901687622;
        if (value8 > interpolateClamped2) interpolateClamped2 = float(value8);
    }
    if (planeClass_538->hookOrWheels == 0.0) {
        if (pointer<EntityPose>(value_42)->worldValid == 0) exe::EntityPose_RefreshWorld(value_42, 0);
        if (5.0 > pointer<EntityPose>(value_42)->field_FC.field_4) {
            at<s32>(pointer<u8>(self->field_4), 56) = 3;
            PilotPlan* pilotPlan = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
            pilotPlan->field_2C4 = float(0.0);
            pilotPlan->field_2CC = 1;
            PilotPlan* pilotPlan2 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
            pilotPlan2->field_2BC = float(interpolateClamped2);
            pilotPlan2->field_2D0 = 1;
            PilotPlan* pilotPlan3 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
            pilotPlan3->field_288 = 1;
            pilotPlan3->field_284 = float(0.0);
            pilotPlan3->field_2D4 = 0;
            PilotPlan* pilotPlan4 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
            pilotPlan4->field_278 = float(1.0);
            pilotPlan4->field_27C = 1;
            pilotPlan4->field_2A8 = float(0.0);
            pilotPlan4->field_2AC = 1;
            pilotPlan4->field_2D8 = 0;
            return addressOf(pilotPlan4);
        }
    }
    do {
        if (callVirtual<bool>(object, 14)) {
            const s32 value9 = at<s32>(pointer<u8>(self->field_4), 8);
            at<double>(&vector3f, 0) = callVirtualFloat(pointer<void>(value_42), 14);
            const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(value9);
            if (at<double>(&vector3f, 0) > levelFlightSpeed && pointer<EntityPose>(value_42)->field_908 > 3.0) {
                at<s32>(pointer<u8>(self->field_4), 56) = 255;
                break;
            }
        }
        at<s32>(pointer<u8>(self->field_4), 56) = 0;
    } while (false);
    if (value_BF4 == 0) {
        PilotPlan* pilotPlan5 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
        pilotPlan5->field_278 = float(1.0);
        pilotPlan5->field_27C = 1;
        pilotPlan5->field_2A8 = float(0.0);
        pilotPlan5->field_2AC = 1;
        pilotPlan5->field_2D8 = 0;
        PilotPlan* pilotPlan6 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
        pilotPlan6->field_2C4 = float(0.0);
        pilotPlan6->field_2CC = 1;
        PilotPlan* pilotPlan7 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
        pilotPlan7->field_2BC = float(interpolateClamped2);
        pilotPlan7->field_2D0 = 1;
        PilotPlan* pilotPlan8 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
        pilotPlan8->field_284 = float(0.0);
        pilotPlan8->field_288 = 1;
        pilotPlan8->field_2D4 = 0;
        return addressOf(pilotPlan8);
    }
    const s32 value10 = at<s32>(pointer<u8>(pointer<AirOpsHolder>(value_BF4)->field_4), 124);
    if ((value10 == 0 || pointer<EntityPose>(value10)->field_5D != 0) && (pointer<EntityPose>(value_42)->field_BF8 == 0 || pointer<EntityPose>(value_42)->field_BF4 == 0)) {
        exe::function_7B9000(value_42);
    }
    PilotPlan* pilotPlan9 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
    pilotPlan9->field_2C4 = float(0.0);
    pilotPlan9->field_2CC = 1;
    PilotPlan* pilotPlan10 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
    pilotPlan10->field_2BC = float(interpolateClamped2);
    pilotPlan10->field_2D0 = 1;
    s32 value_48 = pointer<AirOpsHolder>(value_BF4)->field_4;
    const s32 value_7C2 = pointer<EntityPose>(value_48)->field_7C;
    if (pointer<EntityPose>(value_7C2)->clearedOnRefresh == 0) {
        value_48 = exe::EntityPose_RefreshWorld(value_7C2, value_48);
        void* p = pointer<void>(value_7C2 + 204);
        pointer<EntityPose>(value_7C2)->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(value_7C2 + 272, p);
    }
    if (pointer<EntityPose>(value_42)->worldValid == 0) exe::EntityPose_RefreshWorld(value_42, value_48);
    exe::Vector3f_TransformAffinePoint(value_42 + 252, &vector3, value_7C2 + 272);
    s32 value11{};
    if (u8(value2 >> 8) == 0 && (pointer<EntityPose>(value_42)->field_BF8 == 0 || pointer<EntityPose>(value_42)->field_BF4 == 0)) {
        value11 = 1;
    }
    else {
        value11 = 0;
    }
    const s32 result = callVirtual<s32>(pointer<void>(at<s32>(pointer<u8>(pointer<AirOpsHolder>(value_BF4)->field_4), 60)), 13, {value_42, value11, vector3.field_0, vector3.field_8});
    u32 value12 = (value2 & 0xFFFFFFu) | (u8(result) == 0) * 0x1000000;
    if (pointer<EntityPose>(value_42)->worldValid == 0) exe::EntityPose_RefreshWorld(value_42, result);
    auto* takeoffLocalPoint = exe::AirOpsHolder_TakeoffLocalPoint(value_BF4, local2, value_42 + 252);
    const double x = takeoffLocalPoint->x;
    const double z = takeoffLocalPoint->z;
    vector3f.field_0 = float(x);
    if (u8(value12 >> 8) != 0 && x > 0.0) {
        local.field_0 = float(x - 3.0);
        if (0.0 > local.field_0) {
            vector3f.field_0 = float(0.0);
        }
        else {
            vector3f.field_0 = local.field_0;
        }
    }
    local.field_0 = float(std::atan2(z, vector3f.field_0));
    double value13 = float(1.5707963705062866 - local.field_0);
    if (0.0 > value13) value13 = float(value13 + 6.2831854820251465);
    local.field_0 = float(std::atan2(pointer<EntityPose>(value_42)->field_9C, pointer<EntityPose>(value_42)->field_94));
    double value14 = float(1.5707963705062866 - local.field_0);
    if (0.0 > value14) value14 = float(value14 + 6.2831854820251465);
    double subtractWrappedAngle = exe::Math_SubtractWrappedAngle(value13, value14);
    if (!(subtractWrappedAngle > 0.0)) subtractWrappedAngle = -0.0 - subtractWrappedAngle;
    auto* planeClass_5382 = pointer<EntityPose>(value_42)->planeClass_538.get();
    at<double>(&local, 0) = callVirtualFloat(pointer<void>(value_42), 14);
    const double minControlSpeed = exe::PlaneClass_MinControlSpeed(planeClass_5382);
    local.field_0 = float(at<double>(&local, 0) / minControlSpeed * 8.0);
    double value_03 = !(2.5 > local.field_0) ? local.field_0 : 2.5;
    const s32 value_49 = pointer<AirOpsHolder>(value_BF4)->field_4;
    double value15{};
    if (value_49 == 0) {
        value15 = 40.0;
    }
    else {
        auto* trafficRunwayEndPoint = exe::AirOpsBlock_TrafficRunwayEndPoint(value_49, local2);
        value15 = float(trafficRunwayEndPoint->field_8 + 40.0);
    }
    const double value_84 = vector3.field_8;
    if (value_84 > value15) {
        local.field_0 = float((value_84 - value15) * 0.25);
        if (!(value_03 > local.field_0)) value_03 = local.field_0;
    }
    const double value_B0 = pointer<AirOpsHolder>(value_BF4)->field_B0;
    local.field_0 = float(value_B0 * 0.5 - 1.0);
    if (!(local.field_0 > value_03)) value_03 = local.field_0;
    auto* planeClass_5383 = pointer<EntityPose>(value_42)->planeClass_538.get();
    local.field_0 = float(value_B0);
    const double value_A4 = planeClass_5383->field_A4;
    if (0.800000011920929 > subtractWrappedAngle) {
        double value_04{};
        double value16{};
        if (!callVirtual<bool>(pointer<void>(value_42), 23, {16}) && !callVirtual<bool>(pointer<void>(value_42), 23, {22})) {
            value_04 = local.field_0;
            value16 = value_A4 + 1.0;
        }
        else {
            value_04 = local.field_0;
            value16 = value_A4 - 2.0;
        }
        local.field_0 = float((value_04 - value16) * 0.5);
        if (!(value_03 > local.field_0)) value_03 = local.field_0;
    }
    double value_05{};
    double value_06{};
    if (vector3f.field_0 >= 0.0) {
        local.field_0 = float(vector3f.field_0 - value_03);
        value_06 = local.field_0;
        value_05 = 0.0;
    }
    else {
        local.field_0 = float(value_03 + vector3f.field_0);
        value_05 = local.field_0;
        value_06 = 0.0;
    }
    const double value17 = !(value_06 > value_05) ? 0.0 : local.field_0;
    const s32 value18 = u8(value12 >> 8);
    vector3f.field_0 = float(value17);
    double value_07 = u8(value18) == 0 ? 15.0 : 3.0;
    if (callVirtual<bool>(pointer<void>(value_42), 23, {16}) || callVirtual<bool>(pointer<void>(value_42), 23, {22})) {
        value_07 = float(callVirtualFloat(pointer<void>(value_42), 14) * 1.399999976158142 + value_07);
    }
    do {
        double value_08{};
        if (u8(value18) == 0) {
            if (0.0 > self->field_18) self->field_18 = exe::Random_UniformFloatRange(1, 0.5f, 1.0f);
            value_08 = vector3f.field_0;
            const double value19 = float(self->field_18 * value_07);
            if (value_08 > 0.0) {
                local.field_0 = float(value_08);
            }
            else {
                local.field_0 = float(-0.0 - value_08);
            }
            local.field_0 = float(value19 - local.field_0);
            if (0.0 > local.field_0) {
                vector3f.field_4 = float(0.0);
                break;
            }
            value_07 = local.field_0;
        }
        else {
            value_08 = vector3f.field_0;
        }
        if (value_07 > 0.0) {
            self->field_18 = float(1.0);
            if (value_08 > 0.0) {
                local.field_0 = float(value_08);
            }
            else {
                local.field_0 = float(-0.0 - value_08);
            }
            const double value20 = float(local.field_0 * 6.0 + 2.5);
            local.field_0 = float(value_07 + value_07 * value_07 * 0.10000000149011612);
            if (value20 > local.field_0) {
                vector3f.field_4 = local.field_0;
            }
            else {
                vector3f.field_4 = float(value20);
            }
        }
        else {
            vector3f.field_4 = float(0.0);
        }
    } while (false);
    local.field_0 = float(std::atan2(vector3f.field_4, vector3f.field_0));
    double value21 = float(1.5707963705062866 - local.field_0);
    if (0.0 > value21) value21 = float(value21 + 6.2831854820251465);
    const double subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(value21, value14);
    double value22 = !(subtractWrappedAngle2 > 0.0) ? -0.0 - subtractWrappedAngle2 : subtractWrappedAngle2;
    const double value_85 = vector3.field_8;
    if (value_85 > value15) {
        local.field_0 = float(value22 - (value_85 - value15) * 0.05000000074505806);
        value22 = !(0.0 > local.field_0) ? local.field_0 : 0.0;
    }
    GameTuning* gameTuning{};
    do {
        gameTuning = pointer<GameTuning>(value12 >> 24);
        if (u8(addressOf(gameTuning)) == 0) {
            const double value23 = u8(value18) == 0 ? 6.0 : 1.0;
            const double value_09 = vector3f.field_0;
            if (value_09 > 0.0) {
                local.field_0 = float(value_09);
            }
            else {
                local.field_0 = float(-0.0 - value_09);
            }
            if (value23 >= local.field_0) {
                const double value24 = u8(value18) == 0 ? 8.0 : 5.0;
                local.field_0 = float(value24);
                if (local.field_0 * 3.1415927410125732 / 180.0 >= value22) {
                    value12 = (value12 & 0xFF00FFFFu) | 0x10000u;
                    break;
                }
            }
        }
        value12 &= 0xFF00FFFFu;
        if (u8(addressOf(gameTuning)) == 0 && self->field_1C > 0.800000011920929) value12 = (value12 & 0xFF00FFFFu) | 0x10000u;
    } while (false);
    auto* singleton = exe::GameTuning_GetSingleton(gameTuning);
    const s32 value_410 = self->field_4;
    const s32 value_86 = pointer<EntityPose>(value_410)->field_8;
    double value_010 = float(double(singleton->field_188) / pointer<EntityPose>(value_86)->field_1B0);
    auto* singleton2 = exe::GameTuning_GetSingleton(value_410);
    local.field_0 = float(double(pointer<EntityPose>(value_86)->field_1B0) * singleton2->field_2B0);
    if (local.field_0 > value_010) value_010 = local.field_0;
    const s32 value25 = at<s32>(pointer<u8>(self->field_4), 4);
    local.field_0 = float(value_010);
    auto* singleton3 = exe::GameTuning_GetSingleton(0);
    auto* singleton4 = exe::GameTuning_GetSingleton(0);
    const double result2 = callVirtualFloat(pointer<void>(value25), 14);
    const double interpolateClamped4 = exe::Math_InterpolateClamped(singleton4->field_2A8, local.field_0, singleton3->field_2AC, 1.0f, result2);
    local.field_0 = callVirtualFloat(pointer<void>(at<s32>(pointer<u8>(self->field_4), 4)), 14);
    auto* singleton5 = exe::GameTuning_GetSingleton(0);
    const double value26 = !(1.0 > local.field_0) ? local.field_0 : 1.0;
    const double value_2AC = singleton5->field_2AC;
    local.field_0 = float(value26);
    const s32 value_411 = self->field_4;
    const s32 value_87 = pointer<EntityPose>(value_411)->field_8;
    local.field_0 = float(value_2AC / local.field_0);
    const double value27 = !(local.field_0 > 1.0) ? local.field_0 : 1.0;
    auto* pilotPlan_18 = pointer<EntityPose>(value_411)->pilotPlan_18.get();
    const double value28 = pointer<EntityPose>(value_87)->field_1B0 * 0.6000000238418579;
    local.field_0 = float(value27);
    const double value29 = float(value28 * local.field_0 * interpolateClamped4);
    pilotPlan_18->field_284 = exe::Math_InterpolateClamped(float(-value29), -1.0f, value29, 1.0f, subtractWrappedAngle2);
    pilotPlan_18->field_288 = 1;
    pilotPlan_18->field_2D4 = 0;
    if (!exe::Plane_ActuatorCAtOne(value_42)) {
        exe::Plane_ActuatorCExtend(value_42);
    }
    else if (u8(value12 >> 16) != 0) {
        self->field_1C = float(double(self->field_1C) + x1);
        exe::Plane_FlightStateFiveToFour(value_42);
        const s32 value30 = u8(value12 >> 8);
        double value31{};
        if (u8(value30) == 0) {
            if (!callVirtual<bool>(pointer<void>(value_42), 23, {16}) && !callVirtual<bool>(pointer<void>(value_42), 23, {22})) {
                value31 = 0.8999999761581421;
            }
            else {
                value31 = 1.0;
            }
        }
        else {
            value31 = float(1.2000000476837158 - exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(bitsOf(local.field_8)), 4)), 124)), 4120)) * 0.05000000074505806);
            if (0.800000011920929 > value31) value31 = 0.800000011920929;
        }
        double value32{};
        if (!exe::Unit_CanDropOrdnance(value_42, 0)) {
            value32 = 0.25;
        }
        else {
            value32 = 0.1599999964237213;
        }
        const double value_B18 = pointer<EntityPose>(value_42)->field_B18;
        local.field_8 = float(value32);
        local.field_8 = float((1.399999976158142 - value_B18) * local.field_8);
        const double value33 = !(0.0 > local.field_8) ? local.field_8 : 0.0;
        local.field_8 = float(value33);
        double value_88 = float(local.field_8 + value31);
        local.field_8 = exe::Math_InterpolateClamped(0, 0, 5.0f, 1.0f, self->field_1C);
        if (local.field_8 > value_88) value_88 = local.field_8;
        if (1.0 > value_88) {
            double value34{};
            if (u8(value30) == 0) {
                value34 = 400.0 - callVirtualFloat(pointer<void>(value_42), 14) * 8.0;
            }
            else {
                value34 = 40.0;
            }
            if (value34 > value) value_88 = 1.0;
        }
        if (0.4000000059604645 > value_88) {
            value_88 = 0.4000000059604645;
        }
        else if (value_88 > 1.0) value_88 = 1.0;
        PilotPlan* pilotPlan11 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
        pilotPlan11->field_278 = float(value_88);
        pilotPlan11->field_27C = 1;
        pilotPlan11->field_2A8 = float(0.0);
        pilotPlan11->field_2AC = 1;
        pilotPlan11->field_2D8 = 0;
        return addressOf(pilotPlan11);
    }
    if (value12 >> 24 != 0u) {
        PilotPlan* pilotPlan12 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
        pilotPlan12->field_278 = float(0.009999999776482582);
        pilotPlan12->field_27C = 1;
        pilotPlan12->field_2A8 = float(1.0);
        pilotPlan12->field_2AC = 1;
        pilotPlan12->field_2D8 = 0;
        return addressOf(pilotPlan12);
    }
    double interpolateClamped5{};
    if (u8(value12 >> 8) == 0) {
        auto* singleton6 = exe::GameTuning_GetSingleton(0);
        auto* singleton7 = exe::GameTuning_GetSingleton(0);
        const double interpolateClamped6 = exe::Math_InterpolateClamped(0x3e32b8c3, singleton7->field_184, 0x3edf66f3, float(singleton6->field_2A8 * 0.6000000238418579), value22);
        interpolateClamped5 = float(exe::Math_InterpolateClamped(s32(floatBits(0.5235988f)), 1.0f, 0x3fb2b8c3, s32(floatBits(0.2f)), value22) * interpolateClamped6);
        if (0.8333333730697632 > interpolateClamped5) interpolateClamped5 = 0.8333333730697632;
    }
    else {
        interpolateClamped5 = exe::Math_InterpolateClamped(s32(floatBits(0.08726647f)), s32(floatBits(2.777778f)), 0x3f860a92, s32(floatBits(0.5555556f)), value22);
    }
    PilotPlan* pilotPlan13 = pointer<PilotPlan>(at<s32>(pointer<u8>(self->field_4), 24));
    pilotPlan13->field_2B4 = float(interpolateClamped5);
    pilotPlan13->field_2B0 = 0;
    pilotPlan13->field_2D8 = 1;
    return addressOf(pilotPlan13);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::TakeoffStateTakeoff_Step), "auto_mixed", "TakeoffStateTakeoff_Step", GAME_MEMBER(TakeoffStateTakeoff_Step)},
};
const bool installed = install(rows);
}  // namespace
}
