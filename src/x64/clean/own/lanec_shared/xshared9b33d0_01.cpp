// xshared9b33d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared9b33d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared9b33d0 {
namespace {
// 9B33D0
s32 function_9B33D0() {
    return 0;
}

// 9B3680
void BotTaskLand_SwitchState(BotTaskLand* self, Object_2* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9B36F0
Object_3* BotTaskLand_TargetRecord(BotTaskLand* self, Object_3* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9B4670
Vec3* BotApproachLevelBomb_GetTargetPoint(BotApproachLevelBomb* self, Vec3* to) {
    to->x = self->field_4C;
    to->y = self->field_50;
    to->z = self->field_54;
    return to;
}

// 9B4690
BotApproachLevelBomb* BotApproachLevelBomb_ConstructFromStream(BotApproachLevelBomb* self, s32 arg1, ArchiveReaderRef* archiveReaderRef) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, arg1, singleton->field_458);
    self->speedRatio24 = kTable_BotApproachLevelBomb;
    self->timeErrorC4 = 0;
    Object_8 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_ConstructFromStream(&self->stepC8, local.field_0, local.field_4, local.field_8);
    self->field_A4 = 16.0f;
    self->field_AC = self->projtime74->field_188;
    self->field_B0 = 1.2e+03f;
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_releaseTime, 2, &self->field_A8});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_startDist, 2, &self->field_B4});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_releaseError, 2, &self->field_C4});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_attackDist, 2, &self->field_B8});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_targetDist, 2, &self->field_BC});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_bayDoorState, 3, &self->field_CC});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_insideAttackRange, 3, &self->field_CD});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_targetHdg, 2, &self->field_C0});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_currentAvoidFlag, 1, &self->field_C8});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_calcHitPos, 5, &self->field_D0});
    return self;
}

