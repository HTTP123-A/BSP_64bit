// xplanes609bd0_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes609bd0_lc1g_calls.h"

namespace game::xplanes609bd0_lc1g {
namespace {
// 609BD0
// to polish: block left with break, long
void HudPlaneScreen_UpdateInstruments(HudPlaneScreen* self, float dt, s32 a, s32 b) {
    exe::HudPlaneScreen_HideIndicatorGrid(self);
    if (g_E188A8->field_61F != 0) return;
    auto* child_6C = g_E198C4->field_6C.get();
    auto* child_B8 = child_6C->field_B8.get();
    HudWidgetQuadFade* hudWidgetQuadFade{};
    if (child_B8 && !callVirtual<bool>(child_B8, 23, {16}) && !callVirtual<bool>(child_B8, 23, {22}) && child_6C->field_FC == 1) {
        hudWidgetQuadFade = &self->field_16C;
        exe::function_64A530(hudWidgetQuadFade);
    }
    else {
        hudWidgetQuadFade = &self->field_16C;
        exe::function_64A520(hudWidgetQuadFade);
    }
    auto* update = exe::HudWidgetQuadFade_Update(hudWidgetQuadFade, dt);
    auto* entityPose_168 = self->entityPose_168.get();
    if (entityPose_168->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_168, update);
    Object_5 local4{};
    local4.field_0 = entityPose_168->world.field_34;
    exe::HudGaugeNeedle_SetValue(part<s32>(self->vtable, 336), local4.field_0);
    const u32 setValue = exe::HudGaugeNeedle_SetValue(part<s32>(self->vtable, 340), local4.field_0);
    const s32 value = !(5e+01f > local4.field_0) ? s32(setValue & 0xFFFFFF00u) : s32((setValue & 0xFFFFFF00u) | 1);
    const u32 result = callVirtual<u32>(pointer<void>(part<s32>(self->vtable, 232)), 13, {value});
    const s32 value2 = !(5e+01f > local4.field_0) ? s32(result & 0xFFFFFF00u) : s32((result & 0xFFFFFF00u) | 1);
    callVirtual(pointer<void>(part<s32>(self->vtable, 236)), 13, {value2});
    const bool yes = self->entityPose_168->field_538->field_600 != 0.0f;
    callVirtual(pointer<void>(part<s32>(self->vtable, 212)), 13, {yes});
    float local2{};
    local2 = callVirtualFloat(self->entityPose_168.get(), 129) * 1.946f;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    local2 = singleton->field_6A0 * local2;
    if (g_F88988 != 0) local2 *= 0.621f;
    float local3{};
    local3 = 999.0f;
    auto* p = 999.0f > local2 ? &local2 : &local3;
    exe::function_122F760(part<s32>(self->vtable, 264), *p, dt);
    auto* entityPose_1682 = self->entityPose_168.get();
    if (entityPose_1682->field_970 != 0) {
        const s32 result2 = exe::Unit_CountRemainingOrdnanceRounds(entityPose_1682);
        exe::HudDigitGauge_Update(part<s32>(self->vtable, 268), float(result2), dt);
    }
    exe::HudPlaneScreen_UpdateDropIndicator(self);
    local3 = self->entityPose_168->field_9F0;
    GuiWidget* guiWidget = pointer<GuiWidget>(part<s32>(self->vtable, 200));
    const float local32 = local3;
    const float x = part<float>(self->vtable, 276);
    local3 = local32 * local32;
    local3 = x - local3 * 0.104f;
    exe::GuiWidget_SetLocalY(guiWidget, local3);
    if (!(g_E19690 & 1)) {
        global<u32>(game::exe::var::data::data_E19690) |= 1;
        g_E1968C = 1.4660766f;
    }
    const float x_E84 = self->entityPose_168->field_E84;
    if (0.0f > x_E84) {
        local2 = 0.0f;
    }
    else if (x_E84 > 1.0f) {
        local2 = 1.0f;
    }
    else {
        local2 = x_E84;
    }
    const float global_E1968C = g_E1968C;
    Object_20* object = pointer<Object_20>(part<s32>(self->vtable, 220));
    local3 = 0.5f * global_E1968C - global_E1968C * local2;
    callVirtual(object, 17, {local3});
    Object_21* object2 = pointer<Object_21>(at<s32>(pointer<u8>(part<s32>(self->vtable, 196)), 236));
    local3 = self->entityPose_168->field_C68 - 3.1415927f;
    struct { Matrix part; u8 rest[60]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    struct { Matrix part; u8 rest[60]; } matrix4_{};
    Matrix& matrix4 = matrix4_.part;
    exe::Matrix_Copy4x4X87(&matrix2, exe::Matrix_BuildRotationZ(&matrix4, &local3));
    local2 = self->entityPose_168->field_C64;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    struct { Matrix part; u8 rest[60]; } matrix6_{};
    Matrix& matrix6 = matrix6_.part;
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationX(&matrix6, &local2));
    Object_5 local{};
    local.field_0 = -3.1415927f;
    struct { Matrix part; u8 rest[60]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    struct { Matrix part; u8 rest[60]; } matrix5_{};
    Matrix& matrix5 = matrix5_.part;
    exe::Matrix_Copy4x4X87(&matrix3, exe::Matrix_BuildRotationY(&matrix5, &local));
    u32 local7[16]{};
    u32 local8[16]{};
    auto* result3 = callVirtual<Object_14*>(object2, 14, {exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&matrix3, local8, &matrix), local7, &matrix2)});
    auto* entityPose_1683 = self->entityPose_168.get();
    if (entityPose_1683->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1683, result3);
    auto* object3 = &entityPose_1683->world;
    auto* entityPose_1684 = self->entityPose_168.get();
    const s32 worldValid = entityPose_1684->worldValid;
    Vector3 vector3{};
    vector3.field_0 = entityPose_1683->world.field_20 * 1e+03f;
    vector3.field_4 = object3->field_24 * 1e+03f;
    vector3.field_8 = 1e+03f * object3->field_28;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1684, object3);
    Camera camera{};
    struct { Object_8 part; u8 rest[4]; } local5_{};
    Object_8& local5 = local5_.part;
    Vector3 vector32{};
    struct { Object_8 part; u8 rest[4]; } local6_{};
    Object_8& local6 = local6_.part;
    Camera camera2{};
    do {
        bool leave = false;
        bool leave2 = false;
        s32 value3{};
        s32 value4{};
        do {
            auto* object4 = &entityPose_1684->world;
            value4 = u8(b);
            local.field_0 = entityPose_1684->world.field_34 + vector3.field_4;
            local.field_7 = 0;
            local3 = object4->field_38 + vector3.field_8;
            camera2.vtable = vector3.field_0 + object4->field_30;
            camera2.references = local.field_0;
            camera2.bounds = local3;
            auto* entityPose_4C = g_E198C4->field_CC->entityPose_4C.get();
            auto* entityPose_1685 = self->entityPose_168.get();
            if (!entityPose_1685) {
                if (u8(a) == 0) break;
            }
            else if (u8(a) == 0) {
                if ((u8(value4) == 0 && !callVirtual<bool>(entityPose_1685, 23, {23})) || exe::Camera_ProjectWorldToScreen(&camera2, &local6, 1, 1) != 7) {
                    leave = true;
                    break;
                }
                if (u8(value4) == 0 && callVirtual<bool>(self->entityPose_168.get(), 23, {23})) {
                    if (part<s32>(self->vtable, 56) == 0) {
                        leave = true;
                        break;
                    }
                    callVirtual(pointer<void>(part<s32>(self->vtable, 56)), 34, {1, 0, 1.0f});
                    local.field_0 = local6.field_0;
                    GuiWidget* guiWidget2 = pointer<GuiWidget>(part<s32>(self->vtable, 56));
                    local3 = local6.field_4;
                    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget2, &vector32);
                    const float x_8 = resolvedPosition->field_8;
                    GuiWidget* guiWidget3 = pointer<GuiWidget>(part<s32>(self->vtable, 56));
                    vector3.field_0 = local.field_0;
                    vector3.field_4 = local3;
                    vector3.field_8 = x_8;
                    exe::GuiWidget_SetResolvedPosition(guiWidget3, &vector3);
                    callVirtual(pointer<void>(part<s32>(self->vtable, 56)), 13, {self->field_190});
                    leave = true;
                    break;
                }
                if (entityPose_4C && entityPose_4C->field_5D == 0) {
                    auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->entityPose_168);
                    const float lengthSquared2 = exe::Vector3f_LengthSquared(exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(entityPose_4C), &vector32, worldPositionRefreshed));
                    if (self->entityPose_168->field_49C > lengthSquared2) {
                        if (!callVirtual<bool>(entityPose_4C, 67)) {
                            if (exe::Recon_RelationIfIdentified(self->entityPose_168->recon_54, entityPose_4C) == 1) {
                                callVirtual(pointer<void>(part<s32>(self->vtable, 32)), 13, {self->field_190});
                                local.field_7 = 1;
                            }
                            else if (!callVirtual<bool>(entityPose_4C, 23, {54})) callVirtual(pointer<void>(part<s32>(self->vtable, 20)), 13, {self->field_190});
                        }
                        else if (exe::Recon_RelationIfIdentified(self->entityPose_168->recon_54, entityPose_4C) != 1 && !callVirtual<bool>(entityPose_4C, 23, {54}) && entityPose_4C != self->entityPose_168.get()) {
                            callVirtual(pointer<void>(part<s32>(self->vtable, 20)), 13, {self->field_190});
                        }
                    }
                }
                if (u8(value4) != 0 && local.field_7 == 0) {
                    auto* entityPose_4C2 = g_E198C4->field_CC->entityPose_4C.get();
                    if (entityPose_4C2 && callVirtual<bool>(entityPose_4C2, 67)) {
                        auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(entityPose_4C2);
                        local.field_0 = exe::Vector3f_LengthSquared(exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(self->entityPose_168), &vector32, worldPositionRefreshed2));
                        if (self->entityPose_168->field_49C > local.field_0) {
                            callVirtual(pointer<void>(part<s32>(self->vtable, 32)), 13, {self->field_190});
                            local.field_7 = 1;
                        }
                    }
                }
                exe::GuiWidget_GetResolvedPosition(part<s32>(self->vtable, 16), &vector3);
                GuiWidget* guiWidget4 = pointer<GuiWidget>(part<s32>(self->vtable, 16));
                vector3.field_0 = local6.field_0;
                vector3.field_4 = local6.field_4;
                if (guiWidget4) exe::GuiWidget_SetResolvedPosition(guiWidget4, &vector3);
                GuiWidget* guiWidget5 = pointer<GuiWidget>(part<s32>(self->vtable, 32));
                if (guiWidget5) exe::GuiWidget_SetResolvedPosition(guiWidget5, &vector3);
                GuiWidget* guiWidget6 = pointer<GuiWidget>(part<s32>(self->vtable, 24));
                if (guiWidget6) exe::GuiWidget_SetResolvedPosition(guiWidget6, &vector3);
                GuiWidget* guiWidget7 = pointer<GuiWidget>(part<s32>(self->vtable, 28));
                if (guiWidget7) exe::GuiWidget_SetResolvedPosition(guiWidget7, &vector3);
                GuiWidget* guiWidget8 = pointer<GuiWidget>(part<s32>(self->vtable, 20));
                if (!guiWidget8) break;
                exe::GuiWidget_SetResolvedPosition(guiWidget8, &vector3);
                break;
            }
            const bool hasGeneralBombOrdnance = exe::WeaponController_HasGeneralBombOrdnance(entityPose_1685, 0);
            auto* entityPose_1686 = self->entityPose_168.get();
            if (!hasGeneralBombOrdnance) {
                const bool hasRocketKind33 = exe::WeaponController_HasRocketKind33(entityPose_1686, 0);
                auto* entityPose_1687 = self->entityPose_168.get();
                if (!hasRocketKind33) {
                    if (!exe::WeaponController_HasParatrooperOrdnance(entityPose_1687, 0)) {
                        const bool hasDepthChargeOrdnance = exe::WeaponController_HasDepthChargeOrdnance(self->entityPose_168, 0);
                        auto* entityPose_1688 = self->entityPose_168.get();
                        if (!hasDepthChargeOrdnance) {
                            if (!exe::WeaponController_HasTorpedoOrdnance(entityPose_1688, 0)) {
                                value3 = 0;
                                local.field_7 = 1;
                                leave2 = true;
                                break;
                            }
                            callVirtual(pointer<void>(part<s32>(self->vtable, 92)), 13, {self->field_190});
                            local2 = 0.25f;
                            if (local4.field_0 > 45.0f) {
                                local.field_0 = 0.05f;
                                local4.field_0 = (local4.field_0 - 45.0f) * 0.0005f;
                                auto* object5 = local4.field_0 > 0.05f ? &local : &local4;
                                local2 = 0.25f - (object5->field_0 + 0.015f);
                            }
                            exe::GuiWidget_SetLocalY(part<s32>(self->vtable, 92), local2);
                            if (!entityPose_4C || exe::Recon_RelationIfIdentified(self->entityPose_168->recon_54, entityPose_4C) != 0 || callVirtual<bool>(entityPose_4C, 23, {54}) || entityPose_4C == self->entityPose_168.get()) {
                                value3 = 3;
                                leave2 = true;
                                break;
                            }
                            callVirtual(pointer<void>(part<s32>(self->vtable, 80)), 13, {self->field_190});
                            value3 = 3;
                            leave2 = true;
                            break;
                        }
                        auto* predictBombImpactPoint = exe::Plane_PredictBombImpactPoint(entityPose_1688, &vector32);
                        camera.vtable = predictBombImpactPoint->x;
                        camera.references = predictBombImpactPoint->y;
                        camera.bounds = predictBombImpactPoint->z;
                        if (entityPose_4C && exe::Recon_RelationIfIdentified(self->entityPose_168->recon_54, entityPose_4C) == 0 && !callVirtual<bool>(entityPose_4C, 23, {54}) && entityPose_4C != self->entityPose_168.get()) {
                            callVirtual(pointer<void>(part<s32>(self->vtable, 120)), 13, {self->field_190});
                            value3 = 5;
                        }
                        else {
                            value3 = 5;
                        }
                    }
                    else {
                        auto* result4 = exe::Plane_OrdnanceReleasePointWorld(self->entityPose_168, &vector32);
                        camera.vtable = result4->x;
                        camera.references = result4->y;
                        camera.bounds = result4->z;
                        value3 = 4;
                    }
                }
                else {
                    auto* result5 = exe::Plane_PredictRocketImpactPoint(entityPose_1687, &vector32);
                    camera.vtable = result5->x;
                    camera.references = result5->y;
                    camera.bounds = result5->z;
                    value3 = 1;
                }
            }
            else {
                auto* predictBombImpactPoint2 = exe::Plane_PredictBombImpactPoint(entityPose_1686, &vector32);
                GuiWidget* guiWidget9 = pointer<GuiWidget>(part<s32>(self->vtable, 56));
                camera.vtable = predictBombImpactPoint2->x;
                camera.references = predictBombImpactPoint2->y;
                auto* entityPose_1689 = self->entityPose_168.get();
                camera.bounds = predictBombImpactPoint2->z;
                callVirtual(guiWidget9, 34, {entityPose_1689->field_C4 != 16, 0, 1.0f});
                if (!exe::Unit_CanReleaseOrdnance(self->entityPose_168)) {
                    value3 = 2;
                    local.field_7 = 1;
                    leave2 = true;
                    break;
                }
                value3 = 2;
            }
            if (exe::Camera_ProjectWorldToScreen(&camera, &local5, 1, 1) != 7) {
                local.field_7 = 1;
                leave2 = true;
                break;
            }
            const s32 value5 = value3 * 5;
            GuiWidget* guiWidget10 = pointer<GuiWidget>(at<s32>(self, value5 * 4 + 16));
            auto* object6 = as<Object_4>(advance(self, value5 * 4));
            local.field_0 = local5.field_4 + 0.25f;
            const s32 value_0 = bitsOf(local.field_0);
            local.field_0 = 0.25f + local5.field_0;
            exe::GuiWidget_SetLocalXYAndBounds(guiWidget10, local.field_0, value_0);
            auto* guiWidget_18 = object6->guiWidget_18.get();
            if (guiWidget_18) {
                local.field_0 = local5.field_4 + 0.25f;
                const s32 value_02 = bitsOf(local.field_0);
                local.field_0 = 0.25f + local5.field_0;
                exe::GuiWidget_SetLocalXYAndBounds(guiWidget_18, local.field_0, value_02);
            }
            auto* guiWidget_1C = object6->guiWidget_1C.get();
            if (guiWidget_1C) {
                local.field_0 = local5.field_4 + 0.25f;
                const s32 value_03 = bitsOf(local.field_0);
                local.field_0 = 0.25f + local5.field_0;
                exe::GuiWidget_SetLocalXYAndBounds(guiWidget_1C, local.field_0, value_03);
            }
            auto* guiWidget_14 = object6->guiWidget_14.get();
            if (guiWidget_14) {
                local.field_0 = local5.field_4 + 0.25f;
                const s32 value_04 = bitsOf(local.field_0);
                local.field_0 = 0.25f + local5.field_0;
                exe::GuiWidget_SetLocalXYAndBounds(guiWidget_14, local.field_0, value_04);
            }
            auto* guiWidget_20 = object6->guiWidget_20.get();
            if (guiWidget_20) {
                local.field_0 = local5.field_4 + 0.25f;
                const s32 value_05 = bitsOf(local.field_0);
                local.field_0 = 0.25f + local5.field_0;
                exe::GuiWidget_SetLocalXYAndBounds(guiWidget_20, local.field_0, value_05);
            }
            if (value3 != 1) {
                leave2 = true;
                break;
            }
            auto* entityPose_4C3 = g_E198C4->field_CC->entityPose_4C.get();
            if (!entityPose_4C3 || entityPose_4C3->field_5D != 0) {
                leave2 = true;
                break;
            }
            auto* entityPose_16810 = self->entityPose_168.get();
            if (!entityPose_16810) {
                leave2 = true;
                break;
            }
            if (exe::Recon_RelationIfIdentified(entityPose_16810->recon_54, entityPose_4C3) != value3) {
                callVirtual(pointer<void>(part<s32>(self->vtable, 40)), 13, {self->field_190});
                leave2 = true;
                break;
            }
            callVirtual(pointer<void>(part<s32>(self->vtable, 52)), 13, {self->field_190});
            local.field_7 = 1;
            leave2 = true;
            break;
        } while (false);
        if (!leave && !leave2) {
            if (u8(value4) == 0) {
                leave = true;
            }
            else {
                value3 = 0;
            }
        }
        if (leave) break;
        if (local.field_7 == 0) callVirtual(pointer<void>(at<s32>(self, value3 * 20 + 16)), 13, {self->field_190});
        const s32 value_178 = g_F8A0C4->field_178;
        Ref<Object_26>* p2{};
        if (value_178 == 1) {
            const s32 value6 = value3 * 5;
            p2 = as<Ref<Object_26>>(advance(self, value6 * 4 + 24));
            if (at<s32>(self, value6 * 4 + 24) != 0) {
                callVirtual((*p2).get(), 13, {self->field_190});
                break;
            }
        }
        if (value_178 == 2) {
            const s32 value7 = value3 * 5;
            p2 = as<Ref<Object_26>>(advance(self, value7 * 4 + 28));
            if (at<s32>(self, value7 * 4 + 28) != 0) callVirtual((*p2).get(), 13, {self->field_190});
        }
    } while (false);
    auto* result6 = callVirtual<Object_14*>(&self->entityPose_168->field_72C, 14);
    if (u8(addressOf(result6)) != 0) {
        auto* entityPose_16811 = self->entityPose_168.get();
        if (entityPose_16811->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_16811, result6);
        exe::HudPlaneScreen_StepLowAltitudeBlink(self, entityPose_16811->world.field_34);
    }
    auto* entityPose_16812 = self->entityPose_168.get();
    local.field_0 = part<float>(self->vtable, 312);
    local3 = entityPose_16812->field_E84;
    const float local33 = local3;
    const float x_0 = local.field_0;
    if (x_0 > local33) {
        if (!callVirtual<bool>(pointer<void>(part<s32>(self->vtable, 224)), 14)) {
            callVirtual(pointer<void>(part<s32>(self->vtable, 224)), 13, {1});
        }
        exe::HudPlaneScreen_PulseAlpha(self);
    }
    else if (local33 > x_0 && callVirtual<bool>(pointer<void>(part<s32>(self->vtable, 224)), 14)) {
        callVirtual(pointer<void>(part<s32>(self->vtable, 224)), 13, {0});
        callVirtual(pointer<void>(part<s32>(self->vtable, 224)), 19, {0});
        self->vtable[320] = 0;
    }
    part<float>(self->vtable, 312) = self->entityPose_168->field_E84;
    callVirtual(pointer<void>(part<s32>(self->vtable, 188)), 13, {0});
    auto* p3 = &self->entityPose_168->field_BE8;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    local3 = singleton2->field_194;
    auto* singleton3 = exe::GameTuning_GetSingleton(0);
    local.field_0 = singleton3->field_198;
    auto* singleton4 = exe::GameTuning_GetSingleton(0);
    auto* entityPose_16813 = self->entityPose_168.get();
    const float x2 = p3->z * local.field_0;
    const float local34 = local3;
    const float x3 = local34 * p3->x;
    local4.field_0 = singleton4->field_19C;
    vector3.field_8 = g_F8757C;
    vector3.field_0 = x3 + x2;
    auto* child_538 = entityPose_16813->field_538.get();
    vector3.field_4 = x2 + local34 * p3->y;
    const float result7 = callVirtualFloat(entityPose_16813, 14);
    local.field_0 = result7 / child_538->field_188 - 1.0f;
    const float x_02 = local.field_0;
    if (x_02 > 0.0f) {
        const float x4 = x_02 * local4.field_0;
        vector3.field_0 += x4;
        vector3.field_4 += x4;
        vector3.field_8 = x4 + vector3.field_8;
    }
    auto* singleton5 = exe::GameTuning_GetSingleton(0);
    local4.field_0 = singleton5->field_1A0;
    local2 = exe::Vector3_LengthFloatThreshold(&vector3);
    if (local2 > local4.field_0) local2 = local4.field_0;
    local.field_0 = self->field_164 - dt;
    const float x_03 = local.field_0;
    self->field_164 = x_03;
    if (0.0f > x_03) {
        const bool yes2 = self->field_160 == 0;
        self->field_160 = yes2;
        s32 value_06{};
        s32 value_1A8{};
        s32 local22{};
        float x_1AC{};
        if (!yes2) {
            auto* singleton6 = exe::GameTuning_GetSingleton(0);
            auto* singleton7 = exe::GameTuning_GetSingleton(0);
            local22 = bitsOf(local2);
            value_1A8 = singleton6->field_1A8;
            value_06 = bitsOf(local4.field_0);
            x_1AC = singleton7->field_1AC;
        }
        else {
            auto* singleton8 = exe::GameTuning_GetSingleton(0);
            auto* singleton9 = exe::GameTuning_GetSingleton(0);
            local22 = bitsOf(local2);
            value_1A8 = singleton8->field_1B4;
            value_06 = bitsOf(local4.field_0);
            x_1AC = singleton9->field_1B0;
        }
        self->field_164 = exe::Math_InterpolateClamped(0, x_1AC, value_06, value_1A8, local22);
        auto* singleton10 = exe::GameTuning_GetSingleton(0);
        auto* singleton11 = exe::GameTuning_GetSingleton(0);
        local.field_0 = self->field_164;
        const float x_04 = local.field_0;
        local.field_0 = singleton10->field_1B8 * x_04;
        const s32 value_07 = bitsOf(local.field_0);
        local.field_0 = singleton11->field_1B8 * -x_04;
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, local.field_0, value_07);
        self->field_164 = uniformFloatRange + self->field_164;
    }
    do {
        if (self->field_160 == 0 || !(local2 > 0.0f)) {
            auto* singleton12 = exe::GameTuning_GetSingleton(0);
            local.field_0 = singleton12->field_1BC * local4.field_0;
            if (!(local2 >= local.field_0)) {
                auto* pointEffect_0 = self->field_15C.pointEffect_0.get();
                auto* effectReference = &self->field_15C;
                if (!pointEffect_0) break;
                exe::PointEffect_StopChildren(pointEffect_0);
                pointEffect_0->field_9 = 1;
                exe::EffectReference_AdoptWithoutRetain(effectReference, 0);
                break;
            }
        }
        if (self->field_160 == 0) local2 *= 0.5f;
        auto* gameTuning = g_E188A8.get();
        auto* cameraMover_1ED4 = gameTuning->cameraMover_1ED4.get();
        if (cameraMover_1ED4) {
            auto* singleton13 = exe::GameTuning_GetSingleton(gameTuning);
            local.field_0 = singleton13->field_1A4 * local2;
            exe::CameraMover_ClampZoom(cameraMover_1ED4, local.field_0);
        }
    } while (false);
    auto* entityPose_16814 = self->entityPose_168.get();
    const bool yes3 = entityPose_16814 && entityPose_16814->field_C30 != 0;
    callVirtual(pointer<void>(part<s32>(self->vtable, 284)), 13, {yes3});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::plane::instruments), "lanec_planes", "HudPlaneScreen_UpdateInstruments", GAME_MEMBER(HudPlaneScreen_UpdateInstruments)},
};
const bool installed = install(rows);
}  // namespace
}
