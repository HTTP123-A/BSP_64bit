// xmenu68ab30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu68ab30e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::missile { void forgetWidgets(); }                       // weapons/missiles/missile_map.cpp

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
            exe::FrontEndScreens_SetLevel1Set(41, 73, 68, 53, 0);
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
    ::weapons::missile::forgetWidgets();                                  // memreview: the clones on these screens go with them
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
    checked::checkIteratorRange(addressOf(object), addressOf(object2));
    Object_17* object3{};
    for (;;) {
        checked::checkIteratorRange(at<u32>(&string, 16), addressOf(object2));
        object3 = object2;
        if (object == object2) break;
        checked::checkIterator(addressOf(object) < addressOf(object3));
        if (object->frontEndScreen_0) {
            checked::checkIterator(addressOf(object) < addressOf(object3));
            auto* frontEndScreen_0 = object->frontEndScreen_0.get();
            if (frontEndScreen_0->field_5 != 0) callVirtual(frontEndScreen_0, 7 /* BaseExit */);
            frontEndScreen_0->field_4 = 0;
            frontEndScreen_0->field_5 = 0;
            exe::FrontEndScreen_CommitVisibility(frontEndScreen_0);
            object3 = pointer<Object_17>(at<s32>(&string, 20));
        }
        checked::checkIterator(addressOf(object) < addressOf(object3));
        object2 = object3;
        object = advance(object, 4);
    }
    Object_17* object4 = pointer<Object_17>(at<s32>(&string, 16));
    checked::checkIteratorRange(addressOf(object4), addressOf(object3));
    for (;;) {
        checked::checkIteratorRange(at<u32>(&string, 16), addressOf(object3));
        auto* object5 = object3;
        if (object4 == object3) break;
        checked::checkIterator(addressOf(object4) < addressOf(object5));
        auto* frontEndScreen_02 = object4->frontEndScreen_0.get();
        if (frontEndScreen_02) {
            callVirtual(frontEndScreen_02, 3, {1});
            object5 = pointer<Object_17>(at<s32>(&string, 20));
        }
        checked::checkIterator(addressOf(object4) < addressOf(object5));
        object3 = object5;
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
                    checked::checkIterator(child_05 != child_10);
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_68CC70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::InGameInterface_Init);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xCu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, 1);
    esi = ecx;
    ebx = 0;
    push(c, 0x1Bu);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::menu::InGameInterface_Init + 0x34);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto at68CCC2;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::interface_Textures_game_ats);  // "interface/Textures/game.ats"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::menu::InGameInterface_Init + 0x4F);  // _memcpy
    esp += 0xCu;
at68CCC2:
    ecx = memory<u32>(game::exe::var::effects::atlas);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::scene::loadAtlas, game::exe::fn::menu::InGameInterface_Init + 0x66);  // TextureAtlas_Load
    ecx = memory<u32>(esp + 0x14);
    ebp |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = ebp;
    if (zero) goto at68CCFC;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::InGameInterface_Init + 0x85);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::InGameInterface_Init + 0x8C);  // SizedStoragePool_ReturnBlock
at68CCFC:
    ecx = esi;
    memory<u32>(game::exe::var::view) = esi;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndManager_InitDefault, game::exe::fn::menu::InGameInterface_Init + 0x99);  // FrontEndManager_InitDefault
    push(c, 0x174u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0xA3);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 1;
    if (zero) goto at68CD2F;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_InGameHudRootScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0xBD);  // InGameHudRootScreen_Construct
    goto at68CD31;
at68CD2F:
    eax = 0;
at68CD31:
    memory<u32>(esi + 0x40) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0xD1);
    push(c, 0x34u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0xD8);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 2;
    if (zero) goto at68CD64;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudCommonOverlayScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0xF2);  // HudCommonOverlayScreen_Construct
    goto at68CD66;
at68CD64:
    eax = 0;
