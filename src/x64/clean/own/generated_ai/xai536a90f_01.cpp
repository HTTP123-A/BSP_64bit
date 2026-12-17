// xai536a90f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai536a90f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai536a90f {
namespace {
// 536A90
// to polish: block left with break, long
void HudFormationScreen_UpdateOrderLabels(HudFormationScreen* self, float x1) {
    const s32 value = at<s32>(&self->field_14C.field_24, 0);
    if (value == 296) return;
    Math math{};
    struct { Math part; u8 rest[44]; } math3_{};
    Math& math3 = math3_.part;
    if (value != 236 && value != 239) {
        if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
    }
    else {
        String string2{};
        if (part<u8>(self->field_14C.field_1C, 1) == 0) {
            auto* singleton = exe::InputManager_GetSingleton(self);
            math3.field_10 = singleton->inputManager_4->field_30E4;
            auto* singleton2 = exe::InputManager_GetSingleton(0);
            auto* inputManager_4 = singleton2->inputManager_4.get();
            math3.field_0 = inputManager_4->field_3114;
            auto* singleton3 = exe::InputManager_GetSingleton(inputManager_4);
            Math math2{};
            math2.field_0 = singleton3->inputManager_4->field_3564;
            auto* singleton4 = exe::InputManager_GetSingleton(0);
            math.field_0 = singleton4->inputManager_4->field_3594;
            auto* singleton5 = exe::InputManager_GetSingleton(0);
            auto* inputManager_42 = singleton5->inputManager_4.get();
            string2.length = bitsOf(inputManager_42->field_3744);
            auto* singleton6 = exe::InputManager_GetSingleton(inputManager_42);
            const double length2 = floatOf(string2.length);
            const double value_3774 = singleton6->inputManager_4->field_3774;
            if (length2 > 0.0) {
                math2.field_8 = float(length2);
            }
            else {
                math2.field_8 = float(-0.0 - length2);
            }
            if (value_3774 > 0.0) {
                math2.field_4 = float(value_3774);
            }
            else {
                math2.field_4 = float(-0.0 - value_3774);
            }
            if (double(math2.field_4) + math2.field_8 > 0.800000011920929) {
                if (0.0 > value_3774) {
                    self->field_140 = 0;
                    math.field_0 = self->field_148;
                    self->field_141 = 1;
                    const double value_0 = math.field_0;
                    self->field_142 = 0;
                    self->field_14C.field_0 = float(0.0);
                    if (0.10000000149011612 > value_0) {
                        self->field_148 = float(-0.5);
                        self->field_144 = float(0.0);
                        self->field_14C.field_4 = float(-0.8999999761581421);
                    }
                    else {
                        self->field_14C.field_4 = float(0.0);
                        self->field_148 = float(value_0 - x1);
                    }
                }
                else if (value_3774 > 0.0) {
                    const double value_148 = self->field_148;
                    self->field_140 = 0;
                    self->field_141 = 1;
                    self->field_142 = 0;
                    math.field_0 = float(value_148);
                    self->field_14C.field_0 = float(0.0);
                    if (value_148 > -0.009999999776482582) {
                        self->field_148 = float(0.5);
                        self->field_144 = float(0.0);
                        self->field_14C.field_4 = float(0.8999999761581421);
                    }
                    else {
                        const double value_02 = math.field_0;
                        self->field_14C.field_4 = float(0.0);
                        self->field_148 = float(value_02 + x1);
                    }
                }
                else if (0.0 > length2) {
                    const double value_144 = self->field_144;
                    self->field_140 = 0;
                    self->field_141 = 1;
                    self->field_142 = 0;
                    math.field_0 = float(value_144);
                    self->field_14C.field_4 = float(0.0);
                    if (value_144 > -0.009999999776482582) {
                        self->field_144 = float(0.5);
                        self->field_148 = float(0.0);
                        self->field_14C.field_0 = float(-0.8999999761581421);
                    }
                    else {
                        const double value_03 = math.field_0;
                        self->field_14C.field_0 = float(0.0);
                        self->field_144 = float(value_03 + x1);
                    }
                }
                else if (length2 > 0.0) {
                    const double value_1442 = self->field_144;
                    self->field_140 = 0;
                    self->field_141 = 1;
                    self->field_142 = 0;
                    math.field_0 = float(value_1442);
                    self->field_14C.field_4 = float(0.0);
                    if (0.009999999776482582 > value_1442) {
                        self->field_144 = float(-0.5);
                        self->field_148 = float(0.0);
                        self->field_14C.field_0 = float(0.8999999761581421);
                    }
                    else {
                        const double value_04 = math.field_0;
                        self->field_14C.field_0 = float(0.0);
                        self->field_144 = float(value_04 - x1);
                    }
                }
            }
            else {
                const double value_05 = math2.field_0;
                if (value_05 > 0.0) {
                    math2.field_4 = float(value_05);
                }
                else {
                    math2.field_4 = float(-0.0 - value_05);
                }
                const double value_06 = math.field_0;
                if (value_06 > 0.0) {
                    math2.field_8 = float(value_06);
                }
                else {
                    math2.field_8 = float(-0.0 - value_06);
                }
                const double value_10 = math3.field_10;
                if (value_10 > 0.0) {
                    string2.length = bitsOf(float(value_10));
                }
                else {
                    string2.length = bitsOf(float(-0.0 - value_10));
                }
                const double value_07 = math3.field_0;
                if (value_07 > 0.0) {
                    math2.field_C = float(value_07);
                }
                else {
                    math2.field_C = float(-0.0 - value_07);
                }
                if (double(math2.field_8) + math2.field_4 > math2.field_C + floatOf(string2.length)) {
                    const double value_08 = math2.field_0;
                    self->field_140 = 1;
                    self->field_141 = 0;
                    self->field_142 = 0;
                    math2.field_8 = float(value_08 / 3.0 + self->field_14C.field_0);
                    self->field_14C.field_0 = math2.field_8;
                    math2.field_4 = float(math.field_0 / 3.0 + self->field_14C.field_4);
                    self->field_14C.field_4 = math2.field_4;
                    if (value_05 > 0.0) {
                        string2.length = bitsOf(float(value_05));
                    }
                    else {
                        string2.length = bitsOf(float(-0.0 - value_05));
                    }
                    if (value_06 > 0.0) {
                        math2.field_C = float(value_06);
                    }
                    else {
                        math2.field_C = float(-0.0 - value_06);
                    }
                    if (floatOf(string2.length) > math2.field_C) {
                        if (math2.field_8 > 0.550000011920929) {
                            self->field_14C.field_0 = float(0.6000000238418579);
                            self->field_14C.field_4 = float(0.0);
                        }
                        if (-0.550000011920929 > self->field_14C.field_0) {
                            self->field_14C.field_0 = float(-0.6000000238418579);
                            self->field_14C.field_4 = float(0.0);
                        }
                    }
                    else {
                        if (math2.field_4 > 0.550000011920929) {
                            self->field_14C.field_4 = float(0.6000000238418579);
                            self->field_14C.field_0 = float(0.0);
                        }
                        if (-0.550000011920929 > self->field_14C.field_4) {
                            self->field_14C.field_4 = float(-0.6000000238418579);
                            self->field_14C.field_0 = float(0.0);
                        }
                    }
                }
                else {
                    if (value_05 > 0.0) {
                        math2.field_C = float(value_05);
                    }
                    else {
                        math2.field_C = float(-0.0 - value_05);
                    }
                    if (value_06 > 0.0) {
                        string2.length = bitsOf(float(value_06));
                    }
                    else {
                        string2.length = bitsOf(float(-0.0 - value_06));
                    }
                    if (value_10 > 0.0) {
                        math2.field_4 = float(value_10);
                    }
                    else {
                        math2.field_4 = float(-0.0 - value_10);
                    }
                    if (value_07 > 0.0) {
                        math2.field_8 = float(value_07);
                    }
                    else {
                        math2.field_8 = float(-0.0 - value_07);
                    }
                    if (double(math2.field_8) + math2.field_4 > floatOf(string2.length) + math2.field_C) {
                        self->field_140 = 0;
                        self->field_141 = 0;
                        self->field_142 = 1;
                        self->field_14C.field_0 = float(value_10);
                        self->field_14C.field_4 = float(value_07);
                    }
                    else {
                        string2.length = bitsOf(exe::Math_AbsFloatByRef_Provisional(&math));
                        const double provisional = exe::Math_AbsFloatByRef_Provisional(&math2);
                        at<double>(&string2, 0) = provisional + floatOf(string2.length);
                        math3.field_0 = exe::Math_AbsFloatByRef_Provisional(&math3);
                        const double provisional2 = exe::Math_AbsFloatByRef_Provisional(&math3.field_10);
                        if (at<double>(&string2, 0) == provisional2 + math3.field_0) {
                            if (self->field_141 != 0) {
                                auto* math4 = as<Math>(&self->field_14C.field_4);
                                if (0.5899999737739563 > exe::Math_AbsFloatByRef_Provisional(math4)) {
                                    auto* math5 = &self->field_14C;
                                    if (0.5899999737739563 > exe::Math_AbsFloatByRef_Provisional(math5)) {
                                        math4->field_0 = float(0.0);
                                        math5->field_0 = float(0.0);
                                        self->field_144 = float(0.0);
                                        self->field_148 = float(0.0);
                                    }
                                }
                            }
                            if (self->field_142 != 0) {
                                self->field_14C.field_4 = float(0.0);
                                self->field_14C.field_0 = float(0.0);
                            }
                        }
                    }
                }
            }
            const double value_4 = self->field_14C.field_4;
            if (value_4 > 0.0) {
                math3.field_10 = float(value_4);
            }
            else {
                math3.field_10 = float(-0.0 - value_4);
            }
            do {
                if (0.4000000059604645 > math3.field_10) {
                    const double value_09 = self->field_14C.field_0;
                    if (value_09 > 0.0) {
                        math3.field_10 = float(value_09);
                    }
                    else {
                        math3.field_10 = float(-0.0 - value_09);
                    }
                    if (0.4000000059604645 > math3.field_10) {
                        self->field_14C.field_20 = 0;
                        break;
                    }
                }
                const double value_42 = self->field_14C.field_4;
                if (value_42 > 0.0) {
                    math3.field_10 = float(value_42);
                }
                else {
                    math3.field_10 = float(-0.0 - value_42);
                }
                const double value_010 = self->field_14C.field_0;
                if (value_010 > 0.0) {
                    math3.field_0 = float(value_010);
                }
                else {
                    math3.field_0 = float(-0.0 - value_010);
                }
                if (math3.field_10 > math3.field_0) {
                    if (-0.4000000059604645 > self->field_14C.field_4 && (callVirtual<bool>(self->field_E8.get(), 14) || callVirtual<bool>(self->field_E8.get(), 14) || callVirtual<bool>(self->field_E8.get(), 14))) {
                        self->field_14C.field_20 = 1;
                    }
                }
                else {
                    math3.field_10 = self->field_14C.field_0;
                    const double value_102 = math3.field_10;
                    if (value_102 > 0.4000000059604645) {
                        if (callVirtual<bool>(self->field_DC.get(), 14) || callVirtual<bool>(self->field_E4.get(), 14)) self->field_14C.field_20 = 4;
                    }
                    else if (-0.4000000059604645 > value_102 && (callVirtual<bool>(self->field_D4.get(), 14) || callVirtual<bool>(self->field_D8.get(), 14) || callVirtual<bool>(self->field_E0.get(), 14))) {
                        self->field_14C.field_20 = 3;
                    }
                }
            } while (false);
            callVirtual(self->field_FC.get(), 13, {0});
            callVirtual(self->field_100.get(), 13, {0});
            callVirtual(self->field_104.get(), 13, {0});
            callVirtual(self->field_108.get(), 13, {0});
            callVirtual(self->field_10C.get(), 13, {0});
            const s32 value_20 = self->field_14C.field_20;
            if ((value_20 == 2 && at<s32>(&self->field_14C.field_24, 0) == 239) || (value_20 == 1 && at<s32>(&self->field_14C.field_24, 0) == 236) || (value_20 == 2 && at<s32>(&self->field_14C.field_24, 0) == 236)) {
                self->field_14C.field_20 = 0;
            }
            const s32 value_202 = self->field_14C.field_20;
            if (value_202 == 3) {
                callVirtual(self->field_FC.get(), 13, {1});
                auto* child_FC = self->field_FC.get();
                math3.field_0 = float(1.0);
                math3.field_4 = float(1.0);
                math3.field_8 = float(1.0);
                math3.field_C = float(1.0);
                callVirtual(child_FC, 20, {&math3});
                const s32 value2 = at<s32>(&self->field_14C.field_24, 0);
                if (value2 == 239) {
                    exe::GuiText_SetLocalisedCString(self->guiText_F8, 0, kText_ingame_formation_diamond, 1);
                }
                else if (value2 == 236) {
                    const s32 result = callVirtual<s32>(callVirtual<Object_9*>(self->unitGroup_138->unitGroup_14.get(), 69), 20);
                    auto* guiText_F8 = self->guiText_F8.get();
                    if (result == 0) {
                        exe::GuiText_SetLocalisedCString(guiText_F8, 0, kText_ingame_orders_defensive, 1);
                    }
                    else {
                        exe::GuiText_SetLocalisedCString(guiText_F8, 0, kText_ingame_orders_aggressive, 1);
                    }
                }
            }
            else if (value_202 == 4) {
                const s32 value3 = at<s32>(&self->field_14C.field_24, 0);
                if (value3 == 236) {
                    callVirtual(self->field_100.get(), 13, {1});
                    auto* child_100 = self->field_100.get();
                    math3.field_0 = float(1.0);
                    math3.field_4 = float(1.0);
                    math3.field_8 = float(1.0);
                    math3.field_C = float(1.0);
                    callVirtual(child_100, 20, {&math3});
                    exe::GuiText_SetLocalisedCString(self->guiText_F8, 0, kText_ingame_formation_disband, 1);
                }
                else if (value3 == 239) {
                    callVirtual(self->field_100.get(), 13, {1});
                    auto* child_1002 = self->field_100.get();
                    math3.field_0 = float(1.0);
                    math3.field_4 = float(1.0);
                    math3.field_8 = float(1.0);
                    math3.field_C = float(1.0);
                    callVirtual(child_1002, 20, {&math3});
                    exe::GuiText_SetLocalisedCString(self->guiText_F8, 0, kText_ingame_formation_column, 1);
                }
            }
            else if (value_202 == 1) {
                if (at<s32>(&self->field_14C.field_24, 0) == 239) {
                    callVirtual(self->field_104.get(), 13, {value_202});
                    auto* child_104 = self->field_104.get();
                    math3.field_0 = float(1.0);
                    math3.field_4 = float(1.0);
                    math3.field_8 = float(1.0);
                    math3.field_C = float(1.0);
                    callVirtual(child_104, 20, {&math3});
                    exe::GuiText_SetLocalisedCString(self->guiText_F8, 0, kText_ingame_formation_line, 1);
                }
            }
            else if (value_202 != 2 && value_202 == 0) {
                callVirtual(self->field_FC.get(), 13, {0});
                callVirtual(self->field_100.get(), 13, {0});
                callVirtual(self->field_104.get(), 13, {0});
                callVirtual(self->field_108.get(), 13, {0});
                callVirtual(self->field_10C.get(), 13, {1});
                auto* child_10C = self->field_10C.get();
                math3.field_0 = float(1.0);
                math3.field_4 = float(1.0);
                math3.field_8 = float(1.0);
                math3.field_C = float(1.0);
                callVirtual(child_10C, 20, {&math3});
                exe::GuiText_SetLocalisedCString(self->guiText_F8, 0, kText_ingame_orders_cancel, 1);
                self->field_14C.field_20 = 0;
            }
        }
        const s32 value4 = at<s32>(&self->field_14C.field_24, 0);
        auto* singleton7 = exe::InputManager_GetSingleton(0);
        auto* object = as<Object_7>(advance(singleton7->inputManager_4.get(), value4 * 48));
        if ((object->field_28 == 0 || !(object->field_24 > 0.0)) && object->field_20 != 0 && object->field_1C > 0.0) {
            const s32 value5 = at<s32>(&self->field_14C.field_24, 0);
            part<u8>(self->field_14C.field_1C, 0) = 0;
            part<u8>(self->field_14C.field_1C, 1) = 1;
            at<float>(&self->field_14C, 24) = float(0.0);
            if (value5 == 236) {
                if (self->field_14C.field_20 == 3 && (callVirtual<bool>(self->field_D8.get(), 14) || callVirtual<bool>(self->field_D4.get(), 14))) {
                    self->field_13C = (self->field_13C - 1) & 1;
                    const s32 memberCount = self->unitGroup_138->memberCount;
                    if (memberCount <= 0) {
                        if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
                    }
                    else {
                        s32 value6 = 0;
                        do {
                            auto* memberAt = exe::UnitGroup_MemberAt(self->unitGroup_138, value6);
                            if (memberAt) {
                                auto* result2 = callVirtual<Object_16*>(memberAt, 69);
                                callVirtual(result2, 21, {self->field_13C});
                            }
                            ++value6;
                        } while (value6 < memberCount);
                        if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
                    }
                }
                else if (self->field_14C.field_20 == 4 && callVirtual<bool>(self->field_DC.get(), 14)) {
                    exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&math3, kText_ingame_formation_areyousure);
                    String string{};
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton8 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton8, 2, &math3, 1, kFunction_HudFormationScreen_OnMoveToMarkerConfirm, 0, &string2, 0, 0, string.length, string.characters, 1);
                    exe::NativeString_DestroyStorage(&math3);
                    exe::NativeString_DestroyStorage(&string2);
                    if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
                }
                else if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
            }
            else if (value5 == 239) {
                UnitGroup* unitGroup_14{};
                bool leave{};
                s32 construct{};
                do {
                    leave = false;
                    if (self->field_14C.field_20 == 3 && callVirtual<bool>(self->field_E0.get(), 14)) {
                        exe::UnitGroup_ApplyFormationShape(self->unitGroup_138, 3);
                        construct = exe::SessionMessage_FORMATION_SET_Construct(&math3.field_34, self->unitGroup_138);
                    }
                    else {
                        if (self->field_14C.field_20 == 1 && callVirtual<bool>(self->field_E8.get(), 14)) {
                            exe::UnitGroup_ApplyFormationShape(self->unitGroup_138, 1);
                            construct = exe::SessionMessage_FORMATION_SET_Construct(&math3.field_34, self->unitGroup_138);
                            unitGroup_14 = self->unitGroup_138->unitGroup_14.get();
                            break;
                        }
                        if (self->field_14C.field_20 != 4 || !callVirtual<bool>(self->field_E4.get(), 14)) {
                            if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
                            leave = true;
                            break;
                        }
                        exe::UnitGroup_ApplyFormationShape(self->unitGroup_138, 2);
                        construct = exe::SessionMessage_FORMATION_SET_Construct(&math3.field_34, self->unitGroup_138);
                    }
                    unitGroup_14 = self->unitGroup_138->unitGroup_14.get();
                } while (false);
                if (!leave) {
                    exe::UnitGroup_BroadcastFormation(unitGroup_14, construct);
                    exe::SessionMessageFormation_Destruct(&math3.field_34);
                    if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
                }
            }
            else if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
        }
        else if (part<u8>(self->field_14C.field_1C, 1) == 0) return;
    }
    callVirtual(self->field_A8.get(), 21, {&math3.field_14});
    const s32 value_203 = self->field_14C.field_20;
    math.field_0 = x1;
    if (value_203 == 0) {
        if (1.0 > at<float>(&self->field_14C, 24)) at<float>(&self->field_14C, 24) = float(1.0);
        math.field_0 = float(x1 * 2.0);
    }
    const double value_011 = math.field_0;
    math3.field_10 = float(at<float>(&self->field_14C, 24) + value_011);
    const double value_103 = math3.field_10;
    at<float>(&self->field_14C, 24) = float(value_103);
    if (value_103 > 0.5) math3.field_20 = bitsOf(float(floatOf(math3.field_20) - 2.0 * value_011));
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    if (0.0 >= floatOf(math3.field_20)) {
        part<u8>(self->field_14C.field_1C, 1) = 0;
        part<u8>(self->field_14C.field_1C, 0) = 0;
        at<s32>(&self->field_14C.field_24, 0) = 296;
        exe::HudFormationScreen_HideAllWidgets(self);
        math3.field_20 = bitsOf(float(1.0));
    }
    exe::function_AA85B0(self->field_A8, &math3.field_14);
    double value7{};
    if (at<u8>(&self->field_14C.field_14, 0) == 0) {
        value7 = self->field_14C.field_10 - math.field_0 * 7.0;
    }
    else {
        value7 = math.field_0 * 7.0 + self->field_14C.field_10;
    }
    self->field_14C.field_10 = float(value7);
    math3.field_10 = self->field_14C.field_10;
    if (math3.field_10 > 0.9900000095367432) at<u8>(&self->field_14C.field_14, 0) = 0;
    if (0.009999999776482582 > math3.field_10) at<u8>(&self->field_14C.field_14, 0) = 1;
    if (self->field_14C.field_20 == 0) {
        self->field_14C.field_10 = float(0.5);
        at<u8>(&self->field_14C.field_14, 0) = 1;
    }
    auto* result3 = callVirtual<Object_18*>(self->field_FC.get(), 21, {&math3.field_24});
    const double value_104 = self->field_14C.field_10;
    math3.field_14 = floatOf(result3->field_0);
    at<s32>(&math3, 24) = result3->field_4;
    math3.field_1C = result3->field_8;
    auto* child_FC2 = self->field_FC.get();
    math3.field_20 = result3->field_C;
    math3.field_20 = bitsOf(float(value_104));
    callVirtual(child_FC2, 20, {&math3.field_14});
    callVirtual(self->field_100.get(), 20, {&math3.field_14});
    callVirtual(self->field_104.get(), 20, {&math3.field_14});
    callVirtual(self->field_108.get(), 20, {&math3.field_14});
    callVirtual(self->field_10C.get(), 20, {&math3.field_14});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_UpdateOrderLabels), "auto_ai", "HudFormationScreen_UpdateOrderLabels", GAME_MEMBER(HudFormationScreen_UpdateOrderLabels)},
};
extern "C" const x32::Fn k3a_00536A90 = GAME_MEMBER(HudFormationScreen_UpdateOrderLabels); extern "C" void k3_00536A90(x32::Cpu& c) { k3a_00536A90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