// 9B4D00
// to polish: block left with break, long
Object_13* BotStateLevelBombAttackRun_Tick(BotStateLevelBombAttackRun* self, float x1) {
    const double value_1C = self->field_1C;
    auto* pilotBot = &self->field_4;
    const s32 value_C0 = self->field_4.field_0->field_C0;
    struct { Object_12 part; u8 rest[8]; } local_{};
    Object_12& local = local_.part;
    if (x1 >= value_1C) {
        const double value = double(self->field_18) - x1;
        local.field_20.x = float(100.0);
        self->field_1C = float(value_1C + value);
        auto* child_0 = pilotBot->field_0.get();
        local.field_20.y = float(60.0);
        local.field_20.z = float(120.0);
        local.field_14.x = float(0.0);
        local.field_14.y = float(0.0);
        local.field_14.z = float(0.0);
        exe::Bot_NearFieldUnitAvoidanceProbe(child_0->bot_C, child_0->field_4, &local.field_20, &local.field_40, &local.field_34, &local.field_14, 1);
        self->field_20 = float(float(-local.field_40.x * local.field_34.y * local.field_34.z) * 0.5235987901687622);
        auto* new_ = exe::operator_new((highProductUnsigned(32u, 4u) != 0u ? -1 : 0) | 0x80u);
        callVirtual(pilotBot->field_0.get(), 0, {&local});
        auto* child_13C = g_E188A8->field_19CC->field_13C.get();
        Vec3 place{};
        u32 value2{};
        if (!child_13C) {
            value2 = 0u;
        }
        else {
            value2 = 0u;
            u32 value3 = 32u;
            s32 value4{};
            Object_13* new_2{};
            u32 i{};
            u32 value5{};
            Object_13* object{};
            do {
                auto* bot_8 = child_13C->bot_8.get();
                auto* child_02 = pilotBot->field_0.get();
                if (bot_8 != child_02->bot_C.get() && bot_8->field_54 == child_02->bot_C->field_54 && exe::PlaneSquadron_AnyCanDropOrdnance(bot_8, 0) && callVirtual<s32>(bot_8, 69) != 0) {
                    auto* activeTargetDescriptor = exe::EntityCommand_ActiveTargetDescriptor(callVirtual<EntityCommand*>(bot_8, 69));
                    if (activeTargetDescriptor->hasEntity != 0 || activeTargetDescriptor->kind != 0) {
                        exe::TargetDescriptor_ResolvePosition(exe::EntityCommand_ActiveTargetDescriptor(callVirtual<EntityCommand*>(bot_8, 69)), &place);
                        place.y = float(0.0);
                        place.x = float(double(place.x) - local.field_0);
                        place.z = float(double(place.z) - local.field_8);
                        const double x = place.x;
                        const double z = place.z;
                        if (90000.0 > float(x * x + 0.0 * 0.0 + z * z)) {
                            do {
                                if (value2 == value3) {
                                    value5 = value3 * 2 + 2;
                                    if (value5 > value3) {
                                        new_2 = exe::operator_new((highProductUnsigned(value5, 4u) != 0u ? -1 : 0) | value5 * 4);
                                        if (!new_) break;
                                        value4 = s32(addressOf(new_) - addressOf(new_2));
                                        object = new_2;
                                        for (i = 0u; i < value2; ++i) at<s32>(object, s32(i) * 4) = at<s32>(object, s32(i) * 4 + value4);
                                        exe::free(new_);
                                        break;
                                    }
                                }
                                new_2 = new_;
                                value5 = value3;
                            } while (false);
                            at<s32>(new_2, s32(value2) * 4) = addressOf(bot_8);
                            ++value2;
                            new_ = new_2;
                            value3 = value5;
                        }
                    }
                }
                child_13C = child_13C->field_4.get();
            } while (child_13C);
        }
        self->field_24 = float(0.0);
        if (value2 != 0u) {
            auto* child_03 = pilotBot->field_0.get();
            auto* bot_C = child_03->bot_C.get();
            if (bot_C->field_C8 == 0) exe::EntityPose_RefreshWorld(bot_C, child_03);
            const double value6 = float(double(local.field_8) - bot_C->field_104);
            const double value7 = float(double(local.field_0) - bot_C->field_FC);
            const double value8 = 0.0 * 0.0;
            local.field_2C = value8;
            const double value9 = float(value6 * value6 + value8 + value7 * value7);
            const double value10 = !(value9 > 1e-10) ? 0.0 : float(std::sqrt(value9));
            auto* object2 = advance(new_, s32(value2) * 4);
            u32 local2[16]{};
            if (new_ != object2) {
                local.field_C = 15.0 + value10;
                auto* object3 = new_;
                double value11 = -1.0;
                double value12 = -1.0;
                bool yes{};
                do {
                    auto* bot_0 = as<Object_20>(object3->bot_0[0].get());
                    if (bot_0->field_C8 == 0) {
                        auto* entityPose_3C = bot_0->entityPose_3C.get();
                        if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, object2);
                        auto* entityPose_3C2 = bot_0->entityPose_3C.get();
                        Matrix* multiply4x4{};
                        if (!entityPose_3C2) {
                            multiply4x4 = &bot_0->field_74;
                        }
                        else {
                            multiply4x4 = exe::Matrix_Multiply4x4(&bot_0->field_74, local2, &entityPose_3C2->world);
                        }
                        exe::Matrix_Copy4x4X87(&bot_0->field_CC, multiply4x4);
                        bot_0->field_C8 = 1;
                        bot_0->field_10C = 0;
                    }
                    const double value13 = float(double(local.field_0) - bot_0->field_CC.place);
                    const double value14 = float(double(local.field_8) - bot_0->field_CC.field_38);
                    const double value15 = float(value14 * value14 + value13 * value13 + local.field_2C);
                    const double value16 = !(value15 > 1e-10) ? 0.0 : float(std::sqrt(value15));
                    bool leave = false;
                    do {
                        if (!(value16 > local.field_C)) {
                            if (value16 > value10 - 15.0) {
                                yes = bot_0->field_174 > pilotBot->field_0->bot_C->field_174;
                                if (yes) break;
                            }
                            if (!(0.0 > value12) && !(value12 > value10 - value16)) {
                                leave = true;
                                break;
                            }
                            value12 = float(value10 - value16);
                            if (!(10.0 > value12)) {
                                leave = true;
                                break;
                            }
                            value12 = 10.0;
                            leave = true;
                            break;
                        }
                    } while (false);
                    if (!leave && (0.0 > value11 || value11 > value16 - value10)) {
                        value11 = float(value16 - value10);
                        if (10.0 > value11) value11 = 10.0;
                    }
                    object3 = advance(object3, 4);
                    object2 = advance(new_, s32(value2) * 4);
                } while (object3 != object2);
                if (value12 > 0.0) {
                    const double interpolateClamped = exe::Math_InterpolateClamped(1.8e+02f, 1.0f, 4e+02f, 0, value12);
                    self->field_24 = float(interpolateClamped);
                    if (value11 > 0.0) {
                        local.field_C = interpolateClamped;
                        const double interpolateClamped2 = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), 0.5f, 0.5f, 0, float(value11 / value12));
                        self->field_24 = float(local.field_C - interpolateClamped2);
                    }
                    double value_24 = self->field_24;
                    if (0.0 > value_24) {
                        value_24 = 0.0;
                    }
                    else if (value_24 > 1.0) value_24 = 1.0;
                    self->field_24 = float(value_24);
                }
            }
        }
        if (new_) exe::free(new_);
    }
    else {
        self->field_1C = float(value_1C - x1);
    }
    const double addWrappedAngle = exe::Math_AddWrappedAngle(value_C0, self->field_20);
    auto* child_18 = pilotBot->field_0->field_18.get();
    child_18->field_2C0 = float(addWrappedAngle);
    child_18->field_2CC = 2;
    auto* child_04 = pilotBot->field_0.get();
    const double value_BC = child_04->field_BC;
    const double value17 = !(2000.0 > value_BC) ? 2000.0 : value_BC;
    auto* child_4 = child_04->field_4.get();
    if (child_4->worldValid == 0) {
        auto* parent = child_4->parent.get();
        if (parent) exe::EntityPose_RefreshWorld(parent, child_18);
        auto* parent2 = child_4->parent.get();
        u32 local3[16]{};
        Matrix* multiply4x42{};
        if (!parent2) {
            multiply4x42 = &child_4->local;
        }
        else {
            multiply4x42 = exe::Matrix_Multiply4x4(&child_4->local, local3, &parent2->world);
        }
        child_4->world = multiply4x42->row;
        child_4->field_D0 = multiply4x42->field_4;
        child_4->field_D4 = multiply4x42->field_8;
        child_4->field_D8 = multiply4x42->w0;
        child_4->field_DC = multiply4x42->up;
        child_4->field_E0 = multiply4x42->field_14;
        child_4->field_E4 = multiply4x42->field_18;
        child_4->field_E8 = multiply4x42->w1;
        child_4->field_EC = multiply4x42->forward;
        child_4->field_F0 = multiply4x42->field_24;
        child_4->field_F4 = multiply4x42->field_28;
        child_4->field_F8 = multiply4x42->w2;
        child_4->field_FC = multiply4x42->place;
        child_4->field_100 = multiply4x42->field_34;
        child_4->field_104 = multiply4x42->field_38;
        child_4->field_108 = multiply4x42->one;
        child_4->worldValid = 1;
        child_4->clearedOnRefresh = 0;
    }
    double value18 = float(1400.0 - child_4->field_100);
    if (50.0 > value18) value18 = 50.0;
    auto* child_05 = pilotBot->field_0.get();
    const s32 value_B4 = bitsOf(child_05->field_B4);
    auto* result = callVirtual<Object_23*>(child_05, 0, {&local.field_4C});
    const double value19 = float(double(result->field_4) + child_05->field_B0);
    exe::PilotBot_CommandCruiseAltitude(pilotBot, value19, value_B4, value_BC, exe::Math_InterpolateClamped(s32(floatBits(0.1f)), s32(floatBits(0.4f)), s32(floatBits(0.35f)), 1.0f, float(value18 / value17)));
    auto* planeClass_8 = pilotBot->field_0->planeClass_8.get();
    const u32 value_242 = bitsOf(self->field_24);
    const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_8);
    const double interpolateClamped3 = exe::Math_InterpolateClamped(0, float(planeClass_8->topSpeed * 1.0499999523162842), s32(floatBits(1.05f)), levelFlightSpeed, value_242);
    auto* child_182 = pilotBot->field_0->field_18.get();
    child_182->field_2B4 = float(interpolateClamped3);
    child_182->field_2B0 = 0;
    child_182->field_2D8 = 1;
    return child_182;
}

