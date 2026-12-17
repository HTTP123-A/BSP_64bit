// xships48b120f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships48b120f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships48b120f {
namespace {
// 48B120
// to polish: block left with break, long
void LandingTroop_TickMembers(LandingTroop* self, float x1) {
    const u32 value = self->field_BC == 0 && self->field_D4 == 0 ? 0x1000000u : 0u;
    Object_3 local{};
    local.field_C = 0;
    s32 value2 = 0;
    struct { Matrix part; u8 rest[8]; } matrix_{};
    Matrix& matrix = matrix_.part;
    SceneNode* sceneNode_C{};
    Object_12* object{};
    s32 value3{};
    Object_13* child_8{};
    Object_13* child_82{};
    u32 value4{};
    Object_13* child_83{};
    SceneNode* sceneNode_C2{};
    s32 value_4{};
    s32 value_42{};
    s32 value_43{};
    Object_14* object2{};
    Object_15* object3{};
    PointEffect* pointEffect_180{};
    s32 value_44{};
    Object_12* object5{};
    float x{};
    Object_9* object6{};
    bool leave{};
    s32 value5{};
    float uniformFloatRange{};
    Object_2* child_84{};
    Soldier* soldier_C{};
    Object_7* child_4{};
    SceneNode* sceneNode_C3{};
    Object_13* child_85{};
    SceneNode* sceneNode_48{};
    u32 value6{};
    s32 value7{};
    s32 value8{};
    Object_14* object7{};
    SceneNode* sceneNode_C4{};
    u32 value9{};
    s32 value10{};
    SceneNode* sceneNode_C5{};
    Object_13* child_86{};
    Landscape* landscape_54{};
    Vec3* forwardLocalNormal{};
    s32 value11{};
    Object_13* child_87{};
    Object_15* object8{};
    u32 value12{};
    s32 value_45{};
    Object_6* result{};
    Object_16* object4{};
    float uniformFloatRange2{};
    SceneNode* sceneNode_C6{};
    s32 value13{};
    s32 value14{};
    Object_14* object9{};
    float uniformFloatRange3{};
    SceneNode* sceneNode_C7{};
    float forwardLocalHeight{};
    Object_13* child_88{};
    s32 value_34{};
    Object_13* child_89{};
    Object_13* child_810{};
    float uniformFloatRange4{};
    bool leave2{};
    Object_6* result2{};
    Object_14* object10{};
    for (;;) {
        auto* child_0 = as<Object_2>(advance(self, (value2 * 3 + 45) * 4));
        auto* child_02 = child_0->field_4->field_0.get();
        local.field_8.address = addressOf(child_0);
        do {
            local.field_0.address = addressOf(child_0);
            leave2 = false;
            leave = false;
            for (;;) {
                child_84 = local.field_8.get();
                child_4 = child_84->field_4.get();
                local.field_4.address = addressOf(child_02);
                if (child_02 == child_4) {
                    leave2 = true;
                    break;
                }
                do {
                    child_02->field_38 -= x1;
                    if (child_02->field_34 != 0 && child_02->field_34 != 6 && child_02->field_34 != 3 && self->field_DC == 0 && child_02->field_8->field_39 == 0) {
                        if (0.2 >= child_02->field_40) {
                            uniformFloatRange4 = exe::Random_UniformFloatRange(0, 3.0f, 15.0f);
                        }
                        else {
                            if (1.0f > child_02->field_40) {
                                child_02->field_34 = 3;
                                child_02->field_38 = exe::Random_UniformFloatRange(0, 8.0f, 14.0f);
                                if (child_02->field_8->field_38 == 0) break;
                                child_82 = child_02->field_8.get();
                                value_4 = child_82->field_5C.field_4;
                                object3 = &child_82->field_5C;
                                value12 = value_4 != 0 ? u32(object3->field_8 - value_4 >> 3) : 0u;
                                value13 = exe::RandomThreads_NextU32(0) % value12;
                                child_88 = child_02->field_8.get();
                                object8 = &child_88->field_5C;
                                value7 = object8->field_4 + value13 * 8;
                                exe::Soldier_StartAnimation(child_02->soldier_C, value7, 0, 0);
                                break;
                            }
                            uniformFloatRange4 = child_02->field_40 - x1;
                        }
                        child_02->field_40 = uniformFloatRange4;
                    }
                } while (false);
                if (1.0f > child_02->field_44 && child_02->field_44 > 0.0f) {
                    child_02->field_44 -= x1 / 3.0f;
                    if (child_02->field_44 > 0.0f) {
                        sceneNode_C4 = child_02->soldier_C->model->field_160->sceneNode_C.get();
                        exe::SceneNode_SetVisibilityFactor(sceneNode_C4, child_02->field_44, 1);
                    }
                    else {
                        sceneNode_C5 = child_02->soldier_C->model->field_160->sceneNode_C.get();
                        exe::SceneNode_SetVisibilityFactor(sceneNode_C5, 0, 1);
                        child_02->field_34 = 6;
                        child_02->field_38 = -1.0f;
                    }
                }
                value_34 = child_02->field_34;
                switch (value_34) {
                case 0: {
                    if (child_02->field_40 > 0.0f) {
                        child_02->field_14 = 0.0f;
                        child_02->field_40 -= x1;
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    if (!(0.0f > child_02->field_40)) {
                        x = self->field_24 * x1 + child_02->field_14;
                        child_02->field_14 = x;
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    child_02->field_34 = 1;
                    child_02->field_40 = 0.0f;
                    if (child_02->field_8->field_38 == 0) {
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    child_8 = child_02->field_8.get();
                    value_42 = child_8->field_3C.field_4;
                    object2 = &child_8->field_3C;
                    value9 = value_42 != 0 ? u32(object2->field_8 - value_42 >> 3) : 0u;
                    value14 = exe::RandomThreads_NextU32(0) % value9;
                    child_89 = child_02->field_8.get();
                    object10 = &child_89->field_3C;
                    value8 = object10->field_4 + value14 * 8;
                    exe::Soldier_StartAnimation(child_02->soldier_C, value8, 1, 0);
                    child_02 = child_02->field_0.get();
                    continue;
                }
                case 1: {
                    child_02->field_14 = self->field_24 * x1 + child_02->field_14;
                    if (!(child_02->field_14 > child_02->cameraPath_18->field_1C)) {
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    child_02->field_34 = 4;
                    matrix.field_48 = child_02->cameraPath_18->field_1C;
                    x = matrix.field_48 - 0.01f;
                    child_02->field_14 = x;
                    child_02 = child_02->field_0.get();
                    continue;
                }
                case 2: {
                    if (!callVirtual<bool>(child_02->soldier_C.get(), 23 /* IsKindOf */, {58})) {
                        uniformFloatRange2 = exe::Random_UniformFloatRange(0, 0, 1.0f);
                        if (!(uniformFloatRange2 >= child_02->field_8->field_18 * x1)) exe::SoldierEntity_SpawnMuzzleEffect(child_02->soldier_C, 0);
                    }
                    if (!(0.0f >= child_02->field_38)) {
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    child_02->field_38 = exe::Random_UniformFloatRange(0, self->field_30, self->field_34);
                    pointEffect_180 = child_02->soldier_C->pointEffect_180.get();
                    if (pointEffect_180) {
                        exe::PointEffect_StopChildren(pointEffect_180);
                        pointEffect_180->field_9 = 1;
                    }
                    matrix.field_44 = child_02->cameraPath_18->field_1C;
                    if (!(5.0f > std::fabs(matrix.field_44 - child_02->field_14))) {
                        child_87 = child_02->field_8.get();
                        value_45 = child_87->field_3C.field_4;
                        object9 = &child_87->field_3C;
                        value4 = value_45 != 0 ? u32(object9->field_8 - value_45 >> 3) : 0u;
                        value5 = exe::RandomThreads_NextU32(0) % value4;
                        child_85 = child_02->field_8.get();
                        object7 = &child_85->field_3C;
                        value3 = object7->field_4 + value5 * 8;
                        exe::Soldier_StartAnimation(child_02->soldier_C, value3, 1, 0);
                        child_02->field_34 = 1;
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    child_86 = child_02->field_8.get();
                    object4 = &child_86->field_6C;
                    value_44 = object4->field_4;
                    exe::Soldier_StartAnimation(child_02->soldier_C, value_44, 1, 0);
                    break;
                }
                case 3: {
                    if (6.0f > child_02->field_38 && child_02->field_38 > 1.0f) {
                        sceneNode_C7 = child_02->soldier_C->model->field_160->sceneNode_C.get();
                        exe::SceneNode_SetVisibilityFactor(sceneNode_C7, (child_02->field_38 - 1.0f) / 6.0f, 1);
                        child_02->soldier_C->field_184 = 1;
                    }
                    else if (1.0f > child_02->field_38) {
                        sceneNode_C2 = child_02->soldier_C->model->field_160->sceneNode_C.get();
                        exe::SceneNode_SetVisibilityFactor(sceneNode_C2, 0, 0);
                    }
                    if (!(0.0f >= child_02->field_38)) {
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    if (child_02->field_8->field_39 == 0) {
                        callVirtual(child_02->soldier_C.get(), 69, {0});
                        exe::MissionEntity_Kill(child_02->soldier_C, 2);
                        result = exe::function_484F10(local.field_8, &matrix.field_54, child_0, child_02);
                        child_0 = result->field_0.get();
                        child_02 = result->field_4.get();
                        leave = true;
                        break;
                    }
                    child_02->field_34 = 0;
                    child_02->field_14 = 0.0f;
                    child_02->field_40 = exe::Random_UniformFloatRange(0, 0, child_02->field_8->field_28);
                    sceneNode_C = child_02->soldier_C->model->field_160->sceneNode_C.get();
                    exe::SceneNode_SetVisibilityFactor(sceneNode_C, 1.0f, 0);
                    child_02->soldier_C->field_184 = 0;
                    child_02 = child_02->field_0.get();
                    continue;
                }
                case 4: {
                    matrix.row = 1.0f;
                    matrix.field_4 = 0.0f;
                    matrix.field_8 = 0.0f;
                    matrix.w0 = 0.0f;
                    matrix.up = 0.0f;
                    matrix.field_14 = 1.0f;
                    matrix.field_18 = 0.0f;
                    matrix.w1 = 0.0f;
                    matrix.forward = 0.0f;
                    matrix.field_24 = 0.0f;
                    matrix.field_28 = 1.0f;
                    matrix.w2 = 0.0f;
                    matrix.place = 0.0f;
                    matrix.field_34 = 0.0f;
                    matrix.field_38 = 0.0f;
                    matrix.one = 1.0f;
                    matrix.field_40 = child_02->cameraPath_18->field_1C;
                    exe::CameraPath_SampleWorld(child_02->cameraPath_18, matrix.field_40 - 0.01f, &matrix.place, &matrix.forward, 1);
                    matrix.up = g_F8758C;
                    matrix.field_14 = g_F87590;
                    matrix.field_18 = g_F87594;
                    exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
                    landscape_54 = self->landscape_54.get();
                    forwardLocalHeight = exe::Landscape_ForwardLocalHeight(landscape_54, matrix.place, matrix.field_38);
                    matrix.field_34 = forwardLocalHeight - landscape_54->spatialShapes;
                    if (child_02->field_8->field_38 == 0) {
                        forwardLocalNormal = exe::Landscape_ForwardLocalNormal(self->landscape_54, &matrix.field_5C, matrix.place, matrix.field_38);
                        matrix.up = forwardLocalNormal->x;
                        matrix.field_14 = forwardLocalNormal->y;
                        matrix.field_18 = forwardLocalNormal->z;
                        exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
                    }
                    object6 = &child_02->soldier_C->field_74;
                    object6->field_0 = matrix.row;
                    object6->field_4 = matrix.field_4;
                    object6->field_8 = matrix.field_8;
                    object6->field_C = matrix.w0;
                    object6->field_10 = matrix.up;
                    object6->field_14 = matrix.field_14;
                    object6->field_18 = matrix.field_18;
                    object6->field_1C = matrix.w1;
                    object6->field_20 = matrix.forward;
                    object6->field_24 = matrix.field_24;
                    object6->field_28 = matrix.field_28;
                    object6->field_2C = matrix.w2;
                    object6->field_30 = matrix.place;
                    object6->field_34 = matrix.field_34;
                    object6->field_38 = matrix.field_38;
                    object6->field_3C = matrix.one;
                    soldier_C = child_02->soldier_C.get();
                    sceneNode_48 = soldier_C->sceneNode_48.get();
                    soldier_C->field_C8 = 0;
                    soldier_C->field_10C = 0;
                    while (sceneNode_48) {
                        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
                        sceneNode_48 = sceneNode_48->sceneNode_44.get();
                    }
                    break;
                }
                case 5: {
                    if (child_02->field_8->field_38 == 0) {
                        uniformFloatRange3 = exe::Random_UniformFloatRange(0, 0, 1.0f);
                        if (uniformFloatRange3 >= child_02->field_8->field_18 * x1) {
                            child_02 = child_02->field_0.get();
                            continue;
                        }
                        exe::SoldierEntity_SpawnMuzzleEffect(child_02->soldier_C, 0);
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    if (local.field_C == 1 && value >> 24 != 0u && self->field_DC == 0 && self->field_E0 && !callVirtual<bool>(self->field_E0.get(), 132)) {
                        exe::function_428260(&local)->field_2C = 6;
                        uniformFloatRange = exe::Random_UniformFloatRange(0, 1e+01f, 2e+01f);
                        exe::function_428260(&local)->field_30 = uniformFloatRange;
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    if (!(0.0f >= child_02->field_38) || !(self->field_3C > 0.0f)) {
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    child_02->field_34 = 2;
                    child_02->field_38 = exe::Random_UniformFloatRange(0, self->field_38, self->field_3C);
                    child_83 = child_02->field_8.get();
                    value_43 = child_83->field_4C.field_4;
                    object5 = &child_83->field_4C;
                    value6 = value_43 != 0 ? u32(object5->field_8 - value_43 >> 3) : 0u;
                    value11 = exe::RandomThreads_NextU32(0) % value6;
                    child_810 = child_02->field_8.get();
                    object = &child_810->field_4C;
                    value10 = object->field_4 + value11 * 8;
                    exe::Soldier_StartAnimation(child_02->soldier_C, value10, 1, 0);
                    exe::SoldierEntity_SpawnMuzzleEffect(child_02->soldier_C, value11 + 1);
                    child_02 = child_02->field_0.get();
                    continue;
                }
                case 6: {
                    if (child_02->field_38 > 1.0f) {
                        sceneNode_C3 = child_02->soldier_C->model->field_160->sceneNode_C.get();
                        exe::SceneNode_SetVisibilityFactor(sceneNode_C3, (child_02->field_38 - 2.0f) / 1e+01f, 1);
                        child_02->soldier_C->field_184 = 1;
                    }
                    else if (0.5f > child_02->field_38) {
                        sceneNode_C6 = child_02->soldier_C->model->field_160->sceneNode_C.get();
                        exe::SceneNode_SetVisibilityFactor(sceneNode_C6, 0, 0);
                    }
                    if (!(0.0f >= child_02->field_38)) {
                        child_02 = child_02->field_0.get();
                        continue;
                    }
                    callVirtual(child_02->soldier_C.get(), 69, {0});
                    exe::MissionEntity_Kill(child_02->soldier_C, 2);
                    result2 = exe::function_484F10(local.field_8, &matrix.field_4C, child_0, child_02);
                    child_0 = result2->field_0.get();
                    child_02 = result2->field_4.get();
                    leave = true;
                    break;
                }
                default: {
                    child_02 = child_02->field_0.get();
                    continue;
                }
                }
                if (leave) break;
                child_02->field_34 = 5;
                child_02 = child_02->field_0.get();
            }
        } while (!leave2);
        value2 = local.field_C + 1;
        local.field_C = value2;
        if (value2 >= 3) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_LandingTroop_TickMembers), "auto_ships", "LandingTroop_TickMembers", GAME_MEMBER(LandingTroop_TickMembers)},
};
extern "C" const x32::Fn k3a_0048B120 = GAME_MEMBER(LandingTroop_TickMembers); extern "C" void k3_0048B120(x32::Cpu& c) { k3a_0048B120(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
