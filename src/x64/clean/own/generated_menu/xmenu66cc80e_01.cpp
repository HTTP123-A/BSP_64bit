// xmenu66cc80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/input/device_owner/state.h"
#include "xmenu66cc80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu66cc80e {
namespace {
// 66CC80
void function_66CC80(s32 value, Object_1* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_66CC80(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_664450(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 66DC90
void function_66DC90(s32 value, Object_3* object) {
    u32 local[2]{};
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_66DC90(value, object->field_8);
            auto* child_4 = object->field_14.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_14;
            exe::function_6641B0(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 6723F0
void HudSupportManagerScreen_StepCloseFade(HudSupportManagerScreen* self, float x1) {
    const float x = self->field_28C - x1;
    self->field_28C = x;
    if (0.0f > x) self->field_28C = 0.0f;
    if (self->field_28C > 0.5f) {
        auto* object = &self->half;
        s32 value = 4;
        for (;;) {
            const float x_28C = self->field_28C;
            exe::GuiWidget_SetAlphaRecursive(object->guiWidget_0, x_28C + x_28C - 1.0f);
            object = advance(object, 4);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    else {
        exe::HudSupportManagerScreen_RefreshView(self);
        self->field_30C = 0;
        auto* object2 = &self->half;
        s32 value3 = 4;
        for (;;) {
            const float x_28C2 = self->field_28C;
            exe::GuiWidget_SetAlphaRecursive(object2->guiWidget_0, 1.0f - (x_28C2 + x_28C2));
            object2 = advance(object2, 4);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
    }
    if (self->field_28C == 0.0f) {
        self->field_2B1 = 1;
        self->field_288 = 0;
    }
}

// 6735D0
// to polish: long
HudSupportManagerScreen* HudSupportManagerScreen_Construct(HudSupportManagerScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->record = kTable_HudSupportManagerScreen;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    auto* object = &self->field_34;
    object->field_4 = exe::function_6593A0();
    object->field_8 = 0;
    auto* object2 = &self->field_40;
    auto* result = exe::function_659B90();
    object2->field_4.address = addressOf(result);
    result->field_21 = 1;
    auto* child_4 = object2->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object2->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object2->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object2->field_8 = 0;
    auto* object3 = &self->field_50;
    auto* result2 = exe::function_659B40();
    object3->field_4.address = addressOf(result2);
    result2->field_15 = 1;
    auto* child_44 = object3->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object3->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object3->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object3->field_8 = 0;
    auto* object4 = &self->field_15C;
    object4->field_4 = exe::function_659480();
    object4->field_8 = 0;
    auto* object5 = &self->newUnits;
    object5->field_4 = exe::function_659550();
    object5->field_8 = 0;
    auto* object6 = &self->knownUnits;
    object6->field_4 = exe::function_659550();
    object6->field_8 = 0;
    self->field_20C = 0;
    self->field_210 = 0;
    self->field_214 = 0;
    self->field_21C = 0;
    self->field_218 = 1;
    self->field_208 = kTable_ObserverHandleDerived;
    self->field_224 = kTable_HudSupportManagerScreen_;
    self->field_228 = 0;
    self->field_22C = 0;
    self->field_230 = -1;
    self->field_24C = 15;
    self->field_248 = 0;
    self->field_238 = 0;
    self->field_250 = 0;
    self->field_254 = 0;
    self->field_25C = 0;
    self->field_260 = 0;
    self->field_264 = 0;
    self->field_26C = 0;
    self->field_268 = 1;
    self->field_258 = kTable_FrontEndManager;
    auto* object7 = &self->field_270;
    object7->field_4 = exe::function_6595C0();
    object7->field_8 = 0;
    auto* object8 = &self->field_27C;
    object8->field_4 = exe::function_659350();
    object8->field_8 = 0;
    auto* object9 = &self->field_2E4;
    object9->field_4 = exe::function_659630();
    object9->field_8 = 0;
    auto* object10 = &self->field_2F0;
    object10->field_4 = exe::function_659630();
    object10->field_8 = 0;
    auto* object11 = &self->allSites;
    self->entryCursor = 0;
    self->selectedNode = 0;
    object11->field_4 = exe::function_6596A0();
    object11->field_8 = 0;
    auto* object12 = &self->sites;
    object12->field_4 = exe::function_6596A0();
    object12->field_8 = 0;
    auto* object13 = &self->field_35C;
    self->siteCursor = 0;
    self->field_354 = 0;
    object13->field_4 = exe::function_59FD60();
    object13->field_8 = 0;
    auto* object14 = &self->field_370;
    object14->field_4 = exe::function_4E79F0();
    object14->field_8 = 0;
    auto* object15 = &self->field_37C;
    object15->field_4 = exe::function_6596C0();
    object15->field_8 = 0;
    auto* object16 = &self->field_388;
    object16->field_4 = exe::function_6596C0();
    object16->field_8 = 0;
    auto* object17 = &self->field_394;
    object17->field_4 = exe::function_4870F0();
    object17->field_8 = 0;
    auto* object18 = &self->field_3AC;
    object18->field_4 = exe::function_4C1630();
    object18->field_8 = 0;
    auto* object19 = &self->field_3B8;
    object19->field_4 = exe::function_4C1630();
    object19->field_8 = 0;
    auto* object20 = &self->field_3C4;
    object20->field_4 = exe::function_4C1630();
    object20->field_8 = 0;
    auto* object21 = &self->field_3E0;
    object21->field_4 = exe::function_659760();
    object21->field_8 = 0;
    auto* object22 = &self->field_3EC;
    object22->field_4 = exe::function_659760();
    object22->field_8 = 0;
    auto* object23 = &self->markers;
    auto* result3 = exe::function_659EB0();
    object23->field_4.address = addressOf(result3);
    result3->field_15 = 1;
    auto* child_47 = object23->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object23->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object23->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object23->field_8 = 0;
    auto* object24 = &self->field_408;
    auto* result4 = exe::function_659F40();
    object24->field_4.address = addressOf(result4);
    result4->field_1D = 1;
    auto* child_410 = object24->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object24->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object24->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object24->field_8 = 0;
    auto* object25 = &self->field_414;
    auto* result5 = exe::function_5828E0();
    object25->field_4.address = addressOf(result5);
    result5->field_15 = 1;
    auto* child_413 = object25->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object25->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object25->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object25->field_8 = 0;
    auto* object26 = &self->field_420;
    auto* result6 = exe::function_5828E0();
    object26->field_4.address = addressOf(result6);
    result6->field_15 = 1;
    auto* child_416 = object26->field_4.get();
    child_416->field_4.address = addressOf(child_416);
    auto* child_417 = object26->field_4.get();
    child_417->field_0.address = addressOf(child_417);
    auto* child_418 = object26->field_4.get();
    child_418->field_8.address = addressOf(child_418);
    object26->field_8 = 0;
    auto* object27 = &self->field_42C;
    auto* result7 = exe::function_659F90();
    object27->field_4.address = addressOf(result7);
    result7->field_15 = 1;
    auto* child_419 = object27->field_4.get();
    child_419->field_4.address = addressOf(child_419);
    auto* child_420 = object27->field_4.get();
    child_420->field_0.address = addressOf(child_420);
    auto* child_421 = object27->field_4.get();
    child_421->field_8.address = addressOf(child_421);
    object27->field_8 = 0;
    return self;
}

// 67B110
s32 HudTacticalSheetScreen_Register(HudTacticalSheetScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_TacticalSheetGui));
    self->buffers.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    return callVirtual<s32>(self->buffers.get(), 13 /* SetVisible */, {0});
}

// 67B1D0
s32 HudTacticalSheetScreen_Enter(HudTacticalSheetScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Main_Listbox));
    auto* childByName = exe::GuiWidget_FindChildByName(self->buffers, &string, 1);
    string.destroy();
    exe::GuiListbox_SetListener(childByName, &self->format);
    callVirtual(childByName, 13 /* SetVisible */, {1});
    return callVirtual<s32>(childByName, 24 /* SetActive */, {1});
}

// 67B450
void HudScreenSlot24_Exit(HudScreenSlot24* self) {
    auto* missionEntity_4C = self->missionEntity_4C.get();
    if (missionEntity_4C) {
        exe::MissionEntity_Kill(missionEntity_4C, 2);
        self->missionEntity_4C.address = 0;
    }
    auto* missionEntity_50 = self->missionEntity_50.get();
    if (missionEntity_50) {
        exe::MissionEntity_Kill(missionEntity_50, 2);
        self->missionEntity_50.address = 0;
    }
    exe::InGameInterface_ApplyPendingLevelChange(g_E198C4);
    const s32 value_1C = self->field_1C;
    exe::RenderService_SetTransition(g_F8D39C, value_1C, self->field_20, self->field_24, 0, 0, 0);
}

// 67B7E0
void HudScreenSlot24_Update(HudScreenSlot24* self, InGameInterface* applyPendingLevelChange, s32 extra, float x1) {
    if (g_F876A4 > self->field_54 + 0.25f) {
        auto* singleton = exe::InputManager_GetSingleton(self);
        applyPendingLevelChange = as<InGameInterface>(advance(singleton->field_4.get(), 8064));
        if (applyPendingLevelChange->field_28 == 0 || !(applyPendingLevelChange->field_24 > 0.0f)) {
            applyPendingLevelChange = pointer<InGameInterface>(exe::InGameInterface_ApplyPendingLevelChange(g_E198C4));
            if (u8(addressOf(applyPendingLevelChange)) == 0) {
                applyPendingLevelChange = g_E198C4.get();
                auto* child_9C = applyPendingLevelChange->field_9C.get();
                if (child_9C->field_20 == 0) {
                    applyPendingLevelChange = exe::InGameHudRoot_ForceSelectUnit(applyPendingLevelChange->screenConstructed, extra);
                    if (self->field_48 != 0) {
                        applyPendingLevelChange = g_E198C4->inGameInterface_4C.get();
                        const float x_44 = self->field_44;
                        applyPendingLevelChange->field_44 = self->field_40;
                        applyPendingLevelChange->field_48 = x_44;
                        part<u8>(applyPendingLevelChange->inGameInterface_4C, 0) = 1;
                    }
                }
                self->field_48 = 0;
            }
        }
    }
    auto* missionEntity_4C = self->missionEntity_4C.get();
    if (missionEntity_4C && x1 > 0.0f) {
        if (missionEntity_4C->field_C8 == 0) {
            applyPendingLevelChange = exe::EntityPose_RefreshWorld(missionEntity_4C, applyPendingLevelChange);
        }
        auto* missionEntity_4C2 = self->missionEntity_4C.get();
        const float x = (missionEntity_4C->field_FC - self->field_28) / x1;
        const float x2 = (missionEntity_4C->field_100 - self->field_2C) / x1;
        const float x3 = (missionEntity_4C->field_104 - self->field_30) / x1;
        if (missionEntity_4C2->field_C8 == 0) exe::EntityPose_RefreshWorld(missionEntity_4C2, applyPendingLevelChange);
        self->field_28 = missionEntity_4C2->field_FC;
        self->field_2C = missionEntity_4C2->field_100;
        self->field_30 = missionEntity_4C2->field_104;
        auto* singleton2 = exe::GameTuning_GetSingleton(0);
        auto* singleton3 = exe::GameTuning_GetSingleton(0);
        applyPendingLevelChange = exe::GameTuning_GetSingleton(0);
        auto* renderService = g_F8D39C.get();
        exe::RenderService_SetTransition(renderService, applyPendingLevelChange->field_D8, singleton3->field_DC, singleton2->field_E0, x, x2, x3);
    }
    auto* missionEntity_50 = self->missionEntity_50.get();
    if (!missionEntity_50 || !(x1 > 0.0f)) return;
    if (missionEntity_50->field_C8 == 0) {
        applyPendingLevelChange = exe::EntityPose_RefreshWorld(missionEntity_50, applyPendingLevelChange);
    }
    auto* missionEntity_502 = self->missionEntity_50.get();
    const float x4 = (missionEntity_50->field_FC - self->field_28) / x1;
    const float x5 = (missionEntity_50->field_100 - self->field_2C) / x1;
    const float x6 = (missionEntity_50->field_104 - self->field_30) / x1;
    if (missionEntity_502->field_C8 == 0) exe::EntityPose_RefreshWorld(missionEntity_502, applyPendingLevelChange);
    self->field_28 = missionEntity_502->field_FC;
    self->field_2C = missionEntity_502->field_100;
    self->field_30 = missionEntity_502->field_104;
    auto* singleton4 = exe::GameTuning_GetSingleton(0);
    auto* singleton5 = exe::GameTuning_GetSingleton(0);
    auto* singleton6 = exe::GameTuning_GetSingleton(0);
    const s32 value_D8 = singleton6->field_D8;
    exe::RenderService_SetTransition(g_F8D39C, value_D8, singleton5->field_DC, singleton4->field_E0, x4, x5, x6);
}

// 67BAA0
void HudScreenSlot24_Enter(HudScreenSlot24* self) {
    auto* missionEntity_4C = self->missionEntity_4C.get();
    self->field_38 = 0.0f;
    self->field_3C = 0.0f;
    if (missionEntity_4C) {
        missionEntity_4C->field_3F0 = 0.0f;
        missionEntity_4C->field_3F4 = 0.0f;
    }
    auto* renderService = g_F8D39C.get();
    exe::RenderService_GetTransition(renderService, &self->field_1C, &self->field_20, &self->field_24);
    auto* singleton = exe::GameTuning_GetSingleton(renderService);
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    auto* singleton3 = exe::GameTuning_GetSingleton(0);
    const s32 value_D8 = singleton3->field_D8;
    exe::RenderService_SetTransition(g_F8D39C, value_D8, singleton2->field_DC, singleton->field_E0, 0, 0, 0);
    exe::ControlledListener_Publish(0);
    self->field_54 = g_F876A4;
}

// 67C430
void HudBinocularsOverlayScreen_Register(HudBinocularsOverlayScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_binoculars));
    callVirtual(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0), 13 /* SetVisible */, {0});
    string.destroy();
    self->field_2C = 0;
    self->field_28 = 0;
    self->secondTarget = 0;
    self->field_20 = 0;
}

// 67C4F0
// to polish: block left with break
void HudUnitOrder_UpdateDirectTurnControls(HudUnitOrder* self, s32 arg1) {
    Math math5{};
    math5.field_0 = floatOf(arg1);
    auto* object_58 = g_F8BBF4.get();
    auto* child_70 = object_58->field_70.get();
    if (child_70) {
        Singleton* singleton = pointer<Singleton>(object_58->field_74 - s32(addressOf(child_70)) >> 2);
        if (singleton) {
            checked::checkIndex<4>(advance(object_58, 0x6C), 0);
            auto* object = (*object_58->field_70.get()).get();
            if (object) {
                if (input::historyOf(object).pressed(0x47)) {                             // the keyboard
                    exe::Singleton_Destroy(singleton);
                    exe::GameSettings_GetSingleton(0);
                }
                Object_57 local{};
                local.field_C = math5.field_0;
                exe::HudBinoculars_UpdateViewAndRecentre(self, local.field_C);
                auto* rudder = self->rudder.get();
                if (rudder) {
                    if (rudder->field_6C8 != 0) {
                        Math math{};
                        Math math2{};
                        Math math3{};
                        Math math4{};
                        do {
                            auto* singleton2 = exe::InputManager_GetSingleton(0);
                            math2.field_0 = singleton2->field_4->field_1BE4;
                            math.field_0 = float(1.0);
                            math3.field_0 = float(-1.0);
                            exe::Math_ClampInPlace(&math2, &math3, &math);
                            auto* singleton3 = exe::InputManager_GetSingleton(&math2);
                            math.field_0 = singleton3->field_4->field_1BB4;
                            math3.field_0 = float(1.0);
                            math4.field_0 = float(-1.0);
                            exe::Math_ClampInPlace(&math, &math4, &math3);
                            auto* singleton4 = exe::InputManager_GetSingleton(&math);
                            double value{};
                            if (!exe::InputAction_HasDeviceQuery1C(&singleton4->field_4->field_1B90)) {
                                value = self->unit.field_0 - double(math.field_0) * math5.field_0;
                            }
                            else {
                                if (!exe::InputManager_IsActionEnabled(147)) break;
                                const double value_0 = math.field_0;
                                if (0.0 >= value_0) {
                                    self->unit.field_0 = float(-0.0 - value_0);
                                    break;
                                }
                                value = -math.field_0 * 0.5;
                            }
                            self->unit.field_0 = float(value);
                        } while (false);
                        auto* singleton5 = exe::InputManager_GetSingleton(0);
                        auto* object2 = as<Object_51>(singleton5->field_4->items_3090);
                        const bool yes = object2->field_28 != 0 && object2->field_24 > 0.0;
                        math5.field_0 = float(1.0);
                        auto* math6 = &self->unit;
                        self->field_20 = yes;
                        math4.field_0 = float(-0.5);
                        exe::Math_ClampInPlace(math6, &math4, &math5);
                        const double value_02 = math2.field_0;
                        if (value_02 > 0.0) {
                            math5.field_0 = float(value_02);
                        }
                        else {
                            math5.field_0 = float(-0.0 - value_02);
                        }
                        do {
                            if (!(math5.field_0 > 0.10000000149011612)) {
                                const double value_03 = math.field_0;
                                if (value_03 > 0.0) {
                                    math5.field_0 = float(value_03);
                                }
                                else {
                                    math5.field_0 = float(-0.0 - value_03);
                                }
                                if (!(math5.field_0 > 0.10000000149011612) && self->field_20 == 0) break;
                            }
                            auto* rudder2 = self->rudder.get();
                            if (rudder2->field_1130 == 0 && exe::UnitInstance_IsLocalPlayerRole(rudder2, 0) && !exe::UnitInstance_IsLocalPlayerRole(self->rudder, 1)) {
                                exe::UnitInstance_SendRoleTransfer(self->rudder, 2, 1);
                            }
                        } while (false);
                        if (exe::UnitInstance_IsLocalPlayerRole(self->rudder, 1)) {
                            const s32 value_20 = self->field_20;
                            const double value2 = math6->field_0 * 4.0 + 0.49000000953674316;
                            local.field_8 = float(-0.0 - math2.field_0);
                            math5.field_0 = float(value2);
                            local.field_0 = math5.field_0;
                            auto* rudder3 = self->rudder.get();
                            math5.field_0 = float(std::floor(local.field_0));
                            math5.field_0 = float(math5.field_0 * 0.25);
                            part<float>(local.field_0, 4) = math5.field_0;
                            exe::UnitInstance_IssueOrder(rudder3, part<s32>(local.field_0, 4), local.field_8, value_20);
                        }
                    }
                    exe::HudWeaponGroupScreen_Update(g_E198C4->hudWeaponGroupScreen_50);
                    if (exe::UnitInstance_IsLocalPlayerRole(self->rudder, 1) && g_E188A8->field_19C4 != 0) {
                        exe::UnitInstance_SendRoleTransfer(self->rudder, 2, 0);
                    }
                }
            }
        }
    }
}

// 67CA80
void PressStartScreen_LoadLayout(PressStartScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FE_initial));
    self->promptElement.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
}

