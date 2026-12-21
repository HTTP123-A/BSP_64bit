// xai9cc020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9cc020e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9cc020e {
namespace {
// 9CC020
BotTaskStrafe* BotTaskStrafe_ConstructApproachBlock(BotTaskStrafe* self, BotTask* botTask, s32 arg2) {
    exe::BotApproachStrafe_Construct(self, botTask->field_50, arg2);
    auto* botStateRegistry = &self->field_D4;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_40 = self->field_40;
    const s32 value_38 = self->field_38;
    self->field_0 = kTable_BotTaskStrafe;
    botStateRegistry->profileWord00 = kTable_BotTaskStrafe_;
    exe::BotStateMoveTo_Construct(as<BotStateMoveTo>(self->items_E8), self, arg2, x_40, x_40, value_38);
    exe::BotStateFollow_Construct(&self->field_124, self, 1e+02f);
    exe::BotStateFollow_Construct(&self->field_1BC, self, 1e+02f);
    auto* botStateMoveTo = as<BotStateMoveTo>(self->items_254);
    botStateMoveTo->botTaskStrafe_4.address = addressOf(self);
    botStateMoveTo->field_C = 0;
    botStateMoveTo->field_10 = 0;
    botStateMoveTo->field_14 = 0;
    botStateMoveTo->field_8 = 0;
    botStateMoveTo->widgets = kTable_BotTaskStrafe__;
    botStateMoveTo->field_18 = 8e+02f;
    botStateMoveTo->field_1C = 8e+02f;
    botStateMoveTo->field_20 = 0;
    auto* botStateMoveTo2 = as<BotStateMoveTo>(self->items_278);
    botStateMoveTo2->botTaskStrafe_4.address = addressOf(self);
    botStateMoveTo2->field_C = 0;
    botStateMoveTo2->field_10 = 0;
    botStateMoveTo2->field_14 = 0;
    botStateMoveTo2->field_8 = 0;
    botStateMoveTo2->widgets = kTable_BotTaskStrafe___;
    botStateMoveTo2->field_18 = 0.5f;
    exe::BotStateStrafeGoAway_Construct(advance(self, 664), self);
    exe::BotStateStrafeAttackRun_Construct(&self->field_2E0, self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_strafe, as<BotStateMoveTo>(self->items_E8));
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_strafe, &self->field_124);
    exe::BotStateRegistry_Add(botStateRegistry, kText_strafe_prepare, &self->field_1BC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_strafe_gotowards, botStateMoveTo);
    exe::BotStateRegistry_Add(botStateRegistry, kText_strafe_aim, botStateMoveTo2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_strafe_goaway, advance(self, 664));
    exe::BotStateRegistry_Add(botStateRegistry, kText_strafe_attackrun, &self->field_2E0);
    return self;
}

// 9CC230
BotTaskStrafe* BotTaskStrafe_Construct(BotTaskStrafe* self, BotTask* botTask, s32 arg2) {
    exe::BotTask_ConstructBase(self, botTask, 10);
    auto* botTaskStrafe = advance(self, 1016);
    exe::BotTaskStrafe_ConstructApproachBlock(botTaskStrafe, botTask, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->field_0 = game::exe::var::rdata::rdata_D210E0;
    botTaskStrafe->field_0 = kTable_BotTaskStrafe____;
    self->field_4CC.profileWord00 = kTable_BotTaskStrafe_____;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit_3FC);
    auto* botStateFollow = &self->field_4E0;
    if (!isSquadronFlightLeader) botStateFollow = &self->field_51C;
    self->botStateFollow_310.address = addressOf(botStateFollow);
    callVirtual(botStateFollow, 1 /* Provisional */);
    exe::BotApproach_BindToTask(botTaskStrafe, self);
    return self;
}

// 9CC3D0
s32 BotTaskStrafe_CommandClass() {
    return s32(game::exe::var::script::setTurnsValue);
}

