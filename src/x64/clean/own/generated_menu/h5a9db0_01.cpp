// by hand: fix_network, 15.12.2026; the judge: weak
#include "h5a9db0_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5a9db0 {
namespace {
// 5A9DB0
// to polish: 30 places without a name, block left with break, long
void HudMapScreen_BuildUnitOrderOverlays(HudMapScreen* self, Unit* unit2, s32 flag) {
    Object_9& local3 = argumentObject<Object_9>(1);
    Object_4 local{};
    struct { Object_5 part; u8 rest[60]; } local2_{};
    Object_5& local2 = local2_.part;
    Unit* unit_0{};
    do {
        local.field_0 = bitsOf(self->field_1C);
        local.field_8 = bitsOf(exe::Math_PiecewiseLerp4(s32(floatBits(0.02f)), s32(floatBits(0.01f)), s32(floatBits(0.005f)), s32(floatBits(0.0025f)), local.field_0));
        const double value_8 = floatOf(local.field_8);
        const double piecewiseLerp4 = exe::Math_PiecewiseLerp4(s32(floatBits(0.02f)), s32(floatBits(0.02f)), s32(floatBits(0.02f)), s32(floatBits(0.02f)), local.field_0);
        unit_0 = local3.unit_0.get();
        local2.field_C = bitsOf(float(piecewiseLerp4));
        local.field_10 = local.field_8;
        if (!callVirtual<bool>(unit_0, 23, {28})) {
            if (local3.field_4 != 0) return;
            if (!callVirtual<bool>(unit_0, 23, {5}) && !callVirtual<bool>(unit_0, 23, {24})) break;
        }
        s32 value_10{};
        if (!callVirtual<bool>(unit_0, 23, {5})) {
            if (!callVirtual<bool>(unit_0, 23, {24})) {
                value_10 = local.field_10;
            }
            else {
                value_10 = unit_0->planes->field_538;
            }
        }
        else {
            value_10 = unit_0->unitClass;
        }
        const s32 value_B4 = pointer<HudMapArrowWidget>(value_10)->field_B4;
        if (value_B4 == 0) return;
        local.field_0 = call<s32>(u32(unit_0->field_1E4->field_4), &unit_0->field_1E4) * 96 + value_B4 + 8;
        callVirtual(unit_0, 49, {&local2.field_20});
        const double value = 20070.0 / self->field_30;
        local2.field_B0 = local2.field_20;
        local2.field_B8 = local2.field_28;
        local2.field_70.field_0 = float(0.003329999977722764);
        const double value2 = float(value * 4.982561036372695e-05);
        local2.field_CC = float(value2);
        local2.field_E0 = float(value2);
        local2.field_D0 = float(0.0);
        local2.field_D4 = float(0.0);
        local2.field_D8 = float(0.0);
        local2.field_DC = float(0.0);
        local2.field_E4 = float(0.0);
        local2.field_E8 = float(0.0);
        local2.field_EC = float(0.0);
        local2.field_F0 = float(0.0);
        local2.field_F4 = float(0.0);
        local2.field_F8 = float(0.0);
        local2.field_FC = float(0.0);
        local2.field_100 = float(0.0);
        local2.field_104 = float(0.0);
        local2.field_108 = float(1.0);
        local2.field_80 = float(1.0);
        local2.field_84 = float(0.0);
        local2.field_88 = float(0.0);
        local2.field_8C = float(0.0);
        local2.field_90 = float(0.0);
        local2.field_94 = float(1.0);
        local2.field_98 = float(0.0);
        local2.field_9C = float(0.0);
        local2.field_A0 = float(0.0);
        local2.field_A4 = float(0.0);
        local2.field_A8 = float(1.0);
        local2.field_AC = float(0.0);
        local2.field_BC = float(1.0);
        local2.field_B4 = float(0.0);
        local2.field_74 = float(0.0);
        local2.field_78 = float(0.0);
        local2.field_7C = float(1.0);
        exe::Vector4f_Transform(&local2.field_70, as<CommandTarget>(local2.items_2C), exe::Matrix_InvertOrthogonalScaledAffine(&local2.field_10C, &local2.field_CC));
        auto* object = &self->field_4F4;
        exe::function_5A1800(object, &local2.field_10, &local3);
        local2.field_68 = floatOf(object->field_4);
        checked::checkIteratorOwner(bitsOf(local2.field_10), addressOf(object));
        if (bitsOf(local2.field_14) != bitsOf(local2.field_68)) {
            checked::checkIteratorNode(bitsOf(local2.field_10), bitsOf(local2.field_14));
        }
        const s32 value_0 = local.field_0;
        const s32 value_58 = pointer<Object_13>(value_0)->field_58;
        local.field_8 = 0;
        if (value_58 > 0) {
            s32 value3 = 0;
            s32 value4{};
            s32 value_582{};
            do {
                if (callVirtual<bool>(unit_0, 23, {28})) {
                    auto* orCreate = exe::GuiManager_GetOrCreate(0);
                    local2.field_54 = orCreate->field_5C;
                    local2.field_58 = orCreate->field_60;
                    const double value5 = (double(local2.field_54) - g_E08890) * self->field_30 + self->field_54C;
                    local2.field_44 = float(value5);
                    const double value6 = (double(g_E08894) - local2.field_58) * self->field_34 + self->field_550;
                    local2.field_48 = float(value6);
                    self->field_554 = local2.field_44;
                    self->field_558 = local2.field_48;
                    auto* result = callVirtual<float*>(unit_0, 49, {&local2.field_C0});
                    local2.field_10 = *result;
                    auto* result2 = callVirtual<Object_15*>(unit_0, 49, {&local2.field_70});
                    local2.field_14 = result2->field_8;
                    local2.field_0 = float(double(local2.field_10) - self->field_554);
                    const double value_02 = local2.field_0;
                    const double value7 = float(double(local2.field_14) - self->field_558);
                    if (double(unit_0->markerRange) + 300.0 > float(std::sqrt(float(double(float(value7 * value7)) + float(value_02 * value_02))))) {
                        const double value8 = double(unit_0->markerRange);
                        local2.field_64 = local2.field_20;
                        local.field_0 = bitsOf(float(value8));
                        local2.field_68 = local2.field_28;
                        const double value_03 = floatOf(local.field_0);
                        exe::HudMap_BuildCaptureRadiusModel(self, float(value_03 / 500.0), &local2.field_64, s32(floatBits(1.07e+03f)), value_03, float(double(unit_0->field_7A0)), float(value_8 * 5000.0));
                    }
                }
                if (local3.field_4 == 0) {
                    auto* child_54 = pointer<Object_13>(value_0)->field_54.get();
                    auto* object2 = as<Object_17>(advance(child_54, value3));
                    auto* child_21C4 = g_E188A8->field_21C4.get();
                    const double value9 = float(double(child_21C4->field_74) * object2->field_8);
                    if (at<s32>(child_54, value3) == 0) {
                        const double value10 = value9 / 5000.0;
                        at<double>(&local, 0) = value10;
                        exe::HudMapScreen_AcquireLineModel(self, &local2.field_80, float(value10 + value_8), 7);
                        exe::HudMapScreen_AcquireLineModel(self, &local2.field_80, at<double>(&local, 0), 9);
                    }
                    else if (object2->field_0 == 1) {
                        const double value11 = value9 / 5000.0;
                        at<double>(&local, 0) = value11;
                        exe::HudMapScreen_AcquireLineModel(self, &local2.field_80, float(value11 + value_8), 3);
                        exe::HudMapScreen_AcquireLineModel(self, &local2.field_80, at<double>(&local, 0), 5);
                    }
                    else if (object2->field_0 == 2) {
                        const s32 value_4 = object2->field_4;
                        const double value12 = float(child_21C4->field_78 * value9) / 5000.0;
                        at<double>(&local, 0) = value12;
                        if (value_4 == 0) {
                            exe::HudMapScreen_AcquireLineModel(self, &local2.field_80, float(value12 + value_8), 11);
                            exe::HudMapScreen_AcquireLineModel(self, &local2.field_80, at<double>(&local, 0), 13);
                        }
                        else {
                            const s32 value_C = object2->field_C;
                            const s32 value_C2 = local2.field_C;
                            const s32 value_102 = local.field_10;
                            exe::HudMapScreen_AcquireConeModel(self, &local2.field_80, callVirtualFloat(unit_0, 50), float(value12 + value_8), value_102, value_C2, value_C, 11);
                            const s32 value13 = at<s32>(pointer<Object_13>(value_0)->field_54, value3 + 12);
                            const double value14 = at<double>(&local, 0);
                            exe::HudMapScreen_AcquireConeModel(self, &local2.field_80, callVirtualFloat(unit_0, 50), value14, 0, 0, value13, 13);
                        }
                    }
                }
                value4 = local.field_8 + 1;
                value3 += 32;
                value_582 = pointer<Object_13>(value_0)->field_58;
                local.field_8 = value4;
            } while (value4 < value_582);
        }
        if (local3.field_4 != 0) return;
    } while (false);
    u32 value15{};
    s32 value16{};
    bool yes{};
    do {
        void* p = &self->field_78;
        local2.field_4 = floatOf(self->field_7C);
        auto* result3 = exe::function_5A16F0(p, &local2.field_64, &local3);
        checked::checkIteratorOwner(at<u32>(result3, 0), addressOf(p));
        yes = result3->field_4 != s32(bitsOf(local2.field_4));
        if (!callVirtual<bool>(unit_0, 23, {69}) && !callVirtual<bool>(unit_0, 23, {70})) {
            if (!callVirtual<bool>(unit_0, 23, {9})) {
                value15 = 0u;
                value16 = 1;
                break;
            }
            value16 = 1;
        }
        else {
            value16 = 0;
        }
        value15 = 0x1000000u;
    } while (false);
    do {
        const bool isFormationFollower = exe::Unit_IsFormationFollower(unit_0);
        local.field_F = isFormationFollower;
        if (!yes && ((isFormationFollower && value15 >> 24 == yes) || unit_0->ownerSlot[value16] == 8)) {
            auto* object_18 = g_E188A8.get();
            if (object_18->field_1FE4 == 0) break;
            Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(object_18, object_18->field_18EC * 4 + 6348)), 40));
            if (unit_0->side.get() != recon) break;
        }
        s32 value17{};
        do {
            const s32 result4 = callVirtual<s32>(unit_0, 80);
            if (result4 == g_E188D8) {
                value17 = 2;
            }
            else {
                if (!yes) {
                    const s32 ownerSlot = unit_0->ownerSlot[1];
                    if (ownerSlot != 9 && ownerSlot != g_E188A8->field_18EC) {
                        value17 = 0;
                        break;
                    }
                }
                value17 = 1;
            }
        } while (false);
        local2.field_14 = float(0.06666667014360428);
        local2.field_44 = float(0.06666667014360428);
        local2.field_10 = float(0.48627451062202454);
        local2.field_54 = float(0.0784313753247261);
        local2.field_48 = float(0.1725490242242813);
        local2.field_18 = float(0.03529411926865578);
        local2.field_1C = float(0.800000011920929);
        local2.field_58 = float(0.2705882489681244);
        local2.field_5C = float(0.03529411926865578);
        local2.field_60 = float(0.800000011920929);
        local2.field_4C = float(0.3490196168422699);
        local2.field_50 = float(0.800000011920929);
        auto* result5 = callVirtual<WeaponDirector*>(unit_0, 69);
        if (value15 >> 24 != 0u && result5 && callVirtual<s32>(result5, 7 /* enabled */) != 0) {
            const s32 result6 = callVirtual<s32>(result5, 7 /* enabled */);
            if (pointer<HudMapArrowWidget>(result6)->field_5C != 0 && pointer<HudMapArrowWidget>(result6)->field_5D == 0 && pointer<HudMapArrowWidget>(result6)->field_60 == 0 && pointer<HudMapArrowWidget>(result6)->field_5E == 0 && exe::Recon_RelationIfIdentified(unit_0->side, result6) != 0) {
                const s32 acquireArrowWidget = exe::HudMapScreen_AcquireArrowWidget(self);
                auto* result7 = callVirtual<float*>(pointer<void>(result6), 49, {&local2.field_70});
                exe::HudMapArrowWidget_SetAiArrow(acquireArrowWidget, self, callVirtual<Object_5*>(unit_0, 49, {&local2.field_C0}), result7, &local2.field_10, value17);
            }
        }
        if (local.field_F == 0) {
            s32 filledSlotCount{};
            if (!result5) {
                filledSlotCount = 0;
            }
            else {
                auto* commandTarget = as<CommandTarget>(result5->guard);
                if (s32(result5->guard[0]) != 0) {
                    const s32 resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
                    if (!callVirtual<bool>(pointer<void>(resolveObject), 23, {2})) {
                        local.field_0 = 0;
                    }
                    else {
                        local.field_0 = exe::Recon_RelationIfIdentified(unit_0->side, resolveObject);
                    }
                    const s32 acquireArrowWidget2 = exe::HudMapScreen_AcquireArrowWidget(self);
                    auto* p2 = local.field_0 == 0 ? &local2.field_54 : &local2.field_10;
                    auto* result8 = callVirtual<float*>(pointer<void>(resolveObject), 49, {&local2.field_70});
                    exe::HudMapArrowWidget_SetAiArrow(acquireArrowWidget2, self, callVirtual<Object_5*>(unit_0, 49, {&local2.field_C0}), result8, p2, value17);
                }
                filledSlotCount = exe::WeaponDirector_FilledSlotCount(result5);
            }
            callVirtual(unit_0, 49, {&local2});
            local.field_8 = 0;
            if (filledSlotCount > 0) {
                local.field_0 = addressOf(&result5->field_68);
                s32 relationIfIdentified{};
                double value_05{};
                double z{};
                s32 acquireArrowWidget3{};
                s32 value18{};
                double value_42{};
                s32 result10{};
                s32 value19{};
                s32 resolveObject2{};
                float* p3{};
                float* result11{};
                s32 value_04{};
                s32 result12{};
                Object_23* slotHasMoveOnPathPath{};
                s32 value20{};
                Vec3* result13{};
                s32 result14{};
                s32 value21{};
                Vec3* result9{};
                do {
                    do {
                        if (callVirtual<bool>(result5, 8, {local.field_8})) {
                            value_04 = local.field_0;
                            value20 = at<u16>(pointer<Object_13>(value_04), -16);
                            value21 = at<u16>(pointer<Object_13>(value_04), -14);
                            local2.field_34 = at<float>(pointer<Object_13>(value_04), -8);
                            local2.field_38 = at<float>(pointer<Object_13>(value_04), -4);
                            value_05 = pointer<Object_13>(value_04)->field_0;
                            part<u16>(local2.items_2C, 0) = u16(value20);
                            value18 = at<s32>(pointer<Object_13>(value_04), -12);
                            local2.field_3C = float(value_05);
                            value_42 = pointer<Object_13>(value_04)->field_4;
                            local2.field_2E = u16(value21);
                            local2.field_30 = value18;
                            local2.field_40 = float(value_42);
                            if (s32(local2.items_2C[0]) == 0) {
                                if (s32(local2.items_2C[1]) == 0) {
                                    slotHasMoveOnPathPath = exe::WeaponDirector_SlotHasMoveOnPathPath(result5, local.field_8);
                                    if (!slotHasMoveOnPathPath) break;
                                    result14 = callVirtual<s32>(slotHasMoveOnPathPath, 5);
                                    if (result14 < 0 || result14 >= exe::function_59CAC0(callVirtual<s32>(slotHasMoveOnPathPath, 2))) break;
                                    local.field_10 = exe::HudMapScreen_AcquireArrowWidget(self);
                                    result10 = callVirtual<s32>(slotHasMoveOnPathPath, 2);
                                    exe::HudMapArrowWidget_SetWaypointPath(local.field_10, self, &local2, result10, result14, &local2.field_44, value17);
                                    result12 = exe::function_59CAC0(callVirtual<s32>(slotHasMoveOnPathPath, 2));
                                    result9 = exe::function_59CAE0(callVirtual<s32>(slotHasMoveOnPathPath, 2), &local2.field_70, result12 - 1);
                                    local2.field_0 = result9->x;
                                    local2.field_4 = result9->y;
                                    z = result9->z;
                                }
                                else {
                                    acquireArrowWidget3 = exe::HudMapScreen_AcquireArrowWidget(self);
                                    local2.field_20 = local2.field_34;
                                    local2.field_24 = local2.field_38;
                                    local2.field_28 = local2.field_3C;
                                    exe::HudMapArrowWidget_SetAiArrow(acquireArrowWidget3, self, &local2, &local2.field_20, &local2.field_44, value17);
                                    local2.field_0 = local2.field_34;
                                    local2.field_4 = local2.field_38;
                                    z = local2.field_3C;
                                }
                            }
                            else {
                                resolveObject2 = exe::CommandTarget_ResolveObject(as<CommandTarget>(local2.items_2C));
                                local.field_10 = callVirtual<s32>(result5, 11 /* GetFireTarget */);
                                if (!callVirtual<bool>(pointer<void>(resolveObject2), 23, {2})) {
                                    relationIfIdentified = 0;
                                }
                                else {
                                    relationIfIdentified = exe::Recon_RelationIfIdentified(unit_0->side, resolveObject2);
                                }
                                local2.field_C = exe::HudMapScreen_AcquireArrowWidget(self);
                                p3 = relationIfIdentified != 0 ? (resolveObject2 == local.field_10 ? &local2.field_10 : &local2.field_44) : &local2.field_54;
                                result11 = callVirtual<float*>(pointer<void>(resolveObject2), 49, {&local2.field_C0});
                                exe::HudMapArrowWidget_SetAiArrow(local2.field_C, self, &local2, result11, p3, value17);
                                result13 = callVirtual<Vec3*>(pointer<void>(resolveObject2), 49, {&local2.field_64});
                                local2.field_0 = result13->x;
                                local2.field_4 = result13->y;
                                z = result13->z;
                            }
                            local2.field_8 = float(z);
                        }
                    } while (false);
                    local.field_0 += 28;
                    value19 = local.field_8 + 1;
                    local.field_8 = value19;
                } while (value19 < filledSlotCount);
            }
        }
    } while (false);
    auto* result15 = callVirtual<Object_24*>(unit_0, 12);
    if (!result15) return;
    auto* child_8 = result15->field_8.get();
    if (child_8) {
        auto* object_182 = g_E188A8.get();
        Recon* recon2 = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(object_182, object_182->field_18EC * 4 + 6348)), 40));
        if (unit_0->side.get() == recon2) {
            const s32 acquireArrowWidget4 = exe::HudMapScreen_AcquireArrowWidget(self);
            exe::HudMapArrowWidget_SetLine(acquireArrowWidget4, self, advance(child_8, 28), advance(child_8, 40), child_8->field_34);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudMapScreen_BuildUnitOrderOverlays), "auto_menu", "HudMapScreen_BuildUnitOrderOverlays", GAME_MEMBER(HudMapScreen_BuildUnitOrderOverlays)},
};
extern "C" const x32::Fn k3a_005A9DB0 = GAME_MEMBER(HudMapScreen_BuildUnitOrderOverlays); extern "C" void k3_005A9DB0(x32::Cpu& c) { k3a_005A9DB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
