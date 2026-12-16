// xscene6f5920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene6f5920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene6f5920e {
namespace {
// 6F5920
bool CommandBuilding_IsSelectable(CommandBuilding* self) {
    if ((self->field_790 == 0 || self->field_538->field_70 != 88) && self->field_5C != 0 && self->field_5D == 0 && self->field_60 == 0 && self->field_5E == 0) {
        return true;
    }
    return false;
}

// 6F5960
float CommandBuilding_CaptureRangeSquared(CommandBuilding* self) {
    auto* captureRange = self->captureRange.get();
    return float(s32(addressOf(captureRange)) * s32(addressOf(captureRange)));
}

// 6F5AE0
void CommandBuilding_Destruct(CommandBuilding* self) {
    auto* fixedStepCallback = &self->field_310;
    auto* commandBuildingPowerupBinding = &self->field_758;
    self->table = kTable_CommandBuilding;
    self->byte20 = kText_PXo;
    self->field_24 = kTable_CommandBuilding_;
    self->field_170 = kText__0Xo;
    self->field_1E4 = kTable_CommandBuilding__;
    fixedStepCallback->prev = kTable_CommandBuilding___;
    self->field_38C = kTable_CommandBuilding____;
    self->field_72C = kText_pXo;
    commandBuildingPowerupBinding->field_0 = kTable_CommandBuilding_____;
    exe::FixedStepCallback_Unregister(fixedStepCallback);
    exe::CriticalSection_DestroyOwned(&self->field_764);
    auto* pointerVector = &self->field_7DC;
    exe::PointerVector_Resize(pointerVector, 0);
    exe::free(pointerVector->field_0);
    auto* child_794 = self->field_794.get();
    if (child_794) {
        exe::free(child_794);
        self->field_794.address = 0;
    }
    exe::function_5A0B80(&self->field_784);
    auto* garrisonVector = &self->field_778;
    exe::GarrisonVector_Resize(garrisonVector, 0);
    exe::free(garrisonVector->field_0);
    exe::CommandBuildingPowerupBinding_Destruct(commandBuildingPowerupBinding);
    exe::LandFort_Destruct(self);
}

// 6F5C10
Unit* CommandBuilding_Allocate(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(2024);
    std::memset(new_, 0, 2024u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::CommandBuilding_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 6F6740
Object_9* CommandBuilding_InitAll(CommandBuilding* self) {
    exe::LandFort_LoadSavedState(self);
    exe::CommandBuilding_AdoptNearbyGarrison(self);
    auto* child_54 = self->field_54.get();
    self->field_7B8.address = addressOf(child_54);
    return child_54;
}

// 6F6760
// to polish: 42 places without a name, block left with break, long
void CommandBuilding_CaptureTick(CommandBuilding* self) {
    Object_16 local4{};
    local4.field_1 = 0;
    Object_15 local3{};
    local3.items_0[0] = 0;
    local3.field_1 = 0;
    auto* object_9 = g_E188A8.get();
    auto* child_64 = object_9->field_19CC->field_64.get();
    Object_13 local{};
    local.items_0[2].address = bitsOf(self->field_7A8);
    local.items_0[0].address = 0;
    local.items_0[1].address = 0;
    Object_14 local2{};
    local2.items_0[0].address = 0;
    local2.field_4 = 0;
    local2.field_8 = 0;
    local2.field_C = 0;
    local2.field_10 = 0;
    local2.field_14 = 0;
    local2.field_18 = 0;
    local2.field_1C = 0;
    Object_17 local5{};
    local5.items_0[0] = 0;
    local5.field_4 = 0;
    local5.field_8 = 0;
    local5.field_C = 0;
    local5.field_10 = 0;
    local5.field_14 = 0;
    local5.field_18 = 0;
    local5.field_1C = 0;
    local4.items_0[0] = 0;
    struct { SessionMessage part; u8 rest[60]; } sessionMessage2_{};
    SessionMessage& sessionMessage2 = sessionMessage2_.part;
    Object_8* child_538{};
    Object_8* child_5382{};
    Ref<Object_9>* p{};
    GameplayModifiers* gameplayModifiers{};
    GameplayModifiers* gameplayModifiers2{};
    float productForUnit{};
    float productForUnit2{};
    while (child_64) {
        auto* commandBuilding_8 = child_64->commandBuilding_8.get();
        if (self->field_C8 == 0) {
            auto* entityPose_3C = self->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, object_9);
            auto* entityPose_3C2 = self->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &self->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&self->field_74, &sessionMessage2.field_50, &entityPose_3C2->world);
            }
            object_9 = exe::Matrix_Copy4x4X87(&self->field_CC, multiply4x4);
            self->field_C8 = 1;
            self->field_10C = 0;
        }
        if (commandBuilding_8->field_C8 == 0) {
            auto* entityPose_3C3 = commandBuilding_8->entityPose_3C.get();
            if (entityPose_3C3) exe::EntityPose_RefreshWorld(entityPose_3C3, object_9);
            auto* entityPose_3C4 = commandBuilding_8->entityPose_3C.get();
            Matrix* multiply4x42{};
            if (!entityPose_3C4) {
                multiply4x42 = &commandBuilding_8->field_74;
            }
            else {
                multiply4x42 = exe::Matrix_Multiply4x4(&commandBuilding_8->field_74, &sessionMessage2.field_90, &entityPose_3C4->world);
            }
            exe::Matrix_Copy4x4X87(&commandBuilding_8->field_CC, multiply4x42);
            commandBuilding_8->field_C8 = 1;
            commandBuilding_8->field_10C = 0;
        }
        object_9 = self->captureRange.get();
        local5.field_24 = commandBuilding_8->field_FC - self->field_FC;
        local5.field_20 = commandBuilding_8->field_100 - self->field_100;
        const float x_20 = local5.field_20;
        const float x_24 = local5.field_24;
        const float x = commandBuilding_8->field_104 - self->field_104;
        if (!(x_20 * x_20 + x_24 * x_24 + x * x > float(s32(addressOf(object_9)) * s32(addressOf(object_9))))) {
            object_9 = callVirtual<Object_9*>(commandBuilding_8, 23 /* IsKindOf */, {12});
            if (u8(addressOf(object_9)) == 0 || commandBuilding_8->field_1188 == 0) {
                object_9 = commandBuilding_8->field_54.get();
                if (s32(addressOf(object_9)) < 2 && commandBuilding_8->field_5C != 0 && commandBuilding_8->field_5D == 0 && commandBuilding_8->field_60 == 0 && commandBuilding_8->field_5E == 0) {
                    do {
                        child_538 = commandBuilding_8->field_538.get();
                        p = &local.items_0[s32(addressOf(object_9))];
                        if (g_E0C978 != 0) {
                            gameplayModifiers2 = g_F88C30.get();
                            if (gameplayModifiers2->field_100 != 0) {
                                productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers2, 10, commandBuilding_8);
                                break;
                            }
                        }
                        productForUnit = 1.0f;
                    } while (false);
                    object_9 = pointer<Object_9>(s32(child_538->field_804 * productForUnit + float(s32((*p).address))));
                    const s32 value_188 = commandBuilding_8->field_188;
                    (*p).address = addressOf(object_9);
                    if (value_188 < 8) {
                        do {
                            child_5382 = commandBuilding_8->field_538.get();
                            if (g_E0C978 != 0) {
                                gameplayModifiers = g_F88C30.get();
                                if (gameplayModifiers->field_100 != 0) {
                                    productForUnit2 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 10, commandBuilding_8);
                                    break;
                                }
                            }
                            productForUnit2 = 1.0f;
                        } while (false);
                        auto* p2 = as<Ref<Object_9>>(advance(&local2, value_188 * 4));
                        object_9 = pointer<Object_9>(s32(child_5382->field_804 * productForUnit2 + float(s32((*p2).address))));
                        (*p2).address = addressOf(object_9);
                    }
                }
            }
        }
        child_64 = child_64->field_4.get();
    }
    GameplayModifiers* gameplayModifiers3{};
    float productForUnit3{};
    Object_8* child_5383{};
    float productForUnit4{};
    GameplayModifiers* gameplayModifiers4{};
    for (auto* child_794 = self->field_794.get(); child_794 != self->field_794.get() + self->field_798; ++child_794) {
        auto* result = exe::function_6AC220(*child_794);
        if (result && callVirtual<bool>(result, 23 /* IsKindOf */, {12}) && result->field_5C != 0 && result->field_5D == 0 && result->field_60 == 0 && result->field_5E == 0 && result->field_1188 != 0) {
            auto* child_54 = result->field_54.get();
            if (s32(addressOf(child_54)) < 2) {
                auto* child_5384 = result->field_538.get();
                s32 value_1882 = result->field_188;
                local.items_0[s32(addressOf(child_54))].address = addressOf(advance(local.items_0[s32(addressOf(child_54))].get(), child_5384->field_810));
                bool yes = value_1882 >= 8;
                if (value_1882 == 8) {
                    value_1882 = result->field_180;
                    if (value_1882 == 8) value_1882 = result->field_120C;
                    if (child_5384->field_804 == 0.0f && u32(value_1882) <= 7u) {
                        do {
                            if (g_E0C978 != 0) {
                                gameplayModifiers3 = g_F88C30.get();
                                if (gameplayModifiers3->field_100 != 0) {
                                    productForUnit4 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers3, 10, result);
                                    break;
                                }
                            }
                            productForUnit4 = 1.0f;
                        } while (false);
                        const s32 value = s32(float(child_5384->field_810) * productForUnit4 + float(at<s32>(&local5, value_1882 * 4)));
                        at<s32>(&local5, value_1882 * 4) = value;
                    }
                    yes = value_1882 >= 8;
                }
                if (!yes) {
                    do {
                        child_5383 = result->field_538.get();
                        if (g_E0C978 != 0) {
                            gameplayModifiers4 = g_F88C30.get();
                            if (gameplayModifiers4->field_100 != 0) {
                                productForUnit3 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers4, 10, result);
                                break;
                            }
                        }
                        productForUnit3 = 1.0f;
                    } while (false);
                    const s32 value2 = s32(child_5383->field_804 * productForUnit3 + float(s32(local2.items_0[value_1882].address)));
                    local2.items_0[value_1882].address = value2;
                    at<u8>(&local4, value_1882) = 1;
                }
            }
        }
    }
    CommandBuilding* commandBuilding_AC{};
    u32 value_180{};
    Object_24* result3{};
    Ref<Object_26>* p3{};
    GameplayModifiers* gameplayModifiers5{};
    Object_26* p32{};
    Object_27* result4{};
    s32 value_54{};
    Object_23* result2{};
    Object_29* result5{};
    float productForUnit5{};
    s32 value3{};
    Ref<Object_28>* child_0{};
    for (s32 i = 0; i < self->field_7E0; ++i) {
        do {
            child_0 = self->field_7DC.field_0.get();
            value_54 = child_0[i]->field_54;
            p3 = as<Ref<Object_26>>(child_0 + i);
            p32 = (*p3).get();
            value3 = s32(float(s32(local.items_0[value_54].address)) + (*p3)->field_314->field_D8);
            local.items_0[value_54].address = value3;
            if (callVirtual<s32>(p32, 66) != 0) {
                result4 = callVirtual<Object_27*>(self->field_7DC.field_0.get()[i].get(), 66);
                if (result4->field_AC != 0) {
                    result3 = callVirtual<Object_24*>(self->field_7DC.field_0.get()[i].get(), 66);
                    value_180 = result3->field_AC->field_180;
                    result5 = callVirtual<Object_29*>(self->field_7DC.field_0.get()[i].get(), 66);
                    if (callVirtual<bool>(result5->field_AC.get(), 23, {2})) {
                        result2 = callVirtual<Object_23*>(self->field_7DC.field_0.get()[i].get(), 66);
                        commandBuilding_AC = result2->commandBuilding_AC.get();
                        if (g_E0C978 != 0) {
                            gameplayModifiers5 = g_F88C30.get();
                            if (gameplayModifiers5->field_100 != 0) {
                                productForUnit5 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers5, 10, commandBuilding_AC);
                                break;
                            }
                        }
                    }
                    productForUnit5 = 1.0f;
                    break;
                }
            }
            value_180 = self->field_7DC.field_0.get()[i]->field_4B8;
            productForUnit5 = 1.0f;
        } while (false);
        if (value_180 <= 7u) {
            const float x2 = float(s32(local2.items_0[s32(value_180)].address));
            const s32 value4 = s32(self->field_7DC.field_0.get()[i]->field_314->field_D8 * productForUnit5 + x2);
            local2.items_0[s32(value_180)].address = value4;
            at<u8>(&local3, s32(value_180)) = 1;
        }
    }
    do {
        auto* child_542 = self->field_54.get();
        if (s32(addressOf(child_542)) < 2) {
            auto* p4 = &local.items_0[!child_542];
            float productForUnit6{};
            if (g_E0C978 != 0) {
                auto* gameplayModifiers6 = g_F88C30.get();
                if (gameplayModifiers6->field_10C != 0) {
                    productForUnit6 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers6, 11, self);
                    (*p4).address = s32(float(s32((*p4).address)) / productForUnit6);
                    break;
                }
            }
            productForUnit6 = 1.0f;
            (*p4).address = s32(float(s32((*p4).address)) / productForUnit6);
        }
    } while (false);
    if (self->field_7A8 == 0.0f) exe::WarningManager_ReportCaptureShip(g_F8A0C4, self, 0);
    const s32 value_0 = local.items_0[0].address;
    auto* child_02 = as<MultiLobbyOptionRegistry>(local.items_0[1].get());
    const s32 value5 = value_0 <= s32(addressOf(child_02)) ? (value_0 >= s32(addressOf(child_02))) + 1 : 0;
    do {
        if (value_0 > 0) {
            if (s32(addressOf(child_02)) > 0) {
                self->field_7A8 = float(value_0 - s32(addressOf(child_02))) + self->field_7A8;
                break;
            }
            if (!child_02) {
                const float x_7A8 = self->field_7A8;
                if (!(0.0f > x_7A8)) {
                    self->field_7A8 = float(s32(local.items_0[0].address)) + x_7A8;
                    break;
                }
                auto* singleton = exe::MultiLobbyOptionRegistry_GetSingleton(child_02);
                const float x3 = singleton->field_C0 + self->field_7A8;
                self->field_7A8 = x3;
                if (!(0.0f > x3)) {
                    self->field_7A8 = float(s32(local.items_0[0].address)) + 0.0f;
                    break;
                }
                self->field_7A8 = float(s32(local.items_0[0].address)) + x3;
                break;
            }
        }
        if (value_0 == 0 && s32(addressOf(child_02)) > 0) {
            const float x_7A82 = self->field_7A8;
            if (x_7A82 > 0.0f) {
                auto* singleton2 = exe::MultiLobbyOptionRegistry_GetSingleton(child_02);
                const float x4 = self->field_7A8 - singleton2->field_C0;
                self->field_7A8 = x4;
                if (x4 > 0.0f) {
                    self->field_7A8 = x4 - float(s32(local.items_0[1].address));
                }
                else {
                    self->field_7A8 = 0.0f - float(s32(local.items_0[1].address));
                }
            }
            else {
                self->field_7A8 = x_7A82 - float(s32(local.items_0[1].address));
            }
        }
        else {
            const float x_7A83 = self->field_7A8;
            bool yes2{};
            float x5{};
            if (x_7A83 > 0.0f) {
                auto* singleton3 = exe::MultiLobbyOptionRegistry_GetSingleton(child_02);
                x5 = self->field_7A8 - singleton3->field_C0;
                yes2 = x5 > 0.0f;
            }
            else {
                if (!(0.0f > x_7A83)) {
                    self->field_7A8 = 0.0f;
                    break;
                }
                auto* singleton4 = exe::MultiLobbyOptionRegistry_GetSingleton(child_02);
                x5 = singleton4->field_C0 + self->field_7A8;
                yes2 = 0.0f > x5;
            }
            self->field_7A8 = x5;
            if (!yes2) x5 = 0.0f;
            self->field_7A8 = x5;
        }
    } while (false);
    const float x_7A84 = self->field_7A8;
    float x6 = x_7A84 - floatOf(local.items_0[2].address);
    if (!(x6 > 0.0f)) x6 = -0.0f - x6;
    if (x6 > 0.0f && self->field_54.get() == pointer<Object_9>(0x2)) {
        const s32 value_7A4 = self->field_7A4;
        local.items_0[2].address = bitsOf(x_7A84);
        exe::SessionMessage_ConstructBase(&sessionMessage2.field_28, 213);
        sessionMessage2.field_40 = 0;
        sessionMessage2.position = 1;
        sessionMessage2.field_42 = 0;
        sessionMessage2.field_28 = kText_P2o;
        sessionMessage2.field_44 = floatOf(local.items_0[2].address);
        sessionMessage2.field_48 = value_7A4;
        sessionMessage2.field_4C = value5;
        exe::Session_RouteMessage(self, &sessionMessage2.field_28, 4, 0);
    }
    float x_7A85 = self->field_7A8;
    if (!(x_7A85 > 0.0f)) x_7A85 = -0.0f - x_7A85;
    const s32 value_7A42 = self->field_7A4;
    if (!(x_7A85 >= float(value_7A42))) {
        self->field_7AC = value5;
        return;
    }
    auto* object = &g_E188A8->field_18D0;
    s32 value6 = 8;
    s32 value7 = 0;
    s32 value8 = 2;
    s32 value9{};
    Object_34* child_8{};
    s32 value10{};
    Object_35* child_03{};
    Object_36* child_4{};
    s32 value11{};
    s32 value12{};
    Object_37* object2{};
    do {
        do {
            object2 = pointer<Object_37>(at<s32>(object, -4));
            if (object2->field_28 == value5 || object2->field_8 == 0 || (object2->field_9 != 0 && object2->field_A == 0)) {
                if (value6 != 8) {
                    value12 = at<s32>(&local5, value6 * 4) + s32(local2.items_0[value6].address);
                    if (at<s32>(&local5, value7) + at<s32>(&local2.items_0, value7) <= value12) break;
                }
                value6 = value8 - 2;
            }
        } while (false);
        do {
            child_03 = object->field_0.get();
            if (child_03->field_28 == value5 || child_03->field_8 == 0 || (child_03->field_9 != 0 && child_03->field_A == 0)) {
                if (value6 != 8) {
                    value11 = at<s32>(&local5, value6 * 4) + s32(local2.items_0[value6].address);
                    if (at<s32>(&local5, value7 + 4) + at<s32>(&local2, value7 + 4) <= value11) break;
                }
                value6 = value8 - 1;
            }
        } while (false);
        do {
            child_4 = object->field_4.get();
            if (child_4->field_28 == value5 || child_4->field_8 == 0 || (child_4->field_9 != 0 && child_4->field_A == 0)) {
                if (value6 != 8) {
                    value10 = at<s32>(&local5, value6 * 4) + s32(local2.items_0[value6].address);
                    if (at<s32>(&local5, value7 + 8) + at<s32>(&local2, value7 + 8) <= value10) break;
                }
                value6 = value8;
            }
        } while (false);
        do {
            child_8 = object->field_8.get();
            if (child_8->field_28 == value5 || child_8->field_8 == 0 || (child_8->field_9 != 0 && child_8->field_A == 0)) {
                if (value6 != 8) {
                    value9 = at<s32>(&local5, value6 * 4) + s32(local2.items_0[value6].address);
                    if (at<s32>(&local5, value7 + 12) + at<s32>(&local2, value7 + 12) <= value9) break;
                }
                value6 = value8 + 1;
            }
        } while (false);
        value8 += 4;
        value7 += 16;
        object = advance(object, 16);
    } while (value8 - 2 < 8);
    self->field_7A8 = 0.0f;
    exe::SessionMessage_ConstructBase(&sessionMessage2, 213);
    sessionMessage2.name = 0;
    sessionMessage2.field_4 = 1;
    sessionMessage2.field_1A = 0;
    sessionMessage2.vtable = kText_P2o;
    sessionMessage2.direction = 0.0f;
    sessionMessage2.entries = value_7A42;
    sessionMessage2.field_24 = 2;
    exe::Session_RouteMessage(self, &sessionMessage2, 4, 0);
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 211);
    sessionMessage.name = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.field_1A = 0;
    sessionMessage.vtable = kTable_CommandBuilding______;
    sessionMessage.direction = floatOf(value6);
    part<u8>(sessionMessage.entries, 0) = 0;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
    const s32 value13 = at<u8>(&local3, value6);
    const s32 value14 = at<u8>(&local4, value6);
    sessionMessage.vtable = kTable_SessionMessageRoot;
    const s32 value15 = (u8(value14) != 0 ? -43 : 0) + 55;
    exe::MissionScoring_CaptureAwards(g_E188A8->missionScoring_21A0, value6, value15, (u8(value13) != 0 ? -6 : 0) + 55);
    self->field_7AC = value5;
}

