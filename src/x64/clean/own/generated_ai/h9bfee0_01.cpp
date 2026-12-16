// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9bfee0_calls.h"

namespace game::h9bfee0 {
namespace {
// 9BFEE0
// to polish: block left with break, long
void BotStateFollow_SteerGeometry(BotStateFollow* self) {
    Math math{};
    Math math2{};
    Circle2D circle2D{};
    float local{};
    Math math3{};
    Object_5 local2{};
    Vector2f vector2f{};
    Vector3f vector3f{};
    struct { Vector3f part; u8 rest[4]; } vector3f2_{};
    Vector3f& vector3f2 = vector3f2_.part;
    Vector3f vector3f3{};
    do {
        if (self->field_85 == 0) {
            auto* entityPose_4 = self->field_4->entityPose_4.get();
            const s32 worldValid = entityPose_4->worldValid;
            vector3f2.field_0 = self->field_30.field_0;
            vector3f2.field_4 = self->field_30.field_8;
            if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
            local2.field_0 = entityPose_4->field_FC;
            local2.field_4 = entityPose_4->field_104;
            vector3f3.field_0 = float(local2.field_0 - vector3f2.field_0);
            vector3f3.field_4 = float(local2.field_4 - vector3f2.field_4);
            const double value_4 = vector3f3.field_4;
            const double value_0 = vector3f3.field_0;
            math3.field_0 = float(value_4 * value_4 + value_0 * value_0);
            const double value_02 = math3.field_0;
            if (value_02 > 1e-10) {
                math3.field_0 = float(std::sqrt(value_02));
                circle2D.field_0 = math3.field_0;
            }
            else {
                circle2D.field_0 = float(0.0);
            }
            local = callVirtualFloat(self->entityPose_2C.get(), 20);
            auto* child_6C = self->field_6C.get();
            const s32 value_44 = child_6C->field_44;
            const double interpolateClamped = exe::Math_InterpolateClamped(value_44, child_6C->field_3C, child_6C->field_48, child_6C->field_40, circle2D.field_0);
            auto* entityPose_2C = self->entityPose_2C.get();
            math3.field_0 = float(interpolateClamped);
            const double leaderTurnRate = exe::PlaneFlightController_LeaderTurnRate(&entityPose_2C->field_AB0);
            math3.field_0 = float(leaderTurnRate * math3.field_0);
            local = exe::Math_SubtractWrappedAngle(local, math3.field_0);
            math3.field_0 = float(std::atan2(double(vector3f3.field_4), double(vector3f3.field_0)));
            math3.field_0 = float(1.5707963705062866 - math3.field_0);
            double value_03 = math3.field_0;
            if (0.0 > value_03) {
                math3.field_0 = float(value_03 + 6.2831854820251465);
                value_03 = math3.field_0;
            }
            bool leave = false;
            s32 value{};
            double value2{};
            double value3{};
            u32 value4{};
            double subtractWrappedAngle{};
            do {
                const double subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(value_03, local);
                math3.field_0 = float(std::sin(subtractWrappedAngle2));
                local2.field_0 = float(math3.field_0 * circle2D.field_0);
                math3.field_0 = float(std::cos(subtractWrappedAngle2));
                auto* entityPose_42 = self->field_4->entityPose_4.get();
                local2.field_4 = float(math3.field_0 * circle2D.field_0);
                const double result = callVirtualFloat(entityPose_42, 20);
                subtractWrappedAngle = exe::Math_SubtractWrappedAngle(result, local);
                if (local2.field_0 >= 0.0) {
                    if (subtractWrappedAngle >= 0.0) {
                        value2 = 1.5707963705062866;
                        value3 = subtractWrappedAngle;
                        value4 = 0u;
                        break;
                    }
                    if (subtractWrappedAngle >= -1.5707963705062866) {
                        value = 1;
                        value4 = 0u;
                        leave = true;
                        break;
                    }
                    value4 = 0u;
                }
                else {
                    if (!(subtractWrappedAngle >= 0.0)) {
                        value2 = subtractWrappedAngle;
                        value3 = -1.5707963705062866;
                        value4 = 0x1000000u;
                        break;
                    }
                    if (1.5707963705062866 >= subtractWrappedAngle) {
                        value = 1;
                        value4 = 0x1000000u;
                        leave = true;
                        break;
                    }
                    value4 = 0x1000000u;
                }
                value = 3;
                leave = true;
                break;
            } while (false);
            if (!leave) value = value2 >= value3 ? 2 : 4;
            auto* result2 = callVirtual<Vec3*>(self->entityPose_2C.get(), 13, {&vector3f2});
            vector3f3.field_0 = result2->x;
            vector3f3.field_4 = result2->z;
            const double value_04 = vector3f3.field_0;
            const double value_42 = vector3f3.field_4;
            math3.field_0 = float(value_04 * value_04 + value_42 * value_42);
            const double value_05 = math3.field_0;
            if (value_05 > 1e-10) {
                math3.field_0 = float(std::sqrt(value_05));
                circle2D.field_0 = math3.field_0;
            }
            else {
                circle2D.field_0 = float(0.0);
            }
            auto* child_4 = self->field_4.get();
            auto* entityPose_43 = child_4->entityPose_4.get();
            const double value_270 = child_4->field_8->field_270;
            double value_C{};
            if (!callVirtual<bool>(entityPose_43, 23, {16}) && !callVirtual<bool>(entityPose_43, 23, {22})) {
                value_C = self->field_6C->field_C;
            }
            else {
                value_C = self->field_6C->field_10;
            }
            bool leave2 = false;
            bool leave3 = false;
            bool leave4 = false;
            u32 global_E0E2FA{};
            double value_06{};
            float value5{};
            s32 value6{};
            do {
                const float value7 = value_C * value_270;
                value5 = self->field_4->field_8->field_18C / value7;
                const float value8 = 1.0 / value7;
                if (u8(value) != 1) {
                    if (u8(value) == 2) {
                        value6 = value4 >> 24;
                        if (u8(value6) == 0) {
                            math2.field_0 = float(subtractWrappedAngle);
                            math.field_4 = float(value8 * subtractWrappedAngle + value8 * 3.1415927410125732);
                            math3.field_0 = float(std::cos(double(math2.field_0)));
                            const double value9 = value5 + value5;
                            at<double>(&vector3f3, 0) = value9;
                            vector3f.field_0 = float(value5 * (1.0 - math3.field_0) - value9);
                            math3.field_0 = float(std::sin(double(math2.field_0)));
                        }
                        else {
                            math2.field_0 = float(-subtractWrappedAngle);
                            math.field_4 = float(math2.field_0 * value8 + value8 * 3.1415927410125732);
                            math3.field_0 = float(std::cos(double(math2.field_0)));
                            const double value10 = value5 + value5;
                            at<double>(&vector3f3, 0) = value10;
                            vector3f.field_0 = float(value10 - value5 * (1.0 - math3.field_0));
                            math3.field_0 = float(std::sin(double(math2.field_0)));
                        }
                        do {
                            vector3f.field_4 = float(math3.field_0 * value5 + at<double>(&vector3f3, 0));
                            math3.field_0 = float(vector3f.field_0 + local2.field_0);
                            const double value_07 = math3.field_0;
                            if (u8(value6) == 0) {
                                if (!(0.0 > value_07)) break;
                                math3.field_0 = float(-0.0 - value_07);
                            }
                            else {
                                if (!(value_07 > 0.0)) break;
                                math3.field_0 = float(value_07);
                            }
                            math3.field_0 = float(math3.field_0 * 0.5);
                            math3.field_0 = float(math3.field_0 / value5);
                            math2.field_0 = exe::Geometry_AsinClamped(math3.field_0);
                            vector3f.field_0 = float(-0.0 - local2.field_0);
                            math3.field_0 = float(std::cos(double(math2.field_0)));
                            vector3f.field_4 = float(vector3f.field_4 - (1.0 - math3.field_0) * at<double>(&vector3f3, 0));
                            const double value_08 = math2.field_0;
                            math.field_4 = float(math.field_4 - (value_08 + value_08) * value8);
                        } while (false);
                        math3.field_0 = float(vector3f.field_4 - math.field_4 * circle2D.field_0);
                        vector3f.field_4 = float(math3.field_0 + local2.field_4);
                        if (!(0.0 > vector3f.field_4)) {
                            if (u8(value6) == 0) {
                                math2.field_0 = float(1.5707963705062866 - subtractWrappedAngle);
                                math3.field_0 = float(math2.field_0 * value8 + value8 * 4.71238899230957);
                                math.field_0 = float(std::sin(double(math2.field_0)));
                                math.field_0 = float(std::cos(double(math2.field_0)));
                            }
                            else {
                                math2.field_0 = float(subtractWrappedAngle + 1.5707963705062866);
                                math3.field_0 = float(math2.field_0 * value8 + value8 * 4.71238899230957);
                                math.field_0 = float(std::sin(double(math2.field_0)));
                                math.field_0 = float(std::cos(double(math2.field_0)));
                            }
                            vector3f3.field_4 = float((1.0 - math.field_0) * value5 - value5);
                            math2.field_0 = float(vector3f3.field_4 - math3.field_0 * circle2D.field_0);
                            math2.field_0 = float(math2.field_0 + local2.field_4);
                            if (!(-math2.field_0 > vector3f.field_4)) {
                                value_06 = math3.field_0;
                                break;
                            }
                        }
                        math2.field_0 = math.field_4;
                        if (0.0 > vector3f.field_4) {
                            leave3 = true;
                            break;
                        }
                        math3.field_0 = float(vector3f.field_0 + local2.field_0);
                        const double provisional = exe::Math_AbsFloatByRef_Provisional(&math3);
                        if (provisional > vector3f.field_4 * 0.05000000074505806) {
                            leave3 = true;
                            break;
                        }
                        global_E0E2FA = g_E0E2FA;
                        leave2 = true;
                        break;
                    }
                    value6 = value4 >> 24;
                    double value11{};
                    if (u8(value) == 4) {
                        if (u8(value6) == 0) {
                            math2.field_0 = float(subtractWrappedAngle - 1.5707963705062866);
                            math.field_4 = float((math2.field_0 + 4.71238899230957) * value8);
                            math3.field_0 = float(std::sin(double(math2.field_0)));
                            vector3f2.field_0 = float((math3.field_0 - 1.0) * value5);
                            math3.field_0 = float(std::cos(double(math2.field_0)));
                        }
                        else {
                            math2.field_0 = float(-(subtractWrappedAngle + 1.5707963705062866));
                            math.field_4 = float((math2.field_0 + 4.71238899230957) * value8);
                            math3.field_0 = float(std::sin(double(math2.field_0)));
                            vector3f2.field_0 = float((1.0 - math3.field_0) * value5);
                            math3.field_0 = float(std::cos(double(math2.field_0)));
                        }
                        do {
                            vector3f2.field_4 = float((3.0 - (1.0 - math3.field_0)) * value5);
                            math2.field_0 = float(vector3f2.field_0 + local2.field_0);
                            if (u8(value6) == 0) {
                                if (!(0.0 > math2.field_0)) break;
                            }
                            else if (!(math2.field_0 > 0.0)) break;
                            math2.field_0 = float(exe::Math_AbsFloatByRef_Provisional(&math2) * 0.5);
                            math3.field_0 = float(math2.field_0 / value5);
                            math2.field_0 = exe::Geometry_AsinClamped(math3.field_0);
                            math3.field_0 = float(std::cos(double(math2.field_0)));
                            vector3f2.field_4 = float(vector3f2.field_4 - value5 * 2.0 * (1.0 - math3.field_0));
                            math.field_4 = float(math.field_4 - 2.0 * math2.field_0 * value8);
                        } while (false);
                        math3.field_0 = float(vector3f2.field_4 - math.field_4 * circle2D.field_0);
                        vector3f2.field_4 = float(math3.field_0 + local2.field_4);
                        if (u8(value6) == 0) {
                            math2.field_0 = float(3.1415927410125732 - subtractWrappedAngle);
                            const double value12 = 3.1415927410125732 * value8;
                            at<double>(&vector3f, 0) = value12;
                            math3.field_0 = float(value8 * math2.field_0 + value12);
                            math.field_0 = float(std::cos(double(math2.field_0)));
                            math.field_0 = float(std::sin(double(math2.field_0)));
                        }
                        else {
                            math2.field_0 = float(subtractWrappedAngle + 3.1415927410125732);
                            const double value13 = 3.1415927410125732 * value8;
                            at<double>(&vector3f, 0) = value13;
                            math3.field_0 = float(value8 * math2.field_0 + value13);
                            math.field_0 = float(std::cos(double(math2.field_0)));
                            math.field_0 = float(std::sin(double(math2.field_0)));
                        }
                        const double value_43 = vector3f2.field_4;
                        vector3f3.field_4 = float(-value5 * math.field_0);
                        math2.field_0 = float(vector3f3.field_4 - math3.field_0 * circle2D.field_0);
                        vector3f3.field_4 = float(math2.field_0 + local2.field_4);
                        if (value_43 > 0.0) {
                            math2.field_0 = float(value_43);
                        }
                        else {
                            math2.field_0 = float(-0.0 - value_43);
                        }
                        const double value_45 = vector3f3.field_4;
                        if (value_45 > 0.0) {
                            math.field_0 = float(value_45);
                        }
                        else {
                            math.field_0 = float(-0.0 - value_45);
                        }
                        if (math.field_0 > math2.field_0) {
                            leave4 = true;
                            break;
                        }
                        value11 = at<double>(&vector3f, 0);
                    }
                    else {
                        if (u8(value6) == 0) {
                            math2.field_0 = float(-(subtractWrappedAngle + 1.5707963705062866));
                            math3.field_0 = float((1.5707963705062866 + math2.field_0) * value8);
                            math.field_4 = float(std::cos(double(math2.field_0)));
                            math.field_4 = float(std::sin(double(math2.field_0)));
                        }
                        else {
                            math2.field_0 = float(subtractWrappedAngle - 1.5707963705062866);
                            math3.field_0 = float((1.5707963705062866 + math2.field_0) * value8);
                            math.field_4 = float(std::cos(double(math2.field_0)));
                            math.field_4 = float(std::sin(double(math2.field_0)));
                        }
                        value11 = value8 * 3.1415927410125732;
                    }
                    math2.field_0 = float(value11);
                    math2.field_0 = exe::Math_MinFloatByRef(&math3, &math2);
                    leave3 = true;
                    break;
                }
                value6 = value4 >> 24;
                double value14{};
                double value_09{};
                if (u8(value6) == 0) {
                    math2.field_0 = float(subtractWrappedAngle + 1.5707963705062866);
                    math.field_4 = float(1.5707963705062866 * value8 + math2.field_0 * value8);
                    math3.field_0 = math.field_4;
                    math.field_0 = float(std::sin(double(math2.field_0)));
                    vector2f.field_0 = float(-value5 * math.field_0);
                    math.field_0 = float(std::cos(double(math2.field_0)));
                    vector2f.field_4 = float((1.0 - math.field_0) * value5);
                    value_09 = vector2f.field_0;
                    value14 = value_09 - value5;
                }
                else {
                    math2.field_0 = float(1.5707963705062866 - subtractWrappedAngle);
                    math.field_4 = float(1.5707963705062866 * value8 + math2.field_0 * value8);
                    math3.field_0 = math.field_4;
                    math.field_0 = float(std::sin(double(math2.field_0)));
                    vector2f.field_0 = float(math.field_0 * value5);
                    math.field_0 = float(std::cos(double(math2.field_0)));
                    vector2f.field_4 = float((1.0 - math.field_0) * value5);
                    value_09 = vector2f.field_0;
                    value14 = value_09 + value5;
                }
                double value_46{};
                do {
                    vector3f.field_0 = float(value14);
                    value_46 = vector2f.field_4;
                    vector3f.field_4 = float(value_46 + value5);
                    math.field_0 = float(vector3f.field_0 + local2.field_0);
                    const double value_010 = math.field_0;
                    if (u8(value6) == 0) {
                        if (!(0.0 > value_010)) break;
                        math3.field_0 = float(-0.0 - value_010);
                    }
                    else {
                        if (!(value_010 > 0.0)) break;
                        math3.field_0 = float(value_010);
                    }
                    math.field_0 = float(math3.field_0 * 0.5);
                    math3.field_0 = float(math.field_0 / value5);
                    math.field_0 = exe::Geometry_AsinClamped(math3.field_0);
                    math.field_0 = exe::Math_MinFloatByRef(&math2, &math);
                    vector3f.field_0 = float(-0.0 - local2.field_0);
                    math3.field_0 = float(std::cos(double(math.field_0)));
                    vector3f.field_4 = float(vector3f.field_4 - value5 * 2.0 * (1.0 - math3.field_0));
                    math3.field_0 = float(math.field_4 - math.field_0 * 2.0 * value8);
                    value_46 = vector2f.field_4;
                    value_09 = vector2f.field_0;
                } while (false);
                bool leave5 = false;
                math.field_0 = float(vector3f.field_4 - math3.field_0 * circle2D.field_0);
                vector3f.field_4 = float(math.field_0 + local2.field_4);
                double value_47 = vector3f.field_4;
                if (!(0.0 > value_47)) {
                    bool leave6 = false;
                    do {
                        double value15{};
                        if (u8(value6) == 0) {
                            vector2f.field_0 = float(value_09 - value5);
                            vector2f.field_4 = float(value_46 - value5);
                            math.field_4 = float(value8 * 3.1415927410125732 + math.field_4);
                            math.field_0 = float((vector2f.field_0 + local2.field_0) * 0.5);
                            const double value_011 = math.field_0;
                            if (value_011 >= value5) break;
                            double value_012{};
                            if (0.0 > math.field_0) {
                                math.field_0 = float(value_011 + value5);
                                at<double>(&vector3f2, 0) = 2.0 * value8;
                                math.field_0 = float(math.field_0 / value5);
                                value_012 = math.field_0;
                            }
                            else {
                                math.field_0 = float(value_011 - value5);
                                at<double>(&vector3f2, 0) = 2.0 * value8;
                                math.field_0 = float(-math.field_0 / value5);
                                value_012 = math.field_0;
                            }
                            const double asinClamped = exe::Geometry_AsinClamped(value_012);
                            math2.field_0 = float(-0.0 - subtractWrappedAngle);
                            math.field_4 = float(asinClamped * at<double>(&vector3f2, 0) + math.field_4);
                            math.field_0 = float(std::cos(double(math2.field_0)));
                            vector3f3.field_0 = float((1.0 - math.field_0) * -value5);
                            math.field_0 = float(std::sin(double(math2.field_0)));
                            vector3f3.field_4 = float(math.field_0 * value5);
                            math.field_0 = float((vector3f3.field_0 + local2.field_0) * 0.5);
                            math.field_0 = float(exe::Math_AbsFloatByRef_Provisional(&math) / value5);
                            const double asinClamped2 = exe::Geometry_AsinClamped(math.field_0);
                            math2.field_0 = float(math2.field_0 * value8 + value8 * 6.2831854820251465);
                            value15 = asinClamped2 * at<double>(&vector3f2, 0) + math2.field_0;
                        }
                        else {
                            vector2f.field_0 = float(value_09 + value5);
                            vector2f.field_4 = float(value_46 - value5);
                            math.field_4 = float(value8 * 3.1415927410125732 + math.field_4);
                            math.field_0 = float((vector2f.field_0 + local2.field_0) * 0.5);
                            const double value_013 = math.field_0;
                            if (-value5 >= value_013) break;
                            double value_014{};
                            if (0.0 > math.field_0) {
                                math.field_0 = float(value_013 + value5);
                                at<double>(&vector3f2, 0) = 2.0 * value8;
                                math.field_0 = float(math.field_0 / value5);
                                value_014 = math.field_0;
                            }
                            else {
                                math.field_0 = float(value_013 - value5);
                                at<double>(&vector3f2, 0) = 2.0 * value8;
                                math.field_0 = float(-math.field_0 / value5);
                                value_014 = math.field_0;
                            }
                            const double asinClamped3 = exe::Geometry_AsinClamped(value_014);
                            math2.field_0 = float(subtractWrappedAngle);
                            math.field_4 = float(asinClamped3 * at<double>(&vector3f2, 0) + math.field_4);
                            math.field_0 = float(std::cos(double(math2.field_0)));
                            vector3f3.field_0 = float((1.0 - math.field_0) * value5);
                            math.field_0 = float(std::sin(double(math2.field_0)));
                            vector3f3.field_4 = float(math.field_0 * value5);
                            math.field_0 = float((vector3f3.field_0 + local2.field_0) * 0.5);
                            math2.field_0 = float(exe::Math_AbsFloatByRef_Provisional(&math) / value5);
                            const double asinClamped4 = exe::Geometry_AsinClamped(math2.field_0);
                            math2.field_0 = float(value8 * subtractWrappedAngle + value8 * 6.2831854820251465);
                            value15 = asinClamped4 * at<double>(&vector3f2, 0) + math2.field_0;
                        }
                        math2.field_0 = float(value15);
                        const double value_015 = math2.field_0;
                        if (!(value_015 > math.field_4)) {
                            value_47 = vector3f.field_4;
                            math.field_4 = float(vector3f3.field_4 - value_015 * circle2D.field_0);
                            math.field_4 = float(math.field_4 + local2.field_4);
                            if (-math.field_4 > value_47) {
                                leave6 = true;
                                break;
                            }
                            value_06 = math2.field_0;
                            leave5 = true;
                            break;
                        }
                        value_47 = vector3f.field_4;
                    } while (false);
                    if (!leave5 && !leave6) {
                        math2.field_0 = float(vector2f.field_4 - math.field_4 * circle2D.field_0);
                        math2.field_0 = float(math2.field_0 + local2.field_4);
                        if (!(-math2.field_0 > value_47)) leave4 = true;
                    }
                }
                if (leave5) break;
                if (leave4) break;
                math2.field_0 = math3.field_0;
                if (0.0 > vector3f.field_4) {
                    leave3 = true;
                    break;
                }
                math3.field_0 = float(vector3f.field_0 + local2.field_0);
                if (math3.field_0 > 0.0) {
                    math3.field_0 = math3.field_0;
                }
                else {
                    math3.field_0 = float(-0.0 - math3.field_0);
                }
                if (math3.field_0 > value_47 * 0.05000000074505806) {
                    leave3 = true;
                    break;
                }
                global_E0E2FA = g_E0E2FA;
                leave2 = true;
                break;
            } while (false);
            if (!leave4 && !leave3 && !leave2) {
                math2.field_0 = float(value_06);
                if (u8(value6) == 0) {
                    global_E0E2FA = g_E0E2FB;
                    leave2 = true;
                }
                else {
                    global_E0E2FA = g_E0E2F9;
                    leave2 = true;
                }
            }
            if (!leave3 && !leave2) {
                math2.field_0 = math.field_4;
                if (u8(value6) == 0) {
                    global_E0E2FA = g_E0E2F9;
                    leave2 = true;
                }
                else {
                    global_E0E2FA = g_E0E2FB;
                    leave2 = true;
                }
            }
            if (!leave2) {
                u32 global_E0E2F9 = g_E0E2F9;
                if (u8(value6) == 0) global_E0E2F9 = g_E0E2FB;
                global_E0E2FA = u8(global_E0E2F9) | g_E0E2F8;
            }
            const double value16 = math2.field_0 * circle2D.field_0;
            auto* entityPose_2C2 = self->entityPose_2C.get();
            self->field_5C = float(-1.0);
            const s32 worldValid2 = entityPose_2C2->worldValid;
            math2.field_0 = float(value16);
            if (worldValid2 == 0) exe::EntityPose_RefreshWorld(entityPose_2C2);
            vector3f2.field_0 = at<float>(&entityPose_2C2->world, 32);
            vector3f2.field_4 = entityPose_2C2->world.field_28;
            const double value_016 = vector3f2.field_0;
            const double value_48 = vector3f2.field_4;
            math3.field_0 = float(value_016 * value_016 + value_48 * value_48);
            const double value_017 = math3.field_0;
            if (value_017 > 1e-10) {
                math3.field_0 = float(std::sqrt(value_017));
                math3.field_0 = math3.field_0;
            }
            else {
                math3.field_0 = float(0.0);
            }
            const double value17 = !(0.009999999776482582 > math3.field_0) ? math3.field_0 : 0.009999999776482582;
            circle2D.field_0 = float(value17);
            math3.field_0 = float(1.5707963705062866 - local);
            const double value_018 = math3.field_0;
            if (0.0 > value_018) math3.field_0 = float(value_018 + 6.2831854820251465);
            local = float(std::cos(double(math3.field_0)));
            vector3f3.field_0 = local;
            math.field_4 = float(std::sin(double(math3.field_0)));
            const double value_019 = circle2D.field_0;
            auto* entityPose_2C3 = self->entityPose_2C.get();
            const s32 worldValid3 = entityPose_2C3->worldValid;
            vector3f2.field_0 = float(value_019 * vector3f3.field_0);
            vector3f2.field_4 = float(value_019 * math.field_4);
            vector3f.field_0 = vector3f2.field_0;
            vector3f.field_8 = vector3f2.field_4;
            if (worldValid3 == 0) exe::EntityPose_RefreshWorld(entityPose_2C3);
            vector3f.field_4 = entityPose_2C3->world.field_24;
            Vec3 unitWay{};
            auto* normalize = exe::Vector3f_Normalize(&unitWay, &vector3f);
            auto* entityPose_2C4 = self->entityPose_2C.get();
            const s32 worldValid4 = entityPose_2C4->worldValid;
            vector3f.field_0 = normalize->x;
            vector3f.field_4 = normalize->y;
            vector3f.field_8 = normalize->z;
            if (worldValid4 == 0) exe::EntityPose_RefreshWorld(entityPose_2C4);
            if (!(g_E0E2FA & u8(global_E0E2FA))) {
                if (g_E0E2F8 & u8(global_E0E2FA)) {
                    const double value_020 = vector3f2.field_0;
                    const double value_021 = circle2D.field_0;
                    self->field_5C = float(value5);
                    circle2D.field_0 = float(value_020 / value_021);
                    circle2D.field_4 = float(vector3f2.field_4 / value_021);
                    const double value_49 = circle2D.field_4;
                    circle2D.field_0 = float(circle2D.field_0 + value_49);
                    const double value_022 = circle2D.field_0;
                    circle2D.field_4 = float(value_022 - value_49);
                    circle2D.field_0 = float(value_022 - circle2D.field_4);
                    if (value4 >> 24 == 0u) {
                        circle2D.field_4 = float(-0.0 - circle2D.field_4);
                    }
                    else {
                        circle2D.field_0 = float(-0.0 - circle2D.field_0);
                    }
                    circle2D.field_0 = float(circle2D.field_0 * value5);
                    circle2D.field_4 = float(value5 * circle2D.field_4);
                    const double value_023 = math2.field_0;
                    vector3f3.field_0 = float(value_023 * vector3f.field_0);
                    vector3f3.field_4 = float(vector3f.field_4 * value_023);
                    vector3f3.field_8 = float(value_023 * vector3f.field_8);
                    vector3f2.field_0 = float(vector3f3.field_0 + self->field_30.field_0);
                    vector3f2.field_4 = float(self->field_30.field_4 + vector3f3.field_4);
                    vector3f2.field_8 = float(self->field_30.field_8 + vector3f3.field_8);
                    self->field_44 = vector3f2.field_0;
                    self->field_48 = vector3f2.field_4;
                    self->field_4C = vector3f2.field_8;
                    auto* child_42 = self->field_4.get();
                    circle2D.field_0 = float(circle2D.field_0 + self->field_44);
                    circle2D.field_4 = float(circle2D.field_4 + self->field_4C);
                    auto* entityPose_44 = child_42->entityPose_4.get();
                    if (entityPose_44->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_44);
                    const double value_104 = entityPose_44->field_104;
                    vector3f2.field_0 = entityPose_44->field_FC;
                    math3.field_0 = float(value_104);
                    vector3f2.field_4 = float(value_104);
                    vector2f.field_0 = float(vector3f2.field_0 - circle2D.field_0);
                    vector2f.field_4 = float(math3.field_0 - circle2D.field_4);
                    math3.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f);
                    const double value18 = !(0.009999999776482582 > math3.field_0) ? math3.field_0 : 0.009999999776482582;
                    local = float(value18);
                    const double value19 = 1.0 + value5;
                    const double local3 = local;
                    if (value19 > local3) {
                        math3.field_0 = float(value19 / local3);
                        const double value_024 = math3.field_0;
                        local2.field_0 = float(vector2f.field_0 * value_024);
                        local2.field_4 = float(value_024 * vector2f.field_4);
                        math3.field_0 = float(circle2D.field_0 + local2.field_0);
                        math3.field_4 = float(circle2D.field_4 + local2.field_4);
                        vector3f2.field_0 = math3.field_0;
                        vector3f2.field_4 = math3.field_4;
                    }
                    exe::Circle2D_TangentPointsFrom(&circle2D, &vector3f2, value5, &vector3f3, &vector3f);
                    double value_410{};
                    double value_411{};
                    if (!(g_E0E2F9 & u8(global_E0E2FA))) {
                        const double value20 = vector3f.field_0 - vector3f2.field_0;
                        self->field_60 = vector3f.field_0;
                        self->field_64 = float(0.0);
                        value_410 = vector3f.field_4;
                        local2.field_0 = float(value20);
                        value_411 = vector3f.field_4;
                    }
                    else {
                        const double value21 = vector3f3.field_0 - vector3f2.field_0;
                        self->field_60 = vector3f3.field_0;
                        self->field_64 = float(0.0);
                        value_410 = vector3f3.field_4;
                        local2.field_0 = float(value21);
                        value_411 = vector3f3.field_4;
                    }
                    const double value22 = value_411 - vector3f2.field_4;
                    self->field_68 = float(value_410);
                    local2.field_4 = float(value22);
                    vector2f.field_0 = local2.field_0;
                    vector2f.field_4 = local2.field_4;
                    const double lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
                    auto* child_6C2 = self->field_6C.get();
                    local = float(lengthWithCutoff);
                    math3.field_0 = child_6C2->field_0;
                    const double value_025 = math3.field_0;
                    if (value_025 > local) {
                        at<double>(&local2, 0) = value_025;
                        math3.field_0 = float(0.10000000149011612);
                        const double maxFloatByRef = exe::Math_MaxFloatByRef(&math3, &local);
                        math3.field_0 = float(at<double>(&local2, 0) / maxFloatByRef);
                        const double value_026 = math3.field_0;
                        vector2f.field_0 = float(vector2f.field_0 * value_026);
                        vector2f.field_4 = float(value_026 * vector2f.field_4);
                    }
                    auto* entityPose_45 = self->field_4->entityPose_4.get();
                    if (entityPose_45->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_45);
                    auto* child_43 = self->field_4.get();
                    self->field_44 = float(entityPose_45->field_FC + vector2f.field_0);
                    auto* entityPose_46 = child_43->entityPose_4.get();
                    if (entityPose_46->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_46);
                    const double value_027 = circle2D.field_0;
                    self->field_4C = float(entityPose_46->field_104 + vector2f.field_4);
                    self->field_50 = float(value_027);
                    self->field_54 = float(0.0);
                    self->field_58 = circle2D.field_4;
                    auto* entityPose_47 = self->field_4->entityPose_4.get();
                    if (entityPose_47->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_47);
                    const double value_100 = entityPose_47->field_100;
                    self->field_64 = float(value_100);
                    self->field_54 = float(value_100);
                    break;
                }
                auto* entityPose_48 = self->field_4->entityPose_4.get();
                if (entityPose_48->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_48);
                vector2f.field_0 = at<float>(&entityPose_48->world, 32);
                vector2f.field_4 = entityPose_48->world.field_28;
                math3.field_0 = exe::Vector2f_ReciprocalLength(&vector2f);
                const double value_028 = math3.field_0;
                vector3f3.field_0 = float(vector2f.field_0 * value_028);
                vector3f3.field_4 = float(value_028 * vector2f.field_4);
                const double value_412 = vector3f3.field_4;
                vector2f.field_0 = float(value_412 + vector3f3.field_0);
                const double value_029 = vector2f.field_0;
                vector2f.field_4 = float(value_029 - value_412);
                vector2f.field_0 = float(value_029 - vector2f.field_4);
                if (!(g_E0E2F9 & u8(global_E0E2FA))) {
                    vector2f.field_4 = float(-0.0 - vector2f.field_4);
                }
                else {
                    vector2f.field_0 = float(-0.0 - vector2f.field_0);
                }
                auto* entityPose_49 = self->field_4->entityPose_4.get();
                if (entityPose_49->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_49);
                const double value23 = self->field_6C->field_0 * vector2f.field_0 + entityPose_49->field_FC;
                self->field_44 = float(value23);
                auto* entityPose_410 = self->field_4->entityPose_4.get();
                if (entityPose_410->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_410);
                auto* child_6C3 = self->field_6C.get();
                self->field_4C = float(child_6C3->field_0 * vector2f.field_4 + entityPose_410->field_104);
                self->field_48 = float(vector3f.field_4 * math2.field_0 + self->field_30.field_4);
            }
            else {
                auto* entityPose_411 = self->field_4->entityPose_4.get();
                if (entityPose_411->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_411);
                vector3f3.field_0 = float(entityPose_411->field_FC - self->field_30.field_0);
                vector3f3.field_4 = float(entityPose_411->field_100 - self->field_30.field_4);
                vector3f3.field_8 = float(entityPose_411->field_104 - self->field_30.field_8);
                math3.field_0 = exe::Vector3_LengthFloatThreshold(&vector3f3);
                const double value_030 = math3.field_0;
                vector3f2.field_0 = float(value_030 * vector3f.field_0);
                vector3f2.field_4 = float(value_030 * vector3f.field_4);
                vector3f2.field_8 = float(value_030 * vector3f.field_8);
                vector2f.field_0 = float(self->field_30.field_0 + vector3f2.field_0);
                vector2f.field_4 = float(self->field_30.field_4 + vector3f2.field_4);
                vector2f.field_8 = float(self->field_30.field_8 + vector3f2.field_8);
                self->field_44 = vector2f.field_0;
                self->field_48 = vector2f.field_4;
                self->field_4C = vector2f.field_8;
                auto* entityPose_412 = self->field_4->entityPose_4.get();
                if (entityPose_412->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_412);
                vector3f2.field_0 = float(entityPose_412->field_FC - self->field_44);
                vector3f2.field_4 = float(entityPose_412->field_100 - self->field_48);
                vector3f2.field_8 = float(entityPose_412->field_104 - self->field_4C);
                vector3f3.field_0 = vector3f2.field_0;
                vector3f3.field_4 = vector3f2.field_4;
                vector3f3.field_8 = vector3f2.field_8;
                auto* normalize2 = exe::Vector3f_Normalize(&vector3f2, &vector3f3);
                vector3f3.field_0 = normalize2->x;
                vector3f3.field_4 = normalize2->y;
                vector3f3.field_8 = normalize2->z;
                vector3f2.field_0 = float(vector3f3.field_0 * 0.20000000298023224);
                vector3f2.field_4 = float(vector3f3.field_4 * 0.20000000298023224);
                vector3f2.field_8 = float(0.20000000298023224 * vector3f3.field_8);
                const double value_031 = math3.field_0;
                vector3f3.field_0 = float(value_031 * vector3f2.field_0);
                vector3f3.field_4 = float(value_031 * vector3f2.field_4);
                vector3f3.field_8 = float(value_031 * vector3f2.field_8);
                self->field_44 = float(self->field_44 + vector3f3.field_0);
                self->field_48 = float(vector3f3.field_4 + self->field_48);
                self->field_4C = float(self->field_4C + vector3f3.field_8);
                auto* child_6C4 = self->field_6C.get();
                math3.field_0 = child_6C4->field_0;
                const double value_032 = math3.field_0;
                vector3f3.field_0 = float(value_032 * vector3f.field_0);
                vector3f3.field_4 = float(vector3f.field_4 * value_032);
                vector3f3.field_8 = float(value_032 * vector3f.field_8);
                self->field_44 = float(self->field_44 + vector3f3.field_0);
                self->field_48 = float(self->field_48 + vector3f3.field_4);
                self->field_4C = float(self->field_4C + vector3f3.field_8);
            }
            self->field_60 = self->field_44;
            self->field_64 = self->field_48;
            self->field_68 = self->field_4C;
        }
        else {
            auto* entityPose_413 = self->field_4->entityPose_4.get();
            if (entityPose_413->clearedOnRefresh == 0) {
                exe::EntityPose_RefreshWorld(entityPose_413);
                entityPose_413->clearedOnRefresh = 1;
                exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_413->field_110, &entityPose_413->world);
            }
            auto* vector3f4 = &self->field_30;
            exe::Vector3f_TransformAffinePoint(vector3f4, &vector3f3, &entityPose_413->field_110);
            auto* entityPose_414 = self->field_4->entityPose_4.get();
            if (entityPose_414->clearedOnRefresh == 0) {
                exe::EntityPose_RefreshWorld(entityPose_414);
                entityPose_414->clearedOnRefresh = 1;
                exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_414->field_110, &entityPose_414->world);
            }
            auto* entityPose_2C5 = self->entityPose_2C.get();
            if (entityPose_2C5->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2C5);
            auto* result3 = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f2, advance(&entityPose_2C5->world, 32), &entityPose_414->field_110, 0);
            auto* child_6C5 = self->field_6C.get();
            math3.field_0 = float((child_6C5->field_0 - vector3f3.field_8) / result3->field_8);
            self->field_44 = vector3f4->field_0;
            self->field_48 = vector3f4->field_4;
            self->field_4C = vector3f4->field_8;
            auto* entityPose_2C6 = self->entityPose_2C.get();
            if (entityPose_2C6->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2C6);
            auto* object = &entityPose_2C6->world;
            const double value_033 = math3.field_0;
            vector3f3.field_0 = float(at<float>(&entityPose_2C6->world, 32) * value_033);
            vector3f3.field_4 = float(object->field_24 * value_033);
            vector3f3.field_8 = float(value_033 * object->field_28);
            self->field_44 = float(vector3f3.field_0 + self->field_44);
            self->field_48 = float(self->field_48 + vector3f3.field_4);
            self->field_4C = float(vector3f3.field_8 + self->field_4C);
        }
    } while (false);
    auto* entityPose_2C7 = self->entityPose_2C.get();
    if (entityPose_2C7->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2C7);
    local = float(self->field_6C->field_4 + entityPose_2C7->field_100);
    math3.field_0 = self->field_88;
    const double value24 = !(local > math3.field_0) ? local : math3.field_0;
    auto* entityPose_2C8 = self->entityPose_2C.get();
    const s32 worldValid5 = entityPose_2C8->worldValid;
    math3.field_0 = float(value24);
    if (worldValid5 == 0) exe::EntityPose_RefreshWorld(entityPose_2C8);
    local = float(entityPose_2C8->field_100 - 120.0);
    const double value25 = !(local > math3.field_0) ? math3.field_0 : local;
    auto* entityPose_2C9 = self->entityPose_2C.get();
    const s32 worldValid6 = entityPose_2C9->worldValid;
    math3.field_0 = float(value25);
    if (worldValid6 == 0) exe::EntityPose_RefreshWorld(entityPose_2C9);
    local = float(entityPose_2C9->field_100 + 120.0);
    auto* singleton = exe::GameTuning_GetSingleton(0);
    circle2D.field_0 = singleton->field_210;
    const double value26 = !(circle2D.field_0 > local) ? circle2D.field_0 : local;
    const double value_413 = self->field_30.field_4;
    local = float(value26);
    circle2D.field_0 = float(value_413);
    const double value_034 = circle2D.field_0;
    const double value_035 = math3.field_0;
    const double local4 = local;
    const double value27 = !(value_035 > value_034) ? (!(value_034 > local4) ? circle2D.field_0 : value26) : math3.field_0;
    self->field_30.field_4 = float(value27);
    local = self->field_48;
    const double local5 = local;
    if (value_035 > local5) {
        self->field_48 = math3.field_0;
        return;
    }
    if (!(local5 > local4)) {
        self->field_48 = local;
        return;
    }
    self->field_48 = float(value26);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateFollow_SteerGeometry), "auto_ai", "BotStateFollow_SteerGeometry", GAME_MEMBER(BotStateFollow_SteerGeometry)},
};
const bool installed = install(rows);
}  // namespace
}
