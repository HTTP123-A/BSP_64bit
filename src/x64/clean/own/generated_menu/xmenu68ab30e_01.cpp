// xmenu68ab30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu68ab30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu68ab30e {
namespace {
// 68AB30
void InGameInterface_LeaveUnitRequestLevel(InGameInterface* self) {
    const s32 value_20 = self->field_20;
    if ((value_20 == 50 || value_20 == 49) && self->field_4 == self->field_20 && self->field_1C == self->field_38) {
        exe::FrontEndManager_PushInterfaceRequest(self, 32, g_E188D8);
        const s32 value_202 = self->field_20;
        if (self->field_4 != value_202 || self->field_1C != self->field_38) {
            callVirtual(self, 4 /* ApplyPendingInterface */, {value_202, self->field_38});
        }
    }
}

// 68ACA0
// to polish: long
u8 InGameInterface_ApplyPendingInterface(InGameInterface* self, s32 arg1, Plane* plane) {
    RefCountedPointerSlot refCountedPointerSlot{};
    refCountedPointerSlot.plane_0.address = addressOf(plane);
    auto* plane_0 = refCountedPointerSlot.plane_0.get();
    const bool applyInterfaceRequest = exe::FrontEndManager_ApplyInterfaceRequest(self, arg1, plane_0);
    if (!applyInterfaceRequest) return applyInterfaceRequest;
    if (plane_0 && plane_0->dead != 0) {
        exe::HudLimboScreen_SetState(self->hudLimboScreen_E8, plane_0->cause);
        arg1 = 52;
    }
    exe::InGameHudRootScreen_SetInterface(self->screenConstructed, arg1, plane_0);
    auto* game2 = g_E188A8.get();
    const s32 value_1ED4 = game2->field_1ED4;
    if (value_1ED4 != 0) exe::function_42A930(value_1ED4, game2);
    s32 value{};
    if (arg1 != 41 && arg1 != 43 && arg1 != 44 && arg1 != 45) {
        value = addressOf(game2) & 0xFFFFFF00u;
    }
    else {
        value = 1;
    }
    exe::InGameInterface_CollapseOverlays(self, value, 1);
    const s32 value2 = arg1 - 32;
    Object_12* child_0{};
    SoundReference* soundReference{};
    switch (value2) {
    case 0: {
        if (!plane_0) {
            if (g_E188A8->sessionMode != 0) {
                callVirtual(self, 4 /* ApplyPendingInterface */, {42, 0});
                child_0 = self->field_104.field_0.get();
                soundReference = &self->field_104;
                if (child_0) {
                    callVirtual(child_0, 2, {0});
                    exe::SoundReference_Adopt(soundReference, 0);
                }
                return 1;
            }
            exe::FrontEndScreens_SetLevel1Set(41, 73, 68);
            exe::GameInputContexts_PushLevel(g_E188A8, 4, 17, 18, 12, 11, 0);
            child_0 = self->field_104.field_0.get();
            soundReference = &self->field_104;
            if (child_0) {
                callVirtual(child_0, 2, {0});
                exe::SoundReference_Adopt(soundReference, 0);
            }
            return 1;
        }
        if (!callVirtual<bool>(plane_0, 23, {14})) {
            if (!callVirtual<bool>(plane_0, 23, {8})) {
                if (!callVirtual<bool>(plane_0, 23, {6})) {
                    if (!callVirtual<bool>(plane_0, 23, {15})) {
                        if (!callVirtual<bool>(plane_0, 23, {69})) {
                            if (!callVirtual<bool>(plane_0, 23, {28})) {
                                if (!callVirtual<bool>(plane_0, 23, {70})) {
                                    if (callVirtual<bool>(plane_0, 23, {24})) callVirtual(self, 4 /* ApplyPendingInterface */, {32, plane_0->carrier});
                                }
                                else {
                                    callVirtual(self, 4 /* ApplyPendingInterface */, {48, plane_0});
                                }
                            }
                            else {
                                callVirtual(self, 4 /* ApplyPendingInterface */, {47, plane_0});
                            }
                        }
                        else {
                            callVirtual(self, 4 /* ApplyPendingInterface */, {46, plane_0});
                        }
                    }
                    else if (!exe::Plane_IsLocalInputEnabled(plane_0)) {
                        callVirtual(self, 4 /* ApplyPendingInterface */, {36, plane_0});
                    }
                    else {
                        callVirtual(self, 4 /* ApplyPendingInterface */, {34, plane_0});
                    }
                }
                else {
                    callVirtual(self, 4 /* ApplyPendingInterface */, {37, plane_0});
                }
            }
            else {
                callVirtual(self, 4 /* ApplyPendingInterface */, {40, plane_0});
            }
        }
        else {
            callVirtual(self, 4 /* ApplyPendingInterface */, {39, plane_0});
        }
        break;
    }
    case 2: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 62, 63, 53, 80, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 10, 4, 17, 18, 12, 11, 0);
        exe::PlaneHudScreen_BindPlane(self->planeHudScreen_6C, plane_0);
        exe::HudPlaneScreen_SetPlane(self->hudPlaneScreen_68, plane_0);
        break;
    }
    case 3: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 62, 37, 38, 46, 53, 80, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 9, 4, 17, 18, 12, 11, 0);
        exe::HudBomberView_BindUnit(self->ambientSoundSource, plane_0);
        exe::HudPlaneScreen_SetPlane(self->hudPlaneScreen_68, plane_0);
        break;
    }
    case 4: {
        exe::FrontEndScreens_SetLevel1Set(68, 39, 77, 80, 65, 53, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 23, 4, 17, 18, 12, 11, 0);
        exe::HudPlaneSpawnScreen_AttachPlane(self->ambientSoundInstance, plane_0);
        break;
    }
    case 5: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 69, 70, 38, 46, 53, 80, 0);
        exe::InGameInterface_SetShipInputContexts();
        exe::HudShipView_BindUnitCamera(self->hudShipView_7C, plane_0);
        exe::HudShipScreen45_SetUnit(self->hudShipScreen45_78, plane_0);
        break;
    }
    case 6: {
        const s32 controlledUnit = exe::InGameHud_GetControlledUnit();
        exe::HudBombView_EnsureCamera(self->hudBombView_8C, plane_0, controlledUnit);
        exe::FrontEndScreens_SetLevel1Set(39, 77, 36, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 5, 4, 10, 0);
        const s32 controlledUnit2 = exe::InGameHud_GetControlledUnit();
        self->hudBombView_8C->field_34 = controlledUnit2;
        break;
    }
    case 7: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 69, 74, 38, 46, 53, 80, 0);
        exe::InGameInterface_SetTorpedoBoatInputContexts();
        exe::HudTorpedoBoatView_BindUnitCamera(self->hudTorpedoBoatView_80, plane_0);
        exe::HudShipScreen45_SetUnit(self->hudShipScreen45_78, plane_0);
        break;
    }
    case 8: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 69, 71, 72, 46, 53, 80, 0);
        exe::InGameInterface_SetSubmarineInputContexts();
        exe::HudUnitView_BindUnitAndReset(self->hudUnitView_84, plane_0);
        exe::HudShipScreen45_SetUnit(self->hudShipScreen45_78, plane_0);
        break;
    }
    case 9: {
        exe::FrontEndScreens_SetLevel1Set(43, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 2, 0);
        break;
    }
    case 10: {
        exe::FrontEndScreens_SetLevel1Set(44, 41, 73, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 4, 17, 18, 12, 11, 0);
        break;
    }
    case 11: {
        exe::FrontEndScreens_SetLevel1Set(54, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 3, 0);
        break;
    }
    case 12: {
        exe::FrontEndScreens_SetLevel1Set(55, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 3, 0);
        break;
    }
    case 13: {
        exe::FrontEndScreens_SetLevel1Set(56, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 3, 0);
        break;
    }
    case 14: case 16: case 17: case 18: case 21:
        break;
    case 15: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 47, 38, 46, 53, 80, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 6, 4, 17, 18, 12, 11, 0);
        exe::HudCommandBuildingView_BindUnitCamera(self->hudCommandBuildingView_B0, plane_0);
        break;
    }
    case 19: {
        exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 39, 77, 53, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 22, 17, 18, 0);
        break;
    }
    case 20: {
        exe::FrontEndScreens_SetLevel1Set(50, 0);
        exe::GameInputContexts_PushLevel(g_E188A8, 19, 0);
        break;
    }
    default: {
        exe::FrontEndScreens_SetLevel1Set(0);
        break;
    }
    }
    if (!plane_0 || !callVirtual<bool>(plane_0, 23, {6}) || arg1 == 41 || arg1 == 43 || arg1 == 44 || arg1 == 45 || arg1 == 52) {
        child_0 = self->field_104.field_0.get();
        soundReference = &self->field_104;
        if (child_0) {
            callVirtual(child_0, 2, {0});
            exe::SoundReference_Adopt(soundReference, 0);
        }
        return 1;
    }
    auto* child_02 = self->field_104.field_0.get();
    auto* soundReference2 = &self->field_104;
    const s32 value3 = child_02 ? s32(game::exe::var::data::data_E19311) : 0;
    if (value3 != 0 && self->field_100.field_0.get() == plane_0->field_538->field_10C.get()) return 1;
    if (value3 != 0) {
        callVirtual(child_02, 2, {0});
        exe::SoundReference_Adopt(soundReference2, 0);
    }
    auto* soundSampleReference = &self->field_100;
    exe::SoundSampleReference_Assign(soundSampleReference, &plane_0->field_538->field_10C);
    if (!soundSampleReference->field_0) return 1;
    String string2{};
    exe::NativeString_Assign(&string2, kText_Normal);
    String string{};
    exe::NativeString_Assign(&string, kText__3DEffect);
    auto* soundManager = g_F8BBD8.get();
    auto* child_03 = soundSampleReference->field_0.get();
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string2);
    exe::VoiceSoundReference_Assign(soundReference2, exe::SoundManager_CreateTrackedSound(soundManager, &refCountedPointerSlot, child_03, exe::SoundManager_FindClassByName(soundManager, &string), typeByName, 0));
    exe::RefCountedPointerSlot_Destroy(&refCountedPointerSlot);
    exe::NativeString_DestroyStorage(&string);
    exe::NativeString_DestroyStorage(&string2);
    return 1;
}