at68CD66:
    memory<u32>(esi + 0x44) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x106);
    push(c, 0xB0u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x110);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 3;
    if (zero) goto at68CD9C;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudMarkersScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x12A);  // HudMarkersScreen_Construct
    goto at68CD9E;
at68CD9C:
    eax = 0;
at68CD9E:
    memory<u32>(esi + 0x48) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x13E);
    push(c, 0x50u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x145);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 4;
    if (zero) goto at68CDD1;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudBinocularsScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x15F);  // HudBinocularsScreen_Construct
    goto at68CDD3;
at68CDD1:
    eax = 0;
at68CDD3:
    memory<u32>(esi + 0x4C) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x173);
    push(c, 0x114u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x17D);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 5;
    if (zero) goto at68CE09;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudScreen2E_Construct, game::exe::fn::menu::InGameInterface_Init + 0x197);  // HudScreen2E_Construct
    goto at68CE0B;
at68CE09:
    eax = 0;
at68CE0B:
    memory<u32>(esi + 0x50) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x1AB);
    push(c, 0x614u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x1B5);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 6;
    if (zero) goto at68CE41;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterfaceScreen_Construct_005aaef0, game::exe::fn::menu::InGameInterface_Init + 0x1CF);  // InGameInterfaceScreen_Construct_005aaef0
    goto at68CE43;
at68CE41:
    eax = 0;
at68CE43:
    memory<u32>(esi + 0x54) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x1E3);
    push(c, 0x1B0u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x1ED);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 7;
    if (zero) goto at68CE79;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudMinimapScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x207);  // HudMinimapScreen_Construct
    goto at68CE7B;
at68CE79:
    eax = 0;
at68CE7B:
    memory<u32>(esi + 0x58) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x21B);
    push(c, 0x1ACu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x225);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 8;
    if (zero) goto at68CEB1;
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::BSP_HudFormationScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x23F);  // HudFormationScreen_Construct
    goto at68CEB3;
at68CEB1:
    eax = 0;
at68CEB3:
    memory<u32>(esi + 0x5C) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x253);
    push(c, 0x74u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x25A);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 9;
    if (zero) goto at68CEE6;
    ecx = eax;
    enter(c, esp, game::exe::fn::script::BSP_HudObjectivesScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x274);  // HudObjectivesScreen_Construct
    goto at68CEE8;
at68CEE6:
    eax = 0;
at68CEE8:
    memory<u32>(esi + 0x60) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x288);
    push(c, 0x90u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x292);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0xAu;
    if (zero) goto at68CF1E;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudOrderScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x2AC);  // HudOrderScreen_Construct
    goto at68CF20;
at68CF1E:
    eax = 0;
at68CF20:
    memory<u32>(esi + 0x64) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x2C0);
    push(c, 0x194u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x2CA);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0xBu;
    if (zero) goto at68CF56;
    ecx = eax;
    enter(c, esp, game::exe::fn::planes::BSP_HudPlaneScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x2E4);  // HudPlaneScreen_Construct
    goto at68CF58;
at68CF56:
    eax = 0;
at68CF58:
    memory<u32>(esi + 0x68) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x2F8);
    push(c, 0x110u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x302);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0xCu;
    if (zero) goto at68CF8E;
    ecx = eax;
    enter(c, esp, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x31C);  // HudPlaneEffectsScreen_Construct
    goto at68CF90;
at68CF8E:
    eax = 0;
at68CF90:
    memory<u32>(esi + 0x6C) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    push(c, edi);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x331);
    push(c, 0x30u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x338);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0xDu;
    if (zero) goto at68CFE8;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x354);  // FrontEndScreen_Construct
    memory<u32>(edi + 8) = game::exe::vtable::Observer;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = ebx;
    memory<u32>(edi + 0x14) = ebx;
    memory<u8>(edi + 0x18) = u8(u8(ebx));
    memory<u32>(edi) = game::exe::vtable::WeaponGroupBomber;
    memory<u32>(edi + 8) = game::exe::vtable::WeaponGroupBomberWatcher;
    ecx = edi;
    goto at68CFEA;