// 6FC480
void ElevatorPlatform_Tick(ElevatorPlatform* self, float dt) {
    auto* observer_14 = self->field_20.observer_14.get();
    const u32 value = (self->field_50 != 0) * 0x1000000;
    if (observer_14 && observer_14->field_5D != 0) {
        auto* observer_142 = self->field_20.observer_14.get();
        auto* object = &self->field_20;
        if (observer_142) {
            exe::Observer_UnregisterPair(observer_142, object);
            object->observer_14.address = 0;
        }
    }
    const s32 value_50 = self->field_50;
    if (value_50 == 1) {
        const float x = self->field_18 - self->field_44 * dt * self->field_4C;
        self->field_18 = x;
        if (0.0f >= x) {
            const float x2 = -self->field_1C;
            if (x2 > x) {
                self->field_18 = x2;
                self->field_50 = 0;
            }
            auto* child_54 = self->field_54.get();
            if (child_54) callVirtual(child_54, 3, {0});
        }
    }
    else if (value_50 == 2) {
        const float x3 = self->field_44 * dt * self->field_4C + self->field_18;
        self->field_18 = x3;
        const float x_48 = self->field_48;
        if (x3 >= x_48) {
            const float x4 = x_48 + self->field_1C;
            if (x3 >= x4) {
                self->field_18 = x4;
                self->field_50 = 0;
            }
            auto* child_542 = self->field_54.get();
            if (child_542) callVirtual(child_542, 3, {0});
        }
    }
    if (self->field_20.observer_14) exe::ElevatorPlatform_CarryPlane(self);
    if (value >> 24 != 0u) {
        const float x_18 = self->field_18;
        float x_482{};
        if (0.0f > x_18) {
            x_482 = 0.0f;
        }
        else {
            x_482 = self->field_48;
            if (!(x_18 > x_482)) x_482 = x_18;
        }
        callVirtual(self->field_8.get(), 1, {x_482});
        return;
    }
    self->field_4C = 1.0f;
    if (g_E188A8->field_1FE4 == 2) {
        auto* observer_143 = self->field_20.observer_14.get();
        if (observer_143) {
            const s32 value_900 = observer_143->field_900;
            if (value_900 == 4 || value_900 == 5) {
                auto* observer_144 = self->field_20.observer_14.get();
                auto* object2 = &self->field_20;
                if (observer_144) {
                    exe::Observer_UnregisterPair(observer_144, object2);
                    object2->observer_14.address = 0;
                }
            }
        }
    }
}

