// xai9db380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9db380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9db380e {
namespace {
// 9DB380
void ShipAiObserverMember_DestructA(ShipAiObserverMember* self) {
    exe::ShipAiObserverMember_DestructBody(advance(self, 8));
    self->field_0 = kTable_Vt00D056D0;
}

// 9DB3D0
void ShipAiObserverMember_DestructB(ShipAiObserverMember* self) {
    exe::ShipAiObserverMember_DestructBody(advance(self, 8));
    self->field_0 = kTable_Vt00D056D0;
}

// 9DB420
void ShipAiObserverMember_DestructC(ShipAiObserverMember* self) {
    exe::ShipAiObserverMember_DestructBody(advance(self, 8));
    self->field_0 = kTable_Vt00D056D0;
}

// 9DB470
void ShipAiBrain_DestructMembers(ShipAiBrain* self) {
    auto* child_D4 = self->field_D4.get();
    self->field_D0 = kText_x;
    if (child_D4) callVirtual(child_D4, 2);
    auto* object = &self->field_58;
    exe::ShipAiObserverMember_DestructBody(&object->field_8);
    object->field_0 = kTable_Vt00D056D0;
    auto* object2 = &self->field_34;
    exe::ShipAiObserverMember_DestructBody(&object2->field_8);
    object2->field_0 = kTable_Vt00D056D0;
    auto* botStateRegistry = !self ? nullptr : &self->field_20;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::ShipAiObserverMember_DestructBody(&self->field_8);
    self->field_0 = kTable_Vt00D056D0;
}

// 9DBBC0
s32 LinkedList_ElementAt(LinkedList* self, s32 arg1) {
    if (arg1 < 0 || arg1 >= self->field_0) return 0;
    auto* child_4 = self->field_4.get();
    if (!child_4) return 0;
    s32 value = 0;
    while (arg1 != value) {
        child_4 = child_4->field_4.get();
        ++value;
        if (!child_4) return 0;
    }
    if (!child_4) return 0;
    return child_4->field_8;
}

// 9DBDB0
void ShipAiPathPlan_DestructBody(ShipAiPathPlan* self) {
    auto* first = self->first.get();
    self->pathObject244 = kTable_ShipAiPathPlan;
    if (first) callVirtual(first, 0, {1});
    self->current = 0;
    self->first.address = 0;
    self->value2c4 = 0;
    self->field_38 = 0;
    self->state = 0;
    self->best = 1e+07f;
}

// 9DBDF0
Object_11* function_9DBDF0(Object_11* self) {
    exe::function_BF7CD1(self, 104, 2, kFunction_ShipAiPathPlan_Init, kFunction_ShipAiPathPlan_DestructBody);
    const s32 value = addressOf(advance(self, 104));
    self->field_D4 = value;
    self->field_48 = value;
    self->field_DC = -1.0f;
    self->field_F0 = 0.0f;
    self->field_D8 = 0;
    self->field_D9 = 0;
    self->field_DA = 0;
    self->field_E8 = 0;
    self->field_E4 = 0;
    self->field_EC = 0;
    self->field_E0 = 0;
    self->field_D0.address = addressOf(self);
    self->field_B0.address = addressOf(self);
    self->field_FC = 1e+09f;
    self->field_F8 = 1e+09f;
    return self;
}

// 9DBEF0
ShipAiPathPlan* function_9DBEF0(ShipAiPathPlan* self, u32 arg1) {
    auto* first = self->first.get();
    self->pathObject244 = kTable_ShipAiPathPlan;
    if (first) callVirtual(first, 0, {1});
    self->current = 0;
    self->first.address = 0;
    self->value2c4 = 0;
    self->field_38 = 0;
    self->best = 1e+07f;
    self->state = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DC060
bool ShipAi_RefreshContactTrack_Provisional(ShipAi* self, s32 extra) {
    if (self->field_64 != 0) return self->field_64 == 0;
    const s32 value_48 = bitsOf(self->field_48);
    Math math{};
    Geometry geometry{};
    if (value_48 != 0) {
        if (pointer<EntityPose>(value_48)->worldValid == 0) exe::EntityPose_RefreshWorld(value_48, extra);
        const float x_104 = pointer<EntityPose>(value_48)->field_104;
        self->sectors = pointer<EntityPose>(value_48)->field_FC;
        self->field_30 = x_104;
        auto* result = callVirtual<Vec3*>(pointer<void>(bitsOf(self->field_48)), 13, {&geometry});
        const float z = result->z;
        auto* vector2f = as<Vector2f>(&self->deadline15c.field_C);
        vector2f->field_0 = result->x;
        vector2f->field_4 = z;
        math.field_0 = exe::Vector2f_LengthWithCutoff(vector2f);
        const float x_0 = math.field_0;
        self->deadline15c.field_0 = x_0;
        math.field_0 = x_0;
        const float x_02 = math.field_0;
        vector2f->field_0 /= x_02;
        vector2f->field_4 /= x_02;
        self->deadline15c.field_8 = at<float>(pointer<u8>(bitsOf(self->field_48)), 1132);
        self->deadline15c.field_0 = self->deadline15c.field_4 + self->deadline15c.field_0;
        return self->field_64 == 0;
    }
    const s32 value_60 = self->field_60;
    if (value_60 == 0) {
        self->field_64 = 1;
        return self->field_64 == 0;
    }
    if (pointer<EntityPose>(value_60)->worldValid == 0) exe::EntityPose_RefreshWorld(value_60, extra);
    const float x_1042 = pointer<EntityPose>(value_60)->field_104;
    self->sectors = pointer<EntityPose>(value_60)->field_FC;
    self->field_30 = x_1042;
    auto* math2 = &self->deadline15c;
    math2->field_0 = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(self->field_60), 4120));
    const float result2 = callVirtualFloat(pointer<void>(self->field_60), 20);
    const float x_03 = math2->field_0;
    const s32 value_602 = self->field_60;
    if (x_03 > 0.0f) {
        math.field_0 = x_03;
    }
    else {
        math.field_0 = -0.0f - x_03;
    }
    math.field_0 = exe::Math_InterpolateClamped(1.0f, 0, 5.0f, 2.0f, math.field_0);
    const float currentCommandYawRate = exe::UnitInstance_GetCurrentCommandYawRate(value_602);
    float local{};
    local = 0.35f;
    math.field_0 = currentCommandYawRate * math.field_0;
    geometry.field_0 = -0.35f;
    exe::Math_ClampInPlace(&math, &geometry, &local);
    float subtractWrappedAngle{};
    if (math2->field_0 > -0.4f) {
        subtractWrappedAngle = exe::Math_SubtractWrappedAngle(result2, math.field_0);
        geometry.field_0 = 0.1f;
        math2->field_0 = exe::Math_MaxFloatByRef(math2, &geometry);
    }
    else {
        const float addWrappedAngle = exe::Math_AddWrappedAngle(result2, 0x40490fdb);
        subtractWrappedAngle = exe::Math_AddWrappedAngle(addWrappedAngle, math.field_0);
        math2->field_0 = -0.0f - math2->field_0;
    }
    auto* headingToDirection = exe::Geometry_HeadingToDirection(&geometry, subtractWrappedAngle);
    self->deadline15c.field_C = headingToDirection->field_0;
    at<float>(&self->deadline15c, 16) = headingToDirection->field_4;
    self->deadline15c.field_8 = subtractWrappedAngle;
    return self->field_64 == 0;
}