// 9B6660
s32 BotStateLevelBombPrepare_Exit(BotApproachLevelBomb* self) {
    return exe::BotStateFollow_Exit(self);
}

// 9B6D20
// to polish: block left with break, long
void BotStateLevelBombMoveTo_Tick(BotStateLevelBombMoveTo* self, float x1) {
    exe::BotStateMoveTo_Tick(self, x1);
    const double result = callVirtualFloat(self->field_4->field_4.get(), 14);
    auto* planeClass_8 = self->field_4->planeClass_8.get();
    const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_8);
    const double interpolateClamped = exe::Math_InterpolateClamped(float(planeClass_8->topSpeed * 1.0499999523162842), 0, levelFlightSpeed, s32(floatBits(1.05f)), result);
    const double value_48 = self->field_48;
    if (x1 >= value_48) {
        self->field_48 = float(value_48 + double(self->field_44) - x1);
        auto* new_ = exe::operator_new((highProductUnsigned(32u, 4u) != 0u ? -1 : 0) | 0x80u);
        struct { Object_29 part; u8 rest[60]; } local_{};
        Object_29& local = local_.part;
        callVirtual(self->field_4.get(), 0, {&local});
        auto* child_13C = g_E188A8->field_19CC->field_13C.get();
        Vec3 place{};
        u32 value{};
        if (!child_13C) {
            value = 0u;
        }
        else {
            value = 0u;
            u32 value2 = 32u;
            Object_13* object{};
            Object_13* new_2{};
            u32 value3{};
            s32 value4{};
            u32 i{};
            do {
                auto* bot_8 = child_13C->bot_8.get();
                auto* child_4 = self->field_4.get();
                if (bot_8 != child_4->bot_C.get() && bot_8->field_54 == child_4->bot_C->field_54 && exe::PlaneSquadron_AnyCanDropOrdnance(bot_8, 0) && callVirtual<s32>(bot_8, 69) != 0) {
                    auto* activeTargetDescriptor = exe::EntityCommand_ActiveTargetDescriptor(callVirtual<EntityCommand*>(bot_8, 69));
                    if (activeTargetDescriptor->hasEntity != 0 || activeTargetDescriptor->kind != 0) {
                        exe::TargetDescriptor_ResolvePosition(exe::EntityCommand_ActiveTargetDescriptor(callVirtual<EntityCommand*>(bot_8, 69)), &place);
                        place.y = float(0.0);
                        place.x = float(double(place.x) - local.field_0);
                        place.z = float(double(place.z) - local.field_8);
                        const double x = place.x;
                        const double z = place.z;
                        if (90000.0 > float(x * x + 0.0 * 0.0 + z * z)) {
                            do {
                                if (value == value2) {
                                    value3 = value2 * 2 + 2;
                                    if (value3 > value2) {
                                        new_2 = exe::operator_new((highProductUnsigned(value3, 4u) != 0u ? -1 : 0) | value3 * 4);
                                        if (!new_) break;
                                        value4 = s32(addressOf(new_) - addressOf(new_2));
                                        object = new_2;
                                        for (i = 0u; i < value; ++i) at<s32>(object, s32(i) * 4) = at<s32>(object, s32(i) * 4 + value4);
                                        exe::free(new_);
                                        break;
                                    }
                                }
                                new_2 = new_;
                                value3 = value2;
                            } while (false);
                            at<s32>(new_2, s32(value) * 4) = addressOf(bot_8);
                            ++value;
                            new_ = new_2;
                            value2 = value3;
                        }
                    }
                }
                child_13C = child_13C->field_4.get();
            } while (child_13C);
        }
        self->field_3C = float(0.0);
        if (value != 0u) {
            auto* child_42 = self->field_4.get();
            auto* bot_C = child_42->bot_C.get();
            if (bot_C->field_C8 == 0) exe::EntityPose_RefreshWorld(bot_C, child_42);
            const double value5 = float(double(local.field_8) - bot_C->field_104);
            const double value6 = float(double(local.field_0) - bot_C->field_FC);
            const double value7 = 0.0 * 0.0;
            local.field_14 = value7;
            const double value8 = float(value5 * value5 + value7 + value6 * value6);
            const double value9 = !(value8 > 1e-10) ? 0.0 : float(std::sqrt(value8));
            auto* object2 = advance(new_, s32(value) * 4);
            if (new_ != object2) {
                local.field_C = 15.0 + value9;
                auto* object3 = new_;
                double value10 = -1.0;
                double value11 = -1.0;
                bool yes{};
                do {
                    auto* bot_0 = as<Object_20>(object3->bot_0[0].get());
                    if (bot_0->field_C8 == 0) {
                        auto* entityPose_3C = bot_0->entityPose_3C.get();
                        if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, object2);
                        auto* entityPose_3C2 = bot_0->entityPose_3C.get();
                        Matrix* multiply4x4{};
                        if (!entityPose_3C2) {
                            multiply4x4 = &bot_0->field_74;
                        }
                        else {
                            multiply4x4 = exe::Matrix_Multiply4x4(&bot_0->field_74, &local.field_1C, &entityPose_3C2->world);
                        }
                        exe::Matrix_Copy4x4X87(&bot_0->field_CC, multiply4x4);
                        bot_0->field_C8 = 1;
                        bot_0->field_10C = 0;
                    }
                    const double value12 = float(double(local.field_0) - bot_0->field_CC.place);
                    const double value13 = float(double(local.field_8) - bot_0->field_CC.field_38);
                    const double value14 = float(value13 * value13 + value12 * value12 + local.field_14);
                    const double value15 = !(value14 > 1e-10) ? 0.0 : float(std::sqrt(value14));
                    bool leave = false;
                    do {
                        if (!(value15 > local.field_C)) {
                            if (value15 > value9 - 15.0) {
                                yes = bot_0->field_174 > self->field_4->bot_C->field_174;
                                if (yes) break;
                            }
                            if (!(0.0 > value11) && !(value11 > value9 - value15)) {
                                leave = true;
                                break;
                            }
                            value11 = float(value9 - value15);
                            if (!(10.0 > value11)) {
                                leave = true;
                                break;
                            }
                            value11 = 10.0;
                            leave = true;
                            break;
                        }
                    } while (false);
                    if (!leave && (0.0 > value10 || value10 > value15 - value9)) {
                        value10 = float(value15 - value9);
                        if (10.0 > value10) value10 = 10.0;
                    }
                    object3 = advance(object3, 4);
                    object2 = advance(new_, s32(value) * 4);
                } while (object3 != object2);
                if (value11 > 0.0) self->field_40 = exe::Math_InterpolateClamped(2.5e+02f, 0, 5e+02f, s32(floatBits(1.2f)), value11);
                if (value10 > 0.0) {
                    double interpolateClamped2 = exe::Math_InterpolateClamped(2.5e+02f, 0, 5e+02f, s32(floatBits(1.2f)), value10);
                    const double value_40 = self->field_40;
                    if (interpolateClamped2 > value_40) interpolateClamped2 = value_40;
                    self->field_40 = float(interpolateClamped2);
                }
                if (value11 > 0.0) {
                    const double interpolateClamped3 = exe::Math_InterpolateClamped(1.8e+02f, 1.0f, 4e+02f, 0, value11);
                    self->field_3C = float(interpolateClamped3);
                    if (value10 > 0.0) {
                        local.field_C = interpolateClamped3;
                        const double interpolateClamped4 = exe::Math_InterpolateClamped(s32(floatBits(0.1f)), 0.5f, 0.5f, 0, float(value10 / value11));
                        self->field_3C = float(local.field_C - interpolateClamped4);
                    }
                    double value_3C = self->field_3C;
                    if (0.0 > value_3C) {
                        value_3C = 0.0;
                    }
                    else if (value_3C > 1.0) value_3C = 1.0;
                    self->field_3C = float(value_3C);
                }
            }
        }
        if (new_) exe::free(new_);
    }
    else {
        self->field_48 = float(value_48 - x1);
    }
    const double value_3C2 = self->field_3C;
    if (!(std::fabs(float(value_3C2 - interpolateClamped)) > self->field_40)) return;
    auto* planeClass_82 = self->field_4->planeClass_8.get();
    const double levelFlightSpeed2 = exe::PlaneClass_LevelFlightSpeed(planeClass_82);
    const double interpolateClamped5 = exe::Math_InterpolateClamped(0, float(planeClass_82->topSpeed * 1.0499999523162842), s32(floatBits(1.05f)), levelFlightSpeed2, value_3C2);
    auto* child_18 = self->field_4->field_18.get();
    child_18->field_2B4 = float(interpolateClamped5);
    child_18->field_2B0 = 0;
    child_18->field_2D8 = 1;
}

