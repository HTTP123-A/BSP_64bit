// xai9fb190e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9fb190e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9fb190e {
namespace {
// 9FB190
void BotApproachTargetRef_BindTarget(BotApproachTargetRef* self, Observer* observer) {
    if (!observer) {
        self->field_40 = 0;
        self->observer_18.address = 0;
        self->observer_14.address = 0;
        return;
    }
    self->field_40 = 1;
    self->field_60 = exe::Random_UniformFloatRange(1, 0, 2.0f);
    self->observer_18.address = addressOf(observer);
    self->observer_14.address = addressOf(callVirtual<bool>(observer, 23, {5}) ? observer : nullptr);
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(self);
    exe::Observer_RegisterPair(self->observer_18, self);
}

// 9FB200
BotApproachTargetRef* BotApproachTargetRef_Construct(BotApproachTargetRef* self, Observer* observer) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_BotApproachTargetRef;
    Observer* observer2{};
    if (observer && callVirtual<bool>(observer, 23, {5})) {
        observer2 = observer;
    }
    else {
        observer2 = nullptr;
    }
    self->field_44 = 0.0f;
    self->observer_14.address = addressOf(observer2);
    self->observer_18.address = 0;
    self->field_41 = 1;
    self->field_48 = 0.9f;
    self->field_4C = 0.5f;
    self->field_50 = 0.9f;
    self->field_28 = g_F87574;
    self->field_2C = g_F87578;
    self->field_30 = g_F8757C;
    self->field_34.field_0 = bitsOf(self->field_28);
    self->field_34.field_4 = self->field_2C;
    self->field_34.field_8 = self->field_30;
    self->field_54 = floatOf(self->field_34.field_0);
    self->field_58 = self->field_34.field_4;
    self->field_5C = self->field_34.field_8;
    self->field_60 = exe::Random_UniformFloatRange(1, 0, 2.0f);
    self->field_64 = -1.0f;
    self->field_68 = 1.0f;
    self->field_6C = 1.0f;
    self->field_70 = 1.0f;
    if (!observer) {
        self->field_28 = g_F87574;
        self->field_2C = g_F87578;
        self->field_30 = g_F8757C;
        self->field_1C = bitsOf(self->field_28);
        self->field_20 = self->field_2C;
        self->field_24 = self->field_30;
        self->field_40 = 0;
        return self;
    }
    self->field_40 = 1;
    if (observer->field_C8 == 0) exe::EntityPose_RefreshWorld(observer, 0);
    self->field_1C = bitsOf(observer->field_FC);
    self->field_20 = observer->field_100;
    self->field_24 = observer->field_104;
    if (callVirtual<bool>(observer, 23, {2})) {
        exe::BotApproachTargetRef_BindTarget(self, observer);
        exe::BotApproachTargetRef_Update(self, 0);
    }
    return self;
}

// 9FB3E0
BotApproachTargetRef* BotApproachTargetRef_ConstructFromStream(BotApproachTargetRef* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    Object_5 local{};
    local.botApproachTargetRef_4.address = addressOf(self);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_BotApproachTargetRef;
    auto* object2 = &self->field_34;
    object2->field_0 = bitsOf(g_F87574);
    object2->field_4 = g_F87578;
    object2->field_8 = g_F8757C;
    self->field_60 = exe::Random_UniformFloatRange(1, 0, 2.0f);
    auto* child_8 = archiveReaderRef.field_8.get();
    self->field_28 = g_F87574;
    self->field_2C = g_F87578;
    self->field_30 = g_F8757C;
    self->field_1C = bitsOf(self->field_28);
    self->field_20 = self->field_2C;
    self->field_24 = self->field_30;
    self->field_64 = -1.0f;
    self->field_40 = 0;
    self->field_68 = 1.0f;
    self->field_6C = 1.0f;
    self->field_70 = 1.0f;
    callVirtual(child_8, 4, {0, kText_precision, 5, &self->field_48});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_bullpos, 5, &self->field_54});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_error, 5, object2});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_projtime, 2, &self->field_44});
    Observer observer{};
    local.observer_0.address = addressOf(&observer);
    callVirtual(&archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_vehicle, 4, &local});
    auto* observer_0 = local.observer_0.get();
    self->observer_14.address = addressOf(observer_0);
    if (observer_0) {
        exe::BotApproachTargetRef_BindTarget(self, observer_0);
        exe::BotApproachTargetRef_Update(self, 0);
    }
    self->field_64 = -1.0f;
    self->field_68 = 1.0f;
    self->field_6C = 1.0f;
    self->field_70 = 1.0f;
    self->field_60 = exe::Random_UniformFloatRange(1, 0, 2.0f);
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
    return self;
}