at68CFE8:
    ecx = 0;
at68CFEA:
    memory<u32>(esi + 0x70) = ecx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x388);
    push(c, 0x2Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x38F);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0xEu;
    if (zero) goto at68D01B;
    ecx = eax;
    enter(c, esp, game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x3A9);  // HudPlaneSpawnScreen_Construct
    goto at68D01D;
at68D01B:
    eax = 0;
at68D01D:
    memory<u32>(esi + 0x74) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x3BD);
    push(c, 0x1B0u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x3C7);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0xFu;
    if (zero) goto at68D053;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::Unknown_VtCF5E30_Construct_0064b780, game::exe::fn::menu::InGameInterface_Init + 0x3E1);  // Unknown_VtCF5E30_Construct_0064b780
    goto at68D055;
at68D053:
    eax = 0;
at68D055:
    memory<u32>(esi + 0x78) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x3F5);
    push(c, 0x38u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x3FC);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x10u;
    if (zero) goto at68D0C7;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x418);  // FrontEndScreen_Construct
    x0 = {};
    memory<u32>(edi + 8) = game::exe::vtable::Observer;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = ebx;
    memory<u32>(edi + 0x14) = ebx;
    memory<u8>(edi + 0x18) = u8(u8(ebx));
    memory<u32>(edi) = game::exe::var::rdata::rdata_CF7978;
    memory<u32>(edi + 8) = game::exe::var::rdata::rdata_CF7960;
    memory<u32>(edi + 0x1C) = ebx;
    memory<u32>(edi + 0x20) = ebx;
    memory<u32>(edi + 0x24) = x0.u[0];
    memory<u32>(edi + 0x28) = x0.u[0];
    memory<u8>(edi + 0x30) = u8(u8(ebx));
    memory<u32>(edi + 0x34) = x0.u[0];
    ecx = edi;
    goto at68D0C9;
at68D0C7:
    ecx = 0;
at68D0C9:
    memory<u32>(esi + 0x7C) = ecx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x467);
    push(c, 0x30u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x46E);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x11u;
    if (zero) goto at68D11E;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x48A);  // FrontEndScreen_Construct
    memory<u32>(edi + 8) = game::exe::vtable::Observer;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = ebx;
    memory<u32>(edi + 0x14) = ebx;
    memory<u8>(edi + 0x18) = u8(u8(ebx));
    memory<u32>(edi) = game::exe::var::rdata::rdata_CF79F8;
    memory<u32>(edi + 8) = game::exe::var::rdata::rdata_CF79E0;
    ecx = edi;
    goto at68D120;
at68D11E:
    ecx = 0;
at68D120:
    memory<u32>(esi + 0x80) = ecx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x4C1);
    push(c, 0x7Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x4C8);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x12u;
    if (zero) goto at68D154;
    ecx = eax;
    enter(c, esp, game::exe::fn::ships::BSP_HudPeriscopeScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x4E2);  // HudPeriscopeScreen_Construct
    goto at68D156;
at68D154:
    eax = 0;
at68D156:
    memory<u32>(esi + 0x84) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x4F9);
    push(c, 0x24u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x500);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x13u;
    if (zero) goto at68D18C;
    ecx = eax;
    enter(c, esp, game::exe::fn::ships::BSP_HudSubmarineScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x51A);  // HudSubmarineScreen_Construct
    goto at68D18E;
at68D18C:
    eax = 0;