// 9B7BC0
s32 BotTaskLevelBomb_Slot10() {
    return 4;
}

// 9B8180
// to polish: 3 places without a name
Unit* BotTaskLevelBomb_FlushManualReleases(BotTaskLevelBomb* self) {
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC) {
        unit_3FC = callVirtual<Unit*>(advance(unit_3FC, 1836), 14);
        if (u8(addressOf(unit_3FC)) != 0 && self->field_424 > 0) {
            do {
                unit_3FC = exe::Unit_RequestOrdnanceRelease(self->unit_3FC);
                --self->field_424;
            } while (self->field_424 > 0);
        }
    }
    auto* child_310 = self->field_310.get();
    self->field_424 = 0;
    if (!child_310) return unit_3FC;
    return callVirtual<Unit*>(child_310, 2);
}

// 9B84E0
void BotApproachLevelBomb_Save(BotApproachLevelBomb* self, ArchiveWriterRef* archiveWriterRef) {
    Object_35 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_Save(&self->stepC8, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_releaseTime, 2, self->field_A8});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_startDist, 2, self->field_B4});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_releaseError, 2, self->field_C4});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_attackDist, 2, self->field_B8});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_targetDist, 2, self->field_BC});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_bayDoorState, 3, self->field_CC});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_insideAttackRange, 3, self->field_CD});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_targetHdg, 2, self->field_C0});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_currentAvoidFlag, 1, self->field_C8});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_calcHitPos, 5, &self->field_D0});
}