// 9CC5F0
void BotTaskStrafe_EnterEngaged(BotTaskStrafe* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    if (self->field_404->field_370 == 0) {
        auto* botStateFollow = &self->field_5B4;
        if (botStateFollow != botStateFollow_310) {
            if (botStateFollow_310) callVirtual(botStateFollow_310, 2 /* Exit */);
            self->botStateFollow_310.address = addressOf(botStateFollow);
            callVirtual(botStateFollow, 1 /* Provisional */);
        }
    }
    else if (self->field_448 == 0) {
        auto* botStateFollow2 = &self->field_6D8;
        if (botStateFollow2 != botStateFollow_310) {
            if (botStateFollow_310) callVirtual(botStateFollow_310, 2 /* Exit */);
            self->botStateFollow_310.address = addressOf(botStateFollow2);
            callVirtual(botStateFollow2, 1 /* Provisional */);
        }
    }
    else {
        auto* botStateFollow3 = &self->field_64C;
        if (botStateFollow3 != botStateFollow_310) {
            if (botStateFollow_310) callVirtual(botStateFollow_310, 2 /* Exit */);
            self->botStateFollow_310.address = addressOf(botStateFollow3);
            callVirtual(botStateFollow3, 1 /* Provisional */);
        }
    }
}

// 9CC850
s32 BotTaskStrafe_IsCommandStillValid(BotTaskStrafe* self) {
    auto* child_404 = self->field_404.get();
    if (!child_404) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_404, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::script::setTurnsValue || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        const s32 resolveObject = ::weapons::director::activeTarget(result).found().address;
        s32 value_44C = self->field_44C;
        if (value_44C == 0) {
            value_44C = self->field_468;
            if (value_44C == 0) return 1;
        }
        if (resolveObject == value_44C) return 1;
    }
    return 0;
}