// 9DC2E0
// to polish: block left with break, long
u8 ShipAiAvoidZoneSearcher_FreeBearing(ShipAiAvoidZoneSearcher* self, Object_20* object) {
    if (self->enabled == 0) return 0;
    const double value_10 = object->field_8.field_10;
    Math math{};
    math.field_8 = float(value_10);
    if (10.0 > value_10) return 0;
    const double value_0 = object->field_0;
    const s32 value = at<s32>(object, 32);
    Geometry geometry4{};
    geometry4.field_4 = object->field_8.field_8;
    const double value_C = object->field_8.field_C;
    Object_23 local3{};
    local3.field_0 = float(value_0);
    const double value_4 = object->field_4;
    Geometry geometry6{};
    geometry6.field_8 = float(value_C);
    local3.field_10 = value;
    local3.field_4 = float(value_4);
    const double value2 = !(geometry4.field_4 > geometry6.field_8) ? geometry6.field_8 : geometry4.field_4;
    const double value_8 = math.field_8;
    geometry4.field_4 = float(value2);
    const double value_42 = geometry4.field_4;
    math.field_8 = float(value_8 * value_8 + value_42 * value_42);
    math.field_8 = float(std::sqrt(math.field_8));
    local3.field_C = math.field_8;
    local3.field_8 = local3.field_C;
    exe::ShipAiAvoidZoneSearcher_RefreshCachedQuery(self, &local3);
    auto* avoidZoneSegmentList = &self->field_18;
    if (!avoidZoneSegmentList->field_0) return 0;
    const double value_02 = object->field_0;
    geometry6.field_0 = object->field_8.field_0;
    auto* geometry8 = &object->field_8;
    const double value_43 = geometry8->field_4;
    geometry6.field_8 = float(value_02);
    geometry6.field_4 = float(value_43);
    math.field_0 = float(value_02);
    const double value_44 = object->field_4;
    math.field_8 = object->field_8.field_10;
    geometry4.field_4 = float(value_44);
    const double value_82 = math.field_8;
    Geometry geometry2{};
    geometry2.field_0 = float(geometry6.field_0 * value_82);
    math.field_13 = 0;
    math.field_4 = float(value_44);
    geometry2.field_4 = float(value_82 * geometry6.field_4);
    Geometry geometry3{};
    geometry3.field_0 = float(double(geometry2.field_0) + geometry6.field_8);
    geometry3.field_4 = float(double(geometry2.field_4) + geometry4.field_4);
    Geometry geometry{};
    geometry.field_0 = geometry3.field_0;
    geometry.field_4 = geometry3.field_4;
    Object_21 local{};
    const s32 nearestHit = exe::AvoidZoneSegmentList_NearestHit(avoidZoneSegmentList, &math, &geometry, &local);
    geometry4.field_8 = floatOf(nearestHit);
    Geometry geometry5{};
    struct { Object_22 part; u8 rest[4]; } local2_{};
    Object_22& local2 = local2_.part;
    Geometry geometry7{};
    u32 value3{};
    if (nearestHit != 0) {
        do {
            geometry2.field_0 = float(double(local.field_0) - geometry8->field_0);
            geometry2.field_4 = float(double(local.field_4) - geometry8->field_4);
            geometry.field_0 = geometry2.field_0;
            geometry.field_4 = geometry2.field_4;
            geometry6.field_C = exe::Geometry_HeadingAngle(geometry8);
            const s32 value_102 = bitsOf(object->field_8.field_10);
            local2.field_0 = float(3.1415927410125732);
            geometry2.field_8 = float(3.1415927410125732);
            if (exe::AvoidZoneOutline_WalkToCircle(geometry4.field_8, &math, value_102, 1, 1, &local) != 0) {
                math.field_8 = float(double(local.field_0) - geometry8->field_0);
                math.field_C = float(double(local.field_4) - geometry8->field_4);
                geometry3.field_0 = math.field_8;
                geometry3.field_4 = math.field_C;
                const s32 nearestHit2 = exe::AvoidZoneSegmentList_NearestHit(avoidZoneSegmentList, &math, &geometry3, &local);
                if (nearestHit2 != 0) {
                    exe::AvoidZoneOutline_WalkToCircle(nearestHit2, &math, object->field_8.field_10, 0, 1, &local);
                    geometry3.field_0 = local.field_0;
                    geometry3.field_4 = local.field_4;
                }
                geometry5.field_0 = float(double(geometry3.field_0) - math.field_0);
                geometry5.field_4 = float(double(geometry3.field_4) - math.field_4);
                geometry4.field_0 = exe::Geometry_HeadingAngle(&geometry5);
                math.field_8 = exe::Math_SubtractWrappedAngle(geometry4.field_0, geometry6.field_C);
                local2.field_0 = floatOf(bitsOf(math.field_8) & 0x7FFFFFFFu);
                if (1.3089970350265503 > local2.field_0) {
                    value3 = 0x1000000u;
                    break;
                }
            }
            value3 = 0u;
        } while (false);
        bool leave{};
        do {
            leave = false;
            if (exe::AvoidZoneOutline_WalkToCircle(geometry4.field_8, &math, object->field_8.field_10, 0, 1, &local) != 0) {
                math.field_8 = float(double(local.field_0) - geometry8->field_0);
                math.field_C = float(double(local.field_4) - geometry8->field_4);
                geometry2.field_0 = math.field_8;
                geometry2.field_4 = math.field_C;
                const s32 nearestHit3 = exe::AvoidZoneSegmentList_NearestHit(avoidZoneSegmentList, &math, &geometry2, &local);
                if (nearestHit3 != 0) {
                    exe::AvoidZoneOutline_WalkToCircle(nearestHit3, &math, object->field_8.field_10, 1, 1, &local);
                    geometry2.field_0 = local.field_0;
                    geometry2.field_4 = local.field_4;
                }
                geometry5.field_0 = float(double(geometry2.field_0) - math.field_0);
                geometry5.field_4 = float(double(geometry2.field_4) - math.field_4);
                geometry6.field_10 = exe::Geometry_HeadingAngle(&geometry5);
                math.field_8 = exe::Math_SubtractWrappedAngle(geometry6.field_10, geometry6.field_C);
                geometry2.field_8 = floatOf(bitsOf(math.field_8) & 0x7FFFFFFFu);
                if (1.3089970350265503 > geometry2.field_8) break;
            }
            if (value3 >> 24 == 0u) {
                if (exe::AvoidZoneOutline_WalkToCircle(geometry4.field_8, &math, object->field_8.field_10, 1, 0, &local) != 0) {
                    math.field_8 = float(double(local.field_0) - geometry8->field_0);
                    math.field_C = float(double(local.field_4) - geometry8->field_4);
                    geometry3.field_0 = math.field_8;
                    geometry3.field_4 = math.field_C;
                    const s32 nearestHit4 = exe::AvoidZoneSegmentList_NearestHit(avoidZoneSegmentList, &math, &geometry3, &local);
                    if (nearestHit4 != 0) {
                        exe::AvoidZoneOutline_WalkToCircle(nearestHit4, &math, object->field_8.field_10, 0, 1, &local);
                        geometry3.field_0 = local.field_0;
                        geometry3.field_4 = local.field_4;
                    }
                    geometry5.field_0 = float(double(geometry3.field_0) - math.field_0);
                    geometry5.field_4 = float(double(geometry3.field_4) - math.field_4);
                    geometry4.field_0 = exe::Geometry_HeadingAngle(&geometry5);
                    math.field_8 = exe::Math_SubtractWrappedAngle(geometry4.field_0, geometry6.field_C);
                    value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                    local2.field_0 = floatOf(bitsOf(math.field_8) & 0x7FFFFFFFu);
                    if (!(0.7853981852531433 > local2.field_0)) value3 &= 0xFFFFFFu;
                }
                if (exe::AvoidZoneOutline_WalkToCircle(geometry4.field_8, &math, object->field_8.field_10, 0, 0, &local) != 0) {
                    math.field_8 = float(double(local.field_0) - geometry8->field_0);
                    math.field_C = float(double(local.field_4) - geometry8->field_4);
                    geometry2.field_0 = math.field_8;
                    geometry2.field_4 = math.field_C;
                    const s32 nearestHit5 = exe::AvoidZoneSegmentList_NearestHit(avoidZoneSegmentList, &math, &geometry2, &local);
                    if (nearestHit5 != 0) {
                        exe::AvoidZoneOutline_WalkToCircle(nearestHit5, &math, object->field_8.field_10, 1, 1, &local);
                        geometry2.field_0 = local.field_0;
                        geometry2.field_4 = local.field_4;
                    }
                    geometry5.field_0 = float(double(geometry2.field_0) - math.field_0);
                    geometry5.field_4 = float(double(geometry2.field_4) - math.field_4);
                    geometry6.field_10 = exe::Geometry_HeadingAngle(&geometry5);
                    math.field_8 = exe::Math_SubtractWrappedAngle(geometry6.field_10, geometry6.field_C);
                    geometry2.field_8 = floatOf(bitsOf(math.field_8) & 0x7FFFFFFFu);
                    if (0.7853981852531433 > geometry2.field_8) break;
                }
                if (value3 >> 24 == 0u) leave = true;
            }
        } while (false);
        if (!leave) {
            math.field_13 = 1;
            double value_03{};
            if (value3 >> 24 != 0u && !(local2.field_0 > geometry2.field_8)) {
                value_03 = geometry4.field_0;
            }
            else {
                value_03 = geometry6.field_10;
            }
            object->field_8.field_14 = float(value_03);
            auto* headingToDirection = exe::Geometry_HeadingToDirection(&geometry7, object->field_8.field_14);
            geometry6.field_0 = headingToDirection->field_0;
            geometry6.field_4 = headingToDirection->field_4;
            math.field_8 = object->field_8.field_10;
            const double value_83 = math.field_8;
            math.field_8 = float(value_83 * geometry6.field_0);
            math.field_C = float(value_83 * geometry6.field_4);
            geometry6.field_10 = float(double(math.field_8) + object->field_0);
            geometry6.field_14 = float(double(math.field_C) + object->field_4);
            geometry.field_0 = geometry6.field_10;
            geometry.field_4 = geometry6.field_14;
            if (exe::AvoidZoneSegmentList_NearestHit(avoidZoneSegmentList, &math, &geometry, &local) != 0) {
                geometry2.field_0 = float(double(local.field_0) - geometry6.field_0);
                geometry2.field_4 = float(double(local.field_4) - geometry6.field_4);
                geometry.field_0 = geometry2.field_0;
                geometry.field_4 = geometry2.field_4;
            }
        }
    }
    const double value_84 = object->field_8.field_8;
    geometry3.field_0 = float(value_84);
    if (!(1.0 > value_84) || !(1.0 > object->field_8.field_C)) {
        geometry5.field_0 = float(double(math.field_0) - geometry.field_0);
        geometry5.field_4 = float(double(math.field_4) - geometry.field_4);
        geometry4.field_8 = exe::Vector2f_LengthWithCutoff(&geometry5);
        double value_85 = geometry4.field_8;
        if (10.0 > value_85) return 0;
        auto* child_0 = avoidZoneSegmentList->field_0.get();
        geometry2.field_8 = float(0.0);
        geometry6.field_10 = float(0.0);
        geometry7.field_10 = float(-0.0 - geometry6.field_4);
        u32 value4 = value3 & 0xFFFFFFu;
        if (child_0) {
            double value_103 = geometry7.field_10;
            double value_04 = geometry6.field_0;
            geometry6.field_8 = object->field_0;
            geometry4.field_4 = object->field_4;
            Object_24* child_10{};
            double value5{};
            double minFloatByRef{};
            double minFloatByRef2{};
            double value_45{};
            double value_46{};
            double value6{};
            double value_05{};
            bool yes{};
            for (;;) {
                const double value_86 = geometry4.field_8;
                geometry7.field_8 = float(double(child_0->field_0) - geometry6.field_8);
                geometry7.field_C = float(double(child_0->field_4) - geometry4.field_4);
                const double value_87 = geometry7.field_8;
                local.field_0 = float(value_87);
                const double value_C2 = geometry7.field_C;
                local.field_4 = float(value_C2);
                math.field_0 = float(value_C2 * value_04 + value_87 * value_103);
                const double value_47 = geometry6.field_4;
                math.field_4 = float(value_C2 * value_47 + value_87 * value_04);
                geometry5.field_0 = float(double(child_0->field_8) - geometry6.field_8);
                geometry5.field_4 = float(double(child_0->field_C) - geometry4.field_4);
                const double value_06 = geometry5.field_0;
                local.field_0 = float(value_06);
                const double value_48 = geometry5.field_4;
                local.field_4 = float(value_48);
                geometry.field_0 = float(value_103 * value_06 + value_48 * value_04);
                geometry.field_4 = float(value_06 * value_04 + value_47 * value_48);
                double value_07 = math.field_0;
                double value_08 = geometry.field_0;
                double value_09{};
                if (value_08 >= value_07) {
                    geometry2.field_0 = math.field_0;
                    value_09 = geometry.field_0;
                }
                else {
                    geometry2.field_0 = geometry.field_0;
                    value_09 = math.field_0;
                }
                double value_49 = math.field_4;
                const double value_410 = math.field_4;
                double value_411 = geometry.field_4;
                const double value_412 = geometry.field_4;
                geometry7.field_0 = float(value_09);
                double value7{};
                if (value_411 >= value_49) {
                    geometry2.field_4 = float(value_410);
                    value7 = value_412;
                }
                else {
                    geometry2.field_4 = float(value_412);
                    value7 = value_410;
                }
                do {
                    if (value7 > 0.0 && value_85 > geometry2.field_4 && geometry7.field_0 > -object->field_8.field_C && geometry3.field_0 > geometry2.field_0) {
                        if (0.0 > value_410) {
                            math.field_4 = float(0.0);
                            math.field_0 = float(value_07 + -value_49 / (value_411 - value_49) * (value_08 - value_07));
                            value_49 = math.field_4;
                            value_07 = math.field_0;
                        }
                        else if (0.0 > value_412) {
                            geometry.field_4 = float(0.0);
                            geometry.field_0 = float(value_08 + -value_411 / (value_49 - value_411) * (value_07 - value_08));
                            value_411 = geometry.field_4;
                            value_08 = geometry.field_0;
                        }
                        if (value_49 > value_85) {
                            math.field_4 = float(value_86);
                            value6 = value_07 + (value_49 - value_85) / (value_49 - value_411) * (value_08 - value_07);
                            math.field_0 = float(value6);
                        }
                        else if (value_411 > value_85) {
                            geometry.field_4 = float(value_86);
                            value5 = (value_07 - value_08) * (value_411 - value_85) / (value_411 - value_49) + value_08;
                            geometry.field_0 = float(value5);
                        }
                        geometry4.field_0 = exe::Math_MinFloatByRef(&math, &geometry);
                        local2.field_0 = exe::Math_MaxFloatByRef(&math, &geometry);
                        value_05 = local2.field_0;
                        if (!(0.0 >= value_05) && !(-geometry4.field_0 > value_05)) {
                            yes = !(-1.0 > geometry4.field_0);
                            geometry4.field_0 = float(geometry.field_4 / 1.25);
                            at<double>(&local2, 0) = geometry.field_0;
                            minFloatByRef = exe::Math_MinFloatByRef(&object->field_8.field_8, &geometry4);
                            value_45 = geometry.field_4;
                            geometry.field_0 = float(at<double>(&local2, 0) - minFloatByRef);
                            if (value_45 > 1.0) {
                                geometry6.field_C = float(value_45);
                            }
                            else {
                                geometry6.field_C = float(1.0);
                            }
                            local2.field_0 = float(double(geometry.field_0) / geometry6.field_C);
                            if (geometry2.field_8 > local2.field_0) geometry2.field_8 = local2.field_0;
                        }
                        else {
                            yes = !(local2.field_0 > 1.0);
                            geometry4.field_0 = float(math.field_4 / 1.25);
                            minFloatByRef2 = exe::Math_MinFloatByRef(&object->field_8.field_C, &geometry4);
                            value_46 = math.field_4;
                            math.field_0 = float(minFloatByRef2 + math.field_0);
                            if (value_46 > 1.0) {
                                math.field_8 = float(value_46);
                            }
                            else {
                                math.field_8 = float(1.0);
                            }
                            local2.field_0 = float(double(math.field_0) / math.field_8);
                            if (local2.field_0 > geometry6.field_10) geometry6.field_10 = local2.field_0;
                        }
                        if (!yes && value4 >> 24 == yes) {
                            value_04 = geometry6.field_0;
                            value_85 = geometry4.field_8;
                            value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                            break;
                        }
                        value_04 = geometry6.field_0;
                        value_85 = geometry4.field_8;
                    }
                    if (child_0->field_1C == 0) {
                        child_10 = child_0->field_10.get();
                        if (child_10) {
                            value4 &= 0xFFFFFFu;
                            child_0 = child_10;
                            break;
                        }
                    }
                    child_0 = child_0->field_18.get();
                    value4 &= 0xFFFFFFu;
                } while (false);
                if (!child_0) break;
                value_103 = geometry7.field_10;
            }
        }
        geometry2.field_8 = float(double(geometry6.field_10) + geometry2.field_8);
        geometry3.field_0 = geometry2.field_8;
        geometry3.field_0 = floatOf(bitsOf(geometry3.field_0) & 0x7FFFFFFFu);
        if (geometry3.field_0 > 0.0010000000474974513) {
            math.field_8 = exe::Geometry_HeadingAngle(&geometry6);
            object->field_8.field_14 = math.field_8;
            geometry3.field_0 = float(std::atan(geometry2.field_8));
            object->field_8.field_14 = exe::Math_SubtractWrappedAngle(math.field_8, geometry3.field_0);
            math.field_13 = 1;
        }
    }
    return math.field_13;
}