// 9B8C50
Object_36* BotTaskLevelBomb_TargetRecord(BotTaskLevelBomb* self, Object_36* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9B8F80
s32 BotTaskLevelBomb_Describe(BotTaskLevelBomb* self, s32 arg1) {
    Object_37 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4D4, self->field_310));
    if (local.field_18 >= 16u) exe::free_BF65AC(local.field_4);
    return arg1;
}

// 9B9010
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9B9010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::weapons::BSP_BotTaskLevelBomb_DestructBody, game::exe::fn::shared::fn_9B9010 + 0x8);  // BotTaskLevelBomb_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9B9028;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9B9010 + 0x15);  // _free
at9B9028:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9B94A0
float function_9B94A0() {
    return 3e+01f;
}

// 9BA810
bool function_9BA810() {
    return true;
}

// 9BA900
bool function_9BA900() {
    return true;
}

// 9BA910
s32 BotTaskImmelmann_Slot10() {
    return 10;
}

// 9BAA80
s32 BotTaskGainAltitude_Slot10() {
    return 10;
}

// 9BAAA0
bool function_9BAAA0() {
    return true;
}

// 9BAC40
bool BotTaskStop_Slot30() {
    return false;
}

// 9BAC50
s32 BotTaskStop_Slot10() {
    return 11;
}