at68D18E:
    memory<u32>(esi + 0x88) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x531);
    push(c, 0x58u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x538);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x14u;
    if (zero) goto at68D206;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x554);  // FrontEndScreen_Construct
    x0 = {};
    memory<u32>(edi + 8) = game::exe::vtable::Observer;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = ebx;
    memory<u32>(edi + 0x14) = ebx;
    memory<u8>(edi + 0x18) = u8(u8(ebx));
    memory<u32>(edi) = game::exe::var::rdata::rdata_CF7938;
    memory<u32>(edi + 8) = game::exe::var::rdata::rdata_CF7920;
    memory<u32>(edi + 0x34) = ebx;
    memory<u32>(edi + 0x4C) = ebx;
    memory<u32>(edi + 0x50) = ebx;
    memory<u32>(edi + 0x40) = x0.u[0];
    memory<u32>(edi + 0x44) = x0.u[0];
    memory<u8>(edi + 0x48) = u8(u8(ebx));
    memory<u32>(edi + 0x54) = x0.u[0];
    ecx = edi;
    goto at68D208;
at68D206:
    ecx = 0;
at68D208:
    memory<u32>(esi + 0x8C) = ecx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x5A9);
    push(c, 0x90u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x5B3);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x15u;
    if (zero) goto at68D23F;
    ecx = eax;
    enter(c, esp, game::exe::fn::camera::BSP_HudFreeCameraScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x5CD);  // HudFreeCameraScreen_Construct
    goto at68D241;
at68D23F:
    eax = 0;
at68D241:
    memory<u32>(esi + 0x90) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x5E4);
    push(c, 0x28u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x5EB);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x16u;
    if (zero) goto at68D277;
    ecx = eax;
    enter(c, esp, game::exe::fn::camera::BSP_HudIdleCameraScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x605);  // HudIdleCameraScreen_Construct
    goto at68D279;
at68D277:
    eax = 0;
at68D279:
    memory<u32>(esi + 0x94) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x61C);
    push(c, 0x84u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x626);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x17u;
    if (zero) goto at68D2B2;
    ecx = eax;
    enter(c, esp, game::exe::fn::camera::BSP_HudMovieCameraDebugScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x640);  // HudMovieCameraDebugScreen_Construct
    goto at68D2B4;
at68D2B2:
    eax = 0;
at68D2B4:
    memory<u32>(esi + 0x98) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x657);
    push(c, 0x38u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x65E);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x18u;
    if (zero) goto at68D2EA;
    ecx = eax;
    enter(c, esp, game::exe::fn::camera::BSP_HudMovieCameraScreen_Construct_005cc120, game::exe::fn::menu::InGameInterface_Init + 0x678);  // HudMovieCameraScreen_Construct_005cc120
    goto at68D2EC;
at68D2EA:
    eax = 0;
at68D2EC:
    memory<u32>(esi + 0x9C) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x68F);
    push(c, 0x20u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x696);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x19u;
    if (zero) goto at68D322;
    ecx = eax;
    enter(c, esp, game::exe::fn::planes::BSP_HudEngineMovieScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x6B0);  // HudEngineMovieScreen_Construct
    goto at68D324;
at68D322:
    eax = 0;
at68D324:
    memory<u32>(esi + 0xA0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x6C7);
    push(c, 0xE8u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x6D1);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x1Au;
    if (zero) goto at68D35D;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::Unknown_VtCF0ED8_Construct_005ba7b0, game::exe::fn::menu::InGameInterface_Init + 0x6EB);  // Unknown_VtCF0ED8_Construct_005ba7b0
    goto at68D35F;
at68D35D:
    eax = 0;
at68D35F:
    memory<u32>(esi + 0xA4) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x702);
    push(c, 0x7Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x709);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x1Bu;
    if (zero) goto at68D395;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudHintsScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x723);  // HudHintsScreen_Construct
    goto at68D397;
at68D395:
    eax = 0;
at68D397:
    memory<u32>(esi + 0xA8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x73A);
    push(c, 0x2Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x741);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x1Cu;
    if (zero) goto at68D3CD;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_InGameScreen23_Construct, game::exe::fn::menu::InGameInterface_Init + 0x75B);  // InGameScreen23_Construct
    goto at68D3CF;
at68D3CD:
    eax = 0;