// 9FB5E0
void BotApproachTargetRef_SetTarget(BotApproachTargetRef* self, Observer* target) {
    auto* observer_18 = self->observer_18.get();
    if (target != observer_18) {
        if (observer_18) exe::Observer_UnregisterPair(observer_18, self);
        exe::BotApproachTargetRef_BindTarget(self, target);
    }
}

// 9FB700
float PilotBot_PitchForAltitude(PilotBot* self, float x1) {
    auto* gameTuning_0 = self->gameTuning_0.get();
    auto* closeToCameraDist = gameTuning_0->closeToCameraDist.get();
    if (closeToCameraDist->worldValid == 0) exe::EntityPose_RefreshWorld(closeToCameraDist, gameTuning_0);
    const float x = x1 - closeToCameraDist->field_100;
    if (!(x > 0.0f)) {
        auto* singleton = exe::GameTuning_GetSingleton(0);
        float x2 = x / singleton->field_548;
        if (-1.5f > x2) {
            x2 = -1.5f;
        }
        else if (x2 > 0.0f) x2 = 0.0f;
        return self->gameTuning_0->moveDetailLodError->field_1F0 * x2;
    }
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    float x3 = x / singleton2->field_544;
    if (0.0f > x3) {
        x3 = 0.0f;
    }
    else if (x3 > 1.0f) x3 = 1.0f;
    return self->gameTuning_0->moveDetailLodError->field_1EC * x3;
}

// 9FB800
void PilotBot_CommandPitchFromAltitude(PilotBot* self, float altitude, float gain) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    float x = singleton->field_210 - 5e+01f;
    if (x > altitude) x = altitude;
    auto* gameTuning_0 = self->gameTuning_0.get();
    auto* closeToCameraDist = gameTuning_0->closeToCameraDist.get();
    if (closeToCameraDist->worldValid == 0) exe::EntityPose_RefreshWorld(closeToCameraDist, gameTuning_0);
    const float x2 = (x - closeToCameraDist->field_100) * (gain + 1.0f) * 0.5f;
    if (!(x2 > 0.0f)) {
        auto* closeToCameraDist2 = self->gameTuning_0->closeToCameraDist.get();
        float x3 = closeToCameraDist2->field_538->field_1F0 * 1.6f;
        if (!(x3 > 1.0471976f)) x3 = 1.0471976f;
        auto* singleton2 = exe::GameTuning_GetSingleton(closeToCameraDist2);
        float x4 = -x2 / singleton2->field_548;
        if (0.0f > x4) {
            x4 = 0.0f;
        }
        else if (x4 > gain) x4 = gain;
        auto* gameTuning_02 = self->gameTuning_0.get();
        const float x5 = gameTuning_02->closeToCameraDist->field_538->field_1F0 * x4;
        if (x3 > x5) x3 = x5;
        auto* deathModeChancesSpinning = gameTuning_02->deathModeChancesSpinning.get();
        deathModeChancesSpinning->field_2BC = -0.0f - x3;
        deathModeChancesSpinning->field_2D0 = 2;
        return;
    }
    auto* gameTuning_03 = self->gameTuning_0.get();
    float x6 = gameTuning_03->closeToCameraDist->field_538->field_1EC * 1.6f;
    if (!(x6 > 0.69813174f)) x6 = 0.69813174f;
    auto* singleton3 = exe::GameTuning_GetSingleton(gameTuning_03);
    float x7 = x2 / singleton3->field_544;
    if (0.0f > x7) {
        x7 = 0.0f;
    }
    else if (x7 > gain) x7 = gain;
    auto* gameTuning_04 = self->gameTuning_0.get();
    const float x8 = gameTuning_04->closeToCameraDist->field_538->field_1EC * x7;
    if (!(x6 > x8)) {
        auto* deathModeChancesSpinning2 = gameTuning_04->deathModeChancesSpinning.get();
        deathModeChancesSpinning2->field_2BC = x6;
        deathModeChancesSpinning2->field_2D0 = 2;
        return;
    }
    auto* deathModeChancesSpinning3 = gameTuning_04->deathModeChancesSpinning.get();
    deathModeChancesSpinning3->field_2BC = x8;
    deathModeChancesSpinning3->field_2D0 = 2;
}