// 68B630
// to polish: 75 places without a name, long
void InGameInterface_Destruct(InGameInterface* self) {
    struct { String part; u8 rest[20]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    self->table = kTable_InGameInterface;
    auto* child_0 = self->field_104.field_0.get();
    if (child_0) {
        callVirtual(child_0, 2, {0});
        auto* child_02 = self->field_104.field_0.get();
        if (child_02) {
            letGo(child_02);
            self->field_104.field_0.address = 0;
        }
        self->field_104.field_0.address = 0;
    }
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    string.length = self->inGameHudRootScreen_54.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_58.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_5C.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_60.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_64.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_48.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_4C.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_50.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->screenConstructed.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_44.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudPlaneScreen_68.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->planeHudScreen_6C.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->ambientSoundSource.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->ambientSoundInstance.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudShipScreen45_78.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudShipView_7C.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudTorpedoBoatView_80.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudUnitView_84.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_88.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudBombView_8C.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_90.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_94.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_98.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_9C.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_A0.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_A4.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_A8.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_CC.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_AC.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudCommandBuildingView_B0.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_D4.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_B8.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_BC.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_C0.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_C4.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_C8.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_B4.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_D8.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_DC.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_E0.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->inGameHudRootScreen_E4.address;
    exe::function_686C20(advance(&string, 12), &string);
    string.length = self->hudLimboScreen_E8.address;
    exe::function_686C20(advance(&string, 12), &string);
    Object_17* object = pointer<Object_17>(at<s32>(&string, 16));
    Object_17* object2 = pointer<Object_17>(at<s32>(&string, 20));
    if (object > object2) object2 = pointer<Object_17>(at<s32>(&string, 20));
    Object_17* object3{};
    for (;;) {
        object3 = u32(at<s32>(&string, 16)) <= addressOf(object2) ? object2 : pointer<Object_17>(at<s32>(&string, 20));
        if (object == object2) break;
        if (object >= object3) object3 = pointer<Object_17>(at<s32>(&string, 20));
        if (object->frontEndScreen_0) {
            auto* frontEndScreen_0 = object->frontEndScreen_0.get();
            if (frontEndScreen_0->field_5 != 0) callVirtual(frontEndScreen_0, 7 /* BaseExit */);
            frontEndScreen_0->field_4 = 0;
            frontEndScreen_0->field_5 = 0;
            exe::FrontEndScreen_CommitVisibility(frontEndScreen_0);
            object3 = pointer<Object_17>(at<s32>(&string, 20));
        }
        object2 = object < object3 ? object3 : pointer<Object_17>(at<s32>(&string, 20));
        object = advance(object, 4);
    }
    Object_17* object4 = pointer<Object_17>(at<s32>(&string, 16));
    if (object4 > object3) object3 = pointer<Object_17>(at<s32>(&string, 20));
    for (;;) {
        auto* object5 = u32(at<s32>(&string, 16)) <= addressOf(object3) ? object3 : pointer<Object_17>(at<s32>(&string, 20));
        if (object4 == object3) break;
        if (object4 >= object5) object5 = pointer<Object_17>(at<s32>(&string, 20));
        auto* frontEndScreen_02 = object4->frontEndScreen_0.get();
        if (frontEndScreen_02) {
            callVirtual(frontEndScreen_02, 3, {1});
            object5 = pointer<Object_17>(at<s32>(&string, 20));
        }
        object3 = object4 < object5 ? object5 : pointer<Object_17>(at<s32>(&string, 20));
        object4 = advance(object4, 4);
    }
    g_E198C4.address = 0;
    string.construct(pointer<char>(kText_interface_Textures_game_ats));
    exe::TextureAtlas_Unload(g_F8C26C, &string);
    string.destroy();
    exe::function_530630(exe::MenuPromptScreen_GetSingleton(0), 1);
    Object_17* object6 = pointer<Object_17>(at<s32>(&string, 16));
    if (object6) exe::free(object6);
    auto* child_03 = self->field_104.field_0.get();
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    if (child_03) {
        letGo(child_03);
        self->field_104.field_0.address = 0;
    }
    auto* child_04 = self->field_100.field_0.get();
    if (child_04) {
        letGo(child_04);
        self->field_100.field_0.address = 0;
    }
    exe::FrontEndManager_DestroyBase(self);
}

// 68BC80
// to polish: block left with break, long
bool InGameInterface_BuildTacticalOverlayList() {
    auto* game2 = g_E188A8.get();
    auto* child_16C = game2->world->field_16C.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40);
    Object_19 local{};
    if (child_16C) {
        bool leave = false;
        Object_22* child_02{};
        Object_22* child_42{};
        Object_22* child_43{};
        Object_22* child_4{};
        bool leave2{};
        Object_22* child_0{};
        Object_23* child_04{};
        s32 value_8{};
        for (;;) {
            auto* child_8 = child_16C->field_8.get();
            if (child_8->field_78C != 0) {
                exe::function_5AAAF0(&local.field_C, &child_8->field_784);
                auto* child_10 = local.field_10.get();
                auto* child_05 = child_10->field_0.get();
                for (;;) {
                    leave2 = false;
                    if (child_05 == child_10) break;
                    exe::SupportSite_BuildSupplyClassList(child_05->supportSite_8, &local, value, 1);
                    child_4 = local.field_4.get();
                    child_0 = child_4->field_0.get();
                    value_8 = local.field_8;
                    child_4->field_0.address = addressOf(child_4);
                    child_42 = local.field_4.get();
                    child_42->field_4.address = addressOf(child_42);
                    child_43 = local.field_4.get();
                    local.field_8 = 0;
                    if (value_8 != 0) {
                        leave2 = true;
                        break;
                    }
                    if (child_0 != child_43) {
                        for (;;) {
                            child_02 = child_0->field_0.get();
                            exe::free(child_0);
                            child_43 = local.field_4.get();
                            if (child_02 == child_43) break;
                            child_0 = child_02;
                        }
                    }
                    exe::free(child_43);
                    child_10 = local.field_10.get();
                    local.field_4.address = 0;
                    if (child_05 == child_10) child_10 = local.field_10.get();
                    child_05 = child_05->field_0.get();
                }
                if (leave2) break;
                auto* child_03 = child_10->field_0.get();
                child_10->field_0.address = addressOf(child_10);
                auto* child_102 = local.field_10.get();
                child_102->field_4.address = addressOf(child_102);
                auto* child_103 = local.field_10.get();
                local.field_14 = 0;
                if (child_03 != child_103) {
                    for (;;) {
                        child_04 = child_03->field_0.get();
                        exe::free(child_03);
                        child_103 = local.field_10.get();
                        if (child_04 == child_103) break;
                        child_03 = child_04;
                    }
                }
                exe::free(child_103);
                local.field_10.address = 0;
            }
            child_16C = child_16C->field_4.get();
            if (!child_16C) {
                leave = true;
                break;
            }
        }
        if (!leave) {
            if (child_0 != child_43) {
                for (;;) {
                    auto* child_06 = child_0->field_0.get();
                    exe::free(child_0);
                    child_43 = local.field_4.get();
                    if (child_06 == child_43) break;
                    child_0 = child_06;
                }
            }
            exe::free(child_43);
            auto* child_104 = local.field_10.get();
            local.field_4.address = 0;
            auto* child_07 = child_104->field_0.get();
            child_104->field_0.address = addressOf(child_104);
            auto* child_105 = local.field_10.get();
            child_105->field_4.address = addressOf(child_105);
            auto* child_106 = local.field_10.get();
            local.field_14 = 0;
            if (child_07 != child_106) {
                for (;;) {
                    auto* child_08 = child_07->field_0.get();
                    exe::free(child_07);
                    child_106 = local.field_10.get();
                    if (child_08 == child_106) break;
                    child_07 = child_08;
                }
            }
            exe::free(child_106);
            return true;
        }
        game2 = g_E188A8.get();
    }
    auto* child_358 = game2->world->field_358.get();
    if (child_358) {
        do {
            auto* child_82 = child_358->field_8.get();
            if (value == child_82->field_54) {
                auto* object = !child_82 ? nullptr : &child_82->field_72C;
                if (callVirtual<s32>(object, 0) != 0) return true;
            }
            child_358 = child_358->field_4.get();
        } while (child_358);
        game2 = g_E188A8.get();
    }
    auto* child_88 = game2->world->field_88.get();
    if (child_88) {
        do {
            auto* child_83 = child_88->field_8.get();
            if (value == child_83->field_54) {
                auto* object2 = !child_83 ? nullptr : &child_83->field_1188;
                if (callVirtual<s32>(object2, 0) != 0) return true;
            }
            child_88 = child_88->field_4.get();
        } while (child_88);
        game2 = g_E188A8.get();
    }
    auto* world = game2->world.get();
    auto* child_364 = world->field_364.get();
    while (child_364) {
        auto* child_84 = child_364->field_8.get();
        if (value == child_84->field_54) {
            const s32 value_774 = child_84->field_774;
            if (value_774 != 0 && child_84->field_778 - value_774 >> 5 != 0) return true;
        }
        child_364 = child_364->field_4.get();
    }
    auto* child_3B8 = world->field_3B8.get();
    Object_34* child_85{};
    bool yes{};
    while (child_3B8) {
        do {
            child_85 = child_3B8->field_8.get();
            if (child_85->field_344 == 0 && child_85->field_54 == value) {
                if (value == 0) {
                    yes = child_85->field_330 != 0;
                }
                else {
                    if (value != 1) break;
                    yes = child_85->field_324 != 0;
                }
                if (yes) return true;
            }
        } while (false);
        child_3B8 = child_3B8->field_4.get();
    }
    return false;
}