// 9DD540
u8 ShipAi_ObstacleNodeClipRay(ShipAi* self, Object_25* object, Object_26* object2, float* to) {
    auto* deadline158 = self->deadline158.get();
    if (deadline158 && deadline158->field_5E == 0 && self->field_68 == 0) {
        Object_27 local2{};
        auto* result = exe::ShipAi_ObstacleNodeSupportPoint(self, &local2, object2);
        local2.field_8 = result->field_0;
        local2.field_C = result->field_4;
        const float x_0 = object->field_0;
        local2.field_8 -= x_0;
        const float x_4 = object->field_4;
        local2.field_C -= x_4;
        const float x_42 = object2->field_4;
        const float x_02 = object2->field_0;
        Object_26 local{};
        local.field_0 = x_42 * local2.field_C + x_02 * local2.field_8;
        if (!(0.0f >= local.field_0)) {
            const float x = -0.0f - x_02;
            local2.field_0 = x;
            local.field_0 = x;
            local.field_4 = -0.0f - x_42;
            Object_27 local3{};
            auto* result2 = exe::ShipAi_ObstacleNodeSupportPoint(self, &local3, &local);
            local2.field_8 = result2->field_0;
            local2.field_C = result2->field_4;
            local2.field_8 -= x_0;
            local2.field_C -= x_4;
            local.field_0 = x_42 * local2.field_C + x_02 * local2.field_8;
            if (!(local.field_0 >= *to)) {
                local.field_4 = local2.field_0;
                local.field_0 = x_42;
                auto* result3 = exe::ShipAi_ObstacleNodeSupportPoint(self, &local3, &local);
                local2.field_8 = result3->field_0;
                local2.field_C = result3->field_4;
                local2.field_8 -= x_0;
                local2.field_C -= x_4;
                local2.field_0 = local2.field_C * local.field_4 + local2.field_8 * local.field_0;
                if (!(0.0f >= local2.field_0)) {
                    const float x2 = -0.0f - local.field_4;
                    const float x3 = -0.0f - x_42;
                    local2.field_0 = x3;
                    local2.field_4 = x2;
                    local.field_0 = x3;
                    local.field_4 = x2;
                    auto* result4 = exe::ShipAi_ObstacleNodeSupportPoint(self, &local3, &local);
                    local2.field_8 = result4->field_0;
                    local2.field_C = result4->field_4;
                    local2.field_8 -= x_0;
                    local2.field_C -= x_4;
                    if (!(0.0f >= local2.field_4 * local2.field_C + local2.field_0 * local2.field_8)) {
                        const float x_60 = floatOf(self->field_60);
                        local2.field_0 = x_60;
                        const float x_5C = self->field_5C;
                        const float x4 = x_60 * self->field_54;
                        local.field_0 = x_5C;
                        const float x5 = x_60 * self->field_58;
                        local2.field_8 = self->field_4C * x_5C;
                        local2.field_C = x_5C * self->field_50;
                        const float x6 = self->field_48 + local2.field_C;
                        local2.field_8 = local2.field_8 + self->field_44 + x4;
                        local2.field_C = x6 + x5;
                        Object_28 local4{};
                        local4.field_0 = local2.field_8;
                        local4.field_4 = local2.field_C;
                        const float x_03 = local2.field_0;
                        const float x7 = self->field_54 * x_03;
                        const float x8 = x_03 * self->field_58;
                        const float x_04 = local.field_0;
                        local2.field_0 = self->field_4C * x_04;
                        local2.field_4 = x_04 * self->field_50;
                        local.field_0 = self->field_44 + local2.field_0;
                        local.field_4 = self->field_48 + local2.field_4;
                        local2.field_0 = local.field_0 - x7;
                        local2.field_4 = local.field_4 - x8;
                        local4.field_8 = local2.field_0;
                        local4.field_C = local2.field_4;
                        const float x9 = x_03 * self->field_54;
                        const float x10 = x_03 * self->field_58;
                        local4.field_20 = local2.field_8;
                        const float x_4C = self->field_4C;
                        local4.field_24 = local2.field_C;
                        local2.field_0 = x_4C * x_04;
                        local2.field_4 = x_04 * self->field_50;
                        local.field_0 = self->field_44 - local2.field_0;
                        local.field_4 = self->field_48 - local2.field_4;
                        local2.field_0 = local.field_0 - x9;
                        local2.field_4 = local.field_4 - x10;
                        local4.field_10 = local2.field_0;
                        local4.field_14 = local2.field_4;
                        const float x11 = self->field_54 * x_03;
                        const float x12 = x_03 * self->field_58;
                        local2.field_0 = x_04 * self->field_4C;
                        local2.field_4 = x_04 * self->field_50;
                        local.field_0 = self->field_44 - local2.field_0;
                        local.field_4 = self->field_48 - local2.field_4;
                        local2.field_0 = local.field_0 + x11;
                        local2.field_4 = local.field_4 + x12;
                        local4.field_18 = local2.field_0;
                        local4.field_1C = local2.field_4;
                        auto* object3 = &local4;
                        s32 value = 0;
                        s32 value2 = 4;
                        for (;;) {
                            auto* object4 = as<Object_28>(&object3->field_8);
                            value = u8(value) | exe::ShipAi_ObstacleNodeEdgeRayClip(self, object3, object4, object, object2, to);
                            const s32 value3 = value2 - 1;
                            if (value2 == 1) return u8(value);
                            object3 = object4;
                            value2 = value3;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// 9DD9C0
void ShipAiDebug_DrawPlan(ShipAiDebug* self) {
    auto* shipAiDebug_20 = self->shipAiDebug_20.get();
    if (shipAiDebug_20) exe::ShipAiDebug_DrawPathTree(shipAiDebug_20);
    if (self->field_3C->field_174 != g_E0E300) return;
    const float x_4C = self->field_4C;
    Object_33 local{};
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    Vec3 place{};
    place.y = 1.0f;
    DebugDraw debugDraw{};
    debugDraw.field_0 = self->field_60;
    const float x_64 = self->field_64;
    place.x = 0.0f;
    place.z = 0.0f;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_64;
    exe::DebugDraw_CircleAroundAxis(&debugDraw, &place, x_4C, &local, 64);
    const u32 global_F8A700 = g_F8A700;
    if (!(global_F8A700 & 1)) {
        const u32 value = global_F8A700 | 1;
        g_F8A700 = value;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
        if (!(value & 1)) {
            g_F8A700 = value | 1;
            g_F8A6F0 = 1.0f;
            g_F8A6F4 = 1.0f;
            g_F8A6F8 = 0.0f;
            g_F8A6FC = 1.0f;
        }
    }
    debugDraw.field_0 = self->field_50;
    const float x_54 = self->field_54;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_54;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 1e+01f, game::exe::var::data::data_F8A6F0, 1);
    const u32 global_F8A6D8 = g_F8A6D8;
    if (!(global_F8A6D8 & 1)) {
        const u32 value2 = global_F8A6D8 | 1;
        g_F8A6D8 = value2;
        g_F8A6C8 = 0.0f;
        g_F8A6CC = 0.0f;
        g_F8A6D0 = 1.0f;
        g_F8A6D4 = 1.0f;
        if (!(value2 & 1)) {
            g_F8A6D8 = value2 | 1;
            g_F8A6C8 = 0.0f;
            g_F8A6CC = 0.0f;
            g_F8A6D0 = 1.0f;
            g_F8A6D4 = 1.0f;
        }
    }
    const float x_58 = self->field_58;
    debugDraw.field_4 = 0.0f;
    const float x_5C = self->field_5C;
    debugDraw.field_0 = x_58;
    debugDraw.field_8 = x_5C;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6C8, 1e+01f, game::exe::var::data::data_F8A6C8, 1);
}

// ---- functions whose arguments come in registers
void enter_9DC060(Cpu& c) { enterPrivate(c, 0, [&] { return ShipAi_RefreshContactTrack_Provisional(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAiObserverMember_DestructA), "auto_ai", "ShipAiObserverMember_DestructA", GAME_MEMBER(ShipAiObserverMember_DestructA)},
    {EXE_ROW(fn::ai::ShipAiObserverMember_DestructB), "auto_ai", "ShipAiObserverMember_DestructB", GAME_MEMBER(ShipAiObserverMember_DestructB)},
    {EXE_ROW(fn::ai::ShipAiObserverMember_DestructC), "auto_ai", "ShipAiObserverMember_DestructC", GAME_MEMBER(ShipAiObserverMember_DestructC)},
    {EXE_ROW(fn::ships::BSP_ShipAiBrain_DestructMembers), "auto_ai", "ShipAiBrain_DestructMembers", GAME_MEMBER(ShipAiBrain_DestructMembers)},
    {EXE_ROW(fn::other::BSP_LinkedList_ElementAt), "auto_ai", "LinkedList_ElementAt", GAME_MEMBER(LinkedList_ElementAt)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathPlan_DestructBody), "auto_ai", "ShipAiPathPlan_DestructBody", GAME_MEMBER(ShipAiPathPlan_DestructBody)},
    {EXE_ROW(fn::AI::fn_9DBDF0), "auto_ai", "function_9DBDF0", GAME_MEMBER(function_9DBDF0)},
    {EXE_ROW(fn::ai::function_9DBEF0), "auto_ai", "function_9DBEF0", GAME_MEMBER(function_9DBEF0)},
    {s32(game::exe::fn::ships::BSP_ShipAi_RefreshContactTrack_Provisional), "auto_ai", "ShipAi_RefreshContactTrack_Provisional", enter_9DC060},
    {EXE_ROW(fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing), "auto_ai", "ShipAiAvoidZoneSearcher_FreeBearing", GAME_MEMBER(ShipAiAvoidZoneSearcher_FreeBearing)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeClipRay), "auto_ai", "ShipAi_ObstacleNodeClipRay", GAME_MEMBER(ShipAi_ObstacleNodeClipRay)},
    {EXE_ROW(fn::render::BSP_ShipAiDebug_DrawPlan), "auto_ai", "ShipAiDebug_DrawPlan", GAME_MEMBER(ShipAiDebug_DrawPlan)},
};
extern "C" const x32::Fn k3a_009DC2E0 = GAME_MEMBER(ShipAiAvoidZoneSearcher_FreeBearing); extern "C" void k3_009DC2E0(x32::Cpu& c) { k3a_009DC2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DB470 = GAME_MEMBER(ShipAiBrain_DestructMembers); extern "C" void k3_009DB470(x32::Cpu& c) { k3a_009DB470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DBDF0 = GAME_MEMBER(function_9DBDF0); extern "C" void k3_009DBDF0(x32::Cpu& c) { k3a_009DBDF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DD540 = GAME_MEMBER(ShipAi_ObstacleNodeClipRay); extern "C" void k3_009DD540(x32::Cpu& c) { k3a_009DD540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DD9C0 = GAME_MEMBER(ShipAiDebug_DrawPlan); extern "C" void k3_009DD9C0(x32::Cpu& c) { k3a_009DD9C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009DC060 = &::game::xai9db380e::enter_9DC060; extern "C" void k3_009DC060(x32::Cpu& c) { k3a_009DC060(c); }   // K3 direct target (batch 6: adapter of this module)