// 9FBA50
// to polish: block left with break
void PilotBot_CommandCruiseAltitude(PilotBot* self, float x1, float x2, float x3, float x4) {
    float x = x3 - x2;
    if (0.0f > x) x = 0.0f;
    GameTuning* gameTuning_0{};
    float x_394{};
    do {
        auto* singleton = exe::GameTuning_GetSingleton(self);
        gameTuning_0 = self->gameTuning_0.get();
        auto* moveDetailRadius = gameTuning_0->moveDetailRadius.get();
        const float x5 = singleton->field_210 - 5e+01f;
        if (moveDetailRadius) {
            x_394 = moveDetailRadius->field_394;
            if (!(x_394 > x5)) break;
        }
        x_394 = x5;
    } while (false);
    if (x > 0.0f) x1 = x * x4 * gameTuning_0->moveDetailLodError->field_518 + x1;
    if (x_394 > x1) x_394 = x1;
    exe::PilotBot_CommandPitchFromAltitude(self, x_394, x4);
}

// 9FC000
// to polish: 12 places without a name, block left with break
void BotPathLegManager_Register(BotPathLegManager* self, Object_16* object, BotPathLegManager* botPathLegManager) {
    auto* get = exe::BotPathLegLock_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    do {
        s32 value_4 = self->field_4;
        const bool yes = object != nullptr;
        if (value_4 == s32(self->field_8 * 16) + value_4) {
            if (!yes) break;
        }
        else {
            Object_19* object2 = pointer<Object_19>(value_4 + 12);
            bool leave = false;
            do {
                Object_16* object3 = pointer<Object_16>(part<s32>(pointer<Object_20>(value_4)->items_0, 0));
                if (object3 && object3->field_5D == 0) {
                    if (object3 == object) {
                        leave = true;
                        break;
                    }
                    value_4 += 16;
                    object2 += 4;
                }
                else {
                    Object_24* object4 = pointer<Object_24>(s32(self->field_8 * 16) + self->field_4 - 16);
                    part<s32>(pointer<Object_20>(value_4)->items_0, 0) = object4->field_0.address;
                    at<float>(object2, -8) = object4->field_4;
                    at<float>(object2, -4) = object4->field_8;
                    object2->field_0 = object4->field_C;
                    --self->field_8;
                }
            } while (value_4 != s32(self->field_8 * 16) + self->field_4);
            if (leave) {
                if (child_4) {
                    --child_4->field_18;
                    call(imported(kImport_LeaveCriticalSection), 0, {child_4});
                }
                return;
            }
            if (!yes) break;
        }
        const float vtable00 = botPathLegManager->vtable00;
        const float x_4 = floatOf(botPathLegManager->field_4);
        const u32 value_C = self->field_C;
        const float x_8 = floatOf(botPathLegManager->field_8);
        if (self->field_8 == value_C) {
            const u32 value = value_C * 2 + 2;
            self->field_C = value;
            const s32 new_ = exe::operator_new(value * 16);
            Object_25* object5 = pointer<Object_25>(new_ + 12);
            const s32 value2 = -12 - new_;
            for (u32 i = 0u; i < self->field_8; ++i) {
                if (advance(object5, s32(i) * 16) != pointer<Object_25>(0xC)) {
                    Object_22* object6 = pointer<Object_22>(self->field_4 + value2);
                    const s32 value3 = at<s32>(&object6->items_0, s32(i) * 16 + s32(addressOf(object5)));
                    auto* object7 = as<Object_23>(advance(object6, s32(i) * 16 + s32(addressOf(object5))));
                    at<float>(object5, s32(i) * 16 + -8) = at<float>(&object6->items_0, s32(i) * 16 + s32(addressOf(object5)) + 4);
                    const float x_82 = object7->field_8;
                    at<s32>(object5, s32(i) * 16 + -12) = value3;
                    at<float>(object5, s32(i) * 16 + -4) = x_82;
                    at<float>(object5, s32(i) * 16) = object7->field_C;
                }
            }
            const s32 value_42 = self->field_4;
            if (value_42 != 0) exe::free(value_42);
            self->field_4 = new_;
        }
        Object_20* object8 = pointer<Object_20>(s32(self->field_8 * 16) + self->field_4);
        if (object8) {
            part<float>(object8->items_0, 4) = vtable00;
            part<float>(object8->items_0, 8) = x_4;
            part<s32>(object8->items_0, 0) = addressOf(object);
            object8->field_C.field_0 = x_8;
        }
        ++self->field_8;
        if (child_4) {
            --child_4->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_4});
        }
        return;
    } while (false);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 9FC1C0