// 68CC70
// to polish: long
void InGameInterface_Init(InGameInterface* self) {
    String string{};
    string.construct(pointer<char>(kText_interface_Textures_game_ats));
    exe::TextureAtlas_Load(g_F8C26C, &string);
    string.destroy();
    g_E198C4.address = addressOf(self);
    exe::FrontEndManager_InitDefault();
    auto* allocate2 = as<InGameHudRootScreen>(allocate(372u));
    InGameHudRootScreen* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::InGameHudRootScreen_Construct(allocate2);
    }
    self->screenConstructed.address = addressOf(construct);
    callVirtual(construct, 4);
    auto* allocate3 = as<HudCommonOverlayScreen>(allocate(52u));
    InGameHudRootScreen* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::HudCommonOverlayScreen_Construct(allocate3);
    }
    self->inGameHudRootScreen_44.address = addressOf(construct2);
    callVirtual(construct2, 4);
    auto* allocate4 = as<HudMarkersScreen>(allocate(176u));
    InGameHudRootScreen* construct3{};
    if (!allocate4) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::HudMarkersScreen_Construct(allocate4);
    }
    self->inGameHudRootScreen_48.address = addressOf(construct3);
    callVirtual(construct3, 4);
    auto* allocate5 = as<HudBinocularsScreen>(allocate(80u));
    InGameHudRootScreen* construct4{};
    if (!allocate5) {
        construct4 = nullptr;
    }
    else {
        construct4 = exe::HudBinocularsScreen_Construct(allocate5);
    }
    self->inGameHudRootScreen_4C.address = addressOf(construct4);
    callVirtual(construct4, 4);
    auto* allocate6 = as<HudScreen2E>(allocate(276u));
    InGameHudRootScreen* construct5{};
    if (!allocate6) {
        construct5 = nullptr;
    }
    else {
        construct5 = exe::HudScreen2E_Construct(allocate6);
    }
    self->inGameHudRootScreen_50.address = addressOf(construct5);
    callVirtual(construct5, 4);
    auto* allocate7 = as<InGameInterfaceScreen>(allocate(1556u));
    InGameHudRootScreen* construct6{};
    if (!allocate7) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::InGameInterfaceScreen_Construct(allocate7);
    }
    self->inGameHudRootScreen_54.address = addressOf(construct6);
    callVirtual(construct6, 4);
    auto* allocate8 = as<HudMinimapScreen>(allocate(432u));
    InGameHudRootScreen* construct7{};
    if (!allocate8) {
        construct7 = nullptr;
    }
    else {
        construct7 = exe::HudMinimapScreen_Construct(allocate8);
    }
    self->inGameHudRootScreen_58.address = addressOf(construct7);
    callVirtual(construct7, 4);
    auto* allocate9 = as<HudFormationScreen>(allocate(428u));
    InGameHudRootScreen* construct8{};
    if (!allocate9) {
        construct8 = nullptr;
    }
    else {
        construct8 = exe::HudFormationScreen_Construct(allocate9);
    }
    self->inGameHudRootScreen_5C.address = addressOf(construct8);
    callVirtual(construct8, 4);
    auto* allocate10 = as<HudObjectivesScreen>(allocate(116u));
    InGameHudRootScreen* construct9{};
    if (!allocate10) {
        construct9 = nullptr;
    }
    else {
        construct9 = exe::HudObjectivesScreen_Construct(allocate10);
    }
    self->inGameHudRootScreen_60.address = addressOf(construct9);
    callVirtual(construct9, 4);
    auto* allocate11 = as<HudOrderScreen>(allocate(144u));
    InGameHudRootScreen* construct10{};
    if (!allocate11) {
        construct10 = nullptr;
    }
    else {
        construct10 = exe::HudOrderScreen_Construct(allocate11);
    }
    self->inGameHudRootScreen_64.address = addressOf(construct10);
    callVirtual(construct10, 4);
    auto* allocate12 = as<HudPlaneScreen>(allocate(404u));
    HudPlaneScreen* construct11{};
    if (!allocate12) {
        construct11 = nullptr;
    }
    else {
        construct11 = exe::HudPlaneScreen_Construct(allocate12);
    }
    self->hudPlaneScreen_68.address = addressOf(construct11);
    callVirtual(construct11, 4 /* Register */);
    auto* allocate13 = as<HudPlaneEffectsScreen>(allocate(272u));
    PlaneHudScreen* construct12{};
    if (!allocate13) {
        construct12 = nullptr;
    }
    else {
        construct12 = exe::HudPlaneEffectsScreen_Construct(allocate13);
    }
    self->planeHudScreen_6C.address = addressOf(construct12);
    callVirtual(construct12, 4);
    auto* allocate14 = as<FrontEndScreen>(allocate(48u));
    if (!allocate14) {
        allocate14 = nullptr;
    }
    else {
        exe::FrontEndScreen_Construct(allocate14);
        allocate14->page = kTable_EntityWarning;
        allocate14->buffers = 0;
        allocate14->samples = 0;
        allocate14->sampleQuality = 0;
        allocate14->swap = 0;
        allocate14->table = kTable_HudBomberScreen;
        allocate14->page = kTable_HudBomberScreen_;
    }
    self->ambientSoundSource.address = addressOf(allocate14);
    callVirtual(allocate14, 4 /* Register */);
    auto* allocate15 = as<HudPlaneSpawnScreen>(allocate(44u));
    HudPlaneSpawnScreen* construct13{};
    if (!allocate15) {
        construct13 = nullptr;
    }
    else {
        construct13 = exe::HudPlaneSpawnScreen_Construct(allocate15);
    }
    self->ambientSoundInstance.address = addressOf(construct13);
    callVirtual(construct13, 4 /* Stub */);
    auto* allocate16 = as<Unknown>(allocate(432u));
    HudShipScreen45* construct14{};
    if (!allocate16) {
        construct14 = nullptr;
    }
    else {
        construct14 = exe::Unknown_VtCF5E30_Construct(allocate16);
    }
    self->hudShipScreen45_78.address = addressOf(construct14);
    callVirtual(construct14, 4);
    auto* allocate17 = as<FrontEndScreen>(allocate(56u));
    if (!allocate17) {
        allocate17 = nullptr;
    }
    else {
        exe::FrontEndScreen_Construct(allocate17);
        allocate17->page = kTable_EntityWarning;
        allocate17->buffers = 0;
        allocate17->samples = 0;
        allocate17->sampleQuality = 0;
        allocate17->swap = 0;
        allocate17->table = kTable_HudScreenSlot46;
        allocate17->page = kTable_HudScreenSlot46_;
        allocate17->fullScreenMovies = 0;
        allocate17->isWindowed = 0;
        allocate17->shrinkWideScreenMovie = 0.0f;
        allocate17->moviePlayMovie = 0.0f;
        allocate17->refresh = 0;
        allocate17->interval = 0.0f;
    }
    self->hudShipView_7C.address = addressOf(allocate17);
    callVirtual(allocate17, 4 /* Register */);
    auto* allocate18 = as<FrontEndScreen>(allocate(48u));
    if (!allocate18) {
        allocate18 = nullptr;
    }
    else {
        exe::FrontEndScreen_Construct(allocate18);
        allocate18->page = kTable_EntityWarning;
        allocate18->buffers = 0;
        allocate18->samples = 0;
        allocate18->sampleQuality = 0;
        allocate18->swap = 0;
        allocate18->table = kTable_HudBinocularsOverlayScreen;
        allocate18->page = kTable_HudBinocularsOverlayScreen_;
    }
    self->hudTorpedoBoatView_80.address = addressOf(allocate18);
    callVirtual(allocate18, 4 /* Register */);
    auto* allocate19 = as<HudPeriscopeScreen>(allocate(124u));
    HudUnitView* construct15{};
    if (!allocate19) {
        construct15 = nullptr;
    }
    else {
        construct15 = exe::HudPeriscopeScreen_Construct(allocate19);
    }
    self->hudUnitView_84.address = addressOf(construct15);
    callVirtual(construct15, 4);
    auto* allocate20 = as<HudSubmarineScreen>(allocate(36u));
    InGameHudRootScreen* construct16{};
    if (!allocate20) {
        construct16 = nullptr;
    }
    else {
        construct16 = exe::HudSubmarineScreen_Construct(allocate20);
    }
    self->inGameHudRootScreen_88.address = addressOf(construct16);
    callVirtual(construct16, 4);
    auto* allocate21 = as<FrontEndScreen>(allocate(88u));
    if (!allocate21) {
        allocate21 = nullptr;
    }
    else {
        exe::FrontEndScreen_Construct(allocate21);
        allocate21->page = kTable_EntityWarning;
        allocate21->buffers = 0;
        allocate21->samples = 0;
        allocate21->sampleQuality = 0;
        allocate21->swap = 0;
        allocate21->table = kTable_HudScreenSlot24;
        allocate21->page = kTable_HudScreenSlot24_;
        allocate21->interval = 0.0f;
        allocate21->field_4C = 0;
        allocate21->field_50 = 0;
        allocate21->field_40 = 0.0f;
        allocate21->field_44 = 0.0f;
        allocate21->field_48 = 0;
        allocate21->field_54 = 0.0f;
    }
    self->hudBombView_8C.address = addressOf(allocate21);
    callVirtual(allocate21, 4 /* Register */);
    auto* allocate22 = as<HudFreeCameraScreen>(allocate(144u));
    InGameHudRootScreen* construct17{};
    if (!allocate22) {
        construct17 = nullptr;
    }
    else {
        construct17 = exe::HudFreeCameraScreen_Construct(allocate22);
    }
    self->inGameHudRootScreen_90.address = addressOf(construct17);
    callVirtual(construct17, 4);
    auto* allocate23 = as<HudIdleCameraScreen>(allocate(40u));
    InGameHudRootScreen* construct18{};
    if (!allocate23) {
        construct18 = nullptr;
    }
    else {
        construct18 = exe::HudIdleCameraScreen_Construct(allocate23);
    }
    self->inGameHudRootScreen_94.address = addressOf(construct18);
    callVirtual(construct18, 4);
    auto* allocate24 = as<HudMovieCameraDebugScreen>(allocate(132u));
    InGameHudRootScreen* construct19{};
    if (!allocate24) {
        construct19 = nullptr;
    }
    else {
        construct19 = exe::HudMovieCameraDebugScreen_Construct(allocate24);
    }
    self->inGameHudRootScreen_98.address = addressOf(construct19);
    callVirtual(construct19, 4);
    auto* allocate25 = as<HudMovieCameraScreen>(allocate(56u));
    InGameHudRootScreen* construct20{};
    if (!allocate25) {
        construct20 = nullptr;
    }
    else {
        construct20 = exe::HudMovieCameraScreen_Construct(allocate25);
    }
    self->inGameHudRootScreen_9C.address = addressOf(construct20);
    callVirtual(construct20, 4);
    auto* allocate26 = as<HudEngineMovieScreen>(allocate(32u));
    InGameHudRootScreen* construct21{};
    if (!allocate26) {
        construct21 = nullptr;
    }
    else {
        construct21 = exe::HudEngineMovieScreen_Construct(allocate26);
    }
    self->inGameHudRootScreen_A0.address = addressOf(construct21);
    callVirtual(construct21, 4);
    auto* allocate27 = as<Unknown>(allocate(232u));
    InGameHudRootScreen* construct22{};
    if (!allocate27) {
        construct22 = nullptr;
    }
    else {
        construct22 = exe::Unknown_VtCF0ED8_Construct(allocate27);
    }
    self->inGameHudRootScreen_A4.address = addressOf(construct22);
    callVirtual(construct22, 4);
    auto* allocate28 = as<HudHintsScreen>(allocate(124u));
    InGameHudRootScreen* construct23{};
    if (!allocate28) {
        construct23 = nullptr;
    }
    else {
        construct23 = exe::HudHintsScreen_Construct(allocate28);
    }
    self->inGameHudRootScreen_A8.address = addressOf(construct23);
    callVirtual(construct23, 4);
    auto* allocate29 = as<InGameScreen23>(allocate(44u));
    InGameHudRootScreen* construct24{};
    if (!allocate29) {
        construct24 = nullptr;
    }
    else {
        construct24 = exe::InGameScreen23_Construct(allocate29);
    }
    self->inGameHudRootScreen_AC.address = addressOf(construct24);
    callVirtual(construct24, 4);
    auto* allocate30 = as<FrontEndScreen>(allocate(36u));
    if (!allocate30) {
        allocate30 = nullptr;
    }
    else {
        exe::FrontEndScreen_Construct(allocate30);
        allocate30->page = kTable_EntityWarning;
        allocate30->buffers = 0;
        allocate30->samples = 0;
        allocate30->sampleQuality = 0;
        allocate30->swap = 0;
        allocate30->table = kTable_HudScreenSlot2F;
        allocate30->page = kTable_HudScreenSlot2F_;
        allocate30->fullScreenMovies = 0;
        allocate30->isWindowed = 0;
    }
    self->hudCommandBuildingView_B0.address = addressOf(allocate30);
    callVirtual(allocate30, 4 /* Register */);
    auto* allocate31 = as<HudFollowScreen49>(allocate(12u));
    InGameHudRootScreen* construct25{};
    if (!allocate31) {
        construct25 = nullptr;
    }
    else {
        construct25 = exe::HudFollowScreen49_Construct(allocate31);
    }
    self->inGameHudRootScreen_B4.address = addressOf(construct25);
    callVirtual(construct25, 4);
    auto* new_ = exe::operator_new(240);
    std::memset(new_, 0, 240u);
    InGameHudRootScreen* construct26{};
    if (!new_) {
        construct26 = nullptr;
    }
    else {
        construct26 = exe::HudUnitPickScreen_Construct(new_);
    }
    self->inGameHudRootScreen_CC.address = addressOf(construct26);
    callVirtual(construct26, 4);
    auto* allocate32 = as<HudSceneInitScreen>(allocate(52u));
    InGameHudRootScreen* construct27{};
    if (!allocate32) {
        construct27 = nullptr;
    }
    else {
        construct27 = exe::HudSceneInitScreen_Construct(allocate32);
    }
    self->inGameHudRootScreen_D4.address = addressOf(construct27);
    callVirtual(construct27, 4);
    auto* allocate33 = as<HudPauseScreen>(allocate(356u));
    InGameHudRootScreen* construct28{};
    if (!allocate33) {
        construct28 = nullptr;
    }
    else {
        construct28 = exe::HudPauseScreen_Construct(allocate33);
    }
    self->inGameHudRootScreen_D8.address = addressOf(construct28);
    callVirtual(construct28, 4);
    auto* allocate34 = as<HudPauseCheatScreen>(allocate(12u));
    InGameHudRootScreen* construct29{};
    if (!allocate34) {
        construct29 = nullptr;
    }
    else {
        construct29 = exe::HudPauseCheatScreen_Construct(allocate34);
    }
    self->inGameHudRootScreen_DC.address = addressOf(construct29);
    callVirtual(construct29, 4);
    auto* allocate35 = as<HudScoringScreen>(allocate(72u));
    InGameHudRootScreen* construct30{};
    if (!allocate35) {
        construct30 = nullptr;
    }
    else {
        construct30 = exe::HudScoringScreen_Construct(allocate35);
    }
    self->inGameHudRootScreen_E0.address = addressOf(construct30);
    callVirtual(construct30, 4);
    auto* allocate36 = as<HudPauseMultiScreen>(allocate(40u));
    InGameHudRootScreen* construct31{};
    if (!allocate36) {
        construct31 = nullptr;
    }
    else {
        construct31 = exe::HudPauseMultiScreen_Construct(allocate36);
    }
    self->inGameHudRootScreen_E4.address = addressOf(construct31);
    callVirtual(construct31, 4);
    auto* allocate37 = as<HudLimboScreen>(allocate(28u));
    HudLimboScreen* construct32{};
    if (!allocate37) {
        construct32 = nullptr;
    }
    else {
        construct32 = exe::HudLimboScreen_Construct(allocate37);
    }
    self->hudLimboScreen_E8.address = addressOf(construct32);
    callVirtual(construct32, 4);
    auto* allocate38 = as<HudSpectatorScreen>(allocate(24u));
    InGameHudRootScreen* construct33{};
    if (!allocate38) {
        construct33 = nullptr;
    }
    else {
        construct33 = exe::HudSpectatorScreen_Construct(allocate38);
    }
    self->inGameHudRootScreen_B8.address = addressOf(construct33);
    callVirtual(construct33, 4);
    auto* allocate39 = as<HudSupportManagerScreen>(allocate(1152u));
    InGameHudRootScreen* construct34{};
    if (!allocate39) {
        construct34 = nullptr;
    }
    else {
        construct34 = exe::HudSupportManagerScreen_Construct(allocate39);
    }
    self->inGameHudRootScreen_BC.address = addressOf(construct34);
    callVirtual(construct34, 4);
    auto* allocate40 = as<HudPowerupManagerScreen>(allocate(624u));
    InGameHudRootScreen* construct35{};
    if (!allocate40) {
        construct35 = nullptr;
    }
    else {
        construct35 = exe::HudPowerupManagerScreen_Construct(allocate40);
    }
    self->inGameHudRootScreen_C0.address = addressOf(construct35);
    callVirtual(construct35, 4);
    auto* allocate41 = as<Unknown>(allocate(124u));
    InGameHudRootScreen* construct36{};
    if (!allocate41) {
        construct36 = nullptr;
    }
    else {
        construct36 = exe::Unknown_VtCF7184_Construct(allocate41);
    }
    self->inGameHudRootScreen_C4.address = addressOf(construct36);
    callVirtual(construct36, 4);
    auto* allocate42 = as<HudCountersScreen>(allocate(44u));
    InGameHudRootScreen* construct37{};
    if (!allocate42) {
        construct37 = nullptr;
    }
    else {
        construct37 = exe::HudCountersScreen_Construct(allocate42);
    }
    self->inGameHudRootScreen_C8.address = addressOf(construct37);
    callVirtual(construct37, 4);
    exe::FrontEndManager_PushInterfaceRequest(self, 32, 0);
    exe::InGameInterface_StoreField1C(self->screenConstructed, 0);
}