at68D3CF:
    memory<u32>(esi + 0xAC) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x772);
    push(c, 0x24u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x779);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x1Du;
    if (zero) goto at68D42F;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x795);  // FrontEndScreen_Construct
    memory<u32>(edi + 8) = game::exe::vtable::Observer;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = ebx;
    memory<u32>(edi + 0x14) = ebx;
    memory<u8>(edi + 0x18) = u8(u8(ebx));
    memory<u32>(edi) = game::exe::var::rdata::rdata_CF79B8;
    memory<u32>(edi + 8) = game::exe::var::rdata::rdata_CF79A0;
    memory<u32>(edi + 0x1C) = ebx;
    memory<u32>(edi + 0x20) = ebx;
    ecx = edi;
    goto at68D431;
at68D42F:
    ecx = 0;
at68D431:
    memory<u32>(esi + 0xB0) = ecx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x7D2);
    push(c, 0xCu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x7D9);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x1Eu;
    if (zero) goto at68D465;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudFollowScreen49_Construct, game::exe::fn::menu::InGameInterface_Init + 0x7F3);  // HudFollowScreen49_Construct
    goto at68D467;
at68D465:
    eax = 0;
at68D467:
    memory<u32>(esi + 0xB4) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x80A);
    push(c, 0xF0u);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::menu::InGameInterface_Init + 0x814);  // operator_new
    push(c, 0xF0u);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::menu::InGameInterface_Init + 0x822);  // _memset
    esp += 0x10u;
    memory<u32>(esp + 0x10) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x1Fu;
    if (zero) goto at68D4AE;
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudUnitPickScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x83C);  // HudUnitPickScreen_Construct
    goto at68D4B0;
at68D4AE:
    eax = 0;
at68D4B0:
    memory<u32>(esi + 0xCC) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x24) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x853);
    push(c, 0x34u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x85A);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = 0x20u;
    edi = pop(c);
    if (zero) goto at68D4E7;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudSceneInitScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x875);  // HudSceneInitScreen_Construct
    goto at68D4E9;
at68D4E7:
    eax = 0;
at68D4E9:
    memory<u32>(esi + 0xD4) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x88C);
    push(c, 0x164u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x896);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x21u;
    if (zero) goto at68D522;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudPauseScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x8B0);  // HudPauseScreen_Construct
    goto at68D524;
at68D522:
    eax = 0;
at68D524:
    memory<u32>(esi + 0xD8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x8C7);
    push(c, 0xCu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x8CE);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x22u;
    if (zero) goto at68D55A;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudPauseCheatScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x8E8);  // HudPauseCheatScreen_Construct
    goto at68D55C;
at68D55A:
    eax = 0;
at68D55C:
    memory<u32>(esi + 0xDC) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x8FF);
    push(c, 0x48u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x906);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x23u;
    if (zero) goto at68D592;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudScoringScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x920);  // HudScoringScreen_Construct
    goto at68D594;
at68D592:
    eax = 0;
at68D594:
    memory<u32>(esi + 0xE0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x937);
    push(c, 0x28u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x93E);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x24u;
    if (zero) goto at68D5CA;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudPauseMultiScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x958);  // HudPauseMultiScreen_Construct
    goto at68D5CC;
at68D5CA:
    eax = 0;
at68D5CC:
    memory<u32>(esi + 0xE4) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x96F);
    push(c, 0x1Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x976);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x25u;
    if (zero) goto at68D602;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudLimboScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x990);  // HudLimboScreen_Construct
    goto at68D604;
at68D602:
    eax = 0;
at68D604:
    memory<u32>(esi + 0xE8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x9A7);
    push(c, 0x18u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x9AE);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x26u;
    if (zero) goto at68D63A;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudSpectatorScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0x9C8);  // HudSpectatorScreen_Construct
    goto at68D63C;
at68D63A:
    eax = 0;
at68D63C:
    memory<u32>(esi + 0xB8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0x9DF);
    push(c, 0x480u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0x9E9);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x27u;
    if (zero) goto at68D675;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0xA03);  // HudSupportManagerScreen_Construct
    goto at68D677;
