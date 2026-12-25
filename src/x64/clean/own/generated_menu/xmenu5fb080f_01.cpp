// xmenu5fb080f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xmenu5fb080f_calls.h"

namespace game::xmenu5fb080f {
namespace {
// 5FB080
// to polish: block left with break, long
void HudOrderScreen_Idle(HudOrderScreen* self, Math* math, Unit* unit2) {
    auto* unit3 = g_E188D8.get();
    if (!unit3 && self->field_4 != u8(addressOf(unit3)) && self->state == 236) {
        exe::HudLimboScreen_PollRespawnInput();
        return;
    }
    auto* inGameInterface = g_E198C4.get();
    if (inGameInterface->screenConstructed->field_1C == 1) return;
    const s32 value_20 = inGameInterface->field_20;
    if (value_20 == 43 || value_20 == 44 || value_20 == 45 || value_20 == 41) return;
    if (unit3 && callVirtual<bool>(unit3, 23, {24}) && g_E188D8->field_3B0 != 0) {
        if (self->field_4 != 0) exe::InGameInterface_CollapseOverlays(g_E198C4, 1, 1);
        return;
    }
    InGameInterface* inGameInterface2{};
    if (exe::InputAction_WasPressedThisFrame(75)) {
        inGameInterface2 = g_E198C4.get();
        auto* child_60 = inGameInterface2->field_60.get();
        if (child_60->field_5 != 0 && child_60->field_70 != 0) return;
        if (g_E188A8->field_19C4 != 0) {
            if (exe::InputAction_WasPressedThisFrame(209)) return;
            inGameInterface2 = g_E198C4.get();
        }
        if (!exe::PointerVector_IsEmpty(game::exe::var::screens::level3List)) {
            if (exe::function_6529E0(inGameInterface2->hudSupportManagerScreen_BC) && !exe::HudSupportManagerScreen_IsMode2(g_E198C4->hudSupportManagerScreen_BC)) {
                auto* hudSupportManagerScreen_BC = g_E198C4->hudSupportManagerScreen_BC.get();
                if (exe::function_6529E0(hudSupportManagerScreen_BC)) {
                    hudSupportManagerScreen_BC = g_E198C4->hudSupportManagerScreen_BC.get();
                    exe::function_6529B0(hudSupportManagerScreen_BC, 1);
                }
                auto* singleton = exe::MenuPromptScreen_GetSingleton(hudSupportManagerScreen_BC);
                if (singleton->field_25C == 0) exe::InGameInterface_CollapseOverlays(g_E198C4, 0, 1);
                return;
            }
            inGameInterface2 = g_E198C4.get();
        }
        if (g_E188A8->field_19C4 == 0) {
            exe::InGameInterface_LeaveUnitRequestLevel(inGameInterface2);
            return;
        }
        if (exe::function_6529E0(inGameInterface2->hudSupportManagerScreen_BC) || exe::HudSupportManagerScreen_IsMode2(g_E198C4->hudSupportManagerScreen_BC)) {
            inGameInterface2 = g_E198C4.get();
            exe::InGameInterface_LeaveUnitRequestLevel(inGameInterface2);
            return;
        }
        inGameInterface2 = g_E198C4.get();
        auto* hudHintsScreen_A8 = inGameInterface2->hudHintsScreen_A8.get();
        if (hudHintsScreen_A8->shown != 0 && hudHintsScreen_A8->pausing != 0) {
            exe::InGameInterface_LeaveUnitRequestLevel(inGameInterface2);
            return;
        }
        exe::InGameInterface_RequestSceneForScreen54(inGameInterface2);
        return;
    }
    if (exe::InputAction_WasPressedThisFrame(136) && (g_E188A8->field_19C4 == 0 || !exe::InputManager_WasActionPressed(196)) && exe::Unit_IsKind9Or45Or46(g_E188D8)) {
        unit2 = g_E188D8.get();
        if (exe::Unit_IsRoleOpenToSlot(unit2, 8, g_E188A8->localPlayer)) {
            if (exe::UnitInstance_IsLocalPlayerRole(unit2, 0)) {
                exe::InGameInterface_CollapseOverlays(g_E198C4, 1, 1);
                const bool isBaseScreenActive = exe::InGameInterface_IsBaseScreenActive(g_E198C4);
                inGameInterface2 = g_E198C4.get();
                if (isBaseScreenActive) {
                    exe::InGameInterface_LeaveUnitRequestLevel(inGameInterface2);
                    return;
                }
                exe::InGameInterface_PushControlledUnitRequest(inGameInterface2);
                return;
            }
            if (g_E188A8->field_19C4 != 0) {
                exe::InGameInterface_CollapseOverlays(g_E198C4, 1, 1);
                exe::InGameInterface_PushControlledUnitRequest(g_E198C4);
            }
        }
    }
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    if (self->field_4 == 0) {
        Game* game2{};
        do {
            if (exe::InputAction_WasPressedThisFrame(236)) {
                auto* unit4 = g_E188D8.get();
                if (unit4) {
                    game2 = g_E188A8.get();
                    if (!exe::Unit_IsRoleOpenToSlot(unit4, 0, game2->localPlayer)) break;
                    if (!exe::function_6529E0(g_E198C4->hudSupportManagerScreen_BC)) {
                        auto* inGameInterface3 = g_E198C4.get();
                        const bool hasPendingOrder = exe::HudOrderScreen_HasPendingOrder(inGameInterface3->hudOrderScreen_78);
                        if (!hasPendingOrder && inGameInterface3->field_5C->field_5 == hasPendingOrder) {
                            if (g_F8898C > 1) {
                                exe::NativeString_Assign(&string, kText_ORDER1STUSE);
                                const u32 value = (addressOf(math) & 0xFFFFFF00u) | !exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string);
                                exe::NativeString_DestroyStorage(&string);
                                if (u8(value) != 0) {
                                    exe::NativeString_Assign(&string, kText_ORDER1STUSE);
                                    exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string, 1);
                                    exe::NativeString_DestroyStorage(&string);
                                    return;
                                }
                                math = pointer<Math>((value & 0xFFFFFF00u) | exe::NativeString_EqualsCStringInsensitive(exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string), kText_ORDER1STUSE));
                                exe::NativeString_DestroyStorage(&string);
                                if (u8(addressOf(math)) != 0) return;
                            }
                            self->field_81 = 1;
                            self->field_82 = 0;
                            self->field_68.field_0 = float(0.0);
                            self->field_6C.field_0 = float(0.0);
                            self->state = 236;
                            self->mapPing_88.address = 0;
                            exe::InGameInterface_CollapseOverlays(g_E198C4, 1, 0);
                            exe::InGameInterface_LeaveUnitRequestLevel(g_E198C4);
                            exe::FrontEndScreen_Close(g_E198C4->hudOrderScreen_78);
                            exe::FrontEndScreen_MarkVisibleAndRefresh(self);
                            exe::FrontEndScreens_SetLevel3Set(59, 0);
                            exe::GameInputContexts_PushLevel(g_E188A8, 24, 25, 0);
                            exe::HudOrderScreen_HideAll(self);
                            const bool result = callVirtual<bool>(g_E188D8.get(), 23, {24});
                            auto* unit5 = g_E188D8.get();
                            if (!result) {
                                if (!callVirtual<bool>(unit5, 23, {6})) return;
                                auto* unit6 = g_E188D8.get();
                                if (::units::roleOf(unit6).group == 0) {
                                    if ((g_E188A8->sessionMode != 0 || self->field_8C != 0) && exe::Unit_WithinFriendlyCaptureRadius(unit6)) {
                                        callVirtual(self->field_28.get(), 13, {1});
                                    }
                                }
                                else {
                                    if (exe::Unit_DirectorFlagsAllow(4, unit6)) callVirtual(self->field_2C.get(), 13, {1});
                                    if (exe::Unit_DirectorFlagsAllow(8, g_E188D8)) callVirtual(self->field_18.get(), 13, {1});
                                }
                                if (exe::Unit_DirectorFlagsAllow(16, g_E188D8)) {
                                    auto* object = self->permanent == 0 ? self->field_10.get() : self->field_C.get();
                                    callVirtual(object, 13, {1});
                                }
                                if (exe::HudOrder_CanAttackMove()) {
                                    callVirtual(self->field_24.get(), 13, {1});
                                    callVirtual(self->field_1C.get(), 13, {0});
                                    return;
                                }
                                if (exe::ControlledTarget(g_E188D8) != 0u) callVirtual(self->field_1C.get(), 13, {1});
                                return;
                            }
                            auto* castToSquadron = exe::Unit_CastToSquadron(unit5);
                            if (!castToSquadron) return;
                            if (exe::Unit_DirectorFlagsAllow(64, g_E188D8)) {
                                exe::GuiText_SetLocalisedCString(self->guiText_58, math, s32(game::exe::var::strings::empty), 1);
                                exe::HudOrder_ResolveReturnToBase(&string);
                                const s32 length2 = string.length;
                                if (length2 != 0) {
                                    auto* object2 = length2 != game::exe::var::ship::moveCommand ? self->field_30.get() : self->field_34.get();
                                    callVirtual(object2, 13, {1});
                                }
                            }
                            u32 controlledTarget{};
                            do {
                                Object_18* child_1C{};
                                if (!exe::Unit_DirectorFlagsAllow(128, g_E188D8)) {
                                    controlledTarget = exe::ControlledTarget(g_E188D8);
                                    if (controlledTarget == 0u) break;
                                    child_1C = self->field_1C.get();
                                }
                                else {
                                    child_1C = self->field_20.get();
                                }
                                controlledTarget = callVirtual<u32>(child_1C, 13, {1});
                            } while (false);
                            if (castToSquadron->field_3CC > 0) {
                                controlledTarget = exe::Unit_DirectorFlagsAllow(256, g_E188D8);
                                if (u8(controlledTarget) != 0) controlledTarget = callVirtual<u32>(self->field_14.get(), 13, {1});
                            }
                            callVirtual(self->field_10.get(), 13, {(controlledTarget & 0xFFFFFF00u) | (self->permanent == 0)});
                            callVirtual(self->field_C.get(), 13, {self->permanent});
                            return;
                        }
                    }
                }
            }
            game2 = g_E188A8.get();
        } while (false);
        if (game2->field_19C4 == 0 || game2->sessionMode == 0 || exe::Clock_F88C28AheadOfFixedStep() || !exe::InputAction_WasPressedThisFrame(265)) {
            return;
        }
        self->state = 265;
        exe::InGameInterface_CollapseOverlays(g_E198C4, 0, 1);
        exe::FrontEndScreen_MarkVisibleAndRefresh(self);
        exe::FrontEndScreens_SetLevel3Set(59, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 24, 0);
        return;
    }
    if (self->field_82 == 0) {
        exe::HudWeaponGroupScreen_Resume(g_E198C4->hudWeaponGroupScreen_50, unit2);
        g_E198C4->field_68->field_190 = 0;
        exe::HudShipScreen45_ClearTimedEntry(g_E198C4->screenConstructed);
    }
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    Math math2{};
    Math math3{};
    Math math4{};
    Math math5{};
    Math math6{};
    Math math7{};
    if (self->state == 236 && self->field_82 == 0) {
        do {
            local.field_0 = g_E188A8->frameTime;
            math6.field_0 = exe::InputManager_GetActionHoldTime(260);
            math7.field_0 = exe::InputManager_GetActionHoldTime(261);
            math4.field_0 = exe::InputManager_GetActionHoldTime(284);
            math5.field_0 = exe::InputManager_GetActionHoldTime(285);
            math3.field_0 = exe::InputManager_GetActionHoldTime(294);
            math2.field_0 = exe::InputManager_GetActionHoldTime(295);
            string.length = bitsOf(exe::Math_AbsFloatByRef_Provisional(&math2));
            const double provisional = exe::Math_AbsFloatByRef_Provisional(&math3);
            double value_0{};
            if (provisional + floatOf(string.length) > 0.800000011920929) {
                const double value_02 = math2.field_0;
                if (0.0 > value_02) {
                    self->field_5C = 0;
                    math2.field_0 = self->field_64;
                    self->field_5D = 1;
                    const double value_03 = math2.field_0;
                    self->field_5E = 0;
                    self->field_68.field_0 = float(0.0);
                    if (0.10000000149011612 > value_03) {
                        self->field_60 = float(0.0);
                        self->field_64 = float(-0.5);
                        value_0 = -0.8999999761581421;
                    }
                    else {
                        self->field_64 = float(value_03 - local.field_0);
                        value_0 = 0.0;
                    }
                }
                else {
                    if (!(value_02 > 0.0)) {
                        const double value_04 = math3.field_0;
                        if (0.0 > value_04) {
                            const double value_60 = self->field_60;
                            self->field_5C = 0;
                            self->field_5D = 1;
                            self->field_5E = 0;
                            math2.field_0 = float(value_60);
                            self->field_6C.field_0 = float(0.0);
                            if (!(value_60 > -0.009999999776482582)) {
                                const double value_05 = math2.field_0;
                                self->field_68.field_0 = float(0.0);
                                self->field_60 = float(value_05 + local.field_0);
                                break;
                            }
                            self->field_60 = float(0.5);
                            self->field_64 = float(0.0);
                            self->field_68.field_0 = float(-0.8999999761581421);
                            break;
                        }
                        if (!(value_04 > 0.0)) break;
                        const double value_602 = self->field_60;
                        self->field_5C = 0;
                        self->field_5D = 1;
                        self->field_5E = 0;
                        math2.field_0 = float(value_602);
                        self->field_6C.field_0 = float(0.0);
                        if (!(0.009999999776482582 > value_602)) {
                            const double value_06 = math2.field_0;
                            self->field_68.field_0 = float(0.0);
                            self->field_60 = float(value_06 - local.field_0);
                            break;
                        }
                        self->field_60 = float(-0.5);
                        self->field_64 = float(0.0);
                        self->field_68.field_0 = float(0.8999999761581421);
                        break;
                    }
                    const double value_64 = self->field_64;
                    self->field_5C = 0;
                    self->field_5D = 1;
                    self->field_5E = 0;
                    math2.field_0 = float(value_64);
                    self->field_68.field_0 = float(0.0);
                    if (value_64 > -0.009999999776482582) {
                        self->field_60 = float(0.0);
                        self->field_64 = float(0.5);
                        value_0 = 0.8999999761581421;
                    }
                    else {
                        self->field_64 = float(double(math2.field_0) + local.field_0);
                        value_0 = 0.0;
                    }
                }
            }
            else {
                math2.field_0 = exe::Math_AbsFloatByRef_Provisional(&math5);
                math3.field_0 = exe::Math_AbsFloatByRef_Provisional(&math4);
                at<double>(&local, 0) = double(math3.field_0) + math2.field_0;
                string.length = bitsOf(exe::Math_AbsFloatByRef_Provisional(&math7));
                const double provisional2 = exe::Math_AbsFloatByRef_Provisional(&math6);
                const double value2 = provisional2 + floatOf(string.length);
                const double value3 = at<double>(&local, 0);
                if (value3 > value2) {
                    self->field_5C = 1;
                    self->field_5D = 0;
                    const double value_07 = math4.field_0;
                    self->field_5E = 0;
                    math4.field_0 = float(value_07 / 3.0 + self->field_68.field_0);
                    self->field_68.field_0 = math4.field_0;
                    math5.field_0 = float(math5.field_0 / 3.0 + self->field_6C.field_0);
                    self->field_6C.field_0 = math5.field_0;
                    if (!(math3.field_0 > math2.field_0)) {
                        if (math5.field_0 > 0.550000011920929) {
                            self->field_6C.field_0 = float(0.6000000238418579);
                            self->field_68.field_0 = float(0.0);
                        }
                        if (!(-0.550000011920929 > self->field_6C.field_0)) break;
                        self->field_6C.field_0 = float(-0.6000000238418579);
                        self->field_68.field_0 = float(0.0);
                        break;
                    }
                    if (math4.field_0 > 0.550000011920929) {
                        self->field_68.field_0 = float(0.6000000238418579);
                        self->field_6C.field_0 = float(0.0);
                    }
                    if (!(-0.550000011920929 > self->field_68.field_0)) break;
                    self->field_68.field_0 = float(-0.6000000238418579);
                    value_0 = 0.0;
                }
                else if (value2 > value3) {
                    self->field_68.field_0 = math6.field_0;
                    value_0 = math7.field_0;
                    self->field_5C = 0;
                    self->field_5D = 0;
                    self->field_5E = 1;
                }
                else {
                    if (value3 != value2) break;
                    if (self->field_5D != 0) {
                        math = &self->field_6C;
                        if (0.5899999737739563 > exe::Math_AbsFloatByRef_Provisional(math)) {
                            auto* math8 = &self->field_68;
                            if (0.5899999737739563 > exe::Math_AbsFloatByRef_Provisional(math8)) {
                                math->field_0 = float(0.0);
                                math8->field_0 = float(0.0);
                                self->field_60 = float(0.0);
                                self->field_64 = float(0.0);
                            }
                        }
                    }
                    if (self->field_5E == 0) break;
                    self->field_68.field_0 = float(0.0);
                    value_0 = 0.0;
                }
            }
            self->field_6C.field_0 = float(value_0);
        } while (false);
        auto* math9 = &self->field_6C;
        if (0.4000000059604645 > exe::Math_AbsFloatByRef_Provisional(math9) && 0.4000000059604645 > exe::Math_AbsFloatByRef_Provisional(&self->field_68)) {
            self->mapPing_88.address = 0;
        }
        else {
            math = &self->field_68;
            string.length = bitsOf(exe::Math_AbsFloatByRef_Provisional(math9));
            const double provisional3 = exe::Math_AbsFloatByRef_Provisional(math);
            if (floatOf(string.length) > provisional3) {
                string.length = bitsOf(math9->field_0);
                const double length3 = floatOf(string.length);
                if (length3 > 0.4000000059604645) {
                    if (callVirtual<bool>(self->field_14.get(), 14) || callVirtual<bool>(self->field_18.get(), 14)) {
                        self->mapPing_88.address = addressOf(pointer<MapPing>(0x2));
                    }
                }
                else if (-0.4000000059604645 > length3 && (callVirtual<bool>(self->field_1C.get(), 14) || callVirtual<bool>(self->field_20.get(), 14) || callVirtual<bool>(self->field_24.get(), 14))) {
                    self->mapPing_88.address = addressOf(pointer<MapPing>(0x1));
                }
            }
            else {
                string.length = bitsOf(math->field_0);
                const double length4 = floatOf(string.length);
                if (length4 > 0.4000000059604645) {
                    if (callVirtual<bool>(self->field_28.get(), 14) || callVirtual<bool>(self->field_2C.get(), 14) || callVirtual<bool>(self->field_30.get(), 14) || callVirtual<bool>(self->field_34.get(), 14)) {
                        self->mapPing_88.address = addressOf(pointer<MapPing>(0x4));
                    }
                }
                else if (-0.4000000059604645 > length4 && (callVirtual<bool>(self->field_10.get(), 14) || callVirtual<bool>(self->field_C.get(), 14))) {
                    self->mapPing_88.address = addressOf(pointer<MapPing>(0x3));
                }
            }
        }
        callVirtual(self->pages.get(), 13, {0});
        callVirtual(self->field_48.get(), 13, {0});
        callVirtual(self->field_4C.get(), 13, {0});
        callVirtual(self->field_50.get(), 13, {0});
        callVirtual(self->field_54.get(), 13, {0});
        auto* mapPing_88 = self->mapPing_88.get();
        if (mapPing_88 == pointer<MapPing>(0x3)) {
            callVirtual(self->pages.get(), 13, {1});
            auto* pages = self->pages.get();
            string.length = bitsOf(float(1.0));
            string.characters.address = bitsOf(float(1.0));
            at<float>(&string, 8) = float(1.0);
            at<float>(&string, 12) = float(1.0);
            callVirtual(pages, 20, {&string});
            if (!callVirtual<bool>(self->field_C.get(), 14)) {
                if (callVirtual<bool>(self->field_10.get(), 14)) {
                    exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_defensive, 1);
                }
            }
            else {
                exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_aggressive, 1);
            }
        }
        else if (mapPing_88 == pointer<MapPing>(0x4)) {
            callVirtual(self->field_48.get(), 13, {1});
            auto* child_48 = self->field_48.get();
            string.length = bitsOf(float(1.0));
            string.characters.address = bitsOf(float(1.0));
            at<float>(&string, 8) = float(1.0);
            at<float>(&string, 12) = float(1.0);
            callVirtual(child_48, 20, {&string});
            if (!callVirtual<bool>(self->field_28.get(), 14)) {
                if (!callVirtual<bool>(self->field_34.get(), 14)) {
                    if (!callVirtual<bool>(self->field_30.get(), 14)) {
                        if (callVirtual<bool>(self->field_2C.get(), 14)) {
                            exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_shipleaveformation, 1);
                        }
                    }
                    else {
                        exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_planeretreat, 1);
                    }
                }
                else {
                    exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_planelanding, 1);
                }
            }
            else {
                exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_shipsell, 1);
            }
        }
        else if (mapPing_88 == pointer<MapPing>(0x1)) {
            callVirtual(self->field_4C.get(), 13, {mapPing_88});
            auto* child_4C = self->field_4C.get();
            string.length = bitsOf(float(1.0));
            string.characters.address = bitsOf(float(1.0));
            at<float>(&string, 8) = float(1.0);
            at<float>(&string, 12) = float(1.0);
            callVirtual(child_4C, 20, {&string});
            if (!callVirtual<bool>(self->field_20.get(), 14)) {
                if (!callVirtual<bool>(self->field_24.get(), 14)) {
                    if (callVirtual<bool>(self->field_1C.get(), 14)) {
                        exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_shipplanemove, 1);
                    }
                }
                else {
                    exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_shipattack, 1);
                }
            }
            else {
                exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_planeattack, 1);
            }
        }
        else if (mapPing_88 == pointer<MapPing>(0x2)) {
            callVirtual(self->field_50.get(), 13, {1});
            auto* child_50 = self->field_50.get();
            string.length = bitsOf(float(1.0));
            string.characters.address = bitsOf(float(1.0));
            at<float>(&string, 8) = float(1.0);
            at<float>(&string, 12) = float(1.0);
            callVirtual(child_50, 20, {&string});
            if (!callVirtual<bool>(self->field_18.get(), 14)) {
                if (callVirtual<bool>(self->field_14.get(), 14)) {
                    exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_planeregroup, 1);
                }
            }
            else {
                exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_shipformation, 1);
            }
        }
        else if (!mapPing_88) {
            callVirtual(self->pages.get(), 13, {mapPing_88});
            callVirtual(self->field_48.get(), 13, {0});
            callVirtual(self->field_4C.get(), 13, {0});
            callVirtual(self->field_50.get(), 13, {0});
            callVirtual(self->field_54.get(), 13, {1});
            auto* child_54 = self->field_54.get();
            at<float>(&string, 28) = float(1.0);
            at<float>(&string, 32) = float(1.0);
            at<float>(&string, 36) = float(1.0);
            at<float>(&string, 40) = float(1.0);
            callVirtual(child_54, 20, {advance(&string, 28)});
            exe::GuiText_SetLocalisedCString(self->guiText_58, math, kText_ingame_orders_cancel, 1);
            self->mapPing_88.address = 0;
        }
    }
    do {
        if ((exe::InputAction_WasPressedThisFrame(241) || exe::InputAction_WasPressedThisFrame(242) || exe::InputAction_WasPressedThisFrame(243) || exe::InputAction_WasPressedThisFrame(244)) && self->state == 265) {
            MapPing* mapPing{};
            s32 value_554{};
            s32 value_558{};
            if (!exe::InputAction_WasPressedThisFrame(243)) {
                if (!exe::InputAction_WasPressedThisFrame(244)) break;
                auto* child_542 = g_E198C4->field_54.get();
                value_554 = child_542->field_554;
                value_558 = child_542->field_558;
                mapPing = pointer<MapPing>(0x2);
            }
            else {
                auto* child_543 = g_E198C4->field_54.get();
                value_554 = child_543->field_554;
                value_558 = child_543->field_558;
                mapPing = pointer<MapPing>(0x1);
            }
            exe::MapPing_SendLocal(mapPing, value_554, value_558);
        }
    } while (false);
    if (!exe::InputAction_WasReleasedThisFrame(self->state)) return;
    const s32 state = self->state;
    if (state != 236) {
        if (state != 237 && state == 265) {
            auto* mapPing_882 = self->mapPing_88.get();
            s32 value_5542{};
            s32 value_5582{};
            if (mapPing_882 == pointer<MapPing>(0x1)) {
                auto* child_544 = g_E198C4->field_54.get();
                value_5542 = child_544->field_554;
                value_5582 = child_544->field_558;
            }
            else if (mapPing_882 == pointer<MapPing>(0x2)) {
                auto* child_545 = g_E198C4->field_54.get();
                value_5542 = child_545->field_554;
                value_5582 = child_545->field_558;
            }
            else {
                if (mapPing_882) return;
                auto* child_546 = g_E198C4->field_54.get();
                value_5542 = child_546->field_554;
                value_5582 = child_546->field_558;
                mapPing_882 = nullptr;
            }
            exe::MapPing_SendLocal(mapPing_882, value_5542, value_5582);
        }
        return;
    }
    self->field_81 = 0;
    self->field_82 = 1;
    self->field_70 = float(0.0);
    exe::HudHintsScreen_Dismiss(g_E198C4->hudHintsScreen_A8);
    exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
    if (self->mapPing_88.get() == pointer<MapPing>(0x3) && (callVirtual<bool>(self->field_C.get(), 14) || callVirtual<bool>(self->field_10.get(), 14))) {
        exe::HudOrderScreen_TogglePermanentOrder(self);
        return;
    }
    auto* mapPing_883 = self->mapPing_88.get();
    if (mapPing_883 == pointer<MapPing>(0x1)) {
        if (callVirtual<bool>(self->field_20.get(), 14) || callVirtual<bool>(self->field_24.get(), 14)) {
            exe::HudOrder_Attack();
            return;
        }
        if (callVirtual<bool>(self->field_1C.get(), 14)) {
            if (const auto target = exe::ControlledTarget(g_E188D8)) exe::HudOrder_IssueMoveToEntity(target);   // memreview: it may be lost while the wheel is open
        }
        return;
    }
    if (mapPing_883 == pointer<MapPing>(0x2)) {
        Unit* unit7{};
        do {
            if (callVirtual<bool>(g_E188D8.get(), 23, {6})) {
                unit7 = g_E188D8.get();
                if (::units::roleOf(unit7).group == 0) break;
                if (callVirtual<bool>(self->field_18.get(), 14)) {
                    exe::HudOrderScreen_Close(self);
                    exe::HudOrder_OpenSubmenu();
                    return;
                }
            }
            unit7 = g_E188D8.get();
        } while (false);
        if (callVirtual<bool>(unit7, 23, {24}) && callVirtual<bool>(self->field_14.get(), 14)) exe::HudOrder_Regroup();
        return;
    }
    if (mapPing_883 == pointer<MapPing>(0x4)) {
        if (callVirtual<bool>(g_E188D8.get(), 23, {6}) && ::units::roleOf(g_E188D8.get()).group != 0 && callVirtual<bool>(self->field_2C.get(), 14)) {
            if (g_E198C4->field_5C->field_4 == 0) exe::HudOrder_LeaveOrDisband();
            return;
        }
        if ((exe::Game_GetEffectiveGameMode(g_E188A8) == 8 && self->field_8C != 0 && callVirtual<bool>(self->field_28.get(), 14)) || (exe::Game_GetEffectiveGameMode(g_E188A8) != 8 || self->field_8C != 0) && exe::Unit_WithinFriendlyCaptureRadius(g_E188D8) && callVirtual<bool>(self->field_28.get(), 14)) {
            exe::HudOrder_LeaveUnit();
            return;
        }
        if (callVirtual<bool>(g_E188D8.get(), 23, {24}) && callVirtual<bool>(self->field_30.get(), 14)) {
            exe::HudOrder_ReleaseAndReturnToBase();
            return;
        }
        if (callVirtual<bool>(g_E188D8.get(), 23, {24}) && callVirtual<bool>(self->field_34.get(), 14)) exe::HudOrder_IssueReturnToBase();
    }
}

// ---- functions whose arguments come in registers
void enter_5FB080(Cpu& c) { enterPrivate(c, 0, [&] { return HudOrderScreen_Idle(incoming<HudOrderScreen*>(c.ecx), incoming<Math*>(c.ebx), incoming<Unit*>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudOrderScreen_Idle), "auto_menu", "HudOrderScreen_Idle", enter_5FB080},
};
const bool installed = install(rows);
}  // namespace
}