// 68D8D0
Game* TitleScreen_Activate(TitleScreen* self) {
    if (g_E198CC != 0) {
        auto* resetAvailability = exe::StorageOperation_ResetAvailability(g_109CECC);
        auto* game2 = g_E188A8.get();
        if (game2->field_5E8 != 0) return resetAvailability;
        exe::Game_RequestState(game2, 4);
        auto* game3 = g_E188A8.get();
        game3->field_5EC = 0;
        return game3;
    }
    auto* allocate2 = as<PressStartScreen>(allocate(24u));
    FrontEndScreen* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::PressStartScreen_Construct(allocate2);
    }
    self->frontEndScreen_40.address = addressOf(construct);
    callVirtual(construct, 4 /* Register */);
    auto* frontEndScreen_40 = self->frontEndScreen_40.get();
    frontEndScreen_40->field_4 = 1;
    frontEndScreen_40->field_5 = 1;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen_40);
    auto* result = callVirtual<Game*>(frontEndScreen_40, 6 /* BaseEnter */);
    return result;
}

// 68E730
s32 function_68E730(Object_75* self) {
    const u32 value_C = self->field_C;
    u32 value = value_C >> 1;
    const s32 value2 = value_C & 1;
    const u32 value_8 = self->field_8;
    if (value_8 <= value) value -= value_8;
    const s32 value3 = self->field_4.get()[s32(value)] + value2 * 8;
    return value3;
}