at68D675:
    eax = 0;
at68D677:
    memory<u32>(esi + 0xBC) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0xA1A);
    push(c, 0x270u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0xA24);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x28u;
    if (zero) goto at68D6B0;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0xA3E);  // HudPowerupManagerScreen_Construct
    goto at68D6B2;
at68D6B0:
    eax = 0;
at68D6B2:
    memory<u32>(esi + 0xC0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0xA55);
    push(c, 0x7Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0xA5C);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x29u;
    if (zero) goto at68D6E8;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::Unknown_VtCF7184_Construct_006821c0, game::exe::fn::menu::InGameInterface_Init + 0xA76);  // Unknown_VtCF7184_Construct_006821c0
    goto at68D6EA;
at68D6E8:
    eax = 0;
at68D6EA:
    memory<u32>(esi + 0xC4) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0xA8D);
    push(c, 0x2Cu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::menu::InGameInterface_Init + 0xA94);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC) = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0x2Au;
    if (zero) goto at68D720;
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_HudCountersScreen_Construct, game::exe::fn::menu::InGameInterface_Init + 0xAAE);  // HudCountersScreen_Construct
    goto at68D722;
at68D720:
    eax = 0;
at68D722:
    memory<u32>(esi + 0xC8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, eax, game::exe::fn::menu::InGameInterface_Init + 0xAC5);
    push(c, ebx);
    push(c, 0x20u);
    ecx = esi;
    enter(c, esp, game::exe::fn::screen::open, game::exe::fn::menu::InGameInterface_Init + 0xACF);  // FrontEndManager_PushInterfaceRequest
    ecx = memory<u32>(esi + 0x40);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_StoreField1C, game::exe::fn::menu::InGameInterface_Init + 0xAD8);  // InGameInterface_StoreField1C
    ecx = memory<u32>(esp + 0x18);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x18u;
    c.esp = esp + 4; return;
}


// 68D8D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_68D8D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::TitleScreen_Activate;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    { const u8 left = memory<u8>(game::exe::var::data::data_E198CC), right = 0, result = u8(left - right); zero = result == 0; }
    word14 = esi;
    esi = ecx;
    if (zero) goto at68D92F;
    ecx = memory<u32>(game::exe::var::mission::storage);
    enter(c, entry - 0x14, game::exe::fn::mission::storageCheckAgain, game::exe::fn::menu::TitleScreen_Activate + 0x2D);  // StorageOperation_ResetAvailability
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x5E8) != 0) goto at68D983;
    word18 = 4;
    enter(c, entry - 0x18, game::exe::fn::menu::requestState, game::exe::fn::menu::TitleScreen_Activate + 0x43);  // Game_RequestState
    eax = memory<u32>(game::exe::var::theGame);
    memory<u8>(eax + 0x5EC) = u8(0);
    esi = word14;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at68D92F:
    word18 = 0x18u;
    enter(c, entry - 0x18, game::exe::fn::crt::newMemory, game::exe::fn::menu::TitleScreen_Activate + 0x66);  // operator_new_00bf681b
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto at68D952;
    ecx = eax;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_PressStartScreen_Construct, game::exe::fn::menu::TitleScreen_Activate + 0x80);  // PressStartScreen_Construct
    goto at68D954;
at68D952:
    eax = 0;
at68D954:
    memory<u32>(esi + 0x40) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x14, eax, game::exe::fn::menu::TitleScreen_Activate + 0x98);
    esi = memory<u32>(esi + 0x40);
    setLow(eax, 1);
    ecx = esi;
    memory<u8>(esi + 4) = u8(u8(eax));
    memory<u8>(esi + 5) = u8(u8(eax));
    enter(c, entry - 0x14, game::exe::fn::screen::commitVisibility, game::exe::fn::menu::TitleScreen_Activate + 0xAA);  // FrontEndScreen_CommitVisibility
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x18);
    ecx = esi;
    enter(c, entry - 0x14, eax, game::exe::fn::menu::TitleScreen_Activate + 0xB3);