// 700B60
Object_45* DummyTarget_DetachFromWorldLists(DummyTarget* self) {
    exe::BombFamily_DetachFromWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_238 = child_30->field_238.get();
    auto* unitList = &child_30->field_234;
    if (child_238) {
        bool leave{};
        for (;;) {
            leave = false;
            if (child_238->dummyTarget_8.get() == self) break;
            child_238 = child_238->field_4.get();
            if (!child_238) {
                leave = true;
                break;
            }
        }
        if (!leave) exe::UnitList_EraseNode(unitList, child_238);
    }
    auto* child_302 = self->field_30.get();
    auto* child_244 = child_302->field_244.get();
    auto* unitList2 = &child_302->field_240;
    while (child_244) {
        if (child_244->dummyTarget_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList2, child_244);
            return eraseNode;
        }
        child_244 = child_244->field_4.get();
    }
    return child_244;
}

// 700DD0
Object_47* DummyTargetBulletClass_CreateEntity(DummyTargetClass* self, s32 arg1) {
    auto* new_ = as<DummyTarget>(exe::operator_new(1184));
    std::memset(new_, 0, 1184u);
    Object_47* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::DummyTarget_Construct(new_, arg1);
    }
    construct->dummyTargetClass_314.address = addressOf(self);
    return construct;
}