// 68EA00
void AwardTracker_ClearHintQueue(AwardTracker* self) {
    exe::PooledStringList_ClearStorage(&self->field_48);
    while (self->field_78 != 0) {
        const u32 value_74 = self->field_74;
        String* string = pointer<String>(self->field_6C.get()[s32(value_74 >> 1)] + s32((value_74 & 1) * 8));
        string->destroy();
        ++self->field_74;
        if (u32(self->field_70 * 2) <= self->field_74) self->field_74 = 0u;
        const s32 value = self->field_78 - 1;
        self->field_78 = value;
        if (value == 0) self->field_74 = 0u;
    }
}

// 68EA70
void AwardTracker_TouchRecentHint(AwardTracker* self, s32 arg1, s32 arg2) {
    Object_76& local2 = argumentObject<Object_76>(1);
    auto* child_0 = self->field_54.field_4->field_0.get();
    const s32 value_4 = local2.field_4;
    auto* renderAliasList = &self->field_54;
    for (;;) {
        auto* child_4 = renderAliasList->field_4.get();
        if (child_0 == child_4) break;
        const s32 value_8 = child_0->field_8;
        const s32 value_0 = local2.field_0;
        if (value_8 == value_0) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = value_0 + 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_C, value_4);
            }
            if (stricmp == 0) break;
        }
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = renderAliasList->field_4.get();
    if (child_0 != child_42) {
        u32 local[2]{};
        exe::RenderAliasList_EraseNode(renderAliasList, local, renderAliasList, child_0);
    }
    auto* child_02 = renderAliasList->field_4->field_0.get();
    auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_02, child_02->field_4, &local2);
    exe::NativeAliasList_GrowCount(renderAliasList, 1);
    child_02->field_4.address = addressOf(allocateCopy);
    (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
    if (value_4 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local2.field_0 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, sizedStoragePool, 1);
    }
}

