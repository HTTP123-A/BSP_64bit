// xeffects49b1f0_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects49b1f0_lc1g_calls.h"

namespace game::xeffects49b1f0_lc1g {
namespace {
// 49B1F0
// to polish: block left with break, long
u32 PlaneDebris_Tick(PlaneDebrisSpawner* self, float x1) {
    const s32 value_49 = self->field_49;
    Vector3f vector3f{};
    vector3f.planeDebrisSpawner_10.address = addressOf(self);
    PointEffect pointEffect2{};
    pointEffect2.field_7 = 0;
    if (value_49 == 0 && !self->entityPose_44) {
        self->field_49 = 1;
        ++g_E186E8;
    }
    if (self->field_48 != 0 || self->field_49 == 0) pointEffect2.field_7 = 1;
    const float x = self->field_4C - x1;
    self->field_4C = x;
    Object_4 local{};
    PointEffect pointEffect{};
    Vec3 place{};
    struct { SurfaceProbe part; u8 rest[60]; } surfaceProbe_{};
    SurfaceProbe& surfaceProbe = surfaceProbe_.part;
    if (self->entityPose_44 && self->field_49 == 0 && 0.0f > x) {
        self->field_4C = exe::Random_UniformFloatRange(0, g_E186F8, g_E186F4);
        auto* entityPose_44 = self->entityPose_44.get();
        if (entityPose_44->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_44, 0);
        auto* object = &entityPose_44->world;
        callVirtual(entityPose_44, 13, {&surfaceProbe});
        vector3f.field_F = exe::Unit_UsesSmallTurnRollLimit(entityPose_44);
        auto* global_E18760 = g_E18760.get();
        const s32 value = global_E18760 ? g_E18764 - s32(addressOf(global_E18760)) >> 2 : 0;
        auto* planeDebrisSpawner_10 = vector3f.planeDebrisSpawner_10.get();
        const u32 value_4 = planeDebrisSpawner_10->field_20.field_4;
        auto* object2 = &planeDebrisSpawner_10->field_20;
        s32 value2{};
        if (value_4 == 0u) {
            value2 = 0;
        }
        else {
            const s32 value3 = (object2->field_8 - s32(value_4)) / 84;
            value2 = value3;
        }
        const s32 value4 = value2 + 1;
        vector3f.field_0 = floatOf(addressOf(&local));
        const s32 value_0 = local.field_0;
        const s32 value_42 = local.field_4;
        const s32 value_8 = local.field_8;
        const s32 value_C = local.field_C;
        const s32 value_10 = local.field_10;
        const s32 value_14 = local.field_14;
        const s32 value_18 = local.field_18;
        const s32 value_1C = local.field_1C;
        const s32 value_20 = local.field_20;
        const s32 value_24 = local.field_24;
        const s32 value_28 = local.field_28;
        const s32 value_2C = local.field_2C;
        const s32 value_30 = local.field_30;
        const s32 value_34 = local.field_34;
        const s32 value_38 = local.field_38;
        const s32 value_3C = local.field_3C;
        const s32 value_40 = local.field_40;
        exe::function_495D40(object2, value4, value_0, value_42, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, 0, 0, 0, 0);
        auto* result = exe::function_47BE80(object2, value2);
        const s32 pickBySeed = exe::WeightedIndex_PickBySeed(&vector3f.planeDebrisSpawner_10->field_D, game::exe::var::data::data_E1877C);
        result->field_50 = pickBySeed;
        s32 value5 = value - 1;
        if (pickBySeed >= 0) {
            if (pickBySeed <= value5) value5 = pickBySeed;
        }
        else {
            value5 = 0;
        }
        result->field_50 = value5;
        auto* global_E187602 = g_E18760.get();
        if (!global_E187602 || u32(value5) >= u32(g_E18764 - s32(addressOf(global_E187602)) >> 2)) {
            checked::checkIterator(false);
            global_E187602 = g_E18760.get();
        }
        const s32 value_F = vector3f.field_F;
        result->field_4.address = global_E187602[value5].address;
        result->field_0 = 0;
        result->field_4C = 1;
        const float x2 = value_F == 0 ? g_E18744 : g_E18748;
        const float uniformFloatRange = exe::Random_UniformFloatRange(0, 0, x2);
        auto* setRandomUnitDirection = exe::Vector3f_SetRandomUnitDirection(&vector3f);
        const float x3 = setRandomUnitDirection->x * uniformFloatRange;
        pointEffect.field_0 = setRandomUnitDirection->y * uniformFloatRange;
        pointEffect2.field_C = uniformFloatRange * setRandomUnitDirection->z;
        result->field_8 = x3;
        result->field_C = pointEffect.field_0;
        result->field_10 = pointEffect2.field_C;
        const float x4 = result->field_C * 0.1f;
        result->field_C = x4;
        const float x_8 = result->field_8;
        const float x5 = object->field_0 * x_8;
        pointEffect2.field_0 = object->field_4 * x_8;
        const float x6 = x_8 * object->field_8;
        pointEffect.field_0 = x4 * object->field_10;
        place.z = object->field_14 * x4;
        pointEffect2.field_10 = x4 * object->field_18;
        const float x_10 = result->field_10;
        const float x7 = object->field_20 * x_10;
        pointEffect2.field_C = object->field_24 * x_10;
        place.y = x_10 * object->field_28;
        const float x8 = x7 + pointEffect.field_0;
        pointEffect.field_0 = pointEffect2.field_C + place.z;
        pointEffect2.field_C = place.y + pointEffect2.field_10;
        pointEffect.field_0 += pointEffect2.field_0;
        const float x9 = pointEffect2.field_C + x6;
        result->field_8 = x8 + x5;
        result->field_C = pointEffect.field_0;
        result->field_10 = x9;
        result->field_8 += object->field_30;
        result->field_C = object->field_34 + result->field_C;
        result->field_10 = object->field_38 + result->field_10;
        const float uniformFloatRange2 = exe::Random_UniformFloatRange(0, -0x3FB6F025, 0x40490fdb);
        const float uniformFloatRange3 = exe::Random_UniformFloatRange(0, -0x3FB6F025, 0x40490fdb);
        vector3f.field_0 = exe::Random_UniformFloatRange(0, -0x3FB6F025, 0x40490fdb);
        result->field_20 = vector3f.field_0;
        result->field_24 = uniformFloatRange3;
        result->field_28 = uniformFloatRange2;
        auto* child_4 = result->field_4.get();
        result->field_44 = exe::Random_UniformFloatRange(0, child_4->field_28, child_4->field_2C);
        const float uniformFloatRange4 = exe::Random_UniformFloatRange(0, -1e+01f, 1e+01f);
        const float uniformFloatRange5 = exe::Random_UniformFloatRange(0, -1e+01f, 1e+01f);
        const float uniformFloatRange6 = exe::Random_UniformFloatRange(0, -1e+01f, 1e+01f);
        if (0.0f > uniformFloatRange4) {
            pointEffect2.field_0 = floatOf(0xFFFFFFFF);
        }
        else {
            pointEffect2.field_0 = 1e-45f;
            if (!(uniformFloatRange4 > 0.0f)) pointEffect2.field_0 = 0.0f;
        }
        if (0.0f > uniformFloatRange5) {
            place.x = floatOf(0xFFFFFFFF);
        }
        else {
            place.x = 1e-45f;
            if (!(uniformFloatRange5 > 0.0f)) place.x = 0.0f;
        }
        const s32 value6 = !(0.0f > uniformFloatRange6) ? uniformFloatRange6 > 0.0f : -1;
        auto* child_42 = result->field_4.get();
        const float uniformFloatRange7 = exe::Random_UniformFloatRange(0, child_42->field_48, child_42->field_4C);
        auto* child_43 = result->field_4.get();
        const float x10 = uniformFloatRange7 * float(s32(bitsOf(pointEffect2.field_0)));
        const float uniformFloatRange8 = exe::Random_UniformFloatRange(0, child_43->field_48, child_43->field_4C);
        auto* child_44 = result->field_4.get();
        const float x11 = uniformFloatRange8 * float(s32(bitsOf(place.x)));
        const float uniformFloatRange9 = exe::Random_UniformFloatRange(0, child_44->field_48, child_44->field_4C);
        result->field_34 = x10;
        vector3f.field_0 = uniformFloatRange9 * float(value6);
        result->field_2C = vector3f.field_0;
        result->field_30 = x11;
        auto* child_45 = result->field_4.get();
        const float uniformFloatRange10 = exe::Random_UniformFloatRange(0, child_45->field_50, child_45->field_54);
        auto* child_46 = result->field_4.get();
        const float uniformFloatRange11 = exe::Random_UniformFloatRange(0, child_46->field_50, child_46->field_54);
        auto* child_47 = result->field_4.get();
        vector3f.field_0 = exe::Random_UniformFloatRange(0, child_47->field_50, child_47->field_54);
        result->field_38 = vector3f.field_0;
        result->field_3C = uniformFloatRange11;
        result->field_40 = uniformFloatRange10;
        auto* child_48 = result->field_4.get();
        const float uniformFloatRange12 = exe::Random_UniformFloatRange(0, child_48->field_40, child_48->field_44);
        auto* child_49 = result->field_4.get();
        result->field_48 = uniformFloatRange12;
        const float uniformFloatRange13 = exe::Random_UniformFloatRange(0, child_49->field_30, child_49->field_34);
        auto* child_410 = result->field_4.get();
        pointEffect2.field_8 = uniformFloatRange13;
        pointEffect2.field_10 = exe::Random_UniformFloatRange(0, child_410->field_38, child_410->field_3C);
        const float uniformFloatRange14 = exe::Random_UniformFloatRange(0, -0x3FB6F025, 0x40490fdb);
        pointEffect2.field_0 = float(std::cos(double(uniformFloatRange14)));
        const float x_0 = pointEffect2.field_0;
        const float x12 = object->field_10 * x_0;
        pointEffect2.field_C = object->field_14 * x_0;
        place.y = x_0 * object->field_18;
        place.x = float(std::sin(double(uniformFloatRange14)));
        const float x13 = place.x;
        const float x14 = object->field_0 * x13;
        pointEffect.field_0 = object->field_4 * x13;
        place.z = x13 * object->field_8;
        const float x15 = pointEffect.field_0 + pointEffect2.field_C;
        pointEffect.field_0 = place.z + place.y;
        pointEffect2.field_0 = float(std::cos(double(pointEffect2.field_10)));
        const float x_02 = pointEffect2.field_0;
        pointEffect2.field_C = x_02 * object->field_20;
        place.z = object->field_24 * x_02;
        place.y = x_02 * object->field_28;
        const float x16 = float(std::sin(double(pointEffect2.field_10)));
        pointEffect.field_0 = x16 * pointEffect.field_0;
        pointEffect.field_0 += place.y;
        const float x_82 = pointEffect2.field_8;
        vector3f.field_0 = (x16 * (x14 + x12) + pointEffect2.field_C) * x_82;
        vector3f.field_4 = (x16 * x15 + place.z) * x_82;
        vector3f.field_8 = x_82 * pointEffect.field_0;
        pointEffect2.field_8 = surfaceProbe.field_0 + vector3f.field_0;
        const float x17 = surfaceProbe.field_4 + vector3f.field_4;
        const float x18 = surfaceProbe.field_8 + vector3f.field_8;
        result->field_14 = pointEffect2.field_8;
        result->field_18 = x17;
        result->field_1C = x18;
        self = vector3f.planeDebrisSpawner_10.get();
    }
    u32 value7 = 0u;
    s32 value8 = 0;
    Object_5 local2{};
    float x_20{};
    MissionEntity* missionEntity_0{};
    float x_24{};
    Object_17* child_411{};
    float x_83{};
    MissionEntity* missionEntity_02{};
    Object_17* child_412{};
    Ref<Object_18>* fromPosition{};
    float x_84{};
    Ref<Object_18>* fromPosition2{};
    float x19{};
    MissionEntity* result2{};
    Object_18* fromPosition3{};
    float x_2C{};
    s32 value_02{};
    s32 value_3C2{};
    float x_03{};
    float x20{};
    SurfaceProbe* surfaceProbe2{};
    Vector3* vector3{};
    SurfaceProbe* surfaceProbe3{};
    float x21{};
    u32 value_43{};
    float interpolateClamped{};
    float x22{};
    Object_17* child_413{};
    float x_85{};
    float x_86{};
    s32 value_03{};
    float x_04{};
    float x_28{};
    s32 value_19EC{};
    s32 value_19EC2{};
    float x_102{};
    float x23{};
    float x24{};
    SurfaceProbe* surfaceProbe_60{};
    SurfaceProbe* surfaceProbe_5C{};
    MissionEntity* missionEntity_03{};
    float x_40{};
    Object_14* object3{};
    float x_30{};
    for (;;) {
        value_43 = self->field_20.field_4;
        if (value_43 == 0u) break;
        const u32 value9 = (self->field_20.field_8 - s32(value_43)) / 84;
        value_43 = value9;
        if (value7 >= value_43) break;
        checked::checkIndex<84>(&self->field_20, value7);
        bool leave = false;
        do {
            object3 = pointer<Object_14>(s32(self->field_20.field_4) + value8);
            if (part<u8>(object3->field_8.field_44, 0) != 0) {
                pointEffect2.field_8 = object3->field_8.field_3C - x1;
                x_84 = pointEffect2.field_8;
                object3->field_8.field_3C = x_84;
                if (0.0f > x_84) {
                    missionEntity_02 = object3->missionEntity_0.get();
                    part<u8>(object3->field_8.field_44, 0) = 0;
                    if (missionEntity_02) {
                        callVirtual(missionEntity_02, 69, {0});
                        exe::MissionEntity_Kill(missionEntity_02, 2);
                    }
                    object3->missionEntity_0.address = 0;
                    self = vector3f.planeDebrisSpawner_10.get();
                    ++value7;
                    value8 += 84;
                    leave = true;
                    break;
                }
                vector3 = as<Vector3>(&object3->field_8.field_C);
                x22 = object3->field_4->field_58 * -9.81f;
                pointEffect2.field_7 = 1;
                pointEffect2.field_8 = x22 * x1;
                vector3->field_0 += 0.0f;
                vector3->field_4 = pointEffect2.field_8 + vector3->field_4;
                vector3->field_8 = 0.0f + vector3->field_8;
                x_40 = object3->field_8.field_40;
                if (x_40 > 0.0f) {
                    pointEffect2.field_8 = exe::Vector3_LengthFloatThreshold(vector3);
                    x_83 = pointEffect2.field_8;
                    pointEffect2.field_8 = (x_83 - x_40 * x1) / x_83;
                    x_85 = pointEffect2.field_8;
                    vector3->field_0 = x_85 * vector3->field_0;
                    vector3->field_4 = x_85 * vector3->field_4;
                    vector3->field_8 = x_85 * vector3->field_8;
                }
                do {
                    pointEffect2.field_8 = vector3->field_0 * x1;
                    pointEffect2.field_10 = vector3->field_4 * x1;
                    surfaceProbe2 = &object3->field_8;
                    vector3f.field_0 = x1 * vector3->field_8;
                    surfaceProbe2->field_0 = pointEffect2.field_8 + surfaceProbe2->field_0;
                    surfaceProbe2->field_4 = pointEffect2.field_10 + surfaceProbe2->field_4;
                    surfaceProbe2->field_8 = vector3f.field_0 + surfaceProbe2->field_8;
                    pointEffect2.field_10 = exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, surfaceProbe2->field_0, object3->field_8.field_8);
                    place.x = -1e+02f;
                    exe::World_GroundHeightAt(g_E188A8->world_19CC, surfaceProbe2, &place);
                    vector3f.field_0 = object3->field_8.field_4;
                    x_04 = vector3f.field_0;
                    x_102 = pointEffect2.field_10;
                    x24 = place.x;
                    if (x_102 > x_04 || x24 > x_04) {
                        if (object3->field_4->surfaceProbe_5C && x_102 >= x24 && !exe::SurfaceProbe_Kind6AboveWater(surfaceProbe2)) {
                            x_03 = surfaceProbe2->field_0;
                            child_413 = object3->field_4.get();
                            local2.field_C = 0;
                            surfaceProbe.field_0 = x_03;
                            x_86 = surfaceProbe2->field_8;
                            local2.field_8 = 0;
                            surfaceProbe.field_8 = x_86;
                            local2.surfaceProbe_4.address = addressOf(&surfaceProbe);
                            local2.surfaceProbe_0.address = addressOf(&surfaceProbe);
                            surfaceProbe.field_4 = pointEffect2.field_10;
                            value_19EC2 = g_E188A8->field_19EC;
                            local2.surfaceProbe_0.address = 0;
                            surfaceProbe_5C = child_413->surfaceProbe_5C.get();
                            if (surfaceProbe_5C) {
                                local2.surfaceProbe_0.address = addressOf(surfaceProbe_5C);
                                hold(surfaceProbe_5C);
                            }
                            fromPosition = exe::PointEffect_CreateFromPosition(&pointEffect2, value_19EC2, local2.surfaceProbe_0, local2.surfaceProbe_4, local2.field_8, local2.field_C);
                            fromPosition3 = (*fromPosition).get();
                            value_02 = bitsOf(pointEffect2.field_0);
                            if (value_02 != 0) {
                                letGo(pointer<void>(value_02));
                                pointEffect2.field_0 = 0.0f;
                            }
                            if (fromPosition3) {
                                fromPosition3->field_9 = 1;
                                object3->field_8.field_3C = 0.0f;
                                break;
                            }
                        }
                        object3->field_8.field_3C = 0.0f;
                    }
                } while (false);
                x_30 = object3->field_8.field_30;
                x_24 = object3->field_8.field_24;
                place.y = x_24;
                x19 = x_30 * x1;
                x23 = !(x_24 > 0.0f) ? x19 + place.y : place.y - x19;
                x_28 = object3->field_8.field_28;
                object3->field_8.field_24 = x23;
                place.z = x_28;
                if (x_28 > 0.0f) {
                    x20 = place.z - object3->field_8.field_34 * x1;
                }
                else {
                    x20 = object3->field_8.field_34 * x1 + place.z;
                }
                x_2C = object3->field_8.field_2C;
                object3->field_8.field_28 = x20;
                pointEffect2.field_C = x_2C;
                if (x_2C > 0.0f) {
                    x21 = pointEffect2.field_C - object3->field_8.field_38 * x1;
                }
                else {
                    x21 = object3->field_8.field_38 * x1 + pointEffect2.field_C;
                }
                object3->field_8.field_2C = x21;
                vector3f.field_0 = object3->field_8.field_24 * x1;
                pointEffect2.field_8 = object3->field_8.field_28 * x1;
                object3->field_8.field_18 = vector3f.field_0 + object3->field_8.field_18;
                object3->field_8.field_1C = pointEffect2.field_8 + object3->field_8.field_1C;
                object3->field_8.field_20 = x1 * object3->field_8.field_2C + object3->field_8.field_20;
                missionEntity_0 = object3->missionEntity_0.get();
                if (!missionEntity_0) {
                    child_411 = object3->field_4.get();
                    if (!child_411) {
                        result2 = nullptr;
                    }
                    else {
                        result2 = callVirtual<MissionEntity*>(child_411, 2);
                    }
                    object3->missionEntity_0.address = addressOf(result2);
                    surfaceProbe.field_C = 1.0f;
                    surfaceProbe.field_10 = 0.0f;
                    surfaceProbe.field_14 = 0.0f;
                    surfaceProbe.field_18 = 0.0f;
                    surfaceProbe.field_1C = 0.0f;
                    surfaceProbe.field_20 = 1.0f;
                    surfaceProbe.field_24 = 0.0f;
                    surfaceProbe.field_28 = 0.0f;
                    surfaceProbe.field_2C = 0.0f;
                    surfaceProbe.field_30 = 0.0f;
                    surfaceProbe.field_34 = 1.0f;
                    surfaceProbe.field_38 = 0.0f;
                    surfaceProbe.field_3C = 0.0f;
                    surfaceProbe.field_40 = 0.0f;
                    surfaceProbe.field_44 = 0.0f;
                    surfaceProbe.field_48 = 1.0f;
                    callVirtual(result2, 38, {0, g_E188A8->world_19CC, &surfaceProbe.field_C});
                    callVirtual(object3->missionEntity_0.get(), 69, {vector3f.planeDebrisSpawner_10});
                    callVirtual(object3->missionEntity_0.get(), 40);
                    child_412 = object3->field_4.get();
                    surfaceProbe3 = pointer<SurfaceProbe>(child_412->surfaceProbe_60 ? -1 : 0);
                    if (addressOf(surfaceProbe3) & 0xE17BF8u) {
                        value_19EC = g_E188A8->field_19EC;
                        local2.field_C = 0;
                        local2.field_8 = 0;
                        local2.surfaceProbe_4.address = addressOf(surfaceProbe2);
                        local2.surfaceProbe_0.address = addressOf(surfaceProbe3);
                        local2.surfaceProbe_0.address = 0;
                        surfaceProbe_60 = child_412->surfaceProbe_60.get();
                        if (surfaceProbe_60) {
                            local2.surfaceProbe_0.address = addressOf(surfaceProbe_60);
                            hold(surfaceProbe_60);
                        }
                        fromPosition2 = exe::PointEffect_CreateFromPosition(&pointEffect, value_19EC, local2.surfaceProbe_0, local2.surfaceProbe_4, local2.field_8, local2.field_C);
                        exe::RetainedReference_Assign(&object3->missionEntity_0->field_188, fromPosition2);
                        value_03 = bitsOf(pointEffect.field_0);
                        if (value_03 != 0) {
                            letGo(pointer<void>(value_03));
                            pointEffect.field_0 = 0.0f;
                        }
                    }
                    missionEntity_0 = object3->missionEntity_0.get();
                    if (!missionEntity_0) break;
                }
                if (missionEntity_0->field_188.pointEffect_0) {
                    exe::PointEffect_SetWorldPoint(missionEntity_0->field_188.pointEffect_0, surfaceProbe2);
                }
                surfaceProbe.field_10 = 0.0f;
                surfaceProbe.field_14 = 0.0f;
                surfaceProbe.field_18 = 0.0f;
                surfaceProbe.field_1C = 0.0f;
                surfaceProbe.field_24 = 0.0f;
                surfaceProbe.field_28 = 0.0f;
                surfaceProbe.field_2C = 0.0f;
                surfaceProbe.field_30 = 0.0f;
                surfaceProbe.field_38 = 0.0f;
                surfaceProbe.field_3C = surfaceProbe2->field_0;
                surfaceProbe.field_40 = surfaceProbe2->field_4;
                missionEntity_03 = object3->missionEntity_0.get();
                surfaceProbe.field_44 = surfaceProbe2->field_8;
                surfaceProbe.field_4C = object3->field_8.field_18;
                surfaceProbe.field_50 = object3->field_8.field_1C;
                x_20 = object3->field_8.field_20;
                surfaceProbe.field_C = 1.0f;
                surfaceProbe.field_20 = 1.0f;
                surfaceProbe.field_34 = 1.0f;
                surfaceProbe.field_48 = 1.0f;
                surfaceProbe.field_54 = x_20;
                exe::Matrix_Copy4x4X87(&missionEntity_03->field_74, exe::Matrix_Multiply4x4(exe::Matrix_BuildFromEulerYXZ(&surfaceProbe.field_98, &surfaceProbe.field_4C), &surfaceProbe.field_58, &surfaceProbe.field_C));
                value_3C2 = bitsOf(object3->field_8.field_3C);
                local.field_40 = bitsOf(0.0f);
                interpolateClamped = exe::Math_InterpolateClamped(local.field_40, 0, 2.0f, 1.0f, value_3C2);
                object3->missionEntity_0->field_18C = interpolateClamped;
                callVirtual(object3->missionEntity_0.get(), 54);
            }
        } while (false);
        if (leave) continue;
        self = vector3f.planeDebrisSpawner_10.get();
        ++value7;
        value8 += 84;
    }
    const s32 value_7 = pointEffect2.field_7;
    self->field_48 = 0;
    if (value_7 != 0) return value_43;
    const u32 result3 = callVirtual<u32>(self, 0, {1});
    return result3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::PlaneDebris_Tick), "lanec_effects", "PlaneDebris_Tick", GAME_MEMBER(PlaneDebris_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