// 7021C0
// to polish: 2 places without a name
void MessageLoad_InitRecord(Object_48* filter, Object_49* flags, Object_50* ids, s32 enabled) {
    at<s32>(filter, 0) = 0;
    filter->field_4 = 0;
    filter->field_8 = 0;
    filter->field_C = 0;
    filter->field_10 = 0;
    filter->field_12 = 0;
    if (u8(enabled) == 0) {
        flags->field_0 = 0;
        flags->field_2 = 0;
        return;
    }
    flags->field_0 = 0;
    flags->field_2 = 0;
    for (s32 i = 0; i < ids->field_4; ++i) {
        const s32 value = ids->field_0.get()[i];
        at<u8>(filter, value) = 1;
        if (value != 0 && value != 1 && value != 2 && value != 3 && value != 4 && value != 5 && value != 6 && value != 13) {
            if (value != 7 && value != 8 && value != 9 && value != 10 && value != 12 && value != 11) {
                if (value == 14 || value == 15 || value == 16 || value == 17) flags->field_2 = 1;
            }
            else {
                part<u8>(flags->field_0, 1) = 1;
            }
        }
        else {
            part<u8>(flags->field_0, 0) = 1;
        }
    }
}

// 702A80
String* MessageMap_BuildPath(String* string, String* string2) {
    String string3{};
    string3.construct(pointer<char>(kText_lua));
    String string4{};
    string4.construct(pointer<char>(kText_Scripts_datatables_messagemaps));
    auto* characters = string4.characters.get();
    String string5{};
    exe::NativeString_Concat(exe::NativeString_Concat(&string4, &string5, string2), string, &string3);
    string5.destroy();
    if (characters) {
        const s32 value = string4.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string3.destroy();
    return string;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::CommandBuilding_IsSelectable), "auto_scene", "CommandBuilding_IsSelectable", GAME_MEMBER(CommandBuilding_IsSelectable)},
    {EXE_ROW(fn::scene::CommandBuilding_CaptureRangeSquared), "auto_scene", "CommandBuilding_CaptureRangeSquared", GAME_MEMBER(CommandBuilding_CaptureRangeSquared)},
    {EXE_ROW(fn::other::BSP_CommandBuilding_Destruct), "auto_scene", "CommandBuilding_Destruct", GAME_MEMBER(CommandBuilding_Destruct)},
    {EXE_ROW(fn::scene::CommandBuilding_Allocate), "auto_scene", "CommandBuilding_Allocate", GAME_MEMBER(CommandBuilding_Allocate)},
    {EXE_ROW(fn::scene::CommandBuilding_InitAll), "auto_scene", "CommandBuilding_InitAll", GAME_MEMBER(CommandBuilding_InitAll)},
    {EXE_ROW(fn::scene::CommandBuilding_CaptureTick), "auto_scene", "CommandBuilding_CaptureTick", GAME_MEMBER(CommandBuilding_CaptureTick)},
    {EXE_ROW(fn::planes::stepElevator), "auto_scene", "ElevatorPlatform_Tick", GAME_MEMBER(ElevatorPlatform_Tick)},
    {EXE_ROW(fn::scene::DummyTarget_DetachFromWorldLists), "auto_scene", "DummyTarget_DetachFromWorldLists", GAME_MEMBER(DummyTarget_DetachFromWorldLists)},
    {EXE_ROW(fn::scene::DummyTargetBulletClass_CreateEntity), "auto_scene", "DummyTargetBulletClass_CreateEntity", GAME_MEMBER(DummyTargetBulletClass_CreateEntity)},
    {EXE_ROW(fn::app::BSP_MessageLoad_InitRecord_007021c0), "auto_scene", "MessageLoad_InitRecord", GAME_STDCALL(MessageLoad_InitRecord)},
    {EXE_ROW(fn::other::BSP_MessageMap_BuildPath), "auto_scene", "MessageMap_BuildPath", GAME_STDCALL(MessageMap_BuildPath)},
};
extern "C" const x32::Fn k3a_00702A80 = GAME_STDCALL(MessageMap_BuildPath); extern "C" void k3_00702A80(x32::Cpu& c) { k3a_00702A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007021C0 = GAME_STDCALL(MessageLoad_InitRecord); extern "C" void k3_007021C0(x32::Cpu& c) { k3a_007021C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