at68D983:
    ecx = wordC;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// 68E730
s32 function_68E730(Object_75* self) {
    const u32 value_C = self->field_C;
    checked::checkIteratorRange(value_C, value_C + at<u32>(self, 16));
    u32 value = value_C >> 1;
    const s32 value2 = value_C & 1;
    checked::checkIterator(value_C < self->field_C + at<u32>(self, 16));
    const u32 value_8 = self->field_8;
    if (value_8 <= value) value -= value_8;
    const s32 value3 = at<s32>(self->field_4.get(), s32(value * 4)) + value2 * 8;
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
        checked::checkIteratorOwner(addressOf(renderAliasList), addressOf(renderAliasList));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(addressOf(renderAliasList), addressOf(child_0));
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
        checked::checkIterator(addressOf(child_0) != at<u32>(renderAliasList, 4));
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = renderAliasList->field_4.get();
    checked::checkIteratorOwner(addressOf(renderAliasList), addressOf(renderAliasList));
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_690B00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    eax = arg1;
    if (memory<u32>(eax) == 0) goto at690B1B;
    word4 = eax;
    ecx += 0x30u;
    enter(c, entry - 4, game::exe::fn::menu::fn_5FFB20, game::exe::fn::awardTracker::isActiveHintBlocking + 0x12);
    setLow(eax, memory<u8>(eax + 0x114));
    c.esp = entry + 8; return;
at690B1B:
    setLow(eax, 0);
    c.esp = entry + 8; return;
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
    {EXE_ROW(fn::menu::InGameInterface_Init), "auto_menu", "InGameInterface_Init", enter_68CC70},
    {EXE_ROW(fn::menu::TitleScreen_Activate), "auto_menu", "TitleScreen_Activate", enter_68D8D0},
    {EXE_ROW(fn::menu::function_68E730), "auto_menu", "function_68E730", GAME_MEMBER(function_68E730)},
    {EXE_ROW(fn::hints::clear), "auto_menu", "AwardTracker_ClearHintQueue", GAME_MEMBER(AwardTracker_ClearHintQueue)},
    {EXE_ROW(fn::other::BSP_AwardTracker_TouchRecentHint), "auto_menu", "AwardTracker_TouchRecentHint", GAME_MEMBER(AwardTracker_TouchRecentHint)},
    {EXE_ROW(fn::awardTracker::isActiveHintBlocking), "auto_menu", "AwardTracker_IsActiveHintBlocking", enter_690B00},
    {EXE_ROW(fn::awardTracker::removeStoredHint), "auto_menu", "AwardTracker_RemoveStoredHint", GAME_MEMBER(AwardTracker_RemoveStoredHint)},
    {EXE_ROW(fn::other::BSP_AwardTracker_ClearNewHintHistory), "auto_menu", "AwardTracker_ClearNewHintHistory", GAME_MEMBER(AwardTracker_ClearNewHintHistory)},
};
extern "C" const x32::Fn k3a_0068AB30 = GAME_MEMBER(InGameInterface_LeaveUnitRequestLevel); extern "C" void k3_0068AB30(x32::Cpu& c) { k3a_0068AB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068EA70 = GAME_MEMBER(AwardTracker_TouchRecentHint); extern "C" void k3_0068EA70(x32::Cpu& c) { k3a_0068EA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690B00 = enter_690B00; extern "C" void k3_00690B00(x32::Cpu& c) { k3a_00690B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690C30 = GAME_MEMBER(AwardTracker_RemoveStoredHint); extern "C" void k3_00690C30(x32::Cpu& c) { k3a_00690C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00690CA0 = GAME_MEMBER(AwardTracker_ClearNewHintHistory); extern "C" void k3_00690CA0(x32::Cpu& c) { k3a_00690CA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