// ---- functions whose arguments come in registers
void enter_67B110(Cpu& c) { enterPrivate(c, 0, [&] { return HudTacticalSheetScreen_Register(incoming<HudTacticalSheetScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_67B7E0(Cpu& c) { enterPrivate(c, 1, [&] { return HudScreenSlot24_Update(incoming<HudScreenSlot24*>(c.ecx), incoming<InGameInterface*>(c.eax), incoming<s32>(c.edi), incomingArgument<float>(c, 0)); }); }
void enter_67CA80(Cpu& c) { enterPrivate(c, 0, [&] { return PressStartScreen_LoadLayout(incoming<PressStartScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_66CC80), "auto_menu", "function_66CC80", GAME_MEMBER(function_66CC80)},
    {EXE_ROW(fn::menu::fn_66DC90), "auto_menu", "function_66DC90", GAME_MEMBER(function_66DC90)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_StepCloseFade), "auto_menu", "HudSupportManagerScreen_StepCloseFade", GAME_MEMBER(HudSupportManagerScreen_StepCloseFade)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_Construct), "auto_menu", "HudSupportManagerScreen_Construct", GAME_MEMBER(HudSupportManagerScreen_Construct)},
    {s32(game::exe::fn::hud::BSP_HudTacticalSheetScreen_Register), "auto_menu", "HudTacticalSheetScreen_Register", enter_67B110},
    {EXE_ROW(fn::menu::HudTacticalSheetScreen_Enter), "auto_menu", "HudTacticalSheetScreen_Enter", GAME_MEMBER(HudTacticalSheetScreen_Enter)},
    {EXE_ROW(fn::menu::HudScreenSlot24_Exit), "auto_menu", "HudScreenSlot24_Exit", GAME_MEMBER(HudScreenSlot24_Exit)},
    {s32(game::exe::fn::hud::BSP_HudScreenSlot24_Update), "auto_menu", "HudScreenSlot24_Update", enter_67B7E0},
    {EXE_ROW(fn::menu::HudScreenSlot24_Enter), "auto_menu", "HudScreenSlot24_Enter", GAME_MEMBER(HudScreenSlot24_Enter)},
    {EXE_ROW(fn::menu::HudBinocularsOverlayScreen_Register), "auto_menu", "HudBinocularsOverlayScreen_Register", GAME_MEMBER(HudBinocularsOverlayScreen_Register)},
    {EXE_ROW(fn::menu::HudUnitOrder_UpdateDirectTurnControls), "auto_menu", "HudUnitOrder_UpdateDirectTurnControls", GAME_MEMBER(HudUnitOrder_UpdateDirectTurnControls)},
    {s32(game::exe::fn::other::BSP_PressStartScreen_LoadLayout), "auto_menu", "PressStartScreen_LoadLayout", enter_67CA80},
};
extern "C" const x32::Fn k3a_0066CC80 = GAME_MEMBER(function_66CC80); extern "C" void k3_0066CC80(x32::Cpu& c) { k3a_0066CC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066DC90 = GAME_MEMBER(function_66DC90); extern "C" void k3_0066DC90(x32::Cpu& c) { k3a_0066DC90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006735D0 = GAME_MEMBER(HudSupportManagerScreen_Construct); extern "C" void k3_006735D0(x32::Cpu& c) { k3a_006735D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
