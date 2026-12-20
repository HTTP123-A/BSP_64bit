// xships8206f0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships8206f0f_calls.h"

namespace game::xships8206f0f {
namespace {
// 8206F0
// to polish: block left with break, long
s32 TroopTransport_LaunchLandingCraft(SubmarineUnit* self) {
    const s32 value_538 = self->field_538;
    auto* child_78C = pointer<EntityPose>(value_538)->field_78C.get();
    struct { Object_4 part; u8 rest[276]; } local_{};
    Object_4& local = local_.part;
    local.submarineUnit_18.address = addressOf(self);
    if (!child_78C) return -1;
    if (pointer<EntityPose>(value_538)->field_790 == 0u) return -2;
    if (self->field_1124 > 0.0f) return -3;
    const s32 value_54 = self->field_54;
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, value_538);
    const s32 nearestLandingSite = exe::CommandBuilding_FindNearestLandingSite(&self->field_FC, value_54, 2, &local.field_4C);
    local.field_4 = floatOf(nearestLandingSite);
    if (nearestLandingSite == 0) return local.field_4C - 8;
    local.field_20 = 0;
    local.field_24.address = 0;
    local.field_28 = 0;
    exe::Object764_EnterCriticalSection(nearestLandingSite);
    const s32 value_5382 = self->field_538;
    auto* child_78C2 = pointer<EntityPose>(value_5382)->field_78C.get();
    const float x = child_78C2->field_A0 * 1.25f;
    local.field_50 = pointer<EntityPose>(value_5382)->field_790;
    local.field_48 = x;
    const float x_A0 = child_78C2->field_A0;
    local.field_60 = x_A0 + x_A0;
    s32 takeLandingPad = exe::CommandBuilding_TakeLandingPad(nearestLandingSite, 0);
    PointsArray pointsArray2{};
    pointsArray2.field_C = 1;
    PointsArray pointsArray{};
    u32 local2[16]{};
    u32 local3[16]{};
    u32 local4[16]{};
    u32 local5[16]{};
    u32 local6[16]{};
    float x2{};
    Object_14* object{};
    float x_10{};
    bool leave{};
    float x3{};
    float x4{};
    float x_3C{};
    Object_13* object2{};
    float x5{};
    Object_15* object3{};
    Matrix* multiply4x4{};
    float x6{};
    float x_A02{};
    s32 value_3C{};
    s32 value{};
    float x7{};
    SubmarineUnit* submarineUnit_18{};
    s32 value_46C{};
    s32 value2{};
    s32 value3{};
    s32 value_3C2{};
    float x_2C{};
    float x8{};
    float x9{};
    s32 value_3C3{};
    Matrix* multiply4x42{};
    s32 value4{};
    float x10{};
    s32 value5{};
    float* p{};
    bool leave2{};
    float x11{};
    s32 value_3C4{};
    bool leave3{};
    Vec3* p2{};
    float x12{};
    s32 parent{};
    s32 value6{};
    Matrix* multiply4x43{};
    float x13{};
    s32 value7{};
    s32 value8{};
    float x14{};
    s32 value9{};
    s32 parent2{};
    Vec3* p3{};
    s32 value_4{};
    s32 value10{};
    Object_19* object4{};
    float x15{};
    Matrix* multiply4x44{};
    Object_19* object5{};
    float x_A03{};
    float x16{};
    Object_20* object6{};
    s32 value_82{};
    float x_102{};
    float x17{};
    s32 value12{};
    s32 value11{};
    s32 value13{};
    float x_0{};
    Object_20* object7{};
    float x18{};
    float x19{};
    s32 value14{};
    float x_20{};
    float lengthFloatThreshold{};
    s32 value_42{};
    s32 value_64{};
    Object_20* object8{};
    s32 value_46C2{};
    s32 value15{};
    s32 value_8{};
    s32 value16{};
    float x20{};
    float x21{};
    s32 value_3C5{};
    float x_30{};
    float x22{};
    float x23{};
    s32 value_3C6{};
    s32 value17{};
    float x24{};
    float x25{};
    float x_38{};
    float x_103{};
    Matrix* multiply4x45{};
    Object_21* object9{};
    float x26{};
    float x_382{};
    Object_21* object10{};
    float x27{};
    float x28{};
    s32 value18{};
    float x29{};
    float segmentDistance{};
    float x30{};
    s32 value19{};
    float x31{};
    s32 value_3C7{};
    float x33{};
    float x34{};
    float x35{};
    s32 value_83{};
    s32 value_3C8{};
    s32 value20{};
    s32 value_C{};
    while (local.field_50 != 0u && takeLandingPad != 0) {
        pointsArray.field_0.address = 0;
        pointsArray.field_4 = 0;
        pointsArray.field_8 = 0;
        auto* submarineUnit_182 = local.submarineUnit_18.get();
        const s32 value_5383 = submarineUnit_182->field_538;
        const float x36 = pointer<EntityPose>(value_5383)->local.place * 0.6f;
        const float x37 = 0.6f * pointer<EntityPose>(value_5383)->local.w2;
        const float x38 = float(pointsArray2.field_C) * local.field_48;
        if (submarineUnit_182->field_C8 == 0) exe::EntityPose_RefreshWorld(submarineUnit_182, value_5383);
        void* p4 = &submarineUnit_182->field_CC;
        const float x39 = -x36 - x38;
        local.field_E0 = 0.0f;
        local.field_DC.field_0 = x39;
        const float x40 = -x37 - x38;
        local.field_E4 = x40;
        exe::Vector3f_TransformAffinePoint(&local.field_DC, &local.field_118, p4);
        const s32 pushBack = exe::PointsArray_PushBack(&pointsArray, &local.field_118);
        if (submarineUnit_182->field_C8 == 0) exe::EntityPose_RefreshWorld(submarineUnit_182, pushBack);
        const float x41 = x38 + x36;
        local.field_104 = 0.0f;
        local.field_100.field_0 = x41;
        local.field_108 = x40;
        exe::Vector3f_TransformAffinePoint(&local.field_100, &local.field_10C, p4);
        const s32 pushBack2 = exe::PointsArray_PushBack(&pointsArray, &local.field_10C);
        if (submarineUnit_182->field_C8 == 0) exe::EntityPose_RefreshWorld(submarineUnit_182, pushBack2);
        const float x42 = x38 + x37;
        local.field_C4.field_0 = x41;
        local.field_CC = x42;
        local.field_C8 = 0.0f;
        exe::Vector3f_TransformAffinePoint(&local.field_C4, &local.field_130, p4);
        const s32 pushBack3 = exe::PointsArray_PushBack(&pointsArray, &local.field_130);
        if (submarineUnit_182->field_C8 == 0) exe::EntityPose_RefreshWorld(submarineUnit_182, pushBack3);
        local.field_F4.field_0 = x39;
        local.field_F8 = 0.0f;
        local.field_FC = x42;
        exe::Vector3f_TransformAffinePoint(&local.field_F4, &local.field_124, p4);
        exe::PointsArray_PushBack(&pointsArray, &local.field_124);
        auto* child_0 = pointsArray.field_0.get();
        part<float>(child_0->items_0, 4) = 0.0f;
        at<float>(&child_0->field_8, 8) = 0.0f;
        child_0->field_1C = 0.0f;
        s32 value_43 = pointsArray.field_4;
        child_0->field_28 = 0.0f;
        s32 value21 = 0;
        do {
            value5 = value21 * 3;
            p2 = as<Vec3>(advance(child_0, value5 * 4));
            local.field_30 = at<float>(child_0, value5 * 4);
            local.field_34 = p2->y;
            local.field_38 = p2->z;
            value6 = value21 != 3 ? value21 + 1 : 0;
            value7 = value6 * 3;
            p3 = as<Vec3>(advance(child_0, value7 * 4));
            local.field_54 = at<float>(child_0, value7 * 4);
            local.field_58 = p3->y;
            local.field_5C = p3->z;
            x16 = local.field_54 - local.field_30;
            local.field_D0.field_0 = x16;
            x17 = local.field_58 - local.field_34;
            local.field_D4 = x17;
            x18 = local.field_5C - local.field_38;
            local.field_D8 = x18;
            lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&local.field_D0);
            value16 = s32(float(s32(lengthFloatThreshold)) / local.field_60);
            pointsArray.field_10 = floatOf(value16);
            if (value16 > 1) {
                value_83 = pointsArray.field_8;
                pointsArray.field_10 = float(s32(bitsOf(pointsArray.field_10)));
                x_103 = pointsArray.field_10;
                pointsArray.field_10 = x16 / x_103;
                x28 = x17 / x_103;
                x34 = x18 / x_103;
                value20 = 1;
                do {
                    x3 = float(value20);
                    x10 = pointsArray.field_10 * x3 + local.field_30;
                    x12 = x28 * x3 + local.field_34;
                    x13 = x3 * x34 + local.field_38;
                    if (value_43 == value_83) {
                        value9 = value_83 * 2;
                        if (value9 <= 1) value9 = 1;
                        exe::PointsArray_ReserveCapacity(&pointsArray, value9);
                        value_43 = pointsArray.field_4;
                        child_0 = pointsArray.field_0.get();
                        value_83 = pointsArray.field_8;
                    }
                    object6 = as<Object_20>(advance(child_0, value_43 * 12));
                    if (object6) {
                        object6->field_0 = x10;
                        object6->field_4 = x12;
                        object6->field_8 = x13;
                    }
                    ++value20;
                    ++value_43;
                    pointsArray.field_4 = value_43;
                } while (value20 < value16);
            }
            ++value21;
        } while (value21 < 4);
        local.field_8.field_0.address = 0;
        local.field_C = 0;
        local.field_10 = 0;
        Object_15* child_02{};
        if (value_43 <= 0) {
            child_02 = nullptr;
        }
        else {
            s32 value_44 = pointsArray.field_4;
            auto* object11 = &pointsArray.field_0->field_8;
            s32 value_10 = 0;
            child_02 = nullptr;
            for (;;) {
                if (pointer<EntityPose>(takeLandingPad)->worldValid == 0) exe::EntityPose_RefreshWorld(takeLandingPad, takeLandingPad);
                pointsArray.field_10 = pointer<EntityPose>(takeLandingPad)->field_FC - at<float>(object11, -8);
                x2 = pointer<EntityPose>(takeLandingPad)->field_100 - at<float>(object11, -4);
                x_10 = pointsArray.field_10;
                x4 = pointer<EntityPose>(takeLandingPad)->field_104 - object11->field_0;
                x7 = x2 * x2 + x_10 * x_10 + x4 * x4;
                if (local.field_C == value_10) {
                    value2 = value_10 * 2;
                    if (value2 <= 1) value2 = 1;
                    exe::FloatArray_Reserve(&local.field_8, value2);
                    value_10 = local.field_10;
                    child_02 = local.field_8.field_0.get();
                }
                p = as<float>(advance(child_02, local.field_C * 4));
                if (p) *p = x7;
                ++local.field_C;
                object11 = advance(object11, 12);
                value8 = value_44 - 1;
                if (value_44 == 1) break;
                value_44 = value8;
            }
        }
        pointsArray2.field_0.address = 0;
        pointsArray2.field_4 = 0;
        pointsArray2.field_8 = 0;
        s32 value22 = 0;
        do {
            value_4 = pointsArray.field_4;
            if (value_4 == 0) {
                value22 = value_4;
                break;
            }
            if (value_4 <= 1) {
                value13 = 0;
            }
            else {
                value10 = 1;
                object5 = nullptr;
                value13 = 0;
                do {
                    object4 = pointer<Object_19>(value10 * 4);
                    if (at<float>(object5, s32(addressOf(child_02))) > at<float>(object4, s32(addressOf(child_02)))) {
                        object5 = object4;
                        value13 = value10;
                    }
                    ++value10;
                } while (value10 < value_4);
            }
            value_82 = pointsArray2.field_8;
            object7 = as<Object_20>(advance(pointsArray.field_0.get(), value13 * 12));
            if (pointsArray2.field_4 == value_82) {
                value14 = value_82 * 2;
                if (value14 <= 1) value14 = 1;
                exe::PointsArray_ReserveCapacity(&pointsArray2, value14);
            }
            value_42 = pointsArray2.field_4;
            object8 = as<Object_20>(advance(pointsArray2.field_0.get(), value_42 * 12));
            if (object8) {
                object8->field_0 = object7->field_0;
                object8->field_4 = object7->field_4;
                object8->field_8 = object7->field_8;
            }
            value17 = pointsArray.field_4 - 1;
            pointsArray2.field_4 = value_42 + 1;
            if (value13 < value17) {
                object9 = as<Object_21>(object7->items_14);
                value18 = value17 - value13;
                for (;;) {
                    object10 = advance(object9, 12);
                    value19 = value18 - 1;
                    at<float>(object10, -32) = at<float>(object9, -8);
                    at<float>(object10, -28) = at<float>(object10, -16);
                    at<float>(object10, -24) = at<float>(object10, -12);
                    if (value18 == 1) break;
                    object9 = object10;
                    value18 = value19;
                }
            }
            value_C = local.field_C;
            pointsArray.field_4 = value17;
            object = as<Object_14>(advance(child_02, value_C * 4));
            local.field_3C = float(value13);
            if (addressOf(child_02) < addressOf(object)) {
                x_3C = local.field_3C;
                object3 = child_02;
                leave3 = false;
                while (object3->items_0[0] != x_3C) {
                    object3 = advance(object3, 4);
                    if (addressOf(object3) >= addressOf(object)) {
                        leave3 = true;
                        break;
                    }
                }
                if (!leave3) {
                    value = s32(addressOf(object3) - addressOf(child_02)) >> 2;
                    if (value != -1) {
                        value3 = value_C - 1;
                        if (value != value3) at<float>(child_02, value * 4) = at<float>(object, -4);
                        local.field_C = value3;
                    }
                }
            }
            ++value22;
        } while (value22 < 3);
        if (pointsArray2.field_4 > 0) {
            auto* child_03 = pointsArray2.field_0.get();
            pointsArray.field_10 = 0.0f * 0.0f;
            s32 value23 = 0;
            bool leave4 = false;
            for (;;) {
                if (pointer<EntityPose>(takeLandingPad)->worldValid == 0) {
                    parent = bitsOf(pointer<EntityPose>(takeLandingPad)->parent);
                    if (parent != 0) exe::EntityPose_RefreshWorld(parent, value22);
                    parent2 = bitsOf(pointer<EntityPose>(takeLandingPad)->parent);
                    if (parent2 == 0) {
                        multiply4x44 = pointer<Matrix>(takeLandingPad + 116);
                    }
                    else {
                        multiply4x44 = exe::Matrix_Multiply4x4(takeLandingPad + 116, local2, parent2 + 204);
                    }
                    pointer<EntityPose>(takeLandingPad)->world = multiply4x44->row;
                    pointer<EntityPose>(takeLandingPad)->field_D0 = multiply4x44->field_4;
                    pointer<EntityPose>(takeLandingPad)->field_D4 = multiply4x44->field_8;
                    pointer<EntityPose>(takeLandingPad)->field_D8 = multiply4x44->w0;
                    pointer<EntityPose>(takeLandingPad)->field_DC = multiply4x44->up;
                    pointer<EntityPose>(takeLandingPad)->field_E0 = multiply4x44->field_14;
                    pointer<EntityPose>(takeLandingPad)->field_E4 = multiply4x44->field_18;
                    pointer<EntityPose>(takeLandingPad)->field_E8 = multiply4x44->w1;
                    pointer<EntityPose>(takeLandingPad)->field_EC = multiply4x44->forward;
                    pointer<EntityPose>(takeLandingPad)->field_F0 = multiply4x44->field_24;
                    pointer<EntityPose>(takeLandingPad)->field_F4 = multiply4x44->field_28;
                    pointer<EntityPose>(takeLandingPad)->field_F8 = multiply4x44->w2;
                    pointer<EntityPose>(takeLandingPad)->field_FC = multiply4x44->place;
                    pointer<EntityPose>(takeLandingPad)->field_100 = multiply4x44->field_34;
                    pointer<EntityPose>(takeLandingPad)->field_104 = multiply4x44->field_38;
                    pointer<EntityPose>(takeLandingPad)->field_108 = multiply4x44->one;
                    pointer<EntityPose>(takeLandingPad)->worldValid = 1;
                    pointer<EntityPose>(takeLandingPad)->clearedOnRefresh = 0;
                }
                x22 = pointer<EntityPose>(takeLandingPad)->field_FC - part<float>(child_03->items_0, 0);
                x24 = pointer<EntityPose>(takeLandingPad)->field_104 - child_03->field_8.field_0;
                x6 = std::sqrt(x22 * x22 + pointsArray.field_10 + x24 * x24);
                if (x6 > 0.0f) {
                    local.field_2C = 1.0f / x6;
                }
                else {
                    local.field_2C = 0.0f;
                }
                submarineUnit_18 = local.submarineUnit_18.get();
                x_2C = local.field_2C;
                x8 = x22 * x_2C;
                x9 = 0.0f * x_2C;
                x11 = x_2C * x24;
                value12 = 0;
                leave = false;
                for (;;) {
                    x14 = at<float>(pointer<u8>(at<s32>(pointer<u8>(submarineUnit_18->field_538), 1932)), 160);
                    x19 = float(value12) - 0.5f;
                    x25 = part<float>(child_03->items_0, 4) + x14 * x9 * x19;
                    x27 = x19 * x14 * x11 + child_03->field_8.field_0;
                    local.field_E8 = part<float>(child_03->items_0, 0) + x14 * x8 * x19;
                    local.field_EC = x25;
                    local.field_F0 = x27;
                    if (exe::World_GroundHeightAt(g_E188A8->world_19CC, &local.field_E8, &local.field_40) && local.field_40 > -5.0f) break;
                    ++value12;
                    if (value12 >= 2) {
                        object2 = pointer<Object_13>(at<s32>(pointer<u8>(submarineUnit_18->field_538), 1932));
                        x_A02 = object2->field_A0;
                        value_64 = g_E188A8->world_19CC->field_64;
                        local.field_0 = part<float>(child_03->items_0, 0) - x_A02 * x8 * 0.5f;
                        pointsArray.field_C = bitsOf(child_03->field_8.field_0 - x_A02 * x11 * 0.5f);
                        x_A03 = object2->field_A0;
                        local.field_44 = x_A03 * x8 * 0.5f + part<float>(child_03->items_0, 0);
                        local.field_14 = x_A03 * x11 * 0.5f + child_03->field_8.field_0;
                        if (value_64 == 0) {
                            leave = true;
                            break;
                        }
                        leave2 = false;
                        for (;;) {
                            value_8 = bitsOf(pointer<EntityPose>(value_64)->field_8);
                            if (pointer<Object_18>(value_8)->field_C8 == 0) {
                                value_3C5 = pointer<Object_18>(value_8)->field_3C;
                                if (value_3C5 != 0) exe::EntityPose_RefreshWorld(value_3C5, value_64);
                                value_3C6 = pointer<Object_18>(value_8)->field_3C;
                                if (value_3C6 == 0) {
                                    multiply4x45 = pointer<Matrix>(value_8 + 116);
                                }
                                else {
                                    multiply4x45 = exe::Matrix_Multiply4x4(value_8 + 116, local6, value_3C6 + 204);
                                }
                                pointer<Object_18>(value_8)->field_CC.field_0 = multiply4x45->row;
                                pointer<Object_18>(value_8)->field_CC.field_4 = multiply4x45->field_4;
                                pointer<Object_18>(value_8)->field_CC.field_8 = multiply4x45->field_8;
                                pointer<Object_18>(value_8)->field_CC.field_C = multiply4x45->w0;
                                pointer<Object_18>(value_8)->field_CC.field_10 = multiply4x45->up;
                                pointer<Object_18>(value_8)->field_CC.field_14 = multiply4x45->field_14;
                                pointer<Object_18>(value_8)->field_CC.field_18 = multiply4x45->field_18;
                                pointer<Object_18>(value_8)->field_CC.field_1C = multiply4x45->w1;
                                pointer<Object_18>(value_8)->field_CC.field_20 = multiply4x45->forward;
                                pointer<Object_18>(value_8)->field_CC.field_24 = multiply4x45->field_24;
                                pointer<Object_18>(value_8)->field_CC.field_28 = multiply4x45->field_28;
                                pointer<Object_18>(value_8)->field_CC.field_2C = multiply4x45->w2;
                                pointer<Object_18>(value_8)->field_CC.field_30 = multiply4x45->place;
                                pointer<Object_18>(value_8)->field_CC.field_34 = multiply4x45->field_34;
                                pointer<Object_18>(value_8)->field_CC.field_38 = multiply4x45->field_38;
                                pointer<Object_18>(value_8)->field_CC.parent = multiply4x45->one;
                                pointer<Object_18>(value_8)->field_C8 = 1;
                                pointer<Object_18>(value_8)->field_CC.field_40 = 0;
                            }
                            value_46C = pointer<Object_18>(value_8)->field_CC.field_46C;
                            if (!(-5.0f >= pointer<EntityPose>(value_46C)->local.field_34 + pointer<Object_18>(value_8)->field_CC.field_34)) {
                                if (pointer<Object_18>(value_8)->field_C8 == 0) {
                                    value_3C3 = pointer<Object_18>(value_8)->field_3C;
                                    if (value_3C3 != 0) exe::EntityPose_RefreshWorld(value_3C3, value_46C);
                                    value_3C4 = pointer<Object_18>(value_8)->field_3C;
                                    if (value_3C4 == 0) {
                                        multiply4x43 = pointer<Matrix>(value_8 + 116);
                                    }
                                    else {
                                        multiply4x43 = exe::Matrix_Multiply4x4(value_8 + 116, local5, value_3C4 + 204);
                                    }
                                    pointer<Object_18>(value_8)->field_CC.field_0 = multiply4x43->row;
                                    pointer<Object_18>(value_8)->field_CC.field_4 = multiply4x43->field_4;
                                    pointer<Object_18>(value_8)->field_CC.field_8 = multiply4x43->field_8;
                                    pointer<Object_18>(value_8)->field_CC.field_C = multiply4x43->w0;
                                    pointer<Object_18>(value_8)->field_CC.field_10 = multiply4x43->up;
                                    pointer<Object_18>(value_8)->field_CC.field_14 = multiply4x43->field_14;
                                    pointer<Object_18>(value_8)->field_CC.field_18 = multiply4x43->field_18;
                                    pointer<Object_18>(value_8)->field_CC.field_1C = multiply4x43->w1;
                                    pointer<Object_18>(value_8)->field_CC.field_20 = multiply4x43->forward;
                                    pointer<Object_18>(value_8)->field_CC.field_24 = multiply4x43->field_24;
                                    pointer<Object_18>(value_8)->field_CC.field_28 = multiply4x43->field_28;
                                    pointer<Object_18>(value_8)->field_CC.field_2C = multiply4x43->w2;
                                    pointer<Object_18>(value_8)->field_CC.field_30 = multiply4x43->place;
                                    pointer<Object_18>(value_8)->field_CC.field_34 = multiply4x43->field_34;
                                    pointer<Object_18>(value_8)->field_CC.field_38 = multiply4x43->field_38;
                                    pointer<Object_18>(value_8)->field_CC.parent = multiply4x43->one;
                                    pointer<Object_18>(value_8)->field_C8 = 1;
                                    pointer<Object_18>(value_8)->field_CC.field_40 = 0;
                                }
                                value_46C2 = pointer<Object_18>(value_8)->field_CC.field_46C;
                                x29 = pointer<Object_18>(value_8)->field_CC.field_30 - part<float>(child_03->items_0, 0);
                                x31 = pointer<Object_18>(value_8)->field_CC.field_34 - part<float>(child_03->items_0, 4);
                                x33 = pointer<Object_18>(value_8)->field_CC.field_38 - child_03->field_8.field_0;
                                x35 = at<float>(pointer<u8>(at<s32>(pointer<u8>(submarineUnit_18->field_538), 1932)), 160) + pointer<EntityPose>(value_46C2)->local.w2 * 0.5f;
                                if (!(x29 * x29 + x31 * x31 + x33 * x33 >= x35 * x35)) {
                                    if (pointer<Object_18>(value_8)->field_C8 == 0) {
                                        value_3C = pointer<Object_18>(value_8)->field_3C;
                                        if (value_3C != 0) exe::EntityPose_RefreshWorld(value_3C, value_46C2);
                                        value_3C2 = pointer<Object_18>(value_8)->field_3C;
                                        if (value_3C2 == 0) {
                                            multiply4x42 = pointer<Matrix>(value_8 + 116);
                                        }
                                        else {
                                            multiply4x42 = exe::Matrix_Multiply4x4(value_8 + 116, local3, value_3C2 + 204);
                                        }
                                        value11 = value_8 + 204;
                                        pointer<EntityPose>(value11)->field_0 = multiply4x42->row;
                                        pointer<EntityPose>(value11)->field_4 = multiply4x42->field_4;
                                        pointer<EntityPose>(value11)->field_8 = multiply4x42->field_8;
                                        pointer<EntityPose>(value11)->field_C = multiply4x42->w0;
                                        pointer<EntityPose>(value11)->field_10 = multiply4x42->up;
                                        pointer<EntityPose>(value11)->field_14 = multiply4x42->field_14;
                                        pointer<EntityPose>(value11)->field_18 = multiply4x42->field_18;
                                        pointer<EntityPose>(value11)->field_1C = multiply4x42->w1;
                                        pointer<EntityPose>(value11)->field_20 = multiply4x42->forward;
                                        pointer<EntityPose>(value11)->field_24 = multiply4x42->field_24;
                                        pointer<EntityPose>(value11)->field_28 = multiply4x42->field_28;
                                        pointer<EntityPose>(value11)->field_2C = multiply4x42->w2;
                                        pointer<EntityPose>(value11)->field_30 = multiply4x42->place;
                                        pointer<EntityPose>(value11)->field_34 = multiply4x42->field_34;
                                        pointer<EntityPose>(value11)->field_38 = multiply4x42->field_38;
                                        pointer<EntityPose>(value11)->parent = multiply4x42->one;
                                        pointer<Object_18>(value_8)->field_C8 = 1;
                                        pointer<Object_18>(value_8)->field_CC.field_40 = 0;
                                    }
                                    else {
                                        value11 = value_8 + 204;
                                    }
                                    x20 = -at<float>(pointer<u8>(pointer<Object_18>(value_8)->field_CC.field_46C), 160) * 0.5f;
                                    x_30 = pointer<EntityPose>(value11)->field_30;
                                    x23 = pointer<EntityPose>(value11)->field_20 * x20 + pointer<EntityPose>(value11)->field_10 * 0.0f + pointer<EntityPose>(value11)->field_0 * 0.0f + x_30;
                                    x_382 = pointer<EntityPose>(value11)->field_38;
                                    x30 = x20 * pointer<EntityPose>(value11)->field_28 + pointer<EntityPose>(value11)->field_18 * 0.0f + pointer<EntityPose>(value11)->field_8 * 0.0f + x_382;
                                    if (pointer<Object_18>(value_8)->field_C8 == 0) {
                                        value_3C7 = pointer<Object_18>(value_8)->field_3C;
                                        if (value_3C7 != 0) exe::EntityPose_RefreshWorld(value_3C7, value11);
                                        value_3C8 = pointer<Object_18>(value_8)->field_3C;
                                        if (value_3C8 == 0) {
                                            multiply4x4 = pointer<Matrix>(value_8 + 116);
                                        }
                                        else {
                                            multiply4x4 = exe::Matrix_Multiply4x4(value_8 + 116, local4, value_3C8 + 204);
                                        }
                                        pointer<EntityPose>(value11)->field_0 = multiply4x4->row;
                                        pointer<EntityPose>(value11)->field_4 = multiply4x4->field_4;
                                        pointer<EntityPose>(value11)->field_8 = multiply4x4->field_8;
                                        pointer<EntityPose>(value11)->field_C = multiply4x4->w0;
                                        pointer<EntityPose>(value11)->field_10 = multiply4x4->up;
                                        pointer<EntityPose>(value11)->field_14 = multiply4x4->field_14;
                                        pointer<EntityPose>(value11)->field_18 = multiply4x4->field_18;
                                        pointer<EntityPose>(value11)->field_1C = multiply4x4->w1;
                                        pointer<EntityPose>(value11)->field_20 = multiply4x4->forward;
                                        pointer<EntityPose>(value11)->field_24 = multiply4x4->field_24;
                                        pointer<EntityPose>(value11)->field_28 = multiply4x4->field_28;
                                        pointer<EntityPose>(value11)->field_2C = multiply4x4->w2;
                                        pointer<EntityPose>(value11)->field_30 = multiply4x4->place;
                                        pointer<EntityPose>(value11)->field_34 = multiply4x4->field_34;
                                        pointer<EntityPose>(value11)->field_38 = multiply4x4->field_38;
                                        pointer<EntityPose>(value11)->parent = multiply4x4->one;
                                        pointer<Object_18>(value_8)->field_C8 = 1;
                                        pointer<Object_18>(value_8)->field_CC.field_40 = 0;
                                    }
                                    x15 = 0.5f * at<float>(pointer<u8>(pointer<Object_18>(value_8)->field_CC.field_46C), 160);
                                    local.field_A4 = x23;
                                    local.field_A8 = x30;
                                    x_102 = pointer<EntityPose>(value11)->field_10;
                                    local.field_B4 = local.field_44;
                                    x_0 = pointer<EntityPose>(value11)->field_0;
                                    local.field_B8 = local.field_14;
                                    x_20 = pointer<EntityPose>(value11)->field_20;
                                    local.field_BC.field_0 = local.field_0;
                                    local.field_C0 = floatOf(pointsArray.field_C);
                                    x21 = x_20 * x15 + x_102 * 0.0f + x_0 * 0.0f + pointer<EntityPose>(value11)->field_30;
                                    x_38 = pointer<EntityPose>(value11)->field_38;
                                    x26 = 0.0f * pointer<EntityPose>(value11)->field_8 + pointer<EntityPose>(value11)->field_18 * 0.0f + x15 * pointer<EntityPose>(value11)->field_28 + x_38;
                                    local.field_AC = x21;
                                    local.field_B0 = x26;
                                    segmentDistance = exe::Segment2f_SegmentDistance(&local.field_BC, &local.field_B4, &local.field_A4, &local.field_AC);
                                    x5 = at<float>(pointer<u8>(at<s32>(pointer<u8>(submarineUnit_18->field_538), 1932)), 164) * 0.5f + at<float>(pointer<u8>(pointer<Object_18>(value_8)->field_CC.field_46C), 164) * 0.5f;
                                    if (x5 > segmentDistance) {
                                        leave2 = true;
                                        break;
                                    }
                                }
                            }
                            value_64 = bitsOf(pointer<EntityPose>(value_64)->field_4);
                            if (value_64 == 0) {
                                leave = true;
                                break;
                            }
                        }
                        if (leave2) break;
                        if (leave) break;
                    }
                }
                if (leave) break;
                value22 = value23 + 1;
                child_03 = advance(child_03, 12);
                if (value22 >= pointsArray2.field_4) {
                    leave4 = true;
                    break;
                }
                value23 = value22;
            }
            if (!leave4) {
                local.field_74 = g_E0B68C;
                local.field_78 = g_E0B690;
                local.field_94 = 0.0f;
                local.field_7C = g_E0B694;
                local.field_98 = 0.0f;
                local.field_9C = 0.0f;
                const float x_78 = local.field_78;
                local.field_70 = 0.0f;
                local.field_80 = 0.0f;
                local.field_90 = 0.0f;
                const float x_7C = local.field_7C;
                local.field_A0 = 1.0f;
                local.field_88 = 0.0f;
                auto* object12 = as<Object_20>(advance(pointsArray2.field_0.get(), value23 * 12));
                local.field_84 = x8;
                local.field_8C = x11;
                pointsArray.field_C = bitsOf(x11 * x_78 - x_7C * 0.0f);
                const float x_74 = local.field_74;
                local.field_0 = x_7C * x8 - x11 * x_74;
                local.field_14 = 0.0f * x_74 - x_78 * x8;
                local.field_64.vtable = floatOf(pointsArray.field_C);
                local.field_68 = local.field_0;
                local.field_6C = local.field_14;
                local.field_94 = object12->field_0;
                local.field_98 = object12->field_4;
                const s32 value_5384 = submarineUnit_18->field_538;
                local.field_9C = object12->field_8;
                const s32 result = callVirtual<s32>(pointer<EntityPose>(value_5384)->field_78C.get(), 10, {0});
                auto* world_19CC = g_E188A8->world_19CC.get();
                local.field_0 = floatOf(result);
                callVirtual(pointer<void>(result), 38, {0, world_19CC, &local.field_64});
                if (pointer<Object_24>(result)->field_154 != 11) {
                    auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 12, 1);
                    const s32 value_154 = pointer<Object_24>(result)->field_154;
                    auto* child_158 = pointer<Object_24>(result)->field_158.get();
                    if (child_158) {
                        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(value_154 + 1);
                        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_158, sizedStoragePool, 1);
                    }
                    pointer<Object_24>(result)->field_158.address = addressOf(allocateBlock);
                    pointer<Object_24>(result)->field_154 = 11;
                    allocateBlock->field_B = 0;
                }
                auto* child_1582 = pointer<Object_24>(result)->field_158.get();
                if (child_1582) std::memcpy(child_1582, pointer<void>(kText_LandingShip), u32(pointer<Object_24>(result)->field_154));
                exe::ScenePropertyBag_Construct(&local.field_144, 0);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_Type, at<s32>(pointer<u8>(at<s32>(pointer<u8>(submarineUnit_18->field_538), 1932)), 112));
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_Party, submarineUnit_18->field_54);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_Race, submarineUnit_18->field_58);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_Skill, 2);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_OwnerPlayer, 8);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_LandingCommanderPlayer, submarineUnit_18->field_180);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_LandingPoint, pointer<EntityPose>(takeLandingPad)->field_174);
                const s32 value_45 = bitsOf(local.field_4);
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_CommandBuilding, pointer<Object764>(value_45)->field_174);
                pointsArray.field_C = 3 - pointsArray2.field_C;
                float x43 = float(pointsArray.field_C);
                if (0.0f > x43) x43 = 0.0f;
                exe::ScenePropertyBag_AddIntProperty(&local.field_144, kText_SpawnPhase, s32(x43));
                const s32 allocate2 = addressOf(allocate(12u));
                pointsArray.field_C = allocate2;
                s32 construct{};
                if (allocate2 == 0) {
                    construct = 0;
                }
                else {
                    construct = exe::ScenePropertyBagRef_Construct(allocate2, &local.field_144);
                }
                pointer<Object_24>(result)->field_C0 = construct;
                exe::BuildingPad_SetOccupant(takeLandingPad, result);
                const s32 value_20 = local.field_20;
                auto* child_24 = local.field_24.get();
                if (value_20 != 0 && u32(s32(addressOf(child_24)) - value_20 >> 2) < u32(local.field_28 - value_20 >> 2)) {
                    child_24->field_0 = result;
                    local.field_24.address = addressOf(&child_24->field_4);
                }
                else {
                    checked::checkIteratorRange(at<u32>(&local.field_1C, 4), addressOf(child_24));
                    exe::function_81DAC0(&local.field_1C, &local.field_13C, &local.field_1C, child_24, &local);
                }
                takeLandingPad = exe::CommandBuilding_TakeLandingPad(value_45, 0);
                --pointsArray2.field_C;
                submarineUnit_18->field_1128 = 15.0f;
                exe::ScenePropertyBag_DestroyOwnedRecords(&local.field_144);
            }
        }
        const s32 value_84 = pointsArray2.field_8;
        s32 value_46{};
        if (value_84 < 0 && value_84 < 1) {
            auto* new_ = exe::operator_new(12);
            value_46 = pointsArray2.field_4;
            if (value_46 > 0) {
                auto* child_04 = pointsArray2.field_0.get();
                auto* object13 = as<Object_29>(advance(new_, 4));
                const s32 value24 = s32(addressOf(child_04) - addressOf(new_));
                s32 value25 = value_46;
                for (;;) {
                    if (object13 != pointer<Object_29>(0x4)) {
                        at<float>(object13, -4) = part<float>(child_04->items_0, 0);
                        object13->field_0 = at<float>(object13, value24);
                        object13->field_4 = child_04->field_8.field_0;
                    }
                    object13 = advance(object13, 12);
                    child_04 = advance(child_04, 12);
                    value4 = value25 - 1;
                    if (value25 == 1) break;
                    value25 = value4;
                }
            }
            exe::free(pointsArray2.field_0);
            pointsArray2.field_0.address = addressOf(new_);
            pointsArray2.field_8 = 1;
        }
        else {
            value_46 = pointsArray2.field_4;
        }
        while (value_46 > 0) --value_46;
        pointsArray2.field_4 = 0;
        exe::free(pointsArray2.field_0);
        exe::FloatArray_Resize(&local.field_8, 0);
        exe::free(local.field_8.field_0);
        const s32 value_85 = pointsArray.field_8;
        s32 value_47{};
        if (value_85 < 0 && value_85 < 1) {
            auto* new_2 = exe::operator_new(12);
            value_47 = pointsArray.field_4;
            if (value_47 > 0) {
                auto* child_05 = pointsArray.field_0.get();
                auto* object14 = as<Object_30>(advance(new_2, 4));
                const s32 value26 = s32(addressOf(child_05) - addressOf(new_2));
                s32 value27 = value_47;
                for (;;) {
                    if (object14 != pointer<Object_30>(0x4)) {
                        at<float>(object14, -4) = part<float>(child_05->items_0, 0);
                        object14->field_0 = at<float>(object14, value26);
                        object14->field_4 = child_05->field_8.field_0;
                    }
                    object14 = advance(object14, 12);
                    child_05 = advance(child_05, 12);
                    value15 = value27 - 1;
                    if (value27 == 1) break;
                    value27 = value15;
                }
            }
            exe::free(pointsArray.field_0);
            pointsArray.field_0.address = addressOf(new_2);
            pointsArray.field_8 = 1;
        }
        else {
            value_47 = pointsArray.field_4;
        }
        while (value_47 > 0) --value_47;
        pointsArray.field_4 = 0;
        exe::free(pointsArray.field_0);
        const s32 value28 = pointsArray2.field_C + 1;
        pointsArray2.field_C = value28;
        if (value28 > 4) break;
    }
    s32 value29{};
    s32 value_202{};
    do {
        exe::Object764_LeaveCriticalSection(local.field_4);
        value_202 = local.field_20;
        if (value_202 != 0) {
            auto* child_242 = local.field_24.get();
            const s32 value30 = s32(addressOf(child_242)) - value_202 >> 2;
            if (value30 != 0) {
                auto* submarineUnit_183 = local.submarineUnit_18.get();
                const s32 value_5385 = submarineUnit_183->field_538;
                const s32 value31 = u32(pointer<EntityPose>(value_5385)->field_794 * value30) / pointer<EntityPose>(value_5385)->field_790;
                pointsArray.field_C = value31;
                float x44 = float(pointsArray.field_C);
                if (value31 < 0) x44 += 4.2949673e+09f;
                local.field_4 = x44;
                const float x_4 = local.field_4;
                submarineUnit_183->field_1124 = local.field_4;
                pointsArray.field_C = bitsOf(x_4);
                exe::SessionMessage_ConstructBase(&local.field_64, 149);
                part<u16>(local.field_7C, 0) = 0;
                local.field_68 = 1e-45f;
                part<u8>(local.field_7C, 2) = 0;
                local.field_64.vtable = 1.9120269e-38f;
                local.field_80 = floatOf(pointsArray.field_C);
                exe::Session_RouteMessage(submarineUnit_183, &local.field_64, 4, 0);
                child_242 = local.field_24.get();
                value_202 = local.field_20;
            }
            if (value_202 != 0) {
                value29 = s32(addressOf(child_242)) - value_202 >> 2;
                if (value29 != 0) break;
            }
        }
        value29 = (takeLandingPad == 0) * 4 - 8;
    } while (false);
    if (value_202 != 0) exe::free_BF65AC(value_202);
    return value29;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::TroopTransport_LaunchLandingCraft), "auto_ships", "TroopTransport_LaunchLandingCraft", GAME_MEMBER(TroopTransport_LaunchLandingCraft)},
};
const bool installed = install(rows);
}  // namespace
}