// 690B00
u8 AwardTracker_IsActiveHintBlocking(AwardTracker* self, s32* to) {
    if (*to == 0) return 0;
    auto* result = exe::function_5FFB20(&self->field_30, to);
    return result->field_114;
}

// 690C30
void AwardTracker_RemoveStoredHint(AwardTracker* self, s32 arg1) {
    if (exe::AwardTracker_HasHintBeenShown(self, arg1)) {
        const s32 global_E188D8 = g_E188D8;
        if (global_E188D8 != 0) {
            const s32 result = callVirtual<s32>(pointer<void>(global_E188D8 + 368), 0);
            if (self->lastClass == result) self->lastClass = 19;
        }
        if (!exe::AwardTracker_StoredHintListContains(&g_E188A8->profile, arg1)) {
            exe::AwardTracker_DropMissionSeenHint(self, arg1);
            return;
        }
        exe::function_7FAE60(&g_E188A8->profile, arg1);
    }
}

// 690CA0
void AwardTracker_ClearNewHintHistory(AwardTracker* self) {
    auto* object = &self->field_7C;
    exe::function_4DCDB0(object, self->field_7C.field_4->field_4);
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    object->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::stopBeforeLeaving), "auto_menu", "InGameInterface_LeaveUnitRequestLevel", GAME_MEMBER(InGameInterface_LeaveUnitRequestLevel)},
    {EXE_ROW(fn::menu::InGameInterface_ApplyPendingInterface), "auto_menu", "InGameInterface_ApplyPendingInterface", GAME_MEMBER(InGameInterface_ApplyPendingInterface)},
    {EXE_ROW(fn::menu::InGameInterface_Destruct), "auto_menu", "InGameInterface_Destruct", GAME_MEMBER(InGameInterface_Destruct)},
    {EXE_ROW(fn::other::BSP_InGameInterface_BuildTacticalOverlayList), "auto_menu", "InGameInterface_BuildTacticalOverlayList", GAME_STDCALL(InGameInterface_BuildTacticalOverlayList)},
    {EXE_ROW(fn::menu::InGameInterface_Init), "auto_menu", "InGameInterface_Init", GAME_MEMBER(InGameInterface_Init)},
    {EXE_ROW(fn::menu::TitleScreen_Activate), "auto_menu", "TitleScreen_Activate", GAME_MEMBER(TitleScreen_Activate)},
    {EXE_ROW(fn::menu::function_68E730), "auto_menu", "function_68E730", GAME_MEMBER(function_68E730)},
    {EXE_ROW(fn::hints::clear), "auto_menu", "AwardTracker_ClearHintQueue", GAME_MEMBER(AwardTracker_ClearHintQueue)},
    {EXE_ROW(fn::other::BSP_AwardTracker_TouchRecentHint), "auto_menu", "AwardTracker_TouchRecentHint", GAME_MEMBER(AwardTracker_TouchRecentHint)},
    {EXE_ROW(fn::awardTracker::isActiveHintBlocking), "auto_menu", "AwardTracker_IsActiveHintBlocking", GAME_MEMBER(AwardTracker_IsActiveHintBlocking)},
    {EXE_ROW(fn::awardTracker::removeStoredHint), "auto_menu", "AwardTracker_RemoveStoredHint", GAME_MEMBER(AwardTracker_RemoveStoredHint)},
    {EXE_ROW(fn::other::BSP_AwardTracker_ClearNewHintHistory), "auto_menu", "AwardTracker_ClearNewHintHistory", GAME_MEMBER(AwardTracker_ClearNewHintHistory)},
};
extern "C" const x32::Fn k3a_0068AB30 = GAME_MEMBER(InGameInterface_LeaveUnitRequestLevel); extern "C" void k3_0068AB30(x32::Cpu& c) { k3a_0068AB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068EA70 = GAME_MEMBER(AwardTracker_TouchRecentHint); extern "C" void k3_0068EA70(x32::Cpu& c) { k3a_0068EA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690B00 = GAME_MEMBER(AwardTracker_IsActiveHintBlocking); extern "C" void k3_00690B00(x32::Cpu& c) { k3a_00690B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690C30 = GAME_MEMBER(AwardTracker_RemoveStoredHint); extern "C" void k3_00690C30(x32::Cpu& c) { k3a_00690C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690CA0 = GAME_MEMBER(AwardTracker_ClearNewHintHistory); extern "C" void k3_00690CA0(x32::Cpu& c) { k3a_00690CA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