// 9CC8D0
float BotTaskStrafe_FollowWaitValue(BotTaskStrafe* self) {
    auto* botStateFollow = &self->field_51C;
    if (self->botStateFollow_310.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// 9CD1F0
void BotTaskStrafe_DestructBody(BotTaskStrafe* self) {
    auto* botTaskStrafe = !self ? nullptr : advance(self, 1016);
    exe::BotTaskStrafe_DestructApproachBlock(botTaskStrafe);
    exe::BotTask_DestructBase(self);
}

// 9CD250
s32 BotTaskStrafe_Describe(BotTaskStrafe* self, s32 arg1) {
    Object_11 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4CC, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9CD300
BotTaskStrafe* BotTask_MakeStrafe(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskStrafe>(allocate(1788u));
    if (!allocate2) return nullptr;
    return exe::BotTaskStrafe_Construct(allocate2, self, extra);
}

// 9CD420
BotApproachTakeoff* BotApproachTakeoff_Construct(BotApproachTakeoff* self, EntityPose* entityPose) {
    auto* constructSpeedReference = exe::BotApproach_ConstructSpeedReference(self, entityPose, s32(floatBits(9999.0f)));
    self->field_0 = kTable_Vt00D21148;
    self->field_34 = 0.0f;
    if (entityPose && entityPose->field_BF4 != 0) {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, constructSpeedReference);
        self->field_34 = entityPose->field_100;
    }
    self->field_30 = 15.0f;
    if (callVirtual<bool>(entityPose, 23, {19})) self->field_30 = 15.0f;
    if (callVirtual<bool>(entityPose, 23, {16})) self->field_30 = 25.0f;
    self->field_2C = self->field_30 + self->field_34;
    return self;
}

// 9CD540
// to polish: block left with break, long
void PlaneBot_TaxiStep(TakeoffTask* self, u32) {
    self->field_4->field_38 = 0;
    self->field_4->field_1C->field_40 = float(0.0);
    auto* child_4 = self->field_4.get();
    auto* plane_4 = child_4->plane_4.get();
    auto* base = plane_4->base.get();
    const bool yes = plane_4->field_900 != 5 || !base;
    self->field_18 = yes;
    if (yes) return;
    auto* child_7C = base->field_4->field_7C.get();
    if (!child_7C || child_7C->field_5D != 0) {
        exe::function_7B9000(child_4->plane_4);
        exe::Plane_FlightStateFiveToFour(self->field_4->plane_4);
        return;
    }
    auto* child_18 = child_4->field_18.get();
    child_18->field_2C4 = float(0.0);
    child_18->field_2CC = 1;
    auto* child_182 = self->field_4->field_18.get();
    child_182->field_29C = float(0.0);
    child_182->field_2A0 = 1;
    child_182->field_2D0 = 0;
    Math math5{};
    auto* result = callVirtual<Vec3*>(base->field_4->field_3C.get(), 11, {&math5, self->field_4->plane_4});
    Object_17 local{};
    local.field_4 = result->x;
    auto* plane_42 = self->field_4->plane_4.get();
    Math math4{};
    math4.field_0 = result->z;
    Math math3{};
    math3.field_0 = plane_42->field_A4;
    Object_17 local2{};
    local2.field_0 = plane_42->field_AC;
    local.field_0 = float(double(local.field_4) - math3.field_0);
    Math math{};
    math.field_4 = float(double(math4.field_0) - local2.field_0);
    math5.field_0 = local.field_0;
    math5.field_4 = math.field_4;
    local2.field_0 = callVirtualFloat(plane_42, 14);
    math.field_0 = math.field_4;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* plane_43 = self->field_4->plane_4.get();
    math.field_8 = singleton->field_184;
    double value_8 = float(exe::PlaneClass_StallRangeSpeed(plane_43->planeClass_538) * 0.550000011920929);
    const double value_82 = math.field_8;
    if (value_82 > value_8) value_8 = math.field_8;
    Math math2{};
    math2.field_0 = float(10.0 * value_82);
    const s32 value_0 = bitsOf(math2.field_0);
    math2.field_0 = float(value_82 * 5.0);
    double interpolateClamped = exe::Math_InterpolateClamped(math2.field_0, value_82, value_0, value_8, math.field_4);
    const double value_02 = local2.field_0;
    if (math.field_4 > 100.0) {
        math2.field_0 = float(0.8500000238418579 * value_02);
        if (!(interpolateClamped > math2.field_0)) interpolateClamped = math2.field_0;
    }
    u32 value{};
    s32 value2{};
    do {
        if (value_02 > math.field_8 * 1.5) {
            value2 = 0;
            value = 0u;
        }
        else {
            auto* planeClass_538 = self->field_4->plane_4->planeClass_538.get();
            auto* singleton2 = exe::GameTuning_GetSingleton(0);
            math2.field_0 = float(double(singleton2->field_2B0) * planeClass_538->yawRate);
            math.field_8 = float(1.5 / exe::Math_MaxFloatByRef(&math2, &exe::GameTuning_GetSingleton(0)->field_188));
            auto* singleton3 = exe::GameTuning_GetSingleton(&math2);
            math.field_8 = float(double(singleton3->field_2A8) * math.field_8);
            if (math.field_8 + 30.0 > math.field_4) {
                auto* singleton4 = exe::GameTuning_GetSingleton(0);
                interpolateClamped = singleton4->field_2A8;
                if (math.field_8 >= math.field_4) {
                    value2 = 1;
                    value = 0x1000000u;
                    break;
                }
            }
            value2 = 0;
            value = 0x1000000u;
        }
    } while (false);
    auto* child_42 = self->field_4.get();
    if ((child_42->plane_4->field_900 == 5) != u8(value2)) {
        auto* plane_44 = child_42->plane_4.get();
        if (u8(value2) == 0) {
            exe::Plane_FlightStateFiveToFour(plane_44);
        }
        else {
            exe::Plane_FlightStateFourToFive(plane_44);
        }
    }
    if (value >> 24 == 0u) {
        math5.field_0 = float(0.0);
    }
    else {
        auto* child_43 = self->field_4.get();
        auto* plane_45 = child_43->plane_4.get();
        if (plane_45->field_900 == 5) {
            const double value_03 = local.field_0;
            if (value_03 > 0.0) {
                math.field_0 = float(value_03);
            }
            else {
                math.field_0 = float(-0.0 - value_03);
            }
            local.field_0 = float(15.0);
            math3.field_0 = float(-15.0);
            exe::Math_ClampInPlace(&math5, &math3, &local);
            if (3.0 > math.field_0) exe::Plane_DetachIntoHangar(child_43->plane_4);
        }
        else {
            do {
                auto* planeClass_5382 = plane_45->planeClass_538.get();
                local.field_0 = base->field_B0;
                local.field_0 = float((double(local.field_0) - planeClass_5382->field_A4) * 0.5);
                const double value_04 = local.field_0;
                const double value_05 = math3.field_0;
                double value_06{};
                double value3{};
                if (value_05 > value_04) {
                    value3 = value_04 - value_05;
                }
                else {
                    if (!(-value_04 > value_05)) {
                        math5.field_0 = float(0.0);
                        value_06 = 0.0;
                        math3.field_0 = float(-0.0 - value_06);
                        break;
                    }
                    value3 = -(value_04 + value_05);
                }
                math5.field_0 = float(value3);
                value_06 = math5.field_0;
                if (value_06 > 0.0) {
                    math3.field_0 = float(value_06);
                }
                else {
                    math3.field_0 = float(-0.0 - value_06);
                }
            } while (false);
            const double value4 = 18.0 - math3.field_0;
            math3.field_0 = float(3.0);
            local.field_0 = float(value4);
            local.field_0 = exe::Math_MaxFloatByRef(&math3, &local);
            math5.field_4 = exe::Math_MinFloatByRef(&math, &local);
        }
    }
    if (self->field_4->plane_4->field_900 != 5) {
        auto* plane_46 = self->field_4->plane_4.get();
        if (!callVirtual<bool>(base->field_4->field_3C.get(), 13, {plane_46, 1, local.field_4, math4.field_0})) interpolateClamped = 0.0;
    }
    math4.field_0 = float(std::atan2(math5.field_4, math5.field_0));
    math.field_4 = float(1.5707963705062866 - math4.field_0);
    const double value_4 = math.field_4;
    if (0.0 > value_4) math.field_4 = float(value_4 + 6.2831854820251465);
    auto* plane_47 = self->field_4->plane_4.get();
    math4.field_0 = float(std::atan2(plane_47->field_9C, plane_47->field_94));
    math.field_8 = float(1.5707963705062866 - math4.field_0);
    double value_83 = math.field_8;
    if (0.0 > value_83) {
        math.field_8 = float(value_83 + 6.2831854820251465);
        value_83 = math.field_8;
    }
    const double subtractWrappedAngle = exe::Math_SubtractWrappedAngle(math.field_4, value_83);
    const double value_07 = math5.field_0;
    local.field_4 = float(subtractWrappedAngle);
    math4.field_0 = float(std::fabs(local.field_4));
    local.field_0 = math4.field_0;
    if (value_07 > 0.0) {
        math4.field_0 = float(value_07);
    }
    else {
        math4.field_0 = float(-0.0 - value_07);
    }
    math4.field_0 = float(math4.field_0 * 5.0 + 30.0);
    const double value5 = !(math4.field_0 > 80.0) ? math4.field_0 : 80.0;
    math4.field_0 = float(value5);
    math4.field_0 = float(math4.field_0 * 3.1415927410125732 / 180.0);
    const double interpolateClamped2 = exe::Math_InterpolateClamped(s32(floatBits(0.05235988f)), 1.0f, math4.field_0, s32(floatBits(0.1f)), local.field_0);
    auto* child_44 = self->field_4.get();
    auto* plane_48 = child_44->plane_4.get();
    const double value6 = float(interpolateClamped2 * interpolateClamped);
    double value_42{};
    if (plane_48->field_900 != 5 && (!(math.field_0 > 0.5) || (!(value6 > 0.0) && !(local2.field_0 > 1.388888955116272)))) {
        value_42 = 0.0;
    }
    else {
        local2.field_0 = plane_48->planeClass_538->yawRate;
        const double value_08 = local2.field_0;
        local2.field_0 = float(value_08 * 0.5);
        const s32 value_09 = bitsOf(local2.field_0);
        local2.field_0 = float(0.5 * -value_08);
        math.field_4 = exe::Math_InterpolateClamped(local2.field_0, -0x40733333, value_09, s32(floatBits(1.1f)), local.field_4);
        const double value_43 = math.field_4;
        math4.field_0 = float(0.10000000149011612);
        if (value_43 >= 0.0) {
            local2.field_0 = float((5.0 - math.field_0) * 0.20000000298023224);
            at<double>(&math5, 0) = value_43;
            const double maxFloatByRef = exe::Math_MaxFloatByRef(&math4, &local2);
            local2.field_0 = float(at<double>(&math5, 0) - maxFloatByRef);
            math4.field_0 = float(0.0);
            math.field_4 = exe::Math_MaxFloatByRef(&math4, &local2);
            value_42 = math.field_4;
        }
        else {
            local2.field_0 = float((5.0 - math.field_0) * 0.20000000298023224);
            const double maxFloatByRef2 = exe::Math_MaxFloatByRef(&math4, &local2);
            local2.field_0 = float(maxFloatByRef2 + math.field_4);
            math4.field_0 = float(0.0);
            math.field_4 = exe::Math_MinFloatByRef(&math4, &local2);
            value_42 = math.field_4;
        }
    }
    auto* child_183 = child_44->field_18.get();
    child_183->field_284 = float(value_42);
    child_183->field_288 = 1;
    child_183->field_2D4 = 0;
    auto* child_184 = self->field_4->field_18.get();
    child_184->field_2B4 = float(value6);
    child_184->field_2B0 = 0;
    child_184->field_2D8 = 1;
}

// 9CDE50
void TakeoffStatePrepare_Step(TakeoffTask* self, float x1) {
    self->field_4->field_38 = 0;
    auto* plane_4 = self->field_4->plane_4.get();
    if (!plane_4 || call<bool>(u32(plane_4->wheels->field_38), &plane_4->wheels)) self->field_19 = 1;
    if (self->field_19 != 0) return;
    auto* child_18 = self->field_4->field_18.get();
    child_18->field_278 = 0.01f;
    child_18->field_27C = 1;
    child_18->field_2A8 = 1.0f;
    child_18->field_2AC = 1;
    child_18->field_2D8 = 0;
    auto* child_182 = self->field_4->field_18.get();
    child_182->field_284 = 0.0f;
    child_182->field_288 = 1;
    child_182->field_2D4 = 0;
    auto* plane_42 = self->field_4->plane_4.get();
    if (!exe::Plane_ActuatorCAtOne(plane_42)) return;
    auto* base = plane_42->base.get();
    self->field_1C += x1;
    if (base && callVirtual<bool>(base->field_4->field_7C.get(), 23, {69})) {
        self->field_19 = 1;
        return;
    }
    const float x_1C = self->field_1C;
    if (0.1f > x_1C) return;
    const float x = (x_1C - 0.1f) / self->field_24 + self->field_20;
    Vector2f vector2f{};
    vector2f.field_0 = x;
    const float x2 = float(std::sin(double(vector2f.field_0)));
    vector2f.field_8 = x2;
    const float x3 = float(std::cos(double(vector2f.field_0)));
    vector2f.field_0 = x3;
    vector2f.field_4 = x2;
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
    auto* child_183 = self->field_4->field_18.get();
    child_183->field_294 = 1;
    vector2f.field_0 = reciprocalLength * x3;
    vector2f.field_4 = reciprocalLength * vector2f.field_8;
    child_183->field_290 = vector2f.field_0;
    child_183->field_2CC = 0;
    auto* child_184 = self->field_4->field_18.get();
    child_184->field_29C = vector2f.field_4;
    child_184->field_2A0 = 1;
    child_184->field_2D0 = 0;
    auto* gameTuning_C = self->field_4->gameTuning_C.get();
    Vector3 vector3{};
    if (gameTuning_C->fireFirst > 0) {
        s32 value = 0;
        s32 value2 = 976;
        float x_0 = 3.4028235e+38f;
        do {
            auto* refreshWorld = u32(value) > 4u ? nullptr : pointer<Plane>(at<s32>(self->field_4->gameTuning_C, value2));
            if (refreshWorld != plane_42) {
                if (plane_42->poseIsFresh == 0) refreshWorld = exe::EntityPose_RefreshWorld(plane_42, refreshWorld);
                auto* plane = u32(value) > 4u ? nullptr : pointer<Plane>(at<s32>(self->field_4->gameTuning_C, value2));
                if (plane->poseIsFresh == 0) exe::EntityPose_RefreshWorld(plane, refreshWorld);
                vector3.field_0 = plane->worldPosition - plane_42->worldPosition;
                vector3.field_4 = plane->field_100 - plane_42->field_100;
                vector3.field_8 = plane->field_104 - plane_42->field_104;
                vector2f.field_0 = exe::Vector3_LengthFloatThreshold(&vector3);
                if (x_0 > vector2f.field_0) x_0 = vector2f.field_0;
            }
            gameTuning_C = self->field_4->gameTuning_C.get();
            value2 += 4;
            ++value;
        } while (value < gameTuning_C->fireFirst);
        if (1e+01f > x_0) {
            self->field_19 = 1;
            return;
        }
    }
    auto* singleton = exe::GameTuning_GetSingleton(gameTuning_C);
    if (self->field_1C > singleton->field_4DC && exe::TakeoffStatePrepare_SitePermission(self)) self->field_19 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskStrafe_ConstructApproachBlock), "auto_ai", "BotTaskStrafe_ConstructApproachBlock", GAME_MEMBER(BotTaskStrafe_ConstructApproachBlock)},
    {EXE_ROW(fn::ai::BSP_BotTaskStrafe_Construct), "auto_ai", "BotTaskStrafe_Construct", GAME_MEMBER(BotTaskStrafe_Construct)},
    {EXE_ROW(fn::ai::BotTaskStrafe_CommandClass), "auto_ai", "BotTaskStrafe_CommandClass", GAME_STDCALL(BotTaskStrafe_CommandClass)},
    {EXE_ROW(fn::ai::BotTaskStrafe_EnterEngaged), "auto_ai", "BotTaskStrafe_EnterEngaged", GAME_MEMBER(BotTaskStrafe_EnterEngaged)},
    {EXE_ROW(fn::ai::BotTaskStrafe_IsCommandStillValid), "auto_ai", "BotTaskStrafe_IsCommandStillValid", GAME_MEMBER(BotTaskStrafe_IsCommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskStrafe_FollowWaitValue), "auto_ai", "BotTaskStrafe_FollowWaitValue", GAME_MEMBER(BotTaskStrafe_FollowWaitValue)},
    {EXE_ROW(fn::ai::BSP_BotTaskStrafe_DestructBody), "auto_ai", "BotTaskStrafe_DestructBody", GAME_MEMBER(BotTaskStrafe_DestructBody)},
    {EXE_ROW(fn::ai::BotTaskStrafe_Describe), "auto_ai", "BotTaskStrafe_Describe", GAME_MEMBER(BotTaskStrafe_Describe)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeStrafe), "auto_ai", "BotTask_MakeStrafe", GAME_REGISTERS(BotTask_MakeStrafe)},
    {EXE_ROW(fn::planes::BSP_BotApproachTakeoff_Construct), "auto_ai", "BotApproachTakeoff_Construct", GAME_MEMBER(BotApproachTakeoff_Construct)},
    {EXE_ROW(fn::ai::PlaneBot_TaxiStep), "auto_ai", "PlaneBot_TaxiStep", GAME_MEMBER(PlaneBot_TaxiStep)},
    {EXE_ROW(fn::ai::TakeoffStatePrepare_Step), "auto_ai", "TakeoffStatePrepare_Step", GAME_MEMBER(TakeoffStatePrepare_Step)},
};
extern "C" const x32::Fn k3a_009CC020 = GAME_MEMBER(BotTaskStrafe_ConstructApproachBlock); extern "C" void k3_009CC020(x32::Cpu& c) { k3a_009CC020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CC230 = GAME_MEMBER(BotTaskStrafe_Construct); extern "C" void k3_009CC230(x32::Cpu& c) { k3a_009CC230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CD300 = GAME_REGISTERS(BotTask_MakeStrafe); extern "C" void k3_009CD300(x32::Cpu& c) { k3a_009CD300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CD420 = GAME_MEMBER(BotApproachTakeoff_Construct); extern "C" void k3_009CD420(x32::Cpu& c) { k3a_009CD420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
