// xmenu651800f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/unit_state.h"   // the launches and locked guns of a unit live in its owner
#include "xmenu651800f_calls.h"

namespace game::xmenu651800f {
namespace {
// 651800
// to polish: block left with break, long
void HudUnitView_UpdateOrderAndView(s32 value, u32 arg1) {
    // Hardening of an exe bug (17/12): the exe's 651800 reads [[this+24]+6C8] with no check. Its observer 6502D0 zeroes +24 when
    // the watched unit is removed (Lua Kill(u, true) of the unit the player sits in), and the HUD mode change is only a request
    // (4CC460, applied by 6840F0 at the end of the frame), so the next pump updates screen 47h with unit 0: C0000005 at 6C8 in
    // the original game too. Model: the exe's sibling screen update 64D610 skips its whole update when its unit (+1C) is 0.
    if (pointer<HudUnitView>(value)->unitInstance_24.get() == nullptr) return;
    PointEffect pointEffect2{};
    pointEffect2.field_0 = floatOf(arg1);
    Object_2 local2{};
    Object_3 local3{};
    float local4{};
    PointEffect pointEffect{};
    SessionMessage161 sessionMessage161{};
    do {
        const double value_34 = pointer<HudUnitView>(value)->field_34;
        const double value_0 = pointEffect2.field_0;
        local3.field_4 = value;
        pointer<HudUnitView>(value)->field_34 = float(value_34 - value_0);
        local3.field_4 = bitsOf(float(value_0));
        exe::HudUnitView_UpdateLensEffect(value, local3.field_4);
        auto* unitInstance_24 = pointer<HudUnitView>(value)->unitInstance_24.get();
        if (unitInstance_24->field_6C8 != 0 && exe::UnitInstance_IsLocalPlayerRole(unitInstance_24, 0)) {
            auto* singleton = exe::InputManager_GetSingleton(unitInstance_24);
            double value_1BE4 = singleton->holdTime24->field_1BE4;
            auto* singleton2 = exe::InputManager_GetSingleton(0);
            double value_1BB4 = singleton2->holdTime24->field_1BB4;
            local4 = float(value_1BE4);
            const u32 local42 = bitsOf(local4);
            local4 = float(value_1BB4);
            local4 = floatOf(bitsOf(local4) & 0x7FFFFFFFu);
            pointEffect.field_0 = floatOf(local42 & 0x7FFFFFFFu);
            if (pointEffect.field_0 > local4) {
                value_1BB4 = 0.0;
            }
            else {
                value_1BE4 = 0.0;
            }
            const double value_02 = pointer<HudUnitView>(value)->field_54.field_0;
            Math* math = pointer<Math>(value + 84);
            pointEffect.field_0 = float(1.0);
            math->field_0 = float(value_02 - value_1BB4 * pointEffect2.field_0);
            local4 = float(-0.5);
            exe::Math_ClampInPlace(math, &local4, &pointEffect);
            const double value_03 = pointer<HudUnitView>(value)->field_58.field_0;
            Math* math2 = pointer<Math>(value + 88);
            pointEffect.field_0 = float(1.0);
            math2->field_0 = float(value_03 - value_1BE4 * pointEffect2.field_0);
            local4 = float(-1.0);
            exe::Math_ClampInPlace(math2, &local4, &pointEffect);
            if (!(value_1BE4 > 0.0)) value_1BE4 = -0.0 - value_1BE4;
            do {
                if (!(value_1BE4 > 0.10000000149011612)) {
                    if (!(value_1BB4 > 0.0)) value_1BB4 = -0.0 - value_1BB4;
                    if (!(value_1BB4 > 0.10000000149011612) && !exe::InputAction_WasPressedThisFrame(151) && !exe::InputAction_WasPressedThisFrame(150)) {
                        break;
                    }
                }
                if (exe::UnitInstance_IsLocalPlayerRole(pointer<HudUnitView>(value)->unitInstance_24, 0) && !exe::UnitInstance_IsLocalPlayerRole(pointer<HudUnitView>(value)->unitInstance_24, 1)) {
                    exe::UnitInstance_SendRoleTransfer(pointer<HudUnitView>(value)->unitInstance_24, 2, 1);
                }
            } while (false);
            if (exe::UnitInstance_IsLocalPlayerRole(pointer<HudUnitView>(value)->unitInstance_24, 1)) {
                pointEffect.field_0 = float(math2->field_0 / 0.1666666716337204 + 0.49000000953674316);
                at<double>(&local3, 0) = pointEffect.field_0;
                pointEffect.field_0 = float(std::floor(at<double>(&local3, 0)));
                local4 = pointEffect.field_0;
                pointEffect.field_0 = float(math->field_0 * 4.0 + 0.49000000953674316);
                at<double>(&local3, 0) = pointEffect.field_0;
                pointEffect.field_0 = float(std::floor(at<double>(&local3, 0)));
                auto* unitInstance_242 = pointer<HudUnitView>(value)->unitInstance_24.get();
                const double value_04 = pointEffect.field_0;
                pointEffect.field_0 = float(local4 * 0.1666666716337204);
                local3.field_0 = bitsOf(pointEffect.field_0);
                pointEffect.field_0 = float(value_04 * 0.25);
                exe::UnitInstance_IssueOrder(unitInstance_242, pointEffect.field_0, local3.field_0, 0);
            }
            do {
                SessionMessage161* construct{};
                if (!exe::InputAction_WasPressedThisFrame(151)) {
                    if (!exe::InputAction_WasPressedThisFrame(150)) break;
                    auto* unitInstance_243 = pointer<HudUnitView>(value)->unitInstance_24.get();
                    if (unitInstance_243->field_1268 == 0 && 0.0 > pointer<HudUnitView>(value)->field_34) {
                        auto* child_538 = unitInstance_243->field_538.get();
                        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(unitInstance_243);
                        if (worldPositionRefreshed->field_4 + child_538->field_A8 * 0.5 > 0.0) {
                            pointer<HudUnitView>(value)->field_34 = float(10.0);
                            local2.field_4.address = addressOf(exe::EntityPose_GetWorldPositionRefreshed(pointer<HudUnitView>(value)->entityPose_2C));
                            auto* child_4A4 = pointer<HudUnitView>(value)->unitInstance_24->field_4A4.get();
                            const s32 value_A4 = child_4A4->field_A4;
                            local2.field_0.address = addressOf(child_4A4);
                            exe::function_440490(&local2, value + 48);
                            auto* fromPosition = exe::PointEffect_CreateFromPosition(&pointEffect, value_A4, local2.field_0, local2.field_4, 0, 0);
                            auto* fromPosition2 = (*fromPosition).get();
                            exe::RefPtrSlot_Release(&pointEffect);
                            if (fromPosition2) fromPosition2->field_9 = 1;
                        }
                    }
                    construct = exe::SessionMessage161_Construct(&sessionMessage161, 0);
                }
                else {
                    construct = exe::SessionMessage161_Construct(&sessionMessage161, 1);
                }
                exe::Session_RouteMessage(pointer<HudUnitView>(value)->unitInstance_24, construct, 2, 0);
            } while (false);
            if (exe::InputAction_WasPressedThisFrame(152)) {
                auto* entityPose_2C = pointer<HudUnitView>(value)->entityPose_2C.get();
                const double value2 = !entityPose_2C ? 0.0 : entityPose_2C->field_384;
                exe::SessionMessage_ConstructBase(&sessionMessage161, 123);
                part<u16>(sessionMessage161.field_18, 0) = 0;
                part<u8>(sessionMessage161.field_18, 2) = 0;
                sessionMessage161.field_4 = 1e-45f;
                part<u8>(sessionMessage161.field_1C, 0) = 0;
                sessionMessage161.field_0 = 1.8948128e-38f;
                sessionMessage161.field_20 = float(value2);
                exe::Session_RouteMessage(pointer<HudUnitView>(value)->unitInstance_24, &sessionMessage161, 2, 0);
            }
            if (!exe::InputAction_WasPressedThisFrame(152)) {
                auto* singleton3 = exe::InputManager_GetSingleton(0);
                auto* object = as<Object_13>(singleton3->holdTime24->items_1C80);
                if (object->field_28 == 0 || !(object->field_24 > 0.0) || !(pointer<HudUnitView>(value)->field_60 >= 0.0)) {
                    if (!(pointer<HudUnitView>(value)->field_60 >= 0.0)) break;
                    pointer<HudUnitView>(value)->field_60 = float(-1.0);
                    ::units::stateOf(pointer<HudUnitView>(value)->unitInstance_24.get()).launch.lastSlot = -1;
                    break;
                }
            }
            const double value_60 = pointer<HudUnitView>(value)->field_60;
            pointEffect.field_0 = float(value_60);
            if (0.0 > value_60) {
                const double value_05 = pointEffect2.field_0;
                ::units::stateOf(pointer<HudUnitView>(value)->unitInstance_24.get()).launch.lastSlot = -1;
                auto* entityPose_2C2 = pointer<HudUnitView>(value)->entityPose_2C.get();
                pointer<HudUnitView>(value)->field_60 = float(value_05);
                const double value3 = !entityPose_2C2 ? 0.0 : entityPose_2C2->field_384;
                local3.field_4 = bitsOf(float(value3));
                auto* construct2 = exe::SessionMessage7B_Construct(&sessionMessage161, local3.field_4);
                exe::Session_RouteMessage(pointer<HudUnitView>(value)->unitInstance_24, construct2, 2, 0);
            }
            else {
                pointEffect.field_0 = float(double(pointEffect.field_0) + pointEffect2.field_0);
                const double value_06 = pointEffect.field_0;
                pointer<HudUnitView>(value)->field_60 = float(value_06);
                if (value_06 > 1.0 && exe::ship_spectate_last_catapulted(pointer<HudUnitView>(value)->unitInstance_24)) {
                    pointer<HudUnitView>(value)->field_60 = float(-1.0);
                }
            }
        }
    } while (false);
    bool leave{};
    do {
        leave = false;
        if (pointer<HudUnitView>(value)->field_74 == 2) {
            auto* singleton4 = exe::InputManager_GetSingleton(0);
            auto* inputAction = as<InputAction>(singleton4->holdTime24->items_2A00);
            if ((inputAction->field_28 == 0 || !(inputAction->value > 0.0)) && inputAction->field_20 != 0 && inputAction->field_1C > 0.0) {
                break;
            }
        }
        auto* unitInstance_244 = pointer<HudUnitView>(value)->unitInstance_24.get();
        if (unitInstance_244->field_1268 == 1 || pointer<HudUnitView>(value)->field_74 != 2) leave = true;
    } while (false);
    if (!leave) {
        auto* singleton5 = exe::InputManager_GetSingleton(0);
        exe::InputAction_Reset(as<InputAction>(singleton5->holdTime24->items_2A00));
        auto* unitInstance_245 = pointer<HudUnitView>(value)->unitInstance_24.get();
        if (unitInstance_245->field_122C != 2) unitInstance_245->field_122C = 0;
        callVirtual(pointer<HudUnitView>(value)->field_70.get(), 13, {0});
        exe::SubmarineCamera_SelectMode(pointer<HudUnitView>(value)->entityPose_2C, 0);
        pointer<HudUnitView>(value)->entityPose_2C->field_388 = float(0.0);
        auto* entityPose_2C3 = pointer<HudUnitView>(value)->entityPose_2C.get();
        local3.field_4 = addressOf(entityPose_2C3);
        local3.field_4 = bitsOf(float(0.0));
        callVirtual(entityPose_2C3, 55, {local3.field_4});
        pointer<HudUnitView>(value)->field_5C.zoom = float(1.0);
        local3.field_0 = bitsOf(float(1.0));
        pointer<HudUnitView>(value)->field_64 = float(1.0);
        exe::Game_SetViewFov(g_E188A8, local3.field_0, 1);
        auto* pointEffect_0 = pointer<HudUnitView>(value)->field_40.pointEffect_0.get();
        pointer<HudUnitView>(value)->field_74 = 0;
        if (pointEffect_0) {
            exe::PointEffect_StopChildren(pointEffect_0);
            pointEffect_0->field_9 = 1;
            exe::RenderService_InvalidateListenerRoot(g_F8D39C);
        }
        auto* pointEffect_02 = pointer<HudUnitView>(value)->field_50.pointEffect_0.get();
        if (pointEffect_02) {
            exe::PointEffect_StopChildren(pointEffect_02);
            pointEffect_02->field_9 = 1;
            exe::RenderService_InvalidateListenerRoot(g_F8D39C);
        }
        local3.field_4 = bitsOf(float(0.0));
        local3.field_0 = bitsOf(float(0.0));
        exe::RenderService_SetSightBlur(g_F8D39C, local3.field_0, local3.field_4);
        pointer<HudUnitView>(value)->field_74 = 0;
    }
    HudBinoculars* hudBinoculars = pointer<HudBinoculars>(value + 92);
    if (pointer<HudUnitView>(value)->field_5C.zoom == 1.0 && at<u8>(&pointer<HudUnitView>(value)->field_68, 1) != 0 && pointer<HudUnitView>(value)->unitInstance_24->field_1268 == 0 && pointer<HudUnitView>(value)->field_74 != 0) {
        callVirtual(pointer<HudUnitView>(value)->field_20.get(), 13, {0});
        hudBinoculars->zoom = float(1.0);
        local3.field_0 = bitsOf(float(1.0));
        exe::Game_SetViewFov(g_E188A8, local3.field_0, 1);
        pointer<HudUnitView>(value)->field_74 = 0;
        at<u8>(&pointer<HudUnitView>(value)->field_68, 1) = 0;
    }
    Object_1 local{};
    do {
        const s32 value_74 = pointer<HudUnitView>(value)->field_74;
        if (value_74 == 0) {
            callVirtual(pointer<HudUnitView>(value)->field_70.get(), 13, {value_74});
            callVirtual(pointer<HudUnitView>(value)->field_20.get(), 13, {0});
            auto* singleton6 = exe::InputManager_GetSingleton(0);
            auto* inputAction2 = as<InputAction>(singleton6->holdTime24->items_2A00);
            if ((inputAction2->field_28 != 0 && inputAction2->value > 0.0) || inputAction2->field_20 == 0 || !(inputAction2->field_1C > 0.0)) {
                auto* singleton7 = exe::InputManager_GetSingleton(0);
                if (!(-0.5 > singleton7->holdTime24->field_15E4)) break;
            }
            bool leave2{};
            do {
                auto* unitInstance_246 = pointer<HudUnitView>(value)->unitInstance_24.get();
                leave2 = false;
                if (unitInstance_246->field_122C != 2 && unitInstance_246->field_1214 != 0 && unitInstance_246->field_1268 == 1 && exe::Entity_IsAboveDepthChargeDepth(unitInstance_246) == 0) {
                    auto* unitInstance_247 = pointer<HudUnitView>(value)->unitInstance_24.get();
                    pointEffect.field_0 = unitInstance_247->field_1204;
                    auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(unitInstance_247);
                    pointEffect.field_0 = float(double(worldPositionRefreshed2->field_4) - pointEffect.field_0);
                    pointEffect.field_0 = floatOf(bitsOf(pointEffect.field_0) & 0x7FFFFFFFu);
                    if (2.0 > pointEffect.field_0) {
                        auto* unitInstance_248 = pointer<HudUnitView>(value)->unitInstance_24.get();
                        if (unitInstance_248->field_122C != 2) unitInstance_248->field_122C = 1;
                        const u32 value_07 = bitsOf(pointEffect2.field_0);
                        float* p = pointer<float>(value + 100);
                        pointer<HudUnitView>(value)->field_74 = 2;
                        hudBinoculars->zoom = float(1.0);
                        *p = float(1.0);
                        exe::HudBinoculars_StepInputAxes(hudBinoculars, p, 4.0f, value_07, value + 104, value + 105, value + 106, 1);
                        local3.field_4 = 1;
                        break;
                    }
                }
                const bool isAboveDepthChargeDepth = exe::Entity_IsAboveDepthChargeDepth(pointer<HudUnitView>(value)->unitInstance_24);
                if (!isAboveDepthChargeDepth) {
                    leave2 = true;
                }
                else {
                    auto* unitInstance_249 = pointer<HudUnitView>(value)->unitInstance_24.get();
                    if (unitInstance_249->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unitInstance_249, isAboveDepthChargeDepth);
                    pointEffect.field_0 = pointer<HudUnitView>(value)->unitInstance_24->field_1200;
                    pointEffect.field_0 = float(double(unitInstance_249->field_100) - pointEffect.field_0);
                    pointEffect.field_0 = floatOf(bitsOf(pointEffect.field_0) & 0x7FFFFFFFu);
                    if (4.0 > pointEffect.field_0) {
                        if (pointer<HudUnitView>(value)->field_1C == 0) {
                            pointer<HudUnitView>(value)->field_74 = 1;
                            callVirtual(pointer<HudUnitView>(value)->field_20.get(), 13, {1});
                            const double value_08 = pointEffect2.field_0;
                            u8* p2 = pointer<u8>(value + 106);
                            u8* p3 = pointer<u8>(value + 105);
                            *p2 = 1;
                            float* p4 = pointer<float>(value + 100);
                            *p3 = 1;
                            hudBinoculars->zoom = float(1.0);
                            *p4 = float(1.0);
                            exe::HudBinoculars_StepInputAxes(hudBinoculars, p4, 4.0f, value_08, value + 104, p3, p2, 0);
                            local3.field_4 = 1;
                        }
                        else {
                            pointer<HudUnitView>(value)->field_1C = 0;
                            leave2 = true;
                        }
                    }
                    else {
                        leave2 = true;
                    }
                }
            } while (false);
            if (!leave2) {
                const double zoom = hudBinoculars->zoom;
                local3.field_0 = bitsOf(float(zoom));
                exe::Game_SetViewFov(g_E188A8, local3.field_0, local3.field_4);
            }
        }
        else if (value_74 == 2) {
            double value_44{};
            if (!pointer<HudUnitView>(value)->entityPose_2C) {
                value_44 = 0.0;
            }
            else {
                callVirtual(pointer<HudUnitView>(value)->field_70.get(), 13, {1});
                auto* entityPose_2C4 = pointer<HudUnitView>(value)->entityPose_2C.get();
                if (entityPose_2C4->field_40C != 2) entityPose_2C4->field_388 = float(0.0);
                exe::SubmarineCamera_SelectMode(pointer<HudUnitView>(value)->entityPose_2C, 1);
                auto* entityPose_2C5 = pointer<HudUnitView>(value)->entityPose_2C.get();
                local3.field_4 = addressOf(entityPose_2C5);
                local3.field_4 = bitsOf(float(0.0));
                const s32 result = callVirtual<s32>(entityPose_2C5, 55, {local3.field_4});
                auto* entityPose_2C6 = pointer<HudUnitView>(value)->entityPose_2C.get();
                if (entityPose_2C6->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2C6, result);
                const double value_48 = pointer<HudUnitView>(value)->field_48;
                double value_100 = entityPose_2C6->field_100;
                pointEffect.field_0 = float(value_100);
                if (0.0 > value_48 && value_100 > 0.0) {
                    local.table = addressOf(&sessionMessage161);
                    sessionMessage161.field_0 = float(1.0);
                    sessionMessage161.field_4 = float(0.0);
                    sessionMessage161.field_8 = float(0.0);
                    sessionMessage161.field_C = float(0.0);
                    sessionMessage161.field_10 = float(0.0);
                    sessionMessage161.field_14 = float(1.0);
                    sessionMessage161.field_18 = float(0.0);
                    sessionMessage161.field_1C = float(0.0);
                    sessionMessage161.field_20 = float(0.0);
                    sessionMessage161.field_24 = float(0.0);
                    sessionMessage161.field_28 = float(1.0);
                    sessionMessage161.field_2C = float(0.0);
                    sessionMessage161.field_30 = float(0.0);
                    sessionMessage161.field_34 = float(0.0);
                    sessionMessage161.field_38 = float(0.0);
                    sessionMessage161.field_3C = float(1.0);
                    const s32 camera = g_E188A8->camera;
                    pointEffect2.field_0 = floatOf(addressOf(&local));
                    exe::function_440490(&local, value + 60);
                    const s32 withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect2, camera, local.table, &sessionMessage161, 1, 0, 0);
                    RetainedReference* retainedReference = pointer<RetainedReference>(value + 64);
                    exe::RetainedReference_Assign(retainedReference, withParentMatrix);
                    exe::RefPtrSlot_Release(&pointEffect2);
                    retainedReference->pointEffect_0->field_9 = 1;
                    local.table = addressOf(&sessionMessage161);
                    sessionMessage161.field_0 = float(1.0);
                    sessionMessage161.field_4 = float(0.0);
                    sessionMessage161.field_8 = float(0.0);
                    sessionMessage161.field_C = float(0.0);
                    sessionMessage161.field_10 = float(0.0);
                    sessionMessage161.field_14 = float(1.0);
                    sessionMessage161.field_18 = float(0.0);
                    sessionMessage161.field_1C = float(0.0);
                    sessionMessage161.field_20 = float(0.0);
                    sessionMessage161.field_24 = float(0.0);
                    sessionMessage161.field_28 = float(1.0);
                    sessionMessage161.field_2C = float(0.0);
                    sessionMessage161.field_30 = float(0.0);
                    sessionMessage161.field_34 = float(0.0);
                    sessionMessage161.field_38 = float(0.0);
                    sessionMessage161.field_3C = float(1.0);
                    const s32 camera2 = g_E188A8->camera;
                    pointEffect2.field_0 = floatOf(addressOf(&local));
                    exe::function_440490(&local, value + 76);
                    const s32 withParentMatrix2 = exe::PointEffect_CreateWithParentMatrix(&pointEffect2, camera2, local.table, &sessionMessage161, 1, 0, 0);
                    RetainedReference* retainedReference2 = pointer<RetainedReference>(value + 80);
                    exe::RetainedReference_Assign(retainedReference2, withParentMatrix2);
                    exe::RefPtrSlot_Release(&pointEffect2);
                    retainedReference2->pointEffect_0->field_9 = 1;
                    pointer<HudUnitView>(value)->field_44 = float(1.0);
                    local3.field_4 = bitsOf(float(1.0));
                    local3.field_0 = bitsOf(float(1.0));
                    exe::RenderService_SetSightBlur(g_F8D39C, local3.field_0, local3.field_4);
                    value_100 = pointEffect.field_0;
                }
                pointer<HudUnitView>(value)->field_48 = float(value_100);
                pointEffect2.field_0 = float(pointer<HudUnitView>(value)->field_44 - 0.009999999776482582);
                const double value_09 = pointEffect2.field_0;
                pointer<HudUnitView>(value)->field_44 = float(value_09);
                if (0.0 > value_09) pointer<HudUnitView>(value)->field_44 = float(0.0);
                value_44 = pointer<HudUnitView>(value)->field_44;
            }
            bool leave3{};
            do {
                const s32 global_F8D39C = g_F8D39C;
                local3.field_4 = bitsOf(float(value_44));
                local3.field_0 = bitsOf(float(1.0));
                exe::RenderService_SetSightBlur(global_F8D39C, local3.field_0, local3.field_4);
                const double zoom2 = hudBinoculars->zoom;
                local3.field_0 = global_F8D39C;
                local3.field_0 = bitsOf(float(zoom2));
                exe::Game_SetViewFov(g_E188A8, local3.field_0, 1);
                leave3 = false;
                if (pointer<HudUnitView>(value)->entityPose_2C) {
                    auto* singleton8 = exe::InputManager_GetSingleton(0);
                    if (exe::InputAction_IsReleasedPositive(singleton8, 224) && hudBinoculars->zoom == 0.25) break;
                    auto* singleton9 = exe::InputManager_GetSingleton(singleton8);
                    if (singleton9->holdTime24->field_15E4 > 0.5 && hudBinoculars->zoom >= 1.0) break;
                }
                auto* unitInstance_2410 = pointer<HudUnitView>(value)->unitInstance_24.get();
                if (unitInstance_2410->field_122C != 2 && unitInstance_2410->field_1214 != 0 && unitInstance_2410->field_1268 == 1) {
                    pointEffect2.field_0 = unitInstance_2410->field_1204;
                    auto* worldPositionRefreshed3 = exe::EntityPose_GetWorldPositionRefreshed(unitInstance_2410);
                    pointEffect2.field_0 = float(double(worldPositionRefreshed3->field_4) - pointEffect2.field_0);
                    pointEffect2.field_0 = floatOf(bitsOf(pointEffect2.field_0) & 0x7FFFFFFFu);
                    if (!(pointEffect2.field_0 > 2.0)) leave3 = true;
                }
            } while (false);
            if (!leave3) {
                auto* unitInstance_2411 = pointer<HudUnitView>(value)->unitInstance_24.get();
                if (unitInstance_2411->field_122C != 2) unitInstance_2411->field_122C = 0;
                callVirtual(pointer<HudUnitView>(value)->field_70.get(), 13, {0});
                exe::SubmarineCamera_SelectMode(pointer<HudUnitView>(value)->entityPose_2C, 0);
                pointer<HudUnitView>(value)->entityPose_2C->field_388 = float(0.0);
                auto* entityPose_2C7 = pointer<HudUnitView>(value)->entityPose_2C.get();
                local3.field_4 = addressOf(entityPose_2C7);
                local3.field_4 = bitsOf(float(0.0));
                callVirtual(entityPose_2C7, 55, {local3.field_4});
                hudBinoculars->zoom = float(1.0);
                local3.field_0 = bitsOf(float(1.0));
                exe::Game_SetViewFov(g_E188A8, local3.field_0, 1);
                auto* pointEffect_03 = pointer<HudUnitView>(value)->field_40.pointEffect_0.get();
                pointer<HudUnitView>(value)->field_74 = 0;
                if (pointEffect_03) {
                    exe::PointEffect_StopChildren(pointEffect_03);
                    pointEffect_03->field_9 = 1;
                    exe::RenderService_InvalidateListenerRoot(g_F8D39C);
                }
                auto* pointEffect_04 = pointer<HudUnitView>(value)->field_50.pointEffect_0.get();
                if (pointEffect_04) {
                    exe::PointEffect_StopChildren(pointEffect_04);
                    pointEffect_04->field_9 = 1;
                    exe::RenderService_InvalidateListenerRoot(g_F8D39C);
                }
                local3.field_4 = bitsOf(float(0.0));
                local3.field_0 = bitsOf(float(0.0));
                exe::RenderService_SetSightBlur(g_F8D39C, local3.field_0, local3.field_4);
            }
        }
        else if (value_74 == 1) {
            float* p5 = pointer<float>(value + 100);
            exe::HudBinoculars_StepInputAxes(hudBinoculars, p5, 4.0f, pointEffect2.field_0, value + 104, value + 105, value + 106, 0);
            local3.field_0 = bitsOf(hudBinoculars->zoom);
            exe::Game_SetViewFov(g_E188A8, local3.field_0, 1);
            auto* singleton10 = exe::InputManager_GetSingleton(0);
            if (!exe::InputAction_IsReleasedPositive(singleton10, 224) || hudBinoculars->zoom != 0.25 || pointer<HudUnitView>(value)->unitInstance_24->field_1268 == 0) {
                auto* singleton11 = exe::InputManager_GetSingleton(singleton10);
                if ((!(singleton11->holdTime24->field_15E4 > 0.5) || !(hudBinoculars->zoom >= 1.0)) && exe::Entity_IsAboveDepthChargeDepth(pointer<HudUnitView>(value)->unitInstance_24) != 0) {
                    break;
                }
            }
            callVirtual(pointer<HudUnitView>(value)->field_20.get(), 13, {0});
            hudBinoculars->zoom = float(1.0);
            local3.field_0 = bitsOf(float(1.0));
            exe::Game_SetViewFov(g_E188A8, local3.field_0, 1);
            pointer<HudUnitView>(value)->field_74 = 0;
        }
    } while (false);
    if (g_E198C4->hudWeaponGroupScreen_50->field_44 == 0 && (exe::Submarine_IsAboveDeckGunDepth(pointer<HudUnitView>(value)->unitInstance_24) || exe::Submarine_IsShallowEnoughToEngage(pointer<HudUnitView>(value)->unitInstance_24))) {
        exe::HudWeaponGroupScreen_StepGroup(g_E198C4->hudWeaponGroupScreen_50, 1, 0);
    }
    exe::HudWeaponGroupScreen_Update(g_E198C4->hudWeaponGroupScreen_50);
    s32 isLocalPlayerRole = exe::UnitInstance_IsLocalPlayerRole(pointer<HudUnitView>(value)->unitInstance_24, 1);
    if (u8(isLocalPlayerRole) != 0 && g_E188A8->field_19C4 != 0) {
        isLocalPlayerRole = exe::UnitInstance_SendRoleTransfer(pointer<HudUnitView>(value)->unitInstance_24, 2, 0);
    }
    auto* unitInstance_2412 = pointer<HudUnitView>(value)->unitInstance_24.get();
    if (unitInstance_2412->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unitInstance_2412, isLocalPlayerRole);
    pointEffect2.field_0 = pointer<HudUnitView>(value)->unitInstance_24->field_1208;
    if (0.0 >= double(unitInstance_2412->field_100) - pointEffect2.field_0) {
        pointEffect2.field_0 = 0.0f;
        local3.field_4 = bitsOf(float(1.0));
        local3.field_0 = bitsOf(float(0.0));
        pointEffect.field_0 = exe::Random_UniformFloatRange(1, local3.field_0, local3.field_4);
        const s32 global_CE2220 = g_CE2220;
        u32 value_010{};
        if (pointEffect.field_0 > 0.9900000095367432) {
            local3.field_4 = 0;
            local3.field_0 = 0;
            local.table = addressOf(&sessionMessage161);
            sessionMessage161.field_0 = float(1.0);
            sessionMessage161.field_4 = float(0.0);
            sessionMessage161.field_8 = float(0.0);
            sessionMessage161.field_C = float(0.0);
            sessionMessage161.field_10 = float(0.0);
            sessionMessage161.field_14 = float(1.0);
            sessionMessage161.field_18 = float(0.0);
            sessionMessage161.field_1C = float(0.0);
            sessionMessage161.field_20 = float(0.0);
            sessionMessage161.field_24 = float(0.0);
            sessionMessage161.field_28 = float(1.0);
            sessionMessage161.field_2C = float(0.0);
            sessionMessage161.field_30 = float(0.0);
            sessionMessage161.field_34 = float(0.0);
            sessionMessage161.field_38 = float(0.0);
            sessionMessage161.field_3C = float(1.0);
            const s32 camera3 = g_E188A8->camera;
            pointEffect.field_0 = floatOf(addressOf(&local));
            local.table = 0u;
            auto* sessionMessage161_38 = pointer<HudUnitView>(value)->sessionMessage161_38.get();
            if (sessionMessage161_38) {
                local.table = addressOf(sessionMessage161_38);
                hold(sessionMessage161_38);
            }
            exe::RetainedReference_Assign(&pointEffect2, exe::PointEffect_CreateWithParentMatrix(&pointEffect, camera3, local.table, &sessionMessage161, 1, local3.field_0, local3.field_4));
            const u32 value_011 = bitsOf(pointEffect.field_0);
            if (value_011 != 0u && call<s32>(u32(global_CE2220), 0, {value_011 + 4}) == 0) callVirtual(pointer<void>(value_011), 0);
            value_010 = bitsOf(pointEffect2.field_0);
            pointer<Object_1>(value_010)->field_9 = 1;
        }
        else {
            value_010 = 0u;
        }
        if (value_010 != 0u && call<s32>(u32(global_CE2220), 0, {value_010 + 4}) == 0) callVirtual(pointer<void>(value_010), 0);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudUnitView_UpdateOrderAndView), "auto_menu", "HudUnitView_UpdateOrderAndView", GAME_MEMBER(HudUnitView_UpdateOrderAndView)},
};
const bool installed = install(rows);
}  // namespace
}
