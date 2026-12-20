// xmenu5c0f20f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5c0f20f_calls.h"

namespace game::xmenu5c0f20f {
namespace {
// 5C0F20
// to polish: block left with break, long
GlobalConfig* HudMinimapScreen_Update(HudMinimapScreen* self, float x1) {
    exe::HudMinimapScreen_SelectNearbyCapturePoint(self);
    auto* child_60 = self->field_60.get();
    Object_4 local{};
    struct { Object_5 part; u8 rest[12]; } local2_{};
    Object_5& local2 = local2_.part;
    if (!self->nearbyCapturePoint) {
        if (callVirtual<bool>(child_60, 14)) {
            if (self->field_169 == 0) {
                self->field_16C = 0.0f;
                self->field_169 = 1;
            }
            self->field_16C += x1;
            local.field_0 = g_F876A4 * 4.0f;
            local.field_C = float(std::sin(double(local.field_0)));
            auto* child_54 = self->field_54.get();
            local2.field_54 = 1.0f;
            local2.field_58 = 1.0f;
            local2.field_5C = 1.0f;
            local.field_C = local.field_C * 0.5f + 0.5f;
            local2.field_60 = local.field_C;
            callVirtual(child_54, 20, {&local2.field_54});
            const float x_16C = self->field_16C;
            local.field_0 = x_16C;
            if (0.25f > x_16C) {
                local.field_10 = local.field_C * 0.1f + 1.0f;
                local.field_C = local.field_0 * 4.0f;
                const float x = !(1.0f > local.field_C) ? 1.0f : local.field_C;
                auto* child_542 = self->field_54.get();
                local.field_C = x;
                local2.field_20 = 1.0f - local.field_C;
                local.field_8 = local2.field_20 * local.field_10;
                const float x_8 = local.field_8;
                local2.field_0 = x_8;
                local2.field_4 = bitsOf(x_8);
                callVirtual(child_542, 18, {&local2});
                auto* child_58 = self->field_58.get();
                const float x_82 = local.field_8;
                local2.field_0 = x_82;
                local2.field_4 = bitsOf(x_82);
                callVirtual(child_58, 18, {&local2});
                auto* child_5C = self->field_5C.get();
                const float x_83 = local.field_8;
                local2.field_0 = x_83;
                local2.field_4 = bitsOf(x_83);
                callVirtual(child_5C, 18, {&local2});
                callVirtual(self->guiWidget_1AC.get(), 13 /* SetVisible */, {1});
                auto* guiWidget_1AC = self->guiWidget_1AC.get();
                const float x_20 = local2.field_20;
                local.field_0 = (1.8e+02f - 6e+01f * x_20) / 1.8e+02f * 3.1415927f;
                const s32 value_0 = bitsOf(local.field_0);
                local.field_0 = x_20 * 0.33333334f;
                exe::GuiWidget_SetQuadFloats(guiWidget_1AC, local.field_0, value_0, 0, 1.0f);
                const float x_202 = local2.field_20;
                auto* guiWidget_1A8 = self->guiWidget_1A8.get();
                local.field_0 = self->field_17C * x_202;
                const s32 value_02 = bitsOf(local.field_0);
                local.field_0 = x_202 * self->field_178 * 6e+01f / 3.6e+02f;
                exe::GuiWidget_SetQuadFloats(guiWidget_1A8, local.field_0, 0x40490fdb, 0, value_02);
                const float x_203 = local2.field_20;
                auto* guiWidget_1A4 = self->guiWidget_1A4.get();
                local.field_0 = self->field_178 * x_203;
                const s32 value_03 = bitsOf(local.field_0);
                local.field_0 = x_203 * self->field_17C * 6e+01f / 3.6e+02f;
                exe::GuiWidget_SetQuadFloats(guiWidget_1A4, local.field_0, 0x40490fdb, 0, value_03);
            }
            else {
                callVirtual(self->field_60.get(), 13, {0});
                self->field_169 = 0;
                self->field_16C = 0.0f;
                self->field_178 = 0.0f;
                self->field_17C = 0.0f;
            }
        }
    }
    else {
        self->field_169 = 0;
        callVirtual(child_60, 13, {1});
        self->field_16C += x1;
        callVirtual(self->field_54.get(), 34, {self->nearbyCapturePoint->field_7AC, 0, 1.0f});
        local.field_0 = g_F876A4 * 4.0f;
        local.field_C = float(std::sin(double(local.field_0)));
        auto* child_543 = self->field_54.get();
        local2.field_54 = 1.0f;
        local2.field_58 = 1.0f;
        local2.field_5C = 1.0f;
        local.field_C = local.field_C * 0.5f + 0.5f;
        local2.field_60 = local.field_C;
        callVirtual(child_543, 20, {&local2.field_54});
        local.field_4 = exe::CommandBuilding_CaptureRingFill(self->nearbyCapturePoint);
        local.field_0 = local.field_C * 0.1f + 1.0f;
        local.field_C = self->field_16C * 4.0f;
        const float x2 = !(1.0f > local.field_C) ? 1.0f : local.field_C;
        auto* child_544 = self->field_54.get();
        local.field_18 = x2;
        local.field_8 = local.field_18 * local.field_0;
        const float x_84 = local.field_8;
        local2.field_0 = x_84;
        local2.field_4 = bitsOf(x_84);
        callVirtual(child_544, 18, {&local2});
        auto* child_582 = self->field_58.get();
        const float x_85 = local.field_8;
        local2.field_0 = x_85;
        local2.field_4 = bitsOf(x_85);
        callVirtual(child_582, 18, {&local2});
        auto* child_5C2 = self->field_5C.get();
        const float x_86 = local.field_8;
        local2.field_0 = x_86;
        local2.field_4 = bitsOf(x_86);
        callVirtual(child_5C2, 18, {&local2});
        callVirtual(self->guiWidget_1AC.get(), 13 /* SetVisible */, {1});
        auto* guiWidget_1AC2 = self->guiWidget_1AC.get();
        const float x_18 = local.field_18;
        local.field_0 = (1.8e+02f - 6e+01f * x_18) / 1.8e+02f * 3.1415927f;
        const s32 value_04 = bitsOf(local.field_0);
        local.field_0 = x_18 * 0.33333334f;
        exe::GuiWidget_SetQuadFloats(guiWidget_1AC2, local.field_0, value_04, 0, 1.0f);
        callVirtual(self->guiWidget_1A4.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_1A8.get(), 13 /* SetVisible */, {0});
        const float x_4 = local.field_4;
        if (x_4 != 0.0f) {
            auto* guiWidget_1A42 = self->guiWidget_1A4.get();
            if (x_4 > 0.0f) {
                self->field_178 = x_4;
                self->field_17C = 0.0f;
                callVirtual(guiWidget_1A42, 13 /* SetVisible */, {0});
                callVirtual(self->guiWidget_1A8.get(), 13 /* SetVisible */, {1});
                const s32 value_178 = bitsOf(self->field_178);
                auto* guiWidget_1A82 = self->guiWidget_1A8.get();
                local.field_0 = local.field_4 * 6e+01f / 3.6e+02f;
                exe::GuiWidget_SetQuadFloats(guiWidget_1A82, local.field_0, 0x40490fdb, 0, value_178);
            }
            else if (0.0f > x_4) {
                const float x3 = -0.0f - x_4;
                self->field_17C = x3;
                self->field_178 = 0.0f;
                local.field_0 = x3;
                callVirtual(guiWidget_1A42, 13 /* SetVisible */, {1});
                callVirtual(self->guiWidget_1A8.get(), 13 /* SetVisible */, {0});
                const s32 value_17C = bitsOf(self->field_17C);
                auto* guiWidget_1A43 = self->guiWidget_1A4.get();
                local.field_0 = local.field_0 * 6e+01f / 3.6e+02f;
                exe::GuiWidget_SetQuadFloats(guiWidget_1A43, local.field_0, 0x40490fdb, 0, value_17C);
            }
            else {
                callVirtual(guiWidget_1A42, 13 /* SetVisible */, {0});
                callVirtual(self->guiWidget_1A8.get(), 13 /* SetVisible */, {0});
            }
        }
    }
    s32 controlledVehicle = exe::Game_GetControlledVehicle();
    auto* globalConfig = g_E188A8.get();
    auto* globalConfig_18EC = globalConfig->globalConfig_18EC.get();
    local.field_24 = controlledVehicle;
    if (s32(addressOf(globalConfig_18EC)) < 0 || s32(addressOf(globalConfig_18EC)) > 7 || controlledVehicle == 0) {
        return globalConfig_18EC;
    }
    auto* singleton = exe::GlobalConfig_GetSingleton(globalConfig);
    local.field_0 = singleton->field_70;
    auto* singleton2 = exe::GlobalConfig_GetSingleton(0);
    const s32 worldValid = pointer<EntityPose>(controlledVehicle)->worldValid;
    local2.field_50 = singleton2->field_6C;
    const float x_0 = local.field_0;
    local2.field_30 = x_0 * x_0;
    const float x_50 = local2.field_50;
    local2.field_20 = x_50 * x_50;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(controlledVehicle, singleton2);
    local2.field_38 = pointer<EntityPose>(controlledVehicle)->field_FC;
    local2.field_3C = pointer<EntityPose>(controlledVehicle)->field_100;
    local2.field_40 = pointer<EntityPose>(controlledVehicle)->field_104;
    local2.field_24 = exe::ControlledTarget(g_E188D8);
    auto* globalConfig2 = g_E188A8.get();
    s32 value_C = at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(globalConfig2, s32(globalConfig2->globalConfig_18EC.address) * 4 + 6348)), 48)), 3596);
    local.field_C = floatOf(value_C);
    if (value_C != 0) {
        s32 construct{};
        s32 value_4{};
        s32 allocate2{};
        s32 value{};
        float lengthSquared2{};
        Vec3* worldPositionRefreshed{};
        do {
            do {
                value_4 = pointer<Object_18>(value_C)->field_8->field_4;
                if (pointer<EntityPose>(value_4)->field_5C != 0 && pointer<EntityPose>(value_4)->field_5D == 0 && pointer<EntityPose>(value_4)->field_60 == 0 && pointer<EntityPose>(value_4)->field_5E == 0 && controlledVehicle != value_4 && callVirtual<bool>(pointer<void>(value_4), 23, {5}) && callVirtual<bool>(pointer<void>(value_4), 46)) {
                    if (value_4 != local2.field_24) {
                        worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(value_4);
                        local.field_0 = local2.field_38 - worldPositionRefreshed->x;
                        local.field_10 = local2.field_3C - worldPositionRefreshed->y;
                        local2.field_1C = local2.field_40 - worldPositionRefreshed->z;
                        local2.field_44.field_0 = local.field_0;
                        local2.field_48 = local.field_10;
                        local2.field_4C = local2.field_1C;
                        lengthSquared2 = exe::Vector3f_LengthSquared(&local2.field_44);
                        if (!(local2.field_30 >= lengthSquared2)) break;
                    }
                    value = addressOf(&self->markers);
                    local2.field_4 = self->field_FC;
                    local.field_0 = floatOf(value_4);
                    local2.field_0 = floatOf(value);
                    if (exe::function_5BCC00(exe::HudMinimapIconMap_Find(value, &local2.field_8, &local), &local2)) {
                        allocate2 = addressOf(allocate(12u));
                        local2.field_28 = floatOf(allocate2);
                        if (allocate2 == 0) {
                            construct = 0;
                        }
                        else {
                            construct = exe::HudMinimapIconEntry_Construct(allocate2, value_4);
                        }
                        local.field_0 = floatOf(value_4);
                        *exe::STL_HudMinimapIconMap_Subscript(value, &local) = construct;
                        exe::Observer_RegisterPair(value_4, &self->observer);
                        value_C = bitsOf(local.field_C);
                    }
                    controlledVehicle = local.field_24;
                }
            } while (false);
            value_C = pointer<Object_18>(value_C)->field_4;
            local.field_C = floatOf(value_C);
        } while (value_C != 0);
        globalConfig2 = g_E188A8.get();
    }
    auto* transform_19FC = globalConfig2->transform_19FC.get();
    const s32 value2 = transform_19FC->flags & 2;
    local.field_C = 8e+01f / local2.field_50;
    if (value2 == 0) {
        exe::Transform_RefreshWorldMatrix(transform_19FC);
        globalConfig2 = g_E188A8.get();
    }
    auto* transform_19FC2 = globalConfig2->transform_19FC.get();
    if (!(transform_19FC2->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_19FC2);
    local.field_0 = transform_19FC2->field_110;
    local.field_10 = transform_19FC->field_118;
    local.field_0 = float(std::atan2(double(local.field_0), double(local.field_10)));
    auto* child_4C = self->field_4C.get();
    local.field_14 = -local.field_0;
    callVirtual(child_4C, 24, {1});
    callVirtual(self->field_4C.get(), 13, {1});
    auto* child_4C2 = self->field_4C.get();
    local.field_8 = -local.field_14;
    callVirtual(child_4C2, 17, {local.field_8});
    callVirtual(self->field_50.get(), 24, {1});
    callVirtual(self->field_50.get(), 13, {1});
    callVirtual(self->field_50.get(), 17, {local.field_8});
    auto* child_48 = self->field_48.get();
    const float result = callVirtualFloat(pointer<void>(local.field_24), 50);
    local.field_0 = result - local.field_14 + 1.570796f;
    callVirtual(child_48, 17, {local.field_0});
    auto* globalConfig3 = g_E188A8.get();
    const s32 value3 = at<s32>(pointer<u8>(at<s32>(globalConfig3, s32(globalConfig3->globalConfig_18EC.address) * 4 + 6348)), 40);
    s32 value_2C = at<s32>(pointer<u8>(self->field_FC), 0);
    auto* child_28 = &self->markers;
    local.field_0 = floatOf(value3);
    local2.field_2C = value_2C;
    local2.field_28 = floatOf(addressOf(child_28));
    s32 value_C2{};
    float x_70{};
    float x_74{};
    s32 value4{};
    s32 value5{};
    float x_78{};
    float x_502{};
    GuiWidget* guiWidget_8{};
    float x_10{};
    s32 value6{};
    float x4{};
    s32 value7{};
    s32 value_24{};
    GlobalConfig* globalConfig4{};
    float x_A0{};
    Object_17* object{};
    float x_A4{};
    float x_102{};
    float x_A8{};
    float x_38{};
    float x_103{};
    GuiWidget* guiWidget_82{};
    s32 value_42{};
    s32 value8{};
    s32 value9{};
    float x_C{};
    float x_40{};
    float result2{};
    float x_3C{};
    Vec3* result3{};
    for (;;) {
        const s32 value_FC = self->field_FC;
        checked::checkIteratorOwner(addressOf(child_28), addressOf(&self->markers));
        if (value_2C == value_FC) break;
        bool leave = false;
        do {
            checked::checkIteratorNode(addressOf(child_28), value_2C);
            value_C2 = pointer<Object_23>(value_2C)->field_C;
            if (pointer<EntityPose>(value_C2)->field_5C != 0 && pointer<EntityPose>(value_C2)->field_5D == 0 && pointer<EntityPose>(value_C2)->field_60 == 0 && pointer<EntityPose>(value_C2)->field_5E == 0 && local.field_24 != value_C2) {
                value7 = s32(bitsOf(local.field_0)) * 52;
                object = pointer<Object_17>(value7 + value_C2 + 488);
                if (at<u8>(pointer<EntityPose>(value_C2), value7 + 504) == 0) {
                    value_42 = object->field_4;
                }
                else {
                    value_42 = object->field_8;
                }
                if (value_42 >= 1) {
                    if (value_C2 != local2.field_24) {
                        result3 = callVirtual<Vec3*>(pointer<void>(value_C2), 49, {&local2.field_54});
                        local2.field_A0 = local2.field_38 - result3->x;
                        local2.field_A4 = local2.field_3C - result3->y;
                        local2.field_A8 = local2.field_40 - result3->z;
                        x_A0 = local2.field_A0;
                        x_A4 = local2.field_A4;
                        x_A8 = local2.field_A8;
                        local.field_10 = x_A0 * x_A0 + x_A4 * x_A4 + x_A8 * x_A8;
                        if (local.field_10 > local2.field_30) break;
                    }
                    checked::checkIterator(u32(value_2C) != at<u32>(child_28, 4));
                    x_10 = pointer<Object_23>(value_2C)->field_10;
                    callVirtual(pointer<void>(pointer<Object_24>(bitsOf(x_10))->field_4), 49, {&local2.field_10});
                    x_38 = local2.field_38;
                    local2.field_70 = x_38 - local2.field_10;
                    local2.field_74 = local2.field_3C - local2.field_14;
                    x_40 = local2.field_40;
                    local2.field_78 = x_40 - local2.field_18;
                    x_70 = local2.field_70;
                    x_74 = local2.field_74;
                    x_78 = local2.field_78;
                    local.field_10 = x_70 * x_70 + x_74 * x_74 + x_78 * x_78;
                    x_102 = local.field_10;
                    if (x_102 > local2.field_20) {
                        local.field_10 = std::sqrt(x_102);
                        local.field_10 = local.field_10;
                        x_38 = local2.field_38;
                        local2.field_64 = local2.field_10 - x_38;
                        x_3C = local2.field_3C;
                        local2.field_68 = local2.field_14 - x_3C;
                        x_40 = local2.field_40;
                        local2.field_6C = local2.field_18 - x_40;
                        x_502 = local2.field_50;
                        local2.field_94 = local2.field_64 * x_502;
                        local2.field_98 = local2.field_68 * x_502;
                        local2.field_9C = x_502 * local2.field_6C;
                        x_103 = local.field_10;
                        local2.field_88 = local2.field_94 / x_103;
                        local2.field_8C = local2.field_98 / x_103;
                        local2.field_90 = local2.field_9C / x_103;
                        local2.field_44.field_0 = local2.field_88 + x_38;
                        local2.field_48 = x_3C + local2.field_8C;
                        local2.field_4C = local2.field_90 + x_40;
                        local2.field_10 = local2.field_44.field_0;
                        local2.field_14 = local2.field_48;
                        local2.field_18 = local2.field_4C;
                    }
                    x_C = local.field_C;
                    local.field_18 = (local2.field_10 - x_38) * x_C;
                    local.field_8 = x_C * (local2.field_18 - x_40);
                    if (local.field_14 != 0.0f) {
                        local2.field_8 = local.field_18;
                        local.field_1C = float(std::cos(double(local.field_14)));
                        local.field_10 = local.field_1C;
                        local2.field_34 = float(std::sin(double(local.field_14)));
                        local.field_18 = local2.field_34 * local.field_8 + local.field_10 * local.field_18;
                        local.field_4 = float(std::sin(double(local.field_14)));
                        local.field_10 = local.field_4;
                        local2.field_1C = float(std::cos(double(local.field_14)));
                        local.field_8 = local2.field_1C * local.field_8 - local.field_10 * local2.field_8;
                    }
                    value_24 = local2.field_24;
                    if (value_24 != 0 && (pointer<Object_24>(bitsOf(x_10))->field_4 == value_24 || (callVirtual<bool>(pointer<void>(pointer<Object_24>(bitsOf(x_10))->field_4), 23, {15}) && at<s32>(pointer<u8>(pointer<Object_24>(bitsOf(x_10))->field_4), 2516) == value_24))) {
                        local.field_23 = 1;
                    }
                    else {
                        local.field_23 = 0;
                    }
                    x4 = pointer<Object_24>(bitsOf(x_10))->field_4 != local.field_24 ? (local.field_23 == 0 ? -1.0f : -2.0f) : -4.0f;
                    do {
                        guiWidget_8 = pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get();
                        local2.field_84 = x4;
                        local2.field_7C = local.field_18 * 0.0009765625f;
                        local2.field_80 = -local.field_8 / 768.0f;
                        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget_8, &local2.field_7C);
                        guiWidget_82 = pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get();
                        local.field_8 = floatOf(guiWidget_82->table);
                        result2 = callVirtualFloat(pointer<void>(value_C2), 20);
                        value5 = at<s32>(pointer<u8>(bitsOf(local.field_8)), 68);
                        local.field_10 = 1.5707964f - (result2 + local.field_14);
                        call(u32(value5), guiWidget_82, {local.field_10});
                        if (local.field_23 != 0) {
                            globalConfig4 = g_E188A8.get();
                            value9 = at<s32>(pointer<u8>(at<s32>(globalConfig4, s32(globalConfig4->globalConfig_18EC.address) * 4 + 6348)), 40);
                            if (at<s32>(pointer<u8>(pointer<Object_24>(bitsOf(x_10))->field_4), 84) != value9) {
                                value8 = g_E198C4->field_58 + 208;
                                callVirtual(pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get(), 20 /* SetColor */, {value8});
                                break;
                            }
                        }
                        value4 = g_E198C4->field_58 + 208;
                        if (exe::Vector4_ExactEquals(callVirtual<Vector4*>(pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get(), 21 /* GetCurrentColor */, {&local2.field_AC}), value4)) {
                            value6 = at<s32>(pointer<u8>(pointer<Object_24>(bitsOf(x_10))->field_4), 84);
                            if (value6 == 0) {
                                value8 = g_E198C4->field_58 + 144;
                                callVirtual(pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get(), 20 /* SetColor */, {value8});
                            }
                            else {
                                if (value6 == 1) {
                                    callVirtual(pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get(), 20 /* SetColor */, {g_E198C4->field_58 + 128});
                                    exe::function_5BCF70(&local2.field_28);
                                    value_2C = local2.field_2C;
                                    child_28 = pointer<HudMinimapIconMap>(bitsOf(local2.field_28));
                                    leave = true;
                                    break;
                                }
                                if (value6 == 2) {
                                    value8 = g_E198C4->field_58 + 192;
                                    callVirtual(pointer<Object_24>(bitsOf(x_10))->guiWidget_8.get(), 20 /* SetColor */, {value8});
                                }
                            }
                        }
                    } while (false);
                    if (leave) break;
                    exe::function_5BCF70(&local2.field_28);
                    value_2C = local2.field_2C;
                    child_28 = pointer<HudMinimapIconMap>(bitsOf(local2.field_28));
                    leave = true;
                    break;
                }
            }
        } while (false);
        if (leave) continue;
        checked::checkIterator(u32(value_2C) != at<u32>(child_28, 4));
        const float x_104 = pointer<Object_23>(value_2C)->field_10;
        if (bitsOf(x_104) != 0u) callVirtual(pointer<void>(bitsOf(x_104)), 0, {1});
        exe::function_5BCF70(&local2.field_28);
        exe::function_5BF810(&self->markers, &local2, child_28, value_2C);
        exe::Observer_UnregisterPair(value_C2, &self->observer);
        value_2C = local2.field_2C;
        child_28 = pointer<HudMinimapIconMap>(bitsOf(local2.field_28));
    }
    self->lastUsed = -1;
    self->field_158 = -1;
    self->field_15C = -1;
    self->field_160 = -1;
    self->field_164 = -1;
    auto* globalConfig5 = g_E188A8.get();
    s32 result4 = exe::function_8DA180(at<s32>(globalConfig5, s32(globalConfig5->globalConfig_18EC.address) * 4 + 8612));
    s32 value_05 = at<s32>(pointer<u8>(pointer<Object_27>(result4)->field_4), 0);
    local.field_10 = floatOf(result4);
    float x_3C2{};
    float x5{};
    bool yes{};
    s32 table{};
    float x_02{};
    float x_87{};
    float x_48{};
    Object_16* object2{};
    float x_4C{};
    s32 value_44{};
    s32 value_442{};
    s32 table3{};
    float x_503{};
    s32 table4{};
    s32 value_242{};
    s32 value_2C2{};
    bool leave2{};
    s32 value11{};
    GuiWidget* guiWidget_4{};
    GuiWidget* guiWidget_42{};
    bool leave3{};
    s32 value12{};
    Object_28* acquireMarker{};
    float x_30{};
    float x_382{};
    s32 table2{};
    float x_88{};
    float result5{};
    float x_C2{};
    GuiWidget* guiWidget_43{};
    GuiWidget* guiWidget_44{};
    s32 value_58{};
    float x_402{};
    s32 value10{};
    for (;;) {
        auto* globalConfig6 = g_E188A8.get();
        const s32 value13 = at<s32>(globalConfig6, s32(globalConfig6->globalConfig_18EC.address) * 4 + 8612);
        local2.field_4 = value_05;
        const s32 result6 = exe::function_8DA180(value13);
        const s32 value_45 = pointer<Object_27>(result6)->field_4;
        checked::checkIterator(result4 == result6);
        if (value_05 == value_45) break;
        checked::checkIterator(u32(value_05) != at<u32>(pointer<u8>(result4), 4));
        s32 value_8 = pointer<Object_23>(value_05)->field_8;
        local.field_24 = value_8;
        if (exe::Objective_IsShownInHud(value_8) && exe::Objective_IsActive(value_8)) {
            s32 value_06 = at<s32>(pointer<u8>(pointer<EntityPose>(value_8)->field_20.field_4), 0);
            local2.field_2C = value_06;
            const u32 entryOwner = u32(value_8) + 32;
            for (;;) {
                object2 = pointer<Object_16>(value_8 + 32);
                value_44 = object2->field_4;
                checked::checkIteratorOwner(entryOwner, addressOf(object2));
                if (value_06 == value_44) break;
                checked::checkIteratorNode(entryOwner, value_06);
                value10 = at<s32>(pointer<u8>(local2.field_2C), 8);
                if (exe::ObjectiveEntry_IsRevealedToLocalSide_Provisional(value10)) {
                    table = pointer<EntityPose>(value10)->table;
                    if (table == 0 || !exe::Unit_IsLocalPlayerUnit(callVirtual<s32>(pointer<void>(table), 80))) {
                        exe::ObjectiveEntry_GetPosition(value10, &local2.field_10);
                        x_382 = local2.field_38;
                        local2.field_44.field_0 = x_382 - local2.field_10;
                        local2.field_48 = local2.field_3C - local2.field_14;
                        x_402 = local2.field_40;
                        local2.field_4C = x_402 - local2.field_18;
                        x_02 = local2.field_44.field_0;
                        x_48 = local2.field_48;
                        x_4C = local2.field_4C;
                        local2.field_30 = x_02 * x_02 + x_48 * x_48 + x_4C * x_4C;
                        x_30 = local2.field_30;
                        if (x_30 > local2.field_20) {
                            local2.field_8 = std::sqrt(x_30);
                            local2.field_8 = local2.field_8;
                            x_382 = local2.field_38;
                            local2.field_88 = local2.field_10 - x_382;
                            x_3C2 = local2.field_3C;
                            local2.field_8C = local2.field_14 - x_3C2;
                            x_402 = local2.field_40;
                            local2.field_90 = local2.field_18 - x_402;
                            x_503 = local2.field_50;
                            local2.field_94 = local2.field_88 * x_503;
                            local2.field_98 = local2.field_8C * x_503;
                            local2.field_9C = x_503 * local2.field_90;
                            x_88 = local2.field_8;
                            local2.field_64 = local2.field_94 / x_88;
                            local2.field_68 = local2.field_98 / x_88;
                            local2.field_6C = local2.field_9C / x_88;
                            local2.field_70 = local2.field_64 + x_382;
                            local2.field_74 = x_3C2 + local2.field_68;
                            local2.field_78 = local2.field_6C + x_402;
                            local2.field_10 = local2.field_70;
                            local2.field_14 = local2.field_74;
                            local2.field_18 = local2.field_78;
                        }
                        x_C2 = local.field_C;
                        local.field_4 = (local2.field_10 - x_382) * x_C2;
                        local.field_1C = x_C2 * (local2.field_18 - x_402);
                        if (local.field_14 != 0.0f) {
                            local.field_0 = local.field_4;
                            local.field_8 = float(std::cos(double(local.field_14)));
                            local2.field_8 = local.field_8;
                            local2.field_1C = float(std::sin(double(local.field_14)));
                            local.field_4 = local2.field_1C * local.field_1C + local2.field_8 * local.field_4;
                            local.field_18 = float(std::sin(double(local.field_14)));
                            local2.field_8 = local.field_18;
                            local2.field_34 = float(std::cos(double(local.field_14)));
                            local.field_1C = local.field_1C * local2.field_34 - local.field_0 * local2.field_8;
                        }
                        acquireMarker = exe::HudMinimapScreen_AcquireMarker(self, pointer<EntityPose>(value10)->table);
                        guiWidget_43 = acquireMarker->guiWidget_4.get();
                        yes = local2.field_30 > local2.field_20;
                        leave3 = false;
                        leave2 = false;
                        do {
                            callVirtual(guiWidget_43, 34, {yes, 0, 1.0f});
                            table3 = pointer<EntityPose>(value10)->table;
                            if (table3 == 0) {
                                if (at<s32>(pointer<u8>(local.field_24), 24) != table3) break;
                            }
                            else {
                                value_242 = local2.field_24;
                                if ((value_242 != 0 && table3 == value_242) || (callVirtual<bool>(pointer<void>(table3), 23, {15}) && at<s32>(pointer<u8>(pointer<EntityPose>(value10)->table), 2516) == local2.field_24)) {
                                    guiWidget_42 = acquireMarker->guiWidget_4.get();
                                    value11 = at<s32>(pointer<u8>(guiWidget_42->table), 80);
                                    value12 = g_E198C4->field_58 + 208;
                                    leave3 = true;
                                    break;
                                }
                                if (at<s32>(pointer<u8>(local.field_24), 24) != 0) break;
                            }
                            value12 = g_E198C4->field_58 + 160;
                            leave2 = true;
                            break;
                        } while (false);
                        if (!leave3 && !leave2) {
                            value_58 = g_E198C4->field_58;
                            value12 = value_58 + 176;
                        }
                        if (!leave3) {
                            guiWidget_42 = acquireMarker->guiWidget_4.get();
                            value11 = at<s32>(pointer<u8>(guiWidget_42->table), 80);
                        }
                        call(u32(value11), guiWidget_42, {value12});
                        x5 = at<s32>(pointer<u8>(local.field_24), 24) != 0 ? -8.0f : -9.0f;
                        guiWidget_44 = acquireMarker->guiWidget_4.get();
                        local2.field_84 = x5;
                        local2.field_7C = local.field_4 * 0.0009765625f;
                        local2.field_80 = -local.field_1C / 768.0f;
                        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget_44, &local2.field_7C);
                        table4 = pointer<EntityPose>(value10)->table;
                        guiWidget_4 = acquireMarker->guiWidget_4.get();
                        if (table4 == 0) {
                            value_442 = at<s32>(pointer<u8>(guiWidget_4->table), 68);
                            x_87 = 0.0f;
                        }
                        else {
                            table2 = guiWidget_4->table;
                            result5 = callVirtualFloat(pointer<void>(table4), 20);
                            value_442 = pointer<Object_29>(table2)->field_44;
                            local2.field_8 = 1.5707964f - (result5 + local.field_14);
                            x_87 = local2.field_8;
                        }
                        call(u32(value_442), guiWidget_4, {x_87});
                    }
                }
                value_2C2 = local2.field_2C;
                checked::checkIterator(u32(value_2C2) != at<u32>(pointer<u8>(entryOwner), 4));
                value_06 = pointer<Object_23>(value_2C2)->field_0;
                value_8 = local.field_24;
                local2.field_2C = value_06;
            }
        }
        const s32 value_43 = local2.field_4;
        result4 = bitsOf(local.field_10);
        checked::checkIterator(u32(value_43) != at<u32>(pointer<u8>(result4), 4));
        value_05 = pointer<Object_23>(value_43)->field_0;
    }
    exe::MapPingList_PruneExpired(g_E188A8->mapPingList_21C8);
    auto* mapPingList_21C8 = g_E188A8->mapPingList_21C8.get();
    s32 value_07 = at<s32>(pointer<u8>(mapPingList_21C8->field_4.field_4), 0);
    s32 value_243 = addressOf(&mapPingList_21C8->field_4);
    local.field_24 = value_243;
    local2.field_4 = value_07;
    while (value_07 != pointer<EntityPose>(value_243)->field_4) {
        float x_383 = local2.field_38;
        const float x_105 = pointer<Object_23>(value_07)->field_10;
        const float x_14 = pointer<Object_23>(value_07)->field_14;
        local2.field_1C = x_105;
        local2.field_34 = x_14;
        local2.field_44.field_0 = x_105;
        local2.field_8 = x_383 - local2.field_1C;
        local2.field_4C = x_14;
        local.field_0 = local2.field_3C - 0.0f;
        float x_403 = local2.field_40;
        local.field_4 = x_403 - local2.field_34;
        const float x_89 = local2.field_8;
        const float x_03 = local.field_0;
        const float x_42 = local.field_4;
        local.field_0 = x_89 * x_89 + x_03 * x_03 + x_42 * x_42;
        const float x_04 = local.field_0;
        if (x_04 > local2.field_20) {
            local2.field_8 = std::sqrt(x_04);
            local.field_1C = local2.field_8;
            x_383 = local2.field_38;
            local2.field_8 = local2.field_1C - x_383;
            x_403 = local2.field_40;
            local.field_4 = local2.field_34 - x_403;
            const float x_504 = local2.field_50;
            local2.field_8 *= x_504;
            local.field_4 = x_504 * local.field_4;
            const float x_1C = local.field_1C;
            local2.field_8 /= x_1C;
            local.field_4 /= x_1C;
            local2.field_8 = x_383 + local2.field_8;
            local.field_4 = x_403 + local.field_4;
            local2.field_44.field_0 = local2.field_8;
            local2.field_4C = local.field_4;
        }
        const float x_C3 = local.field_C;
        local.field_4 = (local2.field_44.field_0 - x_383) * x_C3;
        local.field_1C = x_C3 * (local2.field_4C - x_403);
        if (local.field_14 != 0.0f) {
            local2.field_28 = local.field_4;
            local.field_8 = float(std::cos(double(local.field_14)));
            local2.field_8 = local.field_8;
            local2.field_30 = float(std::sin(double(local.field_14)));
            local.field_4 = local.field_1C * local2.field_30 + local.field_4 * local2.field_8;
            local.field_18 = float(std::sin(double(local.field_14)));
            local2.field_8 = local.field_18;
            local.field_10 = float(std::cos(double(local.field_14)));
            local.field_1C = local.field_1C * local.field_10 - local2.field_28 * local2.field_8;
        }
        ++self->lastUsed;
        auto* child_4 = self->pools.field_4.get();
        const s32 lastUsed = self->lastUsed;
        auto* object3 = &self->pools;
        s32 construct2{};
        if (child_4 && u32(lastUsed) < u32(s32(object3->field_8.address - addressOf(child_4)) >> 2)) {
            checked::checkIndex<4>(object3, lastUsed);
            construct2 = object3->field_4.get()[lastUsed];
        }
        else {
            const s32 allocate3 = addressOf(allocate(8u));
            local2.field_28 = floatOf(allocate3);
            if (allocate3 == 0) {
                construct2 = 0;
            }
            else {
                construct2 = exe::HudMinimapMarker_Construct(allocate3, 0);
            }
            auto* child_42 = object3->field_4.get();
            local2.field_28 = floatOf(construct2);
            const u32 value14 = child_42 ? u32(s32(object3->field_8.address - addressOf(child_42)) >> 2) : 0u;
            if (child_42 && value14 < u32(object3->field_C - s32(addressOf(child_42)) >> 2)) {
                auto* child_8 = object3->field_8.get();
                child_8->field_0 = construct2;
                object3->field_8.address = addressOf(&child_8->field_4);
            }
            else {
                auto* child_82 = object3->field_8.get();
                checked::checkIteratorRange(addressOf(child_42), addressOf(child_82));
                exe::function_5C0450(object3, &local2.field_10, object3, child_82, &local2.field_28);
            }
        }
        auto* entity = pointer<HudMinimapIconEntry>(construct2)->entity.get();
        local2.field_7C = local.field_4 * 0.0009765625f;
        local2.field_84 = -1e+01f;
        local2.field_80 = -local.field_1C / 768.0f;
        exe::GuiWidget_SetLocalPositionAndBounds(entity, &local2.field_7C);
        s32 value_46{};
        s32 value_244{};
        if (local.field_0 > local2.field_20) {
            callVirtual(pointer<HudMinimapIconEntry>(construct2)->entity.get(), 34, {1, 0, 1.0f});
            value_46 = local2.field_4;
            value_244 = local.field_24;
        }
        else {
            value_46 = local2.field_4;
            value_244 = local.field_24;
            checked::checkIterator(u32(value_46) != at<u32>(pointer<u8>(value_244), 4));
            if (pointer<Object_23>(value_46)->field_C == 1) {
                callVirtual(pointer<HudMinimapIconEntry>(construct2)->entity.get(), 34, {2, 0, 1.0f});
            }
            checked::checkIterator(u32(value_46) != at<u32>(pointer<u8>(value_244), 4));
            auto* entity2 = pointer<HudMinimapIconEntry>(construct2)->entity.get();
            const s32 value15 = pointer<Object_23>(value_46)->field_C != 2 ? 0 : 3;
            callVirtual(entity2, 34, {value15, 0, 1.0f});
        }
        const s32 value_47 = pointer<EntityPose>(value_244)->field_4;
        local2.field_24 = bitsOf(1.0f);
        checked::checkIterator(value_46 != value_47);
        float x_24 = 1.0f;
        if (pointer<Object_23>(value_46)->field_18 + 2.0f > g_F876A4) {
            checked::checkIterator(u32(value_46) != at<u32>(pointer<u8>(value_244), 4));
            local2.field_24 = bitsOf((pointer<Object_23>(value_46)->field_18 - g_F876A4) * 0.5f);
            x_24 = floatOf(local2.field_24);
        }
        if (0.0f > x_24) {
            x_24 = 0.0f;
        }
        else if (x_24 > 1.0f) x_24 = 1.0f;
        auto* entity3 = pointer<HudMinimapIconEntry>(construct2)->entity.get();
        local2.field_54 = 1.0f;
        local2.field_58 = 1.0f;
        local2.field_5C = 1.0f;
        local2.field_60 = x_24;
        callVirtual(entity3, 20 /* SetColor */, {&local2.field_54});
        checked::checkIterator(u32(value_46) != at<u32>(pointer<u8>(value_244), 4));
        value_07 = pointer<Object_23>(value_46)->field_0;
        value_243 = local.field_24;
        local2.field_4 = value_07;
    }
    exe::HudMinimapScreen_HideUnusedMarkers(self);
    auto* bsp = g_E188D8.get();
    if (bsp) {
        auto* result7 = callVirtual<GlobalConfig*>(bsp, 49, {&local2.field_54});
        self->field_20 = result7->field_0;
        self->field_24 = result7->lookSensitivity;
        self->field_28 = result7->field_8;
        return result7;
    }
    auto* globalConfig7 = g_E188A8.get();
    auto* transform_19FC3 = globalConfig7->transform_19FC.get();
    if (!(transform_19FC3->flags & 2)) globalConfig7 = exe::Transform_RefreshWorldMatrix(transform_19FC3);
    const float x_124 = transform_19FC3->field_124;
    const float x_128 = transform_19FC3->field_128;
    self->field_20 = transform_19FC3->field_120;
    self->field_24 = x_124;
    self->field_28 = x_128;
    return globalConfig7;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudMinimapScreen_Update), "auto_menu", "HudMinimapScreen_Update", GAME_MEMBER(HudMinimapScreen_Update)},
};
const bool installed = install(rows);
}  // namespace
}
