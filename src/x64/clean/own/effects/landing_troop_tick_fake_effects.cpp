// by hand: fix_scene, 15.12.2026; the judge: proven
#include "landing_troop_tick_fake_effects_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_landing_troop_tick_fake_effects {
namespace {
// 48A6D0
// to polish: long
void LandingTroop_TickFakeEffects(LandingTroop* self, float x1) {
    PointEffect pointEffect{};
    pointEffect.landingTroop_24.address = addressOf(self);
    pointEffect.field_1C = 0;
    s32 value_1C = 0;
    Object_3 local{};
    struct { Object_5 part; u8 rest[8]; } local2_{};
    Object_5& local2 = local2_.part;
    u32 local3[16]{};
    u32 local4[16]{};
    Ref<Vec3>* p{};
    Matrix* multiply4x4{};
    float uniformFloatRange{};
    Soldier* soldier_C{};
    s32 value{};
    float x_28{};
    float x{};
    Object_10* child_02{};
    Object_11* child_8{};
    float uniformFloatRange2{};
    s32 value_C{};
    float uniformFloatRange3{};
    Object_12* object2{};
    Soldier* soldier_C2{};
    s32 value2{};
    Object_11* child_82{};
    Ref<Vec3>* p2{};
    Object_15* child_1ED4{};
    s32 value_4{};
    EntityPose* entityPose_3C{};
    s32 value_8{};
    Object_12* object3{};
    u32 value3{};
    s32 value4{};
    LandingTroop* landingTroop_24{};
    EntityPose* entityPose_3C2{};
    float x2{};
    float x3{};
    float x_C{};
    EntityPose* entityPose_3C3{};
    Object_19* object4{};
    float x_4{};
    s32 value5{};
    s32 i{};
    float x4{};
    EntityPose* entityPose_3C4{};
    Soldier* soldier_0{};
    float x_14{};
    float x5{};
    Object_8* child_4{};
    float x6{};
    Vec3* p22{};
    float uniformFloatRange4{};
    s32 value6{};
    s32 value7{};
    Object_20* singleton{};
    Matrix* multiply4x42{};
    for (;;) {
        auto* object = as<Object_2>(advance(pointEffect.landingTroop_24.get(), (value_1C * 3 + 45) * 4));
        auto* child_0 = object->field_4->field_0.get();
        for (;;) {
            child_4 = object->field_4.get();
            if (child_0 == child_4) break;
            child_0->field_3C -= x1;
            if (0.0f > child_0->field_3C && child_0->field_8->field_C != 0 && child_0->field_34 != 0) {
                value4 = 0;
                x3 = 0.0f;
                while (value4 < child_0->field_8->field_C) {
                    value5 = value4 + 1;
                    x3 = at<float>(pointer<u8>(at<s32>(child_0->field_8->field_8, value4 * 4)), 16) + x3;
                    value4 = value5;
                }
                local.field_10 = bitsOf(x3);
                local.field_C = bitsOf(0.0f);
                uniformFloatRange2 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                i = 0;
                value2 = 0;
                for (; i < child_0->field_8->field_C; ++i) {
                    uniformFloatRange2 = uniformFloatRange2 - at<float>(pointer<u8>(at<s32>(child_0->field_8->field_8, i * 4)), 16);
                    if (!(uniformFloatRange2 > 0.0f)) break;
                    ++value2;
                }
                value6 = value2 * 4;
                p = as<Ref<Vec3>>(&child_0->field_8->field_8->items_0[value6]);
                pointEffect.field_8 = value6;
                p2 = as<Ref<Vec3>>(&child_0->field_8->field_8->items_0[pointEffect.field_8]);
                p22 = (*p2).get();
                local.field_10 = bitsOf((*p)->y);
                local.field_C = bitsOf(p22->z);
                child_0->field_3C = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                soldier_C2 = child_0->soldier_C.get();
                if (soldier_C2->field_C8 == 0) {
                    entityPose_3C = soldier_C2->entityPose_3C.get();
                    if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C);
                    entityPose_3C3 = soldier_C2->entityPose_3C.get();
                    if (!entityPose_3C3) {
                        multiply4x42 = &soldier_C2->field_74;
                    }
                    else {
                        multiply4x42 = exe::Matrix_Multiply4x4(&soldier_C2->field_74, local4, &entityPose_3C3->world);
                    }
                    soldier_C2->field_CC = multiply4x42->row;
                    soldier_C2->field_D0 = multiply4x42->field_4;
                    soldier_C2->field_D4 = multiply4x42->field_8;
                    soldier_C2->field_D8 = multiply4x42->w0;
                    soldier_C2->field_DC = multiply4x42->up;
                    soldier_C2->field_E0 = multiply4x42->field_14;
                    soldier_C2->field_E4 = multiply4x42->field_18;
                    soldier_C2->field_E8 = multiply4x42->w1;
                    soldier_C2->field_EC = multiply4x42->forward;
                    soldier_C2->field_F0 = multiply4x42->field_24;
                    soldier_C2->field_F4 = multiply4x42->field_28;
                    soldier_C2->field_F8 = multiply4x42->w2;
                    soldier_C2->field_FC = multiply4x42->place;
                    soldier_C2->field_100 = multiply4x42->field_34;
                    soldier_C2->field_104 = multiply4x42->field_38;
                    soldier_C2->field_108 = multiply4x42->one;
                    soldier_C2->field_C8 = 1;
                    soldier_C2->field_10C = 0;
                }
                pointEffect.field_2C = soldier_C2->field_FC;
                pointEffect.field_30 = soldier_C2->field_100;
                child_1ED4 = g_E188A8->field_1ED4.get();
                pointEffect.field_34 = soldier_C2->field_104;
                if (child_1ED4) {
                    if (child_1ED4->field_C8 == 0) {
                        entityPose_3C2 = child_1ED4->entityPose_3C.get();
                        if (entityPose_3C2) exe::EntityPose_RefreshWorld(entityPose_3C2);
                        entityPose_3C4 = child_1ED4->entityPose_3C.get();
                        if (!entityPose_3C4) {
                            multiply4x4 = &child_1ED4->field_74;
                        }
                        else {
                            multiply4x4 = exe::Matrix_Multiply4x4(&child_1ED4->field_74, local3, &entityPose_3C4->world);
                        }
                        child_1ED4->field_CC = multiply4x4->row;
                        child_1ED4->field_D0 = multiply4x4->field_4;
                        child_1ED4->field_D4 = multiply4x4->field_8;
                        child_1ED4->field_D8 = multiply4x4->w0;
                        child_1ED4->field_DC = multiply4x4->up;
                        child_1ED4->field_E0 = multiply4x4->field_14;
                        child_1ED4->field_E4 = multiply4x4->field_18;
                        child_1ED4->field_E8 = multiply4x4->w1;
                        child_1ED4->field_EC = multiply4x4->forward;
                        child_1ED4->field_F0 = multiply4x4->field_24;
                        child_1ED4->field_F4 = multiply4x4->field_28;
                        child_1ED4->field_F8 = multiply4x4->w2;
                        child_1ED4->field_FC = multiply4x4->place;
                        child_1ED4->field_100 = multiply4x4->field_34;
                        child_1ED4->field_104 = multiply4x4->field_38;
                        child_1ED4->field_108 = multiply4x4->one;
                        child_1ED4->field_C8 = 1;
                        child_1ED4->field_10C = 0;
                    }
                    pointEffect.field_4 = pointEffect.field_2C - child_1ED4->field_FC;
                    pointEffect.field_C = pointEffect.field_30 - child_1ED4->field_100;
                    x_C = pointEffect.field_C;
                    x_4 = pointEffect.field_4;
                    x4 = pointEffect.field_34 - child_1ED4->field_104;
                    x = x_C * x_C + x_4 * x_4 + x4 * x4;
                    if (x > 1e-10) {
                        pointEffect.field_18 = std::sqrt(x);
                    }
                    else {
                        pointEffect.field_18 = 0.0f;
                    }
                    pointEffect.field_14 = float(std::sin(double(exe::Camera_GetFovAspectProduct(g_E188A8->camera_19FC))));
                    x_14 = pointEffect.field_14;
                    singleton = exe::SoldierGlobals_GetSingleton(0);
                    if (singleton->field_8 > pointEffect.field_18 * x_14) {
                        local2.field_0 = 1.0f;
                        local2.field_4 = 0.0f;
                        local2.field_8 = 0.0f;
                        local2.field_C = 0.0f;
                        local2.field_10 = 0.0f;
                        local2.field_14 = 1.0f;
                        local2.field_18 = 0.0f;
                        local2.field_1C = 0.0f;
                        local2.field_20 = 0.0f;
                        local2.field_24 = 0.0f;
                        local2.field_28 = 1.0f;
                        local2.field_2C = 0.0f;
                        local2.field_30 = 0.0f;
                        local2.field_34 = 0.0f;
                        local2.field_38 = 0.0f;
                        local2.field_3C = 1.0f;
                        value_8 = pointEffect.field_8;
                        x2 = at<float>(pointer<u8>(at<s32>(child_0->field_8->field_8, value_8)), 12);
                        pointEffect.field_10 = x2;
                        local.field_10 = bitsOf(pointEffect.field_10);
                        pointEffect.field_20 = -0.0f - x2;
                        local.field_C = bitsOf(pointEffect.field_20);
                        uniformFloatRange = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                        pointEffect.field_4 = local2.field_20 * uniformFloatRange;
                        pointEffect.field_8 = bitsOf(local2.field_24 * uniformFloatRange);
                        pointEffect.field_28 = uniformFloatRange * local2.field_28;
                        local.field_10 = bitsOf(pointEffect.field_10);
                        local.field_C = bitsOf(pointEffect.field_20);
                        uniformFloatRange4 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                        local.field_10 = 0;
                        local.field_C = 0;
                        local.field_8 = 1;
                        local.field_4.address = addressOf(&local2);
                        pointEffect.field_C = local2.field_4 * uniformFloatRange4;
                        x6 = local2.field_0 * uniformFloatRange4 + pointEffect.field_4;
                        pointEffect.field_4 = pointEffect.field_C + floatOf(pointEffect.field_8);
                        local2.field_30 += x6;
                        local2.field_34 += pointEffect.field_4;
                        local2.field_38 = local2.field_38 + pointEffect.field_28 + uniformFloatRange4 * local2.field_8;
                        soldier_C = child_0->soldier_C.get();
                        value_C = soldier_C->model->field_160->field_C;
                        object4 = pointer<Object_19>(at<s32>(child_0->field_8->field_8, value_8));
                        local.soldier_0.address = addressOf(soldier_C);
                        local.soldier_0.address = 0;
                        soldier_0 = object4->soldier_0.get();
                        if (soldier_0) {
                            local.soldier_0.address = addressOf(soldier_0);
                            hold(soldier_0);
                        }
                        exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_C, local.soldier_0, local.field_4, local.field_8, local.field_C, local.field_10);
                        child_02 = pointEffect.field_0.get();
                        if (child_02) {
                            child_02->field_9 = 1;
                            child_02 = pointEffect.field_0.get();
                        }
                        if (8.0f > pointEffect.field_10) {
                            x_28 = child_0->field_18->field_28;
                            local.field_10 = bitsOf(1.0f);
                            local.field_C = bitsOf(0.0f);
                            uniformFloatRange3 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                            landingTroop_24 = pointEffect.landingTroop_24.get();
                            x5 = x1 / x_28 * landingTroop_24->field_24 * landingTroop_24->field_40;
                            if (x5 > uniformFloatRange3) {
                                child_0->field_34 = 3;
                                child_0->field_38 = 2e+01f;
                                child_82 = child_0->field_8.get();
                                value_4 = child_82->field_5C.field_4;
                                object3 = &child_82->field_5C;
                                value3 = value_4 == 0 ? 0u : u32(object3->field_8 - value_4 >> 3);
                                value = exe::RandomThreads_NextU32(0) % value3;
                                child_8 = child_0->field_8.get();
                                object2 = &child_8->field_5C;
                                value7 = object2->field_4 + value * 8;
                                exe::Soldier_StartAnimation(child_0->soldier_C, value7, 0, 0);
                            }
                            child_02 = pointEffect.field_0.get();
                        }
                        if (child_02) {
                            letGo(child_02);
                            pointEffect.field_0.address = 0;
                        }
                    }
                }
            }
            child_0 = child_0->field_0.get();
            value_1C = pointEffect.field_1C;
        }
        ++value_1C;
        pointEffect.field_1C = value_1C;
        if (value_1C >= 3) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_LandingTroop_TickFakeEffects), "effects_landing_troop_tick_fake_effects", "LandingTroop_TickFakeEffects", GAME_MEMBER(LandingTroop_TickFakeEffects)},
};
extern "C" const x32::Fn k3a_0048A6D0 = GAME_MEMBER(LandingTroop_TickFakeEffects); extern "C" void k3_0048A6D0(x32::Cpu& c) { k3a_0048A6D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