void BotPathLegManager_Remove(BotPathLegManager* self, Object_16* object) {
    auto* get = exe::BotPathLegLock_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    s32 value_4 = self->field_4;
    if (value_4 != s32(self->field_8 * 16) + value_4) {
        Object_21* object2 = pointer<Object_21>(value_4 + 12);
        do {
            Object_16* object3 = pointer<Object_16>(part<s32>(pointer<Object_20>(value_4)->items_0, 0));
            if (object3 != object && object3 && object3->field_5D == 0) {
                value_4 += 16;
                object2 = advance(object2, 16);
            }
            else {
                Object_24* object4 = pointer<Object_24>(s32(self->field_8 * 16) + self->field_4 - 16);
                part<s32>(pointer<Object_20>(value_4)->items_0, 0) = object4->field_0.address;
                at<float>(object2, -8) = object4->field_4;
                at<float>(object2, -4) = object4->field_8;
                object2->field_0 = object4->field_C;
                --self->field_8;
            }
        } while (value_4 != s32(self->field_8 * 16) + self->field_4);
    }
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 9FCEF0
PilotBot* PilotBot_OpportunisticRocketConstruct(PilotBot* self, Object_26* task) {
    self->gameTuning_0.address = addressOf(pointer<GameTuning>(0xFFFFFFFF));
    self->field_4.address = addressOf(task);
    auto* unit2 = !task ? nullptr : task->unit_2F4.get();
    self->unit_8.address = addressOf(unit2);
    self->field_C = 0;
    self->field_10 = -1.0f;
    self->field_14 = -1.0f;
    self->field_24.field_4 = 0;
    self->field_24.field_8 = 0;
    self->field_24.field_C = 0;
    self->field_24.observer_14.address = 0;
    self->field_24.field_0 = kTable_ObserverHandleDerived;
    self->field_24.field_10 = 1;
    part<u8>(self->field_24.observer_18, 0) = 0;
    self->field_24.field_1C = 0;
    self->field_24.field_24 = 0.0f;
    self->field_24.field_28 = 0.0f;
    self->field_24.field_2C = 0.0f;
    self->field_24.field_34.field_0 = 0;
    part<u8>(self->field_24.field_30, 0) = 1;
    self->field_24.field_20 = 1.9295785e-38f;
    return self;
}

// 9FD050
void BotApproach_RefreshPathLeg(BotApproach* self, float d, BotPathLegManager* point) {
    if (d >= 0.0f && 3e+03f > d) {
        auto* child_4 = self->field_4.get();
        exe::BotPathLegManager_Register(exe::BotPathLegManager_Get(point), child_4, point);
        self->field_28 = exe::Math_InterpolateClamped(1.2e+03f, 1.0f, s32(floatBits(3e+03f)), 0, d);
        return;
    }
    auto* child_42 = self->field_4.get();
    exe::BotPathLegManager_Remove(exe::BotPathLegManager_Get(self), child_42);
    self->field_28 = -1.0f;
}

// 9FD0E0
void PilotBot_OpportunisticRocketTick(PilotBot* self, s32 arg1) {
    Math math{};
    math.field_0 = floatOf(arg1);
    auto* observer_14 = self->field_24.observer_14.get();
    if (observer_14 && observer_14->field_5D != 0) {
        auto* observer_142 = self->field_24.observer_14.get();
        auto* botApproachTargetRef = &self->field_24;
        if (observer_142) {
            exe::Observer_UnregisterPair(observer_142, botApproachTargetRef);
            botApproachTargetRef->observer_14.address = 0;
        }
    }
    auto* unit_8 = self->unit_8.get();
    if (unit_8->inWorld == 0 || unit_8->gone != 0 || unit_8->dying != 0 || unit_8->removed != 0) return;
    s32 value_1C = self->field_24.field_1C;
    const double value_0 = math.field_0;
    math.field_0 = float(self->field_10 - value_0);
    self->field_10 = math.field_0;
    self->field_14 = float(self->field_14 - value_0);
    if (value_1C == 0) {
        auto* child_4 = self->field_4.get();
        if (child_4) {
            auto* child_3F4 = child_4->field_3F4.get();
            if (child_3F4) {
                const s32 value = child_3F4->field_34 * 584 + child_3F4->field_30 + 12;
                self->field_24.field_1C = value;
            }
        }
        value_1C = self->field_24.field_1C;
        if (value_1C == 0) return;
    }
    Object_35* object{};
    if (0.0 > math.field_0) {
        self->field_C = 0;
        self->field_10 = exe::Random_UniformFloatRange(1, pointer<Object_36>(value_1C)->field_134, pointer<Object_36>(value_1C)->field_138);
        self->gameTuning_0.address = addressOf(pointer<GameTuning>(0xFFFFFFFF));
        if (!self->field_24.observer_14) return;
        math.field_0 = exe::Random_UniformFloatRange(1, 0, 1.0f);
        const bool result = callVirtual<bool>(self->field_24.observer_14.get(), 23, {15});
        auto* observer_143 = self->field_24.observer_14.get();
        if (!result) {
            if (!callVirtual<bool>(observer_143, 23, {6})) {
                if (!callVirtual<bool>(self->field_24.observer_14.get(), 23, {27}) && !callVirtual<bool>(self->field_24.observer_14.get(), 23, {69}) && !callVirtual<bool>(self->field_24.observer_14.get(), 23, {70})) {
                    if (self->gameTuning_0.get() == pointer<GameTuning>(0xFFFFFFFF)) return;
                }
                else {
                    self->gameTuning_0.address = addressOf(pointer<GameTuning>(0x3));
                }
            }
            else {
                self->gameTuning_0.address = addressOf(pointer<GameTuning>(0x2));
            }
        }
        else {
            self->gameTuning_0.address = (exe::Unit_UsesSmallTurnRollLimit(observer_143) ? -1 : 0) + 1;
        }
        value_1C = self->field_24.field_1C;
        object = pointer<Object_35>(s32(self->gameTuning_0.address) * 52 + value_1C + 316);
        if (object && object->field_0 > math.field_0) self->field_C = bitsOf(object->items_4[7]);
    }
    else {
        object = nullptr;
    }
    auto* gameTuning_0 = self->gameTuning_0.get();
    if (gameTuning_0 != pointer<GameTuning>(0xFFFFFFFF)) {
        object = pointer<Object_35>(s32(addressOf(gameTuning_0)) * 52 + value_1C + 316);
    }
    if (!object || !(0.0 > self->field_14) || self->field_C == 0) return;
    auto* observer_144 = self->field_24.observer_14.get();
    if (!observer_144 || !exe::UnitInstance_IsAliveAndVisible(observer_144)) return;
    const s32 value_02 = self->field_24.field_34.field_0;
    if (value_02 == 0 || exe::EntityAncestor(value_02, 1) == 0) {
        exe::PilotBot_OpportunisticRocketSetRocketRef(&self->field_24.field_20, exe::Unit_FindAimRocket(self->unit_8, 1, part<u8>(self->field_24.observer_18, 0)));
    }
    const s32 value_03 = self->field_24.field_34.field_0;
    if (value_03 != 0 && exe::EntityAncestor(value_03, 1) != 0) {
        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->field_24.observer_14);
        Vector3f vector3f{};
        math.field_0 = exe::Vector3_LengthFloatThreshold(exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(self->unit_8), &vector3f, worldPositionRefreshed));
        const double flightTimeToRange = exe::Rocket_FlightTimeToRange(self->field_24.field_34.field_0, math.field_0);
        auto* observer_145 = self->field_24.observer_14.get();
        Object_29 local{};
        local.field_0 = float(flightTimeToRange);
        auto* result2 = callVirtual<Vec3*>(observer_145, 13, {&vector3f});
        const double value_04 = local.field_0;
        auto* observer_146 = self->field_24.observer_14.get();
        Object_31 local4{};
        part<float>(local4.field_0, 0) = float(value_04 * result2->x);
        part<float>(local4.field_0, 4) = float(result2->y * value_04);
        local4.field_8 = float(value_04 * result2->z);
        auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(observer_146);
        auto* unit_82 = self->unit_8.get();
        local.field_0 = float(double(worldPositionRefreshed2->field_0) + part<float>(local4.field_0, 0));
        local.field_4 = float(double(worldPositionRefreshed2->field_4) + part<float>(local4.field_0, 4));
        local.field_8 = float(double(worldPositionRefreshed2->field_8) + local4.field_8);
        exe::Vector3f_TransformAffinePointViaScratch(&vector3f, &local, exe::EntityPose_GetDerivedAffineInverse(unit_82));
        math.field_0 = exe::Vector3_LengthFloatThreshold(&vector3f);
        const double flightTimeToRange2 = exe::Rocket_FlightTimeToRange(self->field_24.field_34.field_0, math.field_0);
        auto* observer_147 = self->field_24.observer_14.get();
        local.field_0 = float(flightTimeToRange2);
        const s32 result3 = exe::PilotBot_OpportunisticRocketRangeSlot(observer_147);
        Object_30 local2{};
        local2.field_0 = object->items_4[result3];
        const double value_05 = local2.field_0;
        float local3{};
        local3 = float(0.4000000059604645 * value_05);
        if (!(vector3f.field_8 > 1.0) || !(value_05 > math.field_0) || !(object->items_4[6] > local.field_0) || !(local.field_0 > 0.25)) {
            return;
        }
        const double value2 = double(self->field_C);
        local4.field_0 = vector3f.field_4;
        const double value3 = double(s32(bitsOf(object->items_4[7])));
        at<double>(&local, 0) = vector3f.field_0;
        local2.field_4 = exe::Math_InterpolateClamped(0, s32(floatBits(0.66f)), float(value3), 1.0f, float(value2));
        const double value4 = at<double>(&local, 0);
        const double value_06 = local4.field_0;
        local.field_0 = float(value4 * value4 + value_06 * value_06);
        local.field_0 = float(std::sqrt(local.field_0));
        local2.field_4 = float(double(local.field_0) * local2.field_4);
        const double value_4 = local2.field_4;
        if (!(5.0 > value_4)) {
            local4.field_0 = value_4;
            const double clampFloatByRef = exe::Math_ClampFloatByRef(&math, &local3, &local2);
            if (!(object->field_28 > local4.field_0 / clampFloatByRef)) return;
        }
        Rocket* rocket = pointer<Rocket>(self->field_24.field_34.field_0 + 1128);
        exe::Rocket_SetHomingTarget(rocket, self->field_24.observer_14, &self->field_18, object->field_2C);
        exe::Unit_RequestOrdnanceRelease(self->unit_8);
        --self->field_C;
        math.field_0 = float(0.07999999821186066);
        self->field_14 = exe::Math_MaxFloatByRef(&object->field_24, &math);
    }
    const s32 value_07 = self->field_24.field_34.field_0;
    auto* pilotBot = as<PilotBot>(&self->field_24.field_20);
    if (value_07 != 0) {
        exe::Observer_UnregisterPair(value_07, pilotBot);
        pilotBot->field_14 = 0.0f;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_BindTarget), "auto_ai", "BotApproachTargetRef_BindTarget", GAME_MEMBER(BotApproachTargetRef_BindTarget)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_Construct), "auto_ai", "BotApproachTargetRef_Construct", GAME_MEMBER(BotApproachTargetRef_Construct)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_ConstructFromStream), "auto_ai", "BotApproachTargetRef_ConstructFromStream", GAME_MEMBER(BotApproachTargetRef_ConstructFromStream)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_SetTarget), "auto_ai", "BotApproachTargetRef_SetTarget", GAME_MEMBER(BotApproachTargetRef_SetTarget)},
    {EXE_ROW(fn::planes::BSP_PilotBot_PitchForAltitude), "auto_ai", "PilotBot_PitchForAltitude", GAME_MEMBER(PilotBot_PitchForAltitude)},
    {EXE_ROW(fn::planes::BSP_PilotBot_CommandPitchFromAltitude), "auto_ai", "PilotBot_CommandPitchFromAltitude", GAME_MEMBER(PilotBot_CommandPitchFromAltitude)},
    {EXE_ROW(fn::planes::BSP_PilotBot_CommandCruiseAltitude), "auto_ai", "PilotBot_CommandCruiseAltitude", GAME_MEMBER(PilotBot_CommandCruiseAltitude)},
    {EXE_ROW(fn::other::BSP_BotPathLegManager_Register), "auto_ai", "BotPathLegManager_Register", GAME_MEMBER(BotPathLegManager_Register)},
    {EXE_ROW(fn::other::BSP_BotPathLegManager_Remove), "auto_ai", "BotPathLegManager_Remove", GAME_MEMBER(BotPathLegManager_Remove)},
    {EXE_ROW(fn::weapons::BSP_PilotBot_OpportunisticRocketConstruct), "auto_ai", "PilotBot_OpportunisticRocketConstruct", GAME_MEMBER(PilotBot_OpportunisticRocketConstruct)},
    {EXE_ROW(fn::other::BSP_BotApproach_RefreshPathLeg), "auto_ai", "BotApproach_RefreshPathLeg", GAME_MEMBER(BotApproach_RefreshPathLeg)},
    {EXE_ROW(fn::weapons::BSP_PilotBot_OpportunisticRocketTick), "auto_ai", "PilotBot_OpportunisticRocketTick", GAME_MEMBER(PilotBot_OpportunisticRocketTick)},
};
extern "C" const x32::Fn k3a_009FB200 = GAME_MEMBER(BotApproachTargetRef_Construct); extern "C" void k3_009FB200(x32::Cpu& c) { k3a_009FB200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FC000 = GAME_MEMBER(BotPathLegManager_Register); extern "C" void k3_009FC000(x32::Cpu& c) { k3a_009FC000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FB190 = GAME_MEMBER(BotApproachTargetRef_BindTarget); extern "C" void k3_009FB190(x32::Cpu& c) { k3a_009FB190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FB3E0 = GAME_MEMBER(BotApproachTargetRef_ConstructFromStream); extern "C" void k3_009FB3E0(x32::Cpu& c) { k3a_009FB3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FB5E0 = GAME_MEMBER(BotApproachTargetRef_SetTarget); extern "C" void k3_009FB5E0(x32::Cpu& c) { k3a_009FB5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FB700 = GAME_MEMBER(PilotBot_PitchForAltitude); extern "C" void k3_009FB700(x32::Cpu& c) { k3a_009FB700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FB800 = GAME_MEMBER(PilotBot_CommandPitchFromAltitude); extern "C" void k3_009FB800(x32::Cpu& c) { k3a_009FB800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FBA50 = GAME_MEMBER(PilotBot_CommandCruiseAltitude); extern "C" void k3_009FBA50(x32::Cpu& c) { k3a_009FBA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FC1C0 = GAME_MEMBER(BotPathLegManager_Remove); extern "C" void k3_009FC1C0(x32::Cpu& c) { k3a_009FC1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FD050 = GAME_MEMBER(BotApproach_RefreshPathLeg); extern "C" void k3_009FD050(x32::Cpu& c) { k3a_009FD050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FD0E0 = GAME_MEMBER(PilotBot_OpportunisticRocketTick); extern "C" void k3_009FD0E0(x32::Cpu& c) { k3a_009FD0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FCEF0 = GAME_MEMBER(PilotBot_OpportunisticRocketConstruct); extern "C" void k3_009FCEF0(x32::Cpu& c) { k3a_009FCEF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
