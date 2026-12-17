// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9ed6b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9ed6b0 {
namespace {
// 9ED6B0
// to polish: block left with break, long
u8 ShipAi_ControlsStep(ShipAi* self, float x1) {
    auto* unit_3FC = self->unit_3FC.get();
    exe::UnitAiOrderSlot_Step(s32(addressOf(unit_3FC)) - unit_3FC->field_B40 * 84 + 2796, x1);
    const double value_300 = self->field_300;
    self->field_344 = float(1.0);
    self->field_358 = 0;
    self->field_328 = float(0.0);
    self->field_A90 = 0;
    Math math3{};
    math3.field_0 = float(value_300);
    if (value_300 >= 0.0) self->field_300 = float(math3.field_0 - x1);
    if (self->field_39C.field_9 != 0) {
        const bool isFormationFollower = exe::Unit_IsFormationFollower(self->unit_3FC);
        if (!isFormationFollower) self->field_39C.field_9 = isFormationFollower;
    }
    const double value_368 = self->field_368;
    self->field_340 = self->field_3C8.field_0;
    self->field_2FD = 0;
    self->field_2FE = 0;
    self->field_330 = float(0.0);
    self->field_36C = 0;
    self->field_304 = 0;
    self->field_338 = 0;
    math3.field_0 = float(value_368);
    if (value_368 >= 0.0) self->field_368 = float(math3.field_0 - x1);
    const double value_360 = self->field_360;
    math3.field_0 = float(value_360);
    if (value_360 >= 0.0) self->field_360 = float(math3.field_0 - x1);
    const s32 value_1C4 = self->field_1C4;
    const bool yes = value_1C4 == 3;
    Math math7{};
    math7.field_B = yes;
    Math math5{};
    if (value_1C4 != 2) {
        bool leave = false;
        bool leave2 = false;
        do {
            if (self->field_1C8 == 0) {
                const double value_1D0 = self->field_1D0;
                math3.field_0 = float(value_1D0);
                math3.field_0 = floatOf(bitsOf(math3.field_0) & 0x7FFFFFFFu);
                if (!(math3.field_0 > 0.05000000074505806)) {
                    if (self->field_35C != 0) {
                        self->field_35C = 0;
                        self->field_374 = float(-1.0);
                        self->field_384 = float(0.0);
                        self->field_360 = float(0.0);
                    }
                    self->field_1D0 = float(0.0);
                    leave = true;
                    break;
                }
                if (value_1D0 > 0.0) {
                    self->field_1CC = 1;
                    break;
                }
                self->field_1CC = 2;
            }
            else {
                const s32 value_1CC = self->field_1CC;
                if (value_1CC == 1) break;
                if (value_1CC != 2) {
                    leave = true;
                    break;
                }
            }
            if (self->field_35C == 2) {
                leave = true;
                break;
            }
            self->field_35C = 2;
            leave2 = true;
            break;
        } while (false);
        if (!leave && !leave2) {
            if (self->field_35C == 1) {
                leave = true;
            }
            else {
                self->field_35C = 1;
            }
        }
        if (!leave) {
            self->field_360 = float(1.0);
            self->field_384 = float(0.0);
            self->field_374 = float(-1.0);
        }
        double value_0{};
        if (self->field_35C == 0) {
            math3.field_0 = exe::UnitController_GetBodyAxisSpeed(self->unit_3FC->unitController_1018);
            auto* unit_3FC2 = self->unit_3FC.get();
            const double value_02 = math3.field_0;
            const double value_03 = unit_3FC2->length.field_0;
            const double value = value_02 * value_02 / unit_3FC2->unitClass->field_508 * 0.5 + value_03;
            math3.field_0 = float(value);
            value_0 = math3.field_0;
            self->field_32C = float(value_0);
        }
        else {
            const double value_18 = self->field_3C8.field_18;
            math3.field_0 = float(value_18);
            value_0 = math3.field_0 + 2000.0;
            self->field_32C = float(value_18);
        }
        self->field_330 = float(value_0);
        double addWrappedAngle{};
        if (self->field_1C4 == 0) {
            math3.field_0 = callVirtualFloat(self->unit_3FC.get(), 20);
            const double value_04 = math3.field_0;
            self->field_324 = float(value_04);
            if (2.0 > self->field_354) self->field_354 = float(2.0);
            if (self->field_35C == 2) self->field_324 = exe::Math_AddWrappedAngle(value_04, 0x40490fdb);
            auto* unit_3FC3 = self->unit_3FC.get();
            math5.field_0 = self->field_324;
            math3.field_0 = exe::UnitInstance_GetCurrentCommandYawRate(unit_3FC3);
            const s32 value_05 = bitsOf(math3.field_0);
            const s32 value_06 = bitsOf(math5.field_0);
            if (self->field_364 == 0) {
                addWrappedAngle = exe::Math_AddWrappedAngle(value_06, value_05);
            }
            else {
                addWrappedAngle = exe::Math_SubtractWrappedAngle(value_06, value_05);
            }
        }
        else {
            addWrappedAngle = self->field_1D8;
        }
        self->field_324 = float(addWrappedAngle);
    }
    if (self->field_3F5 != 0) {
        if (1.0 > self->field_354) self->field_354 = float(1.0);
        return 1;
    }
    const s32 value_9 = self->field_39C.field_9;
    math5.field_B = 0;
    Math math{};
    Math math2{};
    Math math4{};
    Math math6{};
    Math math8{};
    Vector2f vector2f{};
    if (value_9 != 0 && self->field_39C.field_A == 0) {
        do {
            auto* unit_3FC4 = self->unit_3FC.get();
            math3.field_0 = self->field_3C4;
            const double value_07 = math3.field_0;
            const double value2 = value_07 / unit_3FC4->unitClass->field_508;
            math5.field_0 = self->field_38C;
            math3.field_0 = float(value_07 * value2 * 0.5);
            math.field_0 = self->field_1DC;
            math.field_4 = self->field_1E0;
            math5.field_4 = self->field_390;
            math4.field_0 = float(math.field_0 - self->field_184.field_0);
            math4.field_4 = float(math.field_4 - self->field_184.field_4);
            const double value_4 = math4.field_4;
            const double value_42 = math5.field_4;
            const double value_08 = math4.field_0;
            const double value_09 = math5.field_0;
            math6.field_0 = float(value_08 * value_09 + value_4 * value_42);
            part<float>(vector2f.field_0, 0) = float(-value_42);
            math7.field_14 = float(value_08 * part<float>(vector2f.field_0, 0) + value_09 * value_4);
            const double result = callVirtualFloat(unit_3FC4, 20);
            math7.field_C = exe::Math_SubtractWrappedAngle(self->field_394, result);
            math5.field_0 = math7.field_C;
            const s32 value_8 = self->field_39C.field_8;
            math5.field_C = floatOf(bitsOf(math5.field_0) & 0x7FFFFFFFu);
            if (value_8 == 0) {
                if (self->field_35C == 2 || !(0.0 > self->field_360)) break;
                self->field_35C = 2;
            }
            else {
                if (self->field_35C == 1 || !(0.0 > self->field_360)) break;
                self->field_35C = 1;
            }
            self->field_384 = float(0.0);
            self->field_360 = float(1.0);
            self->field_374 = float(-1.0);
        } while (false);
        const double value3 = self->field_398 / self->field_3C4;
        math5.field_0 = float(1.0);
        math8.field_0 = float(-1.0);
        math7.field_0 = float(value3);
        math2.field_0 = exe::Math_ClampFloatByRef(&math7, &math8, &math5);
        const double value_010 = math2.field_0;
        if (value_010 > 0.10000000149011612) {
            math2.field_0 = float((value_010 - 0.10000000149011612) / 0.8999999761581421);
        }
        else if (-0.10000000149011612 > value_010) {
            math2.field_0 = float((0.10000000149011612 + value_010) / 0.8999999761581421);
        }
        else {
            math2.field_0 = float(0.0);
        }
        double value_C{};
        Unit* unit_3FC5{};
        double value_C2{};
        do {
            unit_3FC5 = self->unit_3FC.get();
            const double value4 = math2.field_0 * math3.field_0;
            math5.field_0 = float(120.0);
            math7.field_0 = float(value4 + value4 + math6.field_0);
            const double maxFloatByRef = exe::Math_MaxFloatByRef(&math5, &unit_3FC5->length);
            const s32 value_35C = self->field_35C;
            math2.field_0 = float(maxFloatByRef);
            const s32 value_389 = self->field_389;
            double value_011{};
            if (value_35C == 2) {
                const double value5 = u8(value_389) == 0 ? -0.0 - math2.field_0 : math2.field_0;
                math5.field_0 = float(value5);
                math5.field_0 = float(math5.field_0 + math7.field_0);
                if (!(math5.field_0 > 0.0)) {
                    const double value6 = u8(value_389) == 0 ? 100.0 : 80.0;
                    value_C = math5.field_C;
                    math5.field_0 = float(value6);
                    value_C2 = math5.field_0 * 3.1415927410125732 / 180.0;
                    break;
                }
                if (u8(value_389) == 0) {
                    value_C2 = math5.field_C;
                    math5.field_0 = float(80.0);
                    value_011 = math5.field_0;
                }
                else {
                    value_C2 = math5.field_C;
                    math5.field_0 = float(100.0);
                    value_011 = math5.field_0;
                }
            }
            else {
                const double value7 = u8(value_389) == 0 ? math2.field_0 : -0.0 - math2.field_0;
                math5.field_0 = float(value7);
                math5.field_0 = float(math5.field_0 + math7.field_0);
                if (math5.field_0 > 0.0) {
                    const double value8 = u8(value_389) == 0 ? 100.0 : 80.0;
                    value_C = math5.field_C;
                    math5.field_0 = float(value8);
                    value_C2 = math5.field_0 * 3.1415927410125732 / 180.0;
                    break;
                }
                const double value9 = u8(value_389) == 0 ? 80.0 : 100.0;
                value_C2 = math5.field_C;
                math5.field_0 = float(value9);
                value_011 = math5.field_0;
            }
            value_C = value_011 * 3.1415927410125732 / 180.0;
        } while (false);
        const bool yes2 = value_C > value_C2;
        self->field_388 = yes2;
        math.field_0 = exe::ShipClass_GetTurnRadius(unit_3FC5->unitClass);
        auto* unit_3FC6 = self->unit_3FC.get();
        const double value_43 = unit_3FC6->length.field_4;
        math5.field_0 = math7.field_14;
        const s32 value_012 = bitsOf(math5.field_0);
        math5.field_0 = float(value_43);
        math8.field_0 = floatOf(value_012 & 0x7FFFFFFFu);
        double value_013 = math5.field_0;
        math2.field_0 = float(1.3962634801864624);
        math7.field_0 = float(math8.field_0 - value_013 / 3.0);
        const double value_014 = math7.field_0;
        if (!(0.0 > value_014) && math7.field_0 > 0.0) {
            math7.field_0 = float(value_013 * 2.5);
            math4.field_0 = float(0.800000011920929 * value_014);
            vector2f.field_0 = value_014;
            const double minFloatByRef = exe::Math_MinFloatByRef(&math4, &math7);
            math7.field_0 = float(vector2f.field_0 - minFloatByRef);
            const double value_015 = math7.field_0;
            const double value_016 = math.field_0;
            if (value_016 > value_015) {
                math.field_0 = float((value_016 - value_015) / value_016);
                math.field_0 = exe::function_7789D0(math.field_0);
                math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                math2.field_0 = exe::Math_MinFloatByRef(&math2, &math);
            }
            const double value_017 = math6.field_0;
            math.field_0 = float(value_017);
            math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
            if (math.field_0 > 1.0) {
                math.field_0 = float(value_017);
                math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                math.field_0 = float(math8.field_0 / math.field_0);
                math.field_0 = float(std::atan(math.field_0));
                math.field_0 = float(math.field_0 + 0.1745329350233078);
                math2.field_0 = exe::Math_MinFloatByRef(&math2, &math);
            }
            value_013 = math5.field_0;
        }
        else {
            math2.field_0 = float(0.0);
        }
        s32 value10{};
        do {
            if (self->field_38A == 0) {
                if (0.1745329350233078 > math5.field_C && value_013 + value_013 > math8.field_0) {
                    value10 = 1;
                    break;
                }
            }
            else if (0.2617993950843811 > math5.field_C && value_013 * 3.0 > math8.field_0) {
                value10 = 1;
                break;
            }
            value10 = 0;
        } while (false);
        const s32 value_82 = self->field_39C.field_8;
        auto* math9 = &self->field_39C;
        self->field_38A = u8(value10);
        math.field_0 = float(self->field_398 / self->field_3C4);
        const double value_018 = math.field_0;
        math9->field_0 = float(value_018);
        double value11{};
        if (u8(value_82) == 0) {
            value11 = self->field_39C.field_4 + math6.field_0;
        }
        else {
            value11 = math6.field_0 - self->field_39C.field_4;
        }
        math6.field_0 = float(value11);
        math5.field_0 = float(unit_3FC6->length.field_0 / 3.0);
        const double value12 = !(50.0 > math5.field_0) ? math5.field_0 : 50.0;
        math5.field_0 = float(value12);
        const double value_019 = math5.field_0;
        const double value_020 = math6.field_0;
        if (value_020 > value_019) {
            math9->field_0 = float(value_018 + (value_020 - value_019) / math3.field_0);
        }
        else if (-value_019 > value_020) math9->field_0 = float(value_018 + (value_019 + value_020) / math3.field_0);
        do {
            const double value_021 = math9->field_0;
            math.field_0 = float(value_021);
            math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
            if (0.05000000074505806 > math.field_0) {
                math9->field_0 = float(0.0);
            }
            else if (self->field_38A != 0) {
                s32 value13{};
                if (u8(value_82) == 0) {
                    if (!(value_021 > 0.0)) {
                        value13 = 0;
                        self->field_388 = u8(value13);
                        break;
                    }
                }
                else if (!(0.0 > value_021)) {
                    value13 = 0;
                    self->field_388 = u8(value13);
                    break;
                }
                value13 = 1;
                self->field_388 = u8(value13);
            }
        } while (false);
        bool leave3 = false;
        bool leave4 = false;
        bool leave5 = false;
        bool leave6 = false;
        double clampFloatByRef{};
        double value_022{};
        do {
            const s32 value_3892 = self->field_389;
            const bool yes3 = self->field_388 != u8(value_3892);
            self->field_32C = float(1500.0);
            if (self->field_35C == 2) {
                const double addWrappedAngle2 = exe::Math_AddWrappedAngle(self->field_394, 0x40490fdb);
                const s32 value_3893 = self->field_389;
                math5.field_C = float(addWrappedAngle2);
                if (value_3893 != 0) {
                    if (yes3) {
                        self->field_324 = math5.field_C;
                        math.field_0 = float(1.0);
                        math4.field_0 = float(0.5);
                        clampFloatByRef = exe::Math_ClampFloatByRef(math9, &math4, &math);
                        math.field_0 = math7.field_C;
                        math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                        leave5 = true;
                        break;
                    }
                    const s32 value_023 = bitsOf(math2.field_0);
                    const s32 value_C3 = bitsOf(math5.field_C);
                    double subtractWrappedAngle{};
                    if (math7.field_14 >= 0.0) {
                        subtractWrappedAngle = exe::Math_SubtractWrappedAngle(value_C3, value_023);
                    }
                    else {
                        subtractWrappedAngle = exe::Math_AddWrappedAngle(value_C3, value_023);
                    }
                    self->field_324 = float(subtractWrappedAngle);
                    if (self->field_38A != 0) {
                        leave4 = true;
                        break;
                    }
                    if (0.25 > math9->field_0) math9->field_0 = float(0.25);
                    if (0.0 > math7.field_C * math7.field_14) {
                        math.field_0 = float(1.0);
                        math4.field_0 = float(0.5);
                        math9->field_0 = exe::Math_ClampFloatByRef(math9, &math4, &math);
                        leave3 = true;
                        break;
                    }
                    math.field_0 = float(1.25);
                    math4.field_0 = float(0.5);
                    math3.field_0 = float(std::cos(math2.field_0));
                    math3.field_0 = float(math9->field_0 / math3.field_0);
                    math9->field_0 = exe::Math_ClampFloatByRef(&math3, &math4, &math);
                    leave3 = true;
                    break;
                }
                if (!yes3) {
                    const s32 value_024 = bitsOf(math2.field_0);
                    const s32 value_C4 = bitsOf(math5.field_C);
                    double addWrappedAngle3{};
                    if (math7.field_14 >= 0.0) {
                        addWrappedAngle3 = exe::Math_AddWrappedAngle(value_C4, value_024);
                    }
                    else {
                        addWrappedAngle3 = exe::Math_SubtractWrappedAngle(value_C4, value_024);
                    }
                    self->field_324 = float(addWrappedAngle3);
                    value_022 = math9->field_0;
                    if (self->field_38A != 0) {
                        leave6 = true;
                        break;
                    }
                    if (value_022 > -0.25) math9->field_0 = float(-0.25);
                    math.field_0 = float(-0.25);
                    math4.field_0 = float(-0.625);
                    if (!(math7.field_C * math7.field_14 > 0.0)) {
                        math3.field_0 = float(std::cos(math2.field_0));
                        break;
                    }
                    math9->field_0 = exe::Math_ClampFloatByRef(math9, &math4, &math);
                    leave3 = true;
                    break;
                }
                self->field_324 = math5.field_C;
                math9->field_0 = float(-0.5);
                math.field_0 = math7.field_C;
                math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                if (!(0.2617993950843811 > math.field_0)) {
                    leave3 = true;
                    break;
                }
            }
            else {
                if (u8(value_3892) != 0) {
                    if (yes3) {
                        self->field_324 = self->field_394;
                        math.field_0 = float(-0.25);
                        math4.field_0 = float(-0.5);
                        clampFloatByRef = exe::Math_ClampFloatByRef(math9, &math4, &math);
                        math.field_0 = math7.field_C;
                        math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                        leave5 = true;
                        break;
                    }
                    const s32 value_025 = bitsOf(math2.field_0);
                    const float value_394 = self->field_394;
                    double addWrappedAngle4{};
                    if (math7.field_14 >= 0.0) {
                        addWrappedAngle4 = exe::Math_AddWrappedAngle(value_394, value_025);
                    }
                    else {
                        addWrappedAngle4 = exe::Math_SubtractWrappedAngle(value_394, value_025);
                    }
                    self->field_324 = float(addWrappedAngle4);
                    value_022 = math9->field_0;
                    if (self->field_38A != 0) {
                        leave6 = true;
                        break;
                    }
                    if (value_022 > -0.25) math9->field_0 = float(-0.25);
                    math.field_0 = float(-0.25);
                    if (!(math7.field_C * math7.field_14 > 0.0)) {
                        math4.field_0 = float(-0.625);
                        math3.field_0 = float(std::cos(math2.field_0));
                        break;
                    }
                    math4.field_0 = float(-0.5);
                    math9->field_0 = exe::Math_ClampFloatByRef(math9, &math4, &math);
                    leave3 = true;
                    break;
                }
                if (!yes3) {
                    const s32 value_026 = bitsOf(math2.field_0);
                    const float value_3942 = self->field_394;
                    double subtractWrappedAngle2{};
                    if (math7.field_14 >= 0.0) {
                        subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(value_3942, value_026);
                    }
                    else {
                        subtractWrappedAngle2 = exe::Math_AddWrappedAngle(value_3942, value_026);
                    }
                    self->field_324 = float(subtractWrappedAngle2);
                    if (self->field_38A != 0) {
                        leave4 = true;
                        break;
                    }
                    if (0.25 > math9->field_0) math9->field_0 = float(0.25);
                    if (!(0.0 > math7.field_C * math7.field_14)) {
                        math.field_0 = float(1.25);
                        math4.field_0 = float(0.5);
                        math3.field_0 = float(std::cos(math2.field_0));
                        break;
                    }
                    math.field_0 = float(1.0);
                    math4.field_0 = float(0.5);
                    math9->field_0 = exe::Math_ClampFloatByRef(math9, &math4, &math);
                    leave3 = true;
                    break;
                }
                const double value_3943 = self->field_394;
                math9->field_0 = float(0.5);
                self->field_324 = float(value_3943);
                math.field_0 = math7.field_C;
                math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                if (!(0.2617993950843811 > math.field_0)) {
                    leave3 = true;
                    break;
                }
            }
            self->field_389 = 1;
            leave3 = true;
            break;
        } while (false);
        if (!leave3 && !leave4 && !leave5 && !leave6) {
            math3.field_0 = float(math9->field_0 / math3.field_0);
            math9->field_0 = exe::Math_ClampFloatByRef(&math3, &math4, &math);
            leave3 = true;
        }
        if (!leave3 && !leave4 && !leave5) {
            if (value_022 > 0.0) {
                math9->field_0 = float(0.0);
                leave3 = true;
            }
            else {
                leave3 = true;
            }
        }
        if (!leave3 && !leave4) {
            math9->field_0 = float(clampFloatByRef);
            if (0.2617993950843811 > math.field_0) {
                self->field_389 = 0;
                leave3 = true;
            }
            else {
                leave3 = true;
            }
        }
        if (!leave3 && 0.0 > math9->field_0) math9->field_0 = float(0.0);
    }
    else {
        self->field_38A = 0;
        self->field_388 = 0;
        self->field_389 = 0;
        if (self->field_1C4 == 2 || yes) {
            self->field_39C.field_0 = float(1.25);
            exe::ShipAi_RefreshPathPlan(self, x1);
            auto* shipAiPathPlan_2F4 = self->shipAiPathPlan_2F4.get();
            auto* object = &self->field_184;
            Object_7 local2{};
            local2.field_0 = self->field_184.field_0;
            local2.field_4 = object->field_4;
            exe::ShipAiPathPlan_NextPathPoint(shipAiPathPlan_2F4, &local2);
            auto* child_18 = local2.field_18.get();
            const s32 value_1C = local2.field_1C;
            if (child_18) {
                math3.field_0 = g_E0E304;
                if (value_1C == 1) math3.field_0 = exe::Math_MaxFloatByRef(&math3, &self->shipAiPathPlan_2F4->roomRight);
                auto* unit_3FC7 = self->unit_3FC.get();
                const s32 value14 = unit_3FC7->field_B40 * 84;
                math.field_0 = float(child_18->field_20 * 1.75);
                exe::UnitAiOrder_PushTurnLimit(s32(addressOf(unit_3FC7)) - value14 + 2796, child_18, value_1C, math3.field_0, math.field_0);
            }
            const double value_83 = local2.field_8;
            self->field_A90 = 1;
            self->field_A94 = float(value_83);
            self->field_A98 = float(0.0);
            self->field_A9C = local2.field_C;
            math5.field_0 = exe::ShipAiPathPlan_RemainingLength(self->shipAiPathPlan_2F4, object);
            if (math5.field_0 > self->field_1F0) self->field_1F0 = math5.field_0;
            s32 value_20{};
            do {
                value_20 = local2.field_20;
                if (u8(value_20) != 0) {
                    const s32 value_1E4 = self->field_1E4;
                    part<u8>(math6.field_4, 3) = 1;
                    if (value_1E4 != 0) break;
                }
                part<u8>(math6.field_4, 3) = 0;
            } while (false);
            const s32 value_14 = bitsOf(self->shipAiPathPlan_2F4->roomRight.field_14);
            math3.field_0 = float(local2.field_8 - object->field_0);
            math3.field_4 = float(local2.field_C - object->field_4);
            if (value_14 == 0) {
                self->field_2FD = 1;
            }
            else {
                const bool yes4 = self->field_310 >= self->field_30C;
                self->field_2FD = yes4;
                if (yes4) {
                    const bool yes5 = self->field_2FC == 0 && u8(value_20) != 0;
                    self->field_2FD = yes5;
                }
            }
            if (math7.field_B == 0) {
                self->field_304 = value_1C;
                self->field_32C = exe::Vector2f_LengthWithCutoff(&math3);
                const bool yes6 = local2.field_20 == 0;
                self->field_338 = yes6;
                if (yes6) {
                    math4.field_0 = float(local2.field_10 - local2.field_8);
                    math4.field_4 = float(local2.field_14 - local2.field_C);
                    const double value_44 = math4.field_4;
                    const double value_027 = math4.field_0;
                    math.field_0 = float(value_44 * value_44 + value_027 * value_027);
                    if (math.field_0 > 100.0) {
                        self->field_334 = exe::Geometry_HeadingAngle(&math4);
                    }
                    else {
                        self->field_338 = 0;
                    }
                }
                if (self->field_32C > 0.10000000149011612 && local2.field_21 != 0) {
                    self->field_324 = exe::Geometry_HeadingAngle(&math3);
                    math3.field_0 = self->field_32C;
                    math4.field_0 = float(1000.0);
                    const double value_028 = math3.field_0;
                    if (1000.0 > value_028) {
                        const double value15 = self->field_1F0 * 1.5;
                        math3.field_0 = float(1.0);
                        math.field_0 = float(value15);
                        math6.field_0 = float(0.0);
                        vector2f.field_0 = value_028;
                        const double minFloatByRef2 = exe::Math_MinFloatByRef(&math4, &math);
                        math.field_0 = float(vector2f.field_0 / minFloatByRef2);
                        const double clampFloatByRef2 = exe::Math_ClampFloatByRef(&math, &math6, &math3);
                        auto* unit_3FC8 = self->unit_3FC.get();
                        math.field_0 = float(1.0 - clampFloatByRef2);
                        const double value_029 = math.field_0;
                        math6.field_0 = float(value_029 * value_029 * (1.5707963705062866 - at<float>(&self->field_3C8, 8)));
                        const double result2 = callVirtualFloat(unit_3FC8, 20);
                        const s32 value_35C2 = self->field_35C;
                        math3.field_0 = float(result2);
                        if (value_35C2 == 2) math3.field_0 = exe::Math_AddWrappedAngle(math3.field_0, 0x40490fdb);
                        double value_030{};
                        do {
                            const double subtractWrappedAngle3 = exe::Math_SubtractWrappedAngle(math3.field_0, self->field_324);
                            const s32 value_304 = self->field_304;
                            math2.field_0 = float(subtractWrappedAngle3);
                            value_030 = math2.field_0;
                            bool yes7{};
                            if (value_304 == 2) {
                                yes7 = !(0.0 > value_030);
                            }
                            else {
                                if (value_304 != 1) break;
                                yes7 = !(value_030 > 0.0);
                            }
                            if (!yes7) {
                                math2.field_0 = float(0.0);
                                value_030 = 0.0;
                            }
                        } while (false);
                        const double value16 = at<float>(&self->field_3C8, 8);
                        math.field_0 = float(value_030);
                        math4.field_0 = float(value16);
                        const double value_031 = math4.field_0;
                        math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                        if (math.field_0 > value_031) {
                            double minFloatByRef3{};
                            if (value_030 > 0.0) {
                                math.field_0 = float(math2.field_0 - value_031);
                                minFloatByRef3 = exe::Math_MinFloatByRef(&math, &math6);
                            }
                            else {
                                math4.field_0 = float(value_031 + math2.field_0);
                                math.field_0 = float(-0.0 - math6.field_0);
                                minFloatByRef3 = exe::Math_MaxFloatByRef(&math4, &math);
                            }
                            math2.field_0 = float(minFloatByRef3);
                            const double addWrappedAngle5 = exe::Math_AddWrappedAngle(self->field_324, math2.field_0);
                            const double value_032 = math2.field_0;
                            self->field_324 = float(addWrappedAngle5);
                            self->field_328 = float(value_032);
                        }
                    }
                }
                const double value_340 = self->field_340;
                self->field_330 = math5.field_0;
                if (value_340 + value_340 > self->field_32C) {
                    math.field_0 = exe::Geometry_HeadingAngle(&self->field_19C);
                    math.field_0 = exe::Math_SubtractWrappedAngle(self->field_324, math.field_0);
                    math3.field_0 = float(std::cos(math.field_0));
                    const double value_32C = self->field_32C;
                    math.field_0 = math3.field_0;
                    vector2f.field_0 = value_32C;
                    math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                    math4.field_0 = float(0.0010000000474974513);
                    const double maxFloatByRef2 = exe::Math_MaxFloatByRef(&math4, &math);
                    math.field_0 = float(vector2f.field_0 / (maxFloatByRef2 + maxFloatByRef2));
                    self->field_340 = exe::Math_MinFloatByRef(&self->field_3C8, &math);
                }
                const s32 value_21 = self->unit_3FC->navigator->field_21;
                math2.field_0 = float(0.0);
                if (value_21 != 0 && local2.field_20 != 0 && self->field_604 > 0) {
                    math3.field_0 = self->field_32C;
                    const double value_033 = math3.field_0;
                    if (2000.0 > value_033) {
                        math.field_0 = self->field_328;
                        math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                        math.field_0 = float(value_033 * math.field_0);
                        math7.field_0 = self->field_1DC;
                        math7.field_4 = self->field_1E0;
                        math4.field_0 = object->field_0;
                        math4.field_4 = object->field_4;
                        Object_6 local{};
                        local.field_0 = float(math7.field_0 - math4.field_0);
                        local.field_4 = float(math7.field_4 - math4.field_4);
                        auto* normalize = exe::Vector2f_Normalize(&vector2f, &local);
                        math8.field_0 = normalize->field_0;
                        math8.field_4 = normalize->field_4;
                        Vec3* worldPositionRefreshed{};
                        Unit* elementAt{};
                        double value_034{};
                        double value_3C{};
                        double value_45{};
                        Unit* unit_3FC9{};
                        double value_40{};
                        double value_30{};
                        double value17{};
                        double value_2C{};
                        double value_035{};
                        double maxFloatByRef3{};
                        do {
                            const s32 value_036 = g_E188A8->field_19CC->field_60.field_0;
                            if (value_036 <= 0) break;
                            s32 value18 = 0;
                            bool leave7 = false;
                            for (;;) {
                                elementAt = exe::LinkedList_ElementAt(&g_E188A8->field_19CC->field_60, value18);
                                if (elementAt && callVirtual<bool>(elementAt, 23, {6})) {
                                    unit_3FC9 = self->unit_3FC.get();
                                    if (elementAt != unit_3FC9) {
                                        value17 = elementAt->length.field_0 + unit_3FC9->length.field_0;
                                        math6.field_0 = float(60.0);
                                        math5.field_0 = float(0.0);
                                        math3.field_0 = float(value17 * 0.5);
                                        math4.field_0 = float(math.field_0 - math2.field_0);
                                        math4.field_0 = exe::Math_MaxFloatByRef(&math5, &math4);
                                        maxFloatByRef3 = exe::Math_MaxFloatByRef(&math6, &math3);
                                        math3.field_0 = float(maxFloatByRef3 + math4.field_0);
                                        worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(elementAt);
                                        local2.field_3C = worldPositionRefreshed->x;
                                        local2.field_40 = worldPositionRefreshed->z;
                                        value_034 = math7.field_0;
                                        value_3C = local2.field_3C;
                                        local2.field_2C = float(value_034 - value_3C);
                                        value_45 = math7.field_4;
                                        value_40 = local2.field_40;
                                        local2.field_30 = float(value_45 - value_40);
                                        value_30 = local2.field_30;
                                        value_2C = local2.field_2C;
                                        value_035 = math3.field_0;
                                        math4.field_0 = float(value_30 * value_30 + value_2C * value_2C);
                                        if (value_035 * value_035 > math4.field_0) break;
                                    }
                                }
                                ++value18;
                                if (value18 >= value_036) {
                                    leave7 = true;
                                    break;
                                }
                            }
                            if (leave7) break;
                            local2.field_24 = float(value_3C - value_034);
                            local2.field_28 = float(value_40 - value_45);
                            const double value_46 = math8.field_4;
                            math5.field_C = float(local2.field_28 * value_46 + local2.field_24 * math8.field_0);
                            const double value_C5 = math5.field_C;
                            math2.field_0 = float(math2.field_0 - value_C5);
                            local2.field_4C = float(value_C5 * math8.field_0);
                            local2.field_50 = float(value_46 * value_C5);
                            math7.field_14 = float(value_034 + local2.field_4C);
                            math7.field_18 = float(value_45 + local2.field_50);
                            const double value_142 = math7.field_14;
                            math7.field_C = float(value_142);
                            const double value_182 = math7.field_18;
                            math7.field_10 = float(value_182);
                            part<float>(vector2f.field_0, 0) = float(value_142 - value_3C);
                            part<float>(vector2f.field_0, 4) = float(value_182 - value_40);
                            math5.field_C = exe::Vector2f_LengthWithCutoff(&vector2f);
                            const double value_C6 = math5.field_C;
                            const double value_037 = math3.field_0;
                            if (value_037 > value_C6) {
                                math4.field_0 = float(value_037 * value_037 - value_C6 * value_C6);
                                math4.field_0 = float(std::sqrt(math4.field_0));
                                math5.field_C = math4.field_0;
                                const double value_C7 = math5.field_C;
                                math2.field_0 = float(value_C7 + math2.field_0);
                                local2.field_34 = float(value_C7 * math8.field_0);
                                local2.field_38 = float(value_C7 * math8.field_4);
                                math7.field_C = float(math7.field_14 - local2.field_34);
                                math7.field_10 = float(math7.field_18 - local2.field_38);
                            }
                            local2.field_44 = float(math8.field_0 * 20.0);
                            local2.field_48 = float(math8.field_4 * 20.0);
                            local.field_0 = float(math7.field_C - local2.field_44);
                            local.field_4 = float(math7.field_10 - local2.field_48);
                            math7.field_0 = local.field_0;
                            math7.field_4 = local.field_4;
                            math2.field_0 = float(20.0 + math2.field_0);
                        } while (!(math2.field_0 >= self->field_330));
                    }
                }
                double value_038{};
                if (part<u8>(math6.field_4, 3) == 0) {
                    value_038 = 1.0;
                }
                else {
                    auto* unitClass = self->unit_3FC->unitClass.get();
                    math3.field_0 = self->field_3C4;
                    const double value_330 = self->field_330;
                    const double value_039 = math3.field_0;
                    math4.field_0 = float(1.0);
                    const double value19 = value_039 / unitClass->field_508;
                    math5.field_0 = float(0.25);
                    math.field_0 = float(value_039 * value19 * 0.5);
                    math.field_0 = float(value_330 / math.field_0);
                    math.field_0 = exe::Math_ClampFloatByRef(&math, &math5, &math4);
                    value_038 = math.field_0;
                }
                s32 value20{};
                do {
                    self->field_344 = float(value_038);
                    if (self->field_35C == 0) {
                        if (local2.field_21 == 0 || !(self->field_330 > self->field_3C8.field_10 + math2.field_0)) {
                            value20 = 0;
                            break;
                        }
                        value20 = 1;
                    }
                    else {
                        if (self->field_39C.field_9 != 0) {
                            value20 = 0;
                            break;
                        }
                        if (local2.field_21 != 0 && !(self->field_3C8.field_C + math2.field_0 > self->field_330)) {
                            if (self->field_2FD == 0 || local2.field_20 == 0) {
                                value20 = 0;
                                break;
                            }
                            math.field_0 = float(self->field_1F0 * 0.10000000149011612);
                            math4.field_0 = float(self->field_3C8.field_4 * 0.25);
                            vector2f.field_0 = self->field_340;
                            const double minFloatByRef4 = exe::Math_MinFloatByRef(&math4, &math);
                            if (!(minFloatByRef4 > vector2f.field_0)) {
                                value20 = 0;
                                break;
                            }
                        }
                        if (0.0 > self->field_360) {
                            self->field_35C = 0;
                            self->field_360 = float(0.0);
                            self->field_384 = float(0.0);
                            self->field_374 = float(-1.0);
                            value20 = 0;
                        }
                        else {
                            value20 = 0;
                        }
                    }
                    math5.field_B = 1;
                } while (false);
                const s32 value_35C3 = self->field_35C;
                if (value_35C3 == 0 && u8(value20) == 0) {
                    if (local2.field_21 != u8(value20) && self->field_2FC == u8(value20)) {
                        self->field_2FE = 1;
                        if (s32(bitsOf(self->shipAiPathPlan_2F4->roomRight.field_14)) > 3) self->field_2FD = 1;
                    }
                }
                else {
                    bool leave8 = false;
                    double value21{};
                    do {
                        const s32 value_1CC2 = self->field_1CC;
                        if (value_1CC2 == 0) {
                            if ((self->field_39C.field_9 != 0 && self->field_39C.field_A == 0) || !(0.0 > self->field_360)) {
                                leave8 = true;
                                break;
                            }
                            math.field_0 = callVirtualFloat(self->unit_3FC.get(), 20);
                            const double subtractWrappedAngle4 = exe::Math_SubtractWrappedAngle(self->field_324, math.field_0);
                            auto* unit_3FC10 = self->unit_3FC.get();
                            math.field_0 = float(subtractWrappedAngle4);
                            auto* unitClass2 = unit_3FC10->unitClass.get();
                            math5.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
                            const double turnRadius = exe::ShipClass_GetTurnRadius(unitClass2);
                            auto* unit_3FC11 = self->unit_3FC.get();
                            math.field_0 = float(turnRadius + turnRadius);
                            math4.field_0 = float(unit_3FC11->length.field_0 * 3.0);
                            const double maxFloatByRef4 = exe::Math_MaxFloatByRef(&math4, &math);
                            const s32 value_35C4 = self->field_35C;
                            math3.field_0 = float(maxFloatByRef4);
                            if (value_35C4 == 2) math3.field_0 = float(math3.field_0 + 80.0);
                            do {
                                if (math3.field_0 > self->field_330) {
                                    math.field_0 = floatOf((value_35C4 != 2 ? 10 : 0) + 120);
                                    if (math5.field_0 > double(s32(bitsOf(math.field_0))) * 3.1415927410125732 / 180.0) {
                                        if (value_35C4 == 2) {
                                            leave8 = true;
                                            break;
                                        }
                                        const double value_3602 = self->field_360;
                                        math5.field_B = 1;
                                        if (!(0.0 > value_3602)) {
                                            leave8 = true;
                                            break;
                                        }
                                        self->field_35C = 2;
                                        break;
                                    }
                                }
                                if (value_35C4 == 1) {
                                    leave8 = true;
                                    break;
                                }
                                const double value_3603 = self->field_360;
                                math5.field_B = 1;
                                if (!(0.0 > value_3603)) {
                                    leave8 = true;
                                    break;
                                }
                                self->field_35C = 1;
                            } while (false);
                            if (leave8) break;
                            self->field_384 = float(0.0);
                            self->field_374 = float(-1.0);
                        }
                        else {
                            const s32 value22 = (value_1CC2 != 1) + 1;
                            if (value22 == value_35C3 || !(0.0 > self->field_360)) {
                                leave8 = true;
                                break;
                            }
                            self->field_35C = value22;
                            self->field_374 = float(-1.0);
                            self->field_384 = float(0.0);
                            if (value22 == 0) {
                                value21 = 0.0;
                                break;
                            }
                        }
                        value21 = 1.0;
                    } while (false);
                    if (!leave8) self->field_360 = float(value21);
                }
            }
        }
    }
    exe::ShipAi_HeadingTargetFinalPass(self, x1);
    return math5.field_B;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ControlsStep), "auto_ai", "ShipAi_ControlsStep", GAME_MEMBER(ShipAi_ControlsStep)},
};
// k3_009ED6B0 moved to ai/ship_avoidance.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
const bool installed = install(rows);
}  // namespace
}