// 9BAC60
s32 BotTaskStop_GetName() {
    return kText_stop;
}

// 9BB160
s32 BotTaskManoeuvre_GetTypeId() {
    return 10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_9B33D0), "lanec_shared", "function_9B33D0", GAME_STDCALL(function_9B33D0)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_SwitchState), "lanec_shared", "BotTaskLand_SwitchState", GAME_MEMBER(BotTaskLand_SwitchState)},
    {EXE_ROW(fn::shared::BotTaskLand_TargetRecord), "lanec_shared", "BotTaskLand_TargetRecord", GAME_MEMBER(BotTaskLand_TargetRecord)},
    {EXE_ROW(fn::shared::BotApproachLevelBomb_GetTargetPoint), "lanec_shared", "BotApproachLevelBomb_GetTargetPoint", GAME_MEMBER(BotApproachLevelBomb_GetTargetPoint)},
    {EXE_ROW(fn::weapons::BSP_BotApproachLevelBomb_ConstructFromStream), "lanec_shared", "BotApproachLevelBomb_ConstructFromStream", GAME_MEMBER(BotApproachLevelBomb_ConstructFromStream)},
    {EXE_ROW(fn::shared::BotStateLevelBombAttackRun_Tick), "lanec_shared", "BotStateLevelBombAttackRun_Tick", GAME_MEMBER(BotStateLevelBombAttackRun_Tick)},
    {EXE_ROW(fn::shared::BotStateLevelBombPrepare_Exit), "lanec_shared", "BotStateLevelBombPrepare_Exit", GAME_MEMBER(BotStateLevelBombPrepare_Exit)},
    {EXE_ROW(fn::shared::BotStateLevelBombMoveTo_Tick), "lanec_shared", "BotStateLevelBombMoveTo_Tick", GAME_MEMBER(BotStateLevelBombMoveTo_Tick)},
    {EXE_ROW(fn::shared::BotTaskLevelBomb_Slot10), "lanec_shared", "BotTaskLevelBomb_Slot10", GAME_STDCALL(BotTaskLevelBomb_Slot10)},
    {EXE_ROW(fn::shared::BotTaskLevelBomb_FlushManualReleases), "lanec_shared", "BotTaskLevelBomb_FlushManualReleases", GAME_MEMBER(BotTaskLevelBomb_FlushManualReleases)},
    {EXE_ROW(fn::weapons::BSP_BotApproachLevelBomb_Save), "lanec_shared", "BotApproachLevelBomb_Save", GAME_MEMBER(BotApproachLevelBomb_Save)},
    {EXE_ROW(fn::shared::BotTaskLevelBomb_TargetRecord), "lanec_shared", "BotTaskLevelBomb_TargetRecord", GAME_MEMBER(BotTaskLevelBomb_TargetRecord)},
    {EXE_ROW(fn::shared::BotTaskLevelBomb_Describe), "lanec_shared", "BotTaskLevelBomb_Describe", GAME_MEMBER(BotTaskLevelBomb_Describe)},
    {s32(game::exe::fn::shared::fn_9B9010), "lanec_shared", "sub_9B9010", enter_9B9010},
    {EXE_ROW(fn::shared::function_9B94A0), "lanec_shared", "function_9B94A0", GAME_STDCALL(function_9B94A0)},
    {EXE_ROW(fn::shared::function_9BA810), "lanec_shared", "function_9BA810", GAME_STDCALL(function_9BA810)},
    {EXE_ROW(fn::shared::function_9BA900), "lanec_shared", "function_9BA900", GAME_STDCALL(function_9BA900)},
    {EXE_ROW(fn::shared::BotTaskImmelmann_Slot10), "lanec_shared", "BotTaskImmelmann_Slot10", GAME_STDCALL(BotTaskImmelmann_Slot10)},
    {EXE_ROW(fn::shared::BotTaskGainAltitude_Slot10), "lanec_shared", "BotTaskGainAltitude_Slot10", GAME_STDCALL(BotTaskGainAltitude_Slot10)},
    {EXE_ROW(fn::shared::function_9BAAA0), "lanec_shared", "function_9BAAA0", GAME_STDCALL(function_9BAAA0)},
    {EXE_ROW(fn::shared::BotTaskStop_Slot30), "lanec_shared", "BotTaskStop_Slot30", GAME_STDCALL(BotTaskStop_Slot30)},
    {EXE_ROW(fn::shared::BotTaskStop_Slot10), "lanec_shared", "BotTaskStop_Slot10", GAME_STDCALL(BotTaskStop_Slot10)},
    {EXE_ROW(fn::shared::BotTaskStop_GetName), "lanec_shared", "BotTaskStop_GetName", GAME_STDCALL(BotTaskStop_GetName)},
    {EXE_ROW(fn::shared::BotTaskManoeuvre_GetTypeId), "lanec_shared", "BotTaskManoeuvre_GetTypeId", GAME_STDCALL(BotTaskManoeuvre_GetTypeId)},
};
extern "C" const x32::Fn k3a_009B3680 = GAME_MEMBER(BotTaskLand_SwitchState); extern "C" void k3_009B3680(x32::Cpu& c) { k3a_009B3680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
