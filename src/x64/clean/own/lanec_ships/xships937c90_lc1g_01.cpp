// xships937c90_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships937c90_lc1g_calls.h"

namespace game::xships937c90_lc1g {
namespace {
// 937C90
// to polish: 105 places without a name, block left with break, long
void UnitController_BuildSubObjectsAndHullBody(UnitController* self) {
    part<u8>(self->forceStaging.field_84, 0) = 0;
    self->forceStaging.field_58 = bitsOf(0.0f);
    self->forceStaging.field_54.address = bitsOf(0.0f);
    self->forceStaging.field_48 = bitsOf(0.0f);
    self->forceStaging.field_44 = bitsOf(0.0f);
    self->forceStaging.field_40.address = bitsOf(0.0f);
    at<float>(&self->forceStaging, 60) = 0.0f;
    self->forceStaging.field_50.address = bitsOf(0.0f);
    at<float>(&self->forceStaging.field_4C, 0) = 0.0f;
    part<u8>(self->forceStaging.field_5C, 0) = 0;
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    if (!callVirtual<bool>(pointer<void>(self->forceStaging.field_18), 23, {8})) {
        const float x = at<float>(pointer<u8>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336)), 176);
        local.field_88 = 1;
        if (!(1e+02f > x)) local.field_88 = 0;
    }
    else {
        local.field_88 = 2;
    }
    self->forceStaging.field_70 = g_F87574;
    self->forceStaging.field_74 = g_F87578;
    at<float>(&self->forceStaging, 120) = g_F8757C;
    self->forceStaging.field_64 = self->forceStaging.field_70;
    self->forceStaging.field_68 = self->forceStaging.field_74;
    self->forceStaging.field_6C = at<float>(&self->forceStaging, 120);
    EntityPose* child_18 = pointer<EntityPose>(self->forceStaging.field_18);
    self->forceStaging.field_80 = bitsOf(0.0f);
    s32 value{};
    if (1e+02f > child_18->field_538->field_B0) {
        value = 1;
    }
    else if (!callVirtual<bool>(child_18, 23, {8})) {
        value = 0;
    }
    else {
        value = 2;
    }
    Object_10* object = pointer<Object_10>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336));
    auto* child_52C = object->field_52C.get();
    auto* child_52C2 = object->field_52C.get();
    u32 value2 = 0u;
    float x2 = 0.0f;
    float x3{};
    Object_12* singleton{};
    UnitController* unitController{};
    s32 value4{};
    s32 value5{};
    float x4{};
    float x_4{};
    float x5{};
    float x_C{};
    s32 value3{};
    for (;;) {
        Object_10* object2 = pointer<Object_10>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336));
        auto* child_52C3 = object2->field_52C.get();
        if (!child_52C3) {
            unitController = self;
            break;
        }
        unitController = pointer<UnitController>(object2->field_530 - s32(addressOf(child_52C3)));
        const u32 value6 = s32(addressOf(unitController)) / 36;
        if (value2 >= value6) break;
        do {
            singleton = exe::GameSettings_GetSingleton(unitController);
            x_4 = child_52C2->field_4;
            x_C = child_52C2->field_C;
            value3 = value * 56;
            x3 = at<float>(singleton, value3 + 1292);
            value4 = bitsOf((x_C - child_52C2->field_8) / (x_4 - x_C)) & 0x7FFFFFFFu;
            if (x3 != 1.0f) {
                if (x3 != 2.0f) {
                    if (x3 != 0.5f) break;
                    x5 = std::sqrt(floatOf(value4));
                }
                else {
                    x4 = floatOf(value4);
                    x5 = x4 * x4;
                }
                value5 = bitsOf(x5);
            }
            else {
                value5 = value4;
            }
        } while (false);
        value5 = bitsOf(std::fabs(x_4 - child_52C2->field_C) * floatOf(value5));
        auto* singleton2 = exe::GameSettings_GetSingleton(0);
        ++value2;
        auto* object3 = advance(child_52C2, 36);
        x2 = child_52C2->field_0 * floatOf(value5) * at<float>(singleton2, value3 + 1296) / 1e+01f + x2;
        child_52C2 = object3;
    }
    Object_10* object4 = pointer<Object_10>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336));
    auto* singleton3 = exe::GameSettings_GetSingleton(unitController);
    const float x6 = x2 - at<float>(singleton3, value * 56 + 1296) * object4->field_B0;
    local.field_10.length = 0;
    local.field_10.characters.address = 0;
    self->forceStaging.field_80 = bitsOf(x6);
    exe::NativeString_Resize(&local.field_10, 4, 1);
    auto* characters = local.field_10.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_rope), u32(local.field_10.length + 1));
    exe::Node_CollectDescendantsMatching(at<s32>(pointer<u8>(self->forceStaging.field_18), 1188), &self->forceStaging, &local.field_10);
    local.field_10.destroy();
    auto* object5 = &self->field_30C;
    exe::STL_CheckedFloatVector_Resize(object5, 20, 0);
    u32 value7 = 0u;
    for (;;) {
        auto* child_4 = object5->field_4.get();
        if (!child_4 || value7 >= u32(object5->field_8 - s32(addressOf(child_4)) >> 2)) break;
        object5->field_4->items_0[s32(value7)] = 0.0f;
        ++value7;
    }
    s32 value8 = 0;
    s32 value9 = 0;
    u32 local2[3]{};
    struct { Object_8 part; u8 rest[127]; } local3_{};
    Object_8& local3 = local3_.part;
    u32 local4[65]{};
    Object_14* object6{};
    Object_15* child_54{};
    Object_17* child_40{};
    Ref<SceneNode>* child_20{};
    void* p{};
    Object_15* child_90{};
    u32 value10{};
    Vec3* p2{};
    Object_15* child_50{};
    s32 value_60{};
    s32 value11{};
    s32 value_64{};
    Object_19* child_42{};
    s32 value12{};
    Object_20* nameHeader{};
    s32 value_4{};
    Object_17* child_402{};
    Vec3* p3{};
    s32 strstr{};
    s32 value_18C{};
    s32 value_190{};
    s32* p4{};
    u32 value13{};
    u32 value14{};
    Object_17* child_403{};
    s32 value_0{};
    Object_21* object7{};
    Object_14* object8{};
    Ref<SceneNode>* child_202{};
    Model* model2{};
    Object_19* child_43{};
    u32 value15{};
    Object_17* child_404{};
    Object_21* object9{};
    s32* p5{};
    char* child_0{};
    u32 value16{};
    Model* model3{};
    Object_21* object11{};
    Object_19* child_44{};
    Object_22* child_7C{};
    Model* model4{};
    u32 value17{};
    Object_15* child_542{};
    s32 value_180{};
    Object_21* object12{};
    Object_22* child_7C2{};
    Vec3* p6{};
    Model* model5{};
    Object_17* child_405{};
    s32 value_184{};
    Object_19* child_45{};
    Object_15* child_543{};
    s32* child_502{};
    u32 value18{};
    Object_19* child_46{};
    Ref<SceneNode>* child_203{};
    bool leave{};
    u32 value19{};
    Object_22* child_7C3{};
    Object_22* child_7C4{};
    s32* child_503{};
    Object_21* object13{};
    s32 value_02{};
    void* p7{};
    Object_15* child_504{};
    float* p8{};
    Model* model6{};
    SceneNode* child_2042{};
    Object_23* child_24{};
    Object_15* child_505{};
    Vec3* p9{};
    Object_23* child_544{};
    Object_14* object14{};
    void* p10{};
    Object_19* child_47{};
    s32 value_03{};
    Ref<SceneNode>* child_204{};
    Object_20* nameHeader2{};
    s32 value_42{};
    Object_19* child_48{};
    s32 strstr2{};
    Object_21* object15{};
    Vec3* p11{};
    Vec3* copyLocalPosition{};
    u32 value21{};
    Model* model{};
    do {
        exe::FormatString128(&local3, kText_fizika__02d, value8);
        local.field_10.length = 0;
        local.field_10.characters.address = 0;
        auto* object10 = &local3;
        do {
            child_0 = pointer<char>(object10->field_0);
            ++object10;
        } while (u8(addressOf(child_0)) != 0);
        const s32 value22 = s32(addressOf(object10) - addressOf(advance(&local3, 1)));
        if (object10 != advance(&local3, 1)) {
            auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_0), value22 + 1, 1);
            local.field_10.destroy();
            local.field_10.characters.address = addressOf(allocateBlock);
            local.field_10.length = value22;
            allocateBlock[value22] = 0;
            auto* characters2 = local.field_10.characters.get();
            if (characters2) std::memcpy(characters2, &local3, u32(local.field_10.length));
        }
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        local.field_50.address = 0;
        local.field_54.address = 0;
        local.field_58 = 0;
        local.field_20.address = 0;
        local.field_24.address = 0;
        local.field_28 = 0;
        exe::Node_CollectDescendantsMatching(at<s32>(pointer<u8>(self->forceStaging.field_18), 1188), &local, &local.field_10);
        auto* child_49 = local.field_4.get();
        at<u8>(self, value8 + 844) = 255;
        if (child_49 && local.field_8 - s32(addressOf(child_49)) >> 2 != 0) {
            at<u8>(self, value8 + 844) = u8(value9);
            ++value9;
            u32 value23 = 0u;
            for (;;) {
                child_47 = local.field_4.get();
                if (!child_47 || value23 >= u32(local.field_8 - s32(addressOf(child_47)) >> 2)) break;
                leave = false;
                do {
                    nameHeader2 = exe::Node_GetNameHeader(at<s32>(child_47, s32(value23) * 4));
                    value_42 = nameHeader2->field_4;
                    if (value_42 != 0) {
                        strstr2 = exe::strstr(value_42, kText_ep_fizika);
                        if (strstr2 != 0 && strstr2 - nameHeader2->field_4 != -1) {
                            child_46 = local.field_4.get();
                            if (!child_46 || value23 >= u32(local.field_8 - s32(addressOf(child_46)) >> 2)) child_46 = local.field_4.get();
                            child_502 = local.field_50.get();
                            child_544 = local.field_54.get();
                            object14 = as<Object_14>(advance(child_46, s32(value23) * 4));
                            if (child_502 && u32(s32(addressOf(child_544) - addressOf(child_502)) >> 2) < u32(local.field_58 - s32(addressOf(child_502)) >> 2)) {
                                child_544->field_0 = object14->field_0;
                                local.field_54.address = addressOf(&child_544->field_4);
                                break;
                            }
                            p7 = &local.field_4C;
                            p8 = &local.field_B8;
                            exe::STL_CheckedDwordVector_InsertOne(p7, p8, p7, child_544, object14);
                            break;
                        }
                    }
                    child_42 = local.field_4.get();
                    if (!child_42 || value23 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) child_42 = local.field_4.get();
                    nameHeader = exe::Node_GetNameHeader(at<s32>(child_42, s32(value23) * 4));
                    value_4 = nameHeader->field_4;
                    if (value_4 != 0) {
                        strstr = exe::strstr(value_4, kText_roncs_fizika);
                        if (strstr != 0 && strstr - nameHeader->field_4 != -1) {
                            child_43 = local.field_4.get();
                            if (!child_43 || value23 >= u32(local.field_8 - s32(addressOf(child_43)) >> 2)) child_43 = local.field_4.get();
                            child_202 = local.field_20.get();
                            child_544 = local.field_24.get();
                            object14 = as<Object_14>(advance(child_43, s32(value23) * 4));
                            if (child_202 && u32(s32(addressOf(child_544) - addressOf(child_202)) >> 2) < u32(local.field_28 - s32(addressOf(child_202)) >> 2)) {
                                child_544->field_0 = object14->field_0;
                                local.field_24.address = addressOf(&child_544->field_4);
                                break;
                            }
                            p7 = &local.field_1C;
                            p8 = &local.field_94;
                            exe::STL_CheckedDwordVector_InsertOne(p7, p8, p7, child_544, object14);
                            break;
                        }
                    }
                    ++value23;
                    leave = true;
                    break;
                } while (false);
                if (leave) continue;
                child_48 = local.field_4.get();
                object6 = as<Object_14>(advance(child_48, s32(value23) * 4));
                p = &object6->field_4;
                value11 = local.field_8 - s32(addressOf(p)) >> 2;
                if (value11 > 0) {
                    value12 = value11 * 4;
                    exe::memmove_s(object6, value12, p, value12);
                }
                local.field_8 -= 4;
            }
            local.field_B4 = float(value9);
            s32 value24 = 0;
            do {
                local.field_A0 = at<float>(pointer<u8>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336)), 72);
                ++value24;
                at<float>(self->field_30C.field_4, value24 * 4 + -4) = local.field_A0 / local.field_B4;
            } while (value24 < 20);
            local.field_7C.address = 0;
            local.field_80 = 0;
            local.field_84 = 0;
            auto* child_410 = local.field_4.get();
            const s32 value25 = child_410 ? local.field_8 - s32(addressOf(child_410)) >> 2 : 0;
            exe::UnitController_PartNodeEntryVector_Resize(advance(&local, 120), value25, local.field_E0, local.field_E4, local.field_E8, local.field_EC, local.field_F0);
            u32 value26 = 0u;
            s32 value27 = 0;
            for (;;) {
                child_44 = local.field_4.get();
                if (!child_44 || value26 >= u32(local.field_8 - s32(addressOf(child_44)) >> 2)) break;
                do {
                    child_7C = local.field_7C.get();
                    object8 = as<Object_14>(advance(child_44, s32(value26) * 4));
                    if (child_7C) {
                        value15 = (local.field_80 - s32(addressOf(child_7C))) / 20;
                        if (value26 < value15) break;
                    }
                    child_7C = local.field_7C.get();
                } while (false);
                at<s32>(child_7C, value27) = object8->field_0;
                child_45 = local.field_4.get();
                if (!child_45 || value26 >= u32(local.field_8 - s32(addressOf(child_45)) >> 2)) child_45 = local.field_4.get();
                do {
                    exe::SceneNode_SetVisibilityFactor(at<s32>(child_45, s32(value26) * 4), 0, 0);
                    child_7C4 = local.field_7C.get();
                    if (child_7C4) {
                        value19 = (local.field_80 - s32(addressOf(child_7C4))) / 20;
                        if (value26 < value19) break;
                    }
                    child_7C4 = local.field_7C.get();
                } while (false);
                at<s32>(child_7C4, value27 + 4) = 0;
                object13 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
                model6 = !object13 ? nullptr : object13->model_160.get();
                child_505 = model6->field_50.get();
                p10 = &model6->field_4C;
                local.field_8C.address = addressOf(p10);
                local.field_90.address = addressOf(child_505);
                for (;;) {
                    object15 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
                    model = !object15 ? nullptr : object15->model_160.get();
                    child_54 = model->field_54.get();
                    child_90 = local.field_90.get();
                    if (child_90 == child_54) break;
                    if (child_90->field_4 == at<s32>(local.field_4, s32(value26) * 4)) {
                        do {
                            value_0 = child_90->field_0;
                            child_7C2 = local.field_7C.get();
                            local.field_17C = pointer<Object_24>(value_0)->field_14.x;
                            local.field_180 = pointer<Object_24>(value_0)->field_14.y;
                            local.field_184 = pointer<Object_24>(value_0)->field_14.z;
                            if (child_7C2) {
                                value16 = (local.field_80 - s32(addressOf(child_7C2))) / 20;
                                if (value26 < value16) break;
                            }
                            child_7C2 = local.field_7C.get();
                        } while (false);
                        value_180 = bitsOf(local.field_180);
                        p6 = as<Vec3>(&child_7C2->items_8[value27]);
                        p6->x = local.field_17C;
                        value_184 = bitsOf(local.field_184);
                        p6->y = floatOf(value_180);
                        p6->z = floatOf(value_184);
                        child_7C3 = local.field_7C.get();
                        if (child_7C3) {
                            value18 = (local.field_80 - s32(addressOf(child_7C3))) / 20;
                            if (value26 < value18) {
                                at<s32>(child_7C3, value27 + 4) = value_0 + 12;
                                break;
                            }
                        }
                        child_7C3 = local.field_7C.get();
                        at<s32>(child_7C3, value27 + 4) = value_0 + 12;
                        break;
                    }
                    local.field_90.address = addressOf(&child_90->field_8);
                }
                ++value26;
                exe::FormatString256(local4, kText_Hajodarabnak_nincs_utkozoje_fizika__d_kb, value8, value26);
                value27 += 20;
            }
            exe::UnitController_PartGroupVector_PushBack(advance(self, 796), advance(&local, 120));
            local.field_40.address = 0;
            local.field_44 = 0;
            local.field_48 = 0;
            auto* child_506 = local.field_50.get();
            const s32 value28 = child_506 ? s32(local.field_54.address - addressOf(child_506)) >> 2 : 0;
            exe::UnitController_DebrisNodeEntryVector_Resize(advance(&local, 60), value28, 0, local.field_E4, local.field_E8, local.field_EC, 0);
            u32 value29 = 0u;
            s32 value30 = 0;
            for (;;) {
                child_503 = local.field_50.get();
                if (!child_503 || value29 >= u32(s32(local.field_54.address - addressOf(child_503)) >> 2)) break;
                do {
                    child_404 = local.field_40.get();
                    p4 = child_503 + s32(value29);
                    if (child_404) {
                        value14 = (local.field_44 - s32(addressOf(child_404))) / 20;
                        if (value29 < value14) break;
                    }
                    child_404 = local.field_40.get();
                } while (false);
                at<s32>(child_404, value30) = *p4;
                object9 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
                model3 = !object9 ? nullptr : object9->model_160.get();
                child_504 = model3->field_50.get();
                for (;;) {
                    object12 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
                    model5 = !object12 ? nullptr : object12->model_160.get();
                    child_543 = model5->field_54.get();
                    if (child_504 == child_543) break;
                    if (child_504->field_4 == local.field_50.get()[s32(value29)]) {
                        do {
                            value_03 = child_504->field_0;
                            child_402 = local.field_40.get();
                            p11 = pointer<Vec3>(value_03 + 20);
                            local.field_188 = pointer<Object_24>(value_03)->field_14.x;
                            local.field_18C = p11->y;
                            local.field_190 = p11->z;
                            if (child_402) {
                                value10 = (local.field_44 - s32(addressOf(child_402))) / 20;
                                if (value29 < value10) break;
                            }
                            child_402 = local.field_40.get();
                        } while (false);
                        p3 = as<Vec3>(&child_402->items_4[value30]);
                        value_18C = bitsOf(local.field_18C);
                        p3->x = local.field_188;
                        value_190 = bitsOf(local.field_190);
                        p3->y = floatOf(value_18C);
                        p3->z = floatOf(value_190);
                        break;
                    }
                    child_504 = advance(child_504, 8);
                }
                ++value29;
                value30 += 20;
            }
            exe::UnitController_DebrisGroupVector_PushBack(advance(self, 812), advance(&local, 60));
            auto* child_205 = local.field_20.get();
            const s32 value31 = child_205 ? s32(local.field_24.address - addressOf(child_205)) >> 2 : 0;
            exe::UnitController_DebrisNodeEntryVector_Resize(advance(&local, 60), value31, 0, local.field_E4, local.field_E8, local.field_EC, 0);
            u32 value20 = 0u;
            s32 value32 = 0;
            for (;;) {
                child_20 = local.field_20.get();
                if (!child_20 || value20 >= u32(s32(local.field_24.address - addressOf(child_20)) >> 2)) break;
                do {
                    child_405 = local.field_40.get();
                    p5 = as<s32>(child_20 + s32(value20));
                    if (child_405) {
                        value17 = (local.field_44 - s32(addressOf(child_405))) / 20;
                        if (value20 < value17) break;
                    }
                    child_405 = local.field_40.get();
                } while (false);
                at<s32>(child_405, value32) = *p5;
                child_203 = local.field_20.get();
                if (!child_203 || value20 >= u32(s32(local.field_24.address - addressOf(child_203)) >> 2)) child_203 = local.field_20.get();
                do {
                    exe::SceneNode_SetVisibilityFactor(child_203[s32(value20)], 0, 0);
                    child_204 = local.field_20.get();
                    if (child_204) {
                        child_24 = local.field_24.get();
                        if (value20 < u32(s32(addressOf(child_24) - addressOf(child_204)) >> 2)) break;
                    }
                    child_24 = local.field_24.get();
                    child_204 = local.field_20.get();
                } while (false);
                child_2042 = child_204[s32(value20)].get();
                if (!child_204 || value20 >= u32(s32(addressOf(child_24) - addressOf(child_204)) >> 2)) child_204 = local.field_20.get();
                do {
                    copyLocalPosition = exe::Node_CopyLocalPosition(child_204[s32(value20)], local2);
                    local.field_68 = copyLocalPosition->y + 1e+05f;
                    local.field_18 = bitsOf(copyLocalPosition->z + 1e+05f);
                    local.field_C4 = 1e+05f + copyLocalPosition->x;
                    local.field_C8 = local.field_68;
                    local.field_CC = floatOf(local.field_18);
                    callVirtual(child_2042, 11, {&local.field_C4});
                    child_403 = local.field_40.get();
                    if (child_403) {
                        value13 = (local.field_44 - s32(addressOf(child_403))) / 20;
                        if (value20 < value13) break;
                    }
                    child_403 = local.field_40.get();
                } while (false);
                at<s32>(child_403, value32 + 16) = 0;
                object7 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
                model2 = !object7 ? nullptr : object7->model_160.get();
                child_50 = model2->field_50.get();
                for (;;) {
                    object11 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
                    model4 = !object11 ? nullptr : object11->model_160.get();
                    child_542 = model4->field_54.get();
                    if (child_50 == child_542) break;
                    if (child_50->field_4 == s32(local.field_20.get()[s32(value20)].address)) {
                        do {
                            value_02 = child_50->field_0;
                            child_40 = local.field_40.get();
                            p9 = pointer<Vec3>(value_02 + 20);
                            local.field_5C = pointer<Object_24>(value_02)->field_14.x;
                            local.field_60 = p9->y;
                            local.field_64 = p9->z;
                            if (child_40) {
                                value21 = (local.field_44 - s32(addressOf(child_40))) / 20;
                                if (value20 < value21) break;
                            }
                            child_40 = local.field_40.get();
                        } while (false);
                        p2 = as<Vec3>(&child_40->items_4[value32]);
                        value_60 = bitsOf(local.field_60);
                        p2->x = local.field_5C;
                        value_64 = bitsOf(local.field_64);
                        p2->y = floatOf(value_60);
                        p2->z = floatOf(value_64);
                        break;
                    }
                    child_50 = advance(child_50, 8);
                }
                ++value20;
                value32 += 20;
            }
            exe::UnitController_DebrisGroupVector_PushBack(advance(self, 828), advance(&local, 60));
            auto* child_406 = local.field_40.get();
            if (child_406) exe::free(child_406);
            auto* child_7C5 = local.field_7C.get();
            local.field_40.address = 0;
            local.field_44 = 0;
            local.field_48 = 0;
            if (child_7C5) exe::free(child_7C5);
            auto* child_206 = local.field_20.get();
            local.field_7C.address = 0;
            local.field_80 = 0;
            local.field_84 = 0;
            if (child_206) exe::free(child_206);
            auto* child_507 = local.field_50.get();
            local.field_20.address = 0;
            local.field_24.address = 0;
            local.field_28 = 0;
            if (child_507) exe::free(child_507);
            auto* child_411 = local.field_4.get();
            local.field_50.address = 0;
            local.field_54.address = 0;
            local.field_58 = 0;
            if (child_411) exe::free(child_411);
        }
        else {
            auto* child_207 = local.field_20.get();
            if (child_207) exe::free(child_207);
            auto* child_508 = local.field_50.get();
            local.field_20.address = 0;
            local.field_24.address = 0;
            local.field_28 = 0;
            if (child_508) exe::free(child_508);
            auto* child_412 = local.field_4.get();
            local.field_50.address = 0;
            local.field_54.address = 0;
            local.field_58 = 0;
            if (child_412) exe::free(child_412);
        }
        auto* characters3 = local.field_10.characters.get();
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        const bool yes = !characters3;
        if (!yes) {
            const s32 value33 = local.field_10.length + 1;
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, value33, 1);
        }
        ++value8;
    } while (value8 < 20);
    Object_21* object16 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
    auto* model7 = !object16 ? nullptr : object16->model_160.get();
    self->field_370 = exe::Model_FindNoteNode(model7, kText_front);
    Object_21* object17 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
    auto* model8 = !object17 ? nullptr : object17->model_160.get();
    self->field_374 = exe::Model_FindNoteNode(model8, kText_back);
    Object_21* object18 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
    auto* model9 = !object18 ? nullptr : object18->model_160.get();
    exe::Node_CollectChildrenByNamePrefix(model9, &local.field_D0, kText_hajobelso);
    u32 value34 = 0u;
    Ref<SceneNode>* child_D4{};
    s32 value_D8{};
    for (;;) {
        auto* child_D42 = local.field_D4.get();
        if (!child_D42 || value34 >= u32(local.field_D8 - s32(addressOf(child_D42)) >> 2)) break;
        do {
            exe::SceneNode_SetVisibilityFactor(child_D42[s32(value34)], 0, 0);
            child_D4 = local.field_D4.get();
            if (child_D4) {
                value_D8 = local.field_D8;
                if (value34 < u32(value_D8 - s32(addressOf(child_D4)) >> 2)) break;
            }
            value_D8 = local.field_D8;
            child_D4 = local.field_D4.get();
        } while (false);
        auto* child_D43 = child_D4[s32(value34)].get();
        if (!child_D4 || value34 >= u32(value_D8 - s32(addressOf(child_D4)) >> 2)) child_D4 = local.field_D4.get();
        auto* copyLocalPosition2 = exe::Node_CopyLocalPosition(child_D4[s32(value34)], local2);
        local.field_18 = bitsOf(copyLocalPosition2->y + 1e+05f);
        local.field_68 = copyLocalPosition2->z + 1e+05f;
        local.field_C4 = 1e+05f + copyLocalPosition2->x;
        local.field_C8 = floatOf(local.field_18);
        local.field_CC = local.field_68;
        callVirtual(child_D43, 11, {&local.field_C4});
        ++value34;
    }
    local.field_30.address = 0;
    local.field_34 = 0;
    local.field_38 = 0;
    Object_21* object19 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
    auto* model10 = !object19 ? nullptr : object19->model_160.get();
    local.field_18 = exe::Model_FindNoteNode(model10, kText_firstnode);
    exe::UnitController_NodePtrVector_Resize(&self->forceStaging.field_2C, 0, 0);
    local.field_A8 = 0;
    local.field_AC.address = 0;
    local.field_B0 = 0;
    EntityPose* child_182 = pointer<EntityPose>(self->forceStaging.field_18);
    auto* child_360 = child_182->field_360.get();
    auto* model11 = !child_360 ? nullptr : child_360->model_160.get();
    auto* child_3602 = child_182->field_360.get();
    local.field_68 = floatOf(model11->field_C);
    auto* model12 = !child_3602 ? nullptr : child_3602->model_160.get();
    auto* child_509 = model12->field_50.get();
    void* child_8C = &model12->field_4C;
    local.field_8C.address = addressOf(child_8C);
    s32 value_A8{};
    s32 value_04{};
    Object_25* child_AC{};
    Object_19* child_413{};
    Object_19* child_414{};
    s32 value_30{};
    UnitController* unitController2{};
    u32 value35{};
    s32 value36{};
    for (;;) {
        Object_21* object20 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
        auto* model13 = !object20 ? nullptr : object20->model_160.get();
        auto* child_545 = model13->field_54.get();
        if (child_509 == child_545) break;
        do {
            if (child_509->field_4 != local.field_18 && child_509->field_4 != s32(bitsOf(local.field_68)) && child_509->field_4 != self->field_370) {
                if (child_509->field_4 != self->field_374) break;
                child_8C = local.field_8C.get();
            }
            value_04 = child_509->field_0;
            value_30 = self->forceStaging.field_30.address;
            unitController2 = as<UnitController>(&self->forceStaging.field_2C);
            value36 = value_04 + 12;
            local.field_A0 = floatOf(value_04);
            local.field_B4 = floatOf(value36);
            value35 = value_30 != 0 ? u32(s32(unitController2->forceStaging.field_4.address) - value_30 >> 2) : 0u;
            if (value_30 != 0 && value35 < u32(unitController2->forceStaging.field_8 - value_30 >> 2)) {
                child_414 = unitController2->forceStaging.field_4.get();
                part<s32>(child_414->items_0, 0) = value36;
                unitController2->forceStaging.field_4.address = addressOf(&child_414->field_4);
            }
            else {
                child_413 = unitController2->forceStaging.field_4.get();
                exe::UnitController_NodePtrVector_InsertOne(unitController2, &local.field_94, unitController2, child_413, &local.field_B4);
            }
            value_A8 = local.field_A8;
            child_AC = local.field_AC.get();
            if (value_A8 != 0 && u32(s32(addressOf(child_AC)) - value_A8 >> 2) < u32(local.field_B0 - value_A8 >> 2)) {
                child_AC->field_0 = value_04;
                local.field_AC.address = addressOf(&child_AC->field_4);
            }
            else {
                exe::GameResource_Type54List_InsertOne(&local.field_A4, &local.field_B8, &local.field_A4, child_AC, &local.field_A0);
            }
        } while (false);
        child_8C = local.field_8C.get();
        child_509 = advance(child_509, 8);
    }
    const s32 value_302 = self->forceStaging.field_30.address;
    auto* unitController3 = as<UnitController>(&self->forceStaging.field_2C);
    const s32 value37 = value_302 != 0 ? s32(unitController3->forceStaging.field_4.address) - value_302 >> 2 : 0;
    const s32 value_330 = self->field_330;
    const s32 value38 = value_330 != 0 ? self->field_334 - value_330 >> 4 : 0;
    exe::DynShapeDescVector_ResizeWithDefault(&local.field_2C, value38 + value37);
    local.field_F8 = 1.0f;
    local.field_FC = 1.0f;
    local.field_100 = 1.0f;
    local.field_104 = 1.0f;
    local.field_128 = 1.0f;
    local.field_118 = 1.0f;
    local.field_108 = 1.0f;
    local.field_124 = 0.0f;
    local.field_120 = 0.0f;
    local.field_11C = 0.0f;
    local.field_114 = 0.0f;
    local.field_110 = 0.0f;
    local.field_10C = 0.0f;
    local.field_134 = 0.0f;
    local.field_130 = 0.0f;
    local.field_12C = 0.0f;
    local.field_140 = 0.0f;
    local.field_13C = 0.0f;
    local.field_138 = 0.0f;
    local.field_14C = 0.0f;
    local.field_148 = 0.0f;
    local.field_144 = 0.0f;
    local.field_154 = 0.0f;
    local.field_158 = 0.0f;
    local.field_16C.address = 0;
    local.field_170 = 0u;
    local.field_174 = 0u;
    local.field_F4 = 0;
    local.field_150 = 0;
    local.field_15C = 1e+03f;
    local.field_160 = 1e+03f;
    local.entityPose_168.address = 0;
    local.field_164.address = 0;
    u32 value39 = 0u;
    s32 value40 = 0;
    Object_26* child_30{};
    s32 value_34{};
    Object_27* object21{};
    s32* p12{};
    u32 value41{};
    u32 value42{};
    Object_28* object22{};
    s32 value_602{};
    Object_26* child_302{};
    Vec3* p13{};
    u32 value43{};
    Object_26* child_303{};
    u32 value44{};
    Vec3* p14{};
    s32 value_642{};
    Object_26* child_304{};
    Object_12* singleton5{};
    u32 value45{};
    Object_26* child_305{};
    u32 value46{};
    Object_26* child_306{};
    Object_26* child_307{};
    u32 value47{};
    u32 value48{};
    u32 value49{};
    Object_6* object23{};
    u32 i{};
    for (;;) {
        const s32 value_303 = self->forceStaging.field_30.address;
        auto* unitController4 = as<UnitController>(&self->forceStaging.field_2C);
        if (value_303 == 0 || value39 >= u32(s32(unitController4->forceStaging.field_4.address) - value_303 >> 2)) break;
        do {
            singleton5 = exe::GameSettings_GetSingleton(value_303);
            child_303 = local.field_30.get();
            if (child_303) {
                value48 = (local.field_34 - s32(addressOf(child_303))) / 72;
                if (value39 < value48) break;
            }
            child_303 = local.field_30.get();
        } while (false);
        do {
            at<float>(child_303, value40 + 4) = at<float>(singleton5, local.field_88 * 56 + 1300);
            child_306 = local.field_30.get();
            object21 = pointer<Object_27>(value39 * 4);
            p12 = as<s32>(advance(self->forceStaging.field_30.get(), s32(addressOf(object21))));
            if (child_306) {
                value43 = (local.field_34 - s32(addressOf(child_306))) / 72;
                if (value39 < value43) break;
            }
            child_306 = local.field_30.get();
        } while (false);
        at<s32>(child_306, value40 + 20) = *p12;
        s32 value_A82 = local.field_A8;
        if (value_A82 == 0 || value39 >= u32(s32(local.field_AC.address) - value_A82 >> 2)) value_A82 = local.field_A8;
        do {
            object22 = pointer<Object_28>(at<s32>(object21, value_A82));
            child_302 = local.field_30.get();
            p14 = as<Vec3>(&object22->field_14);
            local.field_5C = object22->field_14;
            local.field_60 = p14->y;
            local.field_64 = p14->z;
            if (child_302) {
                value47 = (local.field_34 - s32(addressOf(child_302))) / 72;
                if (value39 < value47) break;
            }
            child_302 = local.field_30.get();
        } while (false);
        do {
            value_602 = bitsOf(local.field_60);
            p13 = as<Vec3>(&child_302->items_3C[value40]);
            p13->x = local.field_5C;
            value_642 = bitsOf(local.field_64);
            p13->y = floatOf(value_602);
            p13->z = floatOf(value_642);
            child_30 = local.field_30.get();
            if (child_30) {
                value46 = (local.field_34 - s32(addressOf(child_30))) / 72;
                if (value39 < value46) break;
            }
            child_30 = local.field_30.get();
        } while (false);
        do {
            at<s32>(child_30, value40 + 12) = 13;
            child_305 = local.field_30.get();
            if (child_305) {
                value44 = (local.field_34 - s32(addressOf(child_305))) / 72;
                if (value39 < value44) break;
            }
            child_305 = local.field_30.get();
        } while (false);
        at<s32>(child_305, value40 + 8) = 1;
        const s32 value50 = callVirtual<s32>(pointer<void>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336)), 7) - 7;
        switch (value50) {
        case 0: {
            value49 = 64u;
            break;
        }
        case 1: {
            value49 = 8192u;
            break;
        }
        case 2: {
            value49 = 32u;
            break;
        }
        case 3: {
            value49 = (pointer<u8>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336))[2056] != 0 ? 2048 : 0) + 2048;
            break;
        }
        case 4: {
            value49 = 1024u;
            break;
        }
        case 5: {
            value49 = (pointer<u8>(at<s32>(pointer<u8>(self->forceStaging.field_18), 1336))[2056] != 0 ? 256 : 0) + 256;
            break;
        }
        case 6: {
            value49 = 16u;
            break;
        }
        case 7: {
            value49 = 128u;
            break;
        }
        default: {
            value49 = 0u;
            break;
        }
        }
        do {
            child_307 = local.field_30.get();
            if (child_307) {
                value_34 = local.field_34;
                value45 = (value_34 - s32(addressOf(child_307))) / 72;
                if (value39 < value45) break;
            }
            value_34 = local.field_34;
            child_307 = local.field_30.get();
        } while (false);
        do {
            object23 = as<Object_6>(advance(child_307, value40));
            if (child_307) {
                value42 = (value_34 - s32(addressOf(child_307))) / 72;
                if (value39 < value42) break;
            }
            child_307 = local.field_30.get();
        } while (false);
        do {
            at<s32>(child_307, value40 + 12) = object23->field_C | value49;
            child_304 = local.field_30.get();
            if (child_304) {
                value41 = (local.field_34 - s32(addressOf(child_304))) / 72;
                if (value39 < value41) break;
            }
            child_304 = local.field_30.get();
        } while (false);
        const u32 value_174 = local.field_174;
        auto* object24 = as<Object_6>(advance(child_304, value40));
        if (local.field_170 == value_174) {
            const u32 value51 = value_174 * 2 + 2;
            local.field_174 = value51;
            auto* new_ = exe::operator_new(value51 * 4);
            auto* p15 = new_;
            for (i = 0u; i < local.field_170; ++i) {
                if (p15) p15[i] = local.field_16C.get()[i];
            }
            auto* child_16C = local.field_16C.get();
            if (child_16C) exe::free_BF6989(child_16C);
            local.field_16C.address = addressOf(new_);
        }
        auto* p16 = as<Ref<Object_6>>(local.field_16C.get() + s32(local.field_170));
        if (p16) (*p16).address = addressOf(object24);
        ++local.field_170;
        value40 += 72;
        ++value39;
    }
    Object_21* object25 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
    auto* model14 = !object25 ? nullptr : object25->model_160.get();
    const s32 noteNode = exe::Model_FindNoteNode(model14, kText_periszkop);
    EntityPose* child_183 = pointer<EntityPose>(self->forceStaging.field_18);
    auto* child_538 = child_183->field_538.get();
    if (!(child_538->field_510 > 0.0f) && !(child_538->field_514 > 0.0f) && noteNode != 0) {
        local.field_1A4 = 4;
        local.field_194.field_0 = 0.0f;
        local.field_194.field_4 = 0.0f;
        local.field_194.field_8 = 0;
        local.field_194.field_C = 0u;
        local.sizedStoragePool_1A8.address = 0;
        local.field_1CC = 1.0f;
        local.field_1BC = 1.0f;
        local.field_1AC = 1.0f;
        local.field_1C8 = 0.0f;
        local.field_1C4 = 0.0f;
        local.field_1C0 = 0.0f;
        local.field_1B8 = 0.0f;
        local.field_1B4 = 0.0f;
        local.field_1B0 = 0.0f;
        local.field_1D8 = 0.0f;
        local.field_1D4 = 0.0f;
        local.field_1D0 = 0.0f;
        auto* child_3603 = child_183->field_360.get();
        auto* model15 = !child_3603 ? nullptr : child_3603->model_160.get();
        auto* child_5010 = model15->field_50.get();
        bool leave2 = false;
        for (;;) {
            Object_21* object26 = pointer<Object_21>(at<s32>(pointer<u8>(self->forceStaging.field_18), 864));
            auto* model16 = !object26 ? nullptr : object26->model_160.get();
            auto* child_546 = model16->field_54.get();
            if (child_5010 == child_546) {
                leave2 = true;
                break;
            }
            if (child_5010->field_4 == noteNode) break;
            child_5010 = advance(child_5010, 8);
        }
        if (!leave2) {
            const s32 value_05 = child_5010->field_0;
            char* p17 = pointer<char>(value_05 + 12);
            local.field_194.field_4 = 1.0f;
            self->forceStaging.field_10.characters.address = addressOf(p17);
            local.sizedStoragePool_1A8.address = addressOf(p17);
            exe::function_C336C0(&local.field_1AC, exe::Node_GetLocalMatrix(noteNode));
            local.field_5C = pointer<Object_24>(value_05)->field_14.x;
            const u32 value_1742 = local.field_174;
            const u32 value_170 = local.field_170;
            local.field_60 = pointer<Object_24>(value_05)->field_14.y;
            const float z = pointer<Object_24>(value_05)->field_14.z;
            local.field_194.field_8 = 2;
            local.field_64 = z;
            local.field_194.field_C = 5u;
            local.field_1D0 = local.field_5C + local.field_1D0;
            local.field_1D4 += local.field_60;
            local.field_1D8 = local.field_64 + local.field_1D8;
            self->field_390 = local.field_1D4;
            if (value_170 == value_1742) {
                const u32 value52 = value_1742 * 2 + 2;
                local.field_174 = value52;
                auto* new_2 = exe::operator_new(value52 * 4);
                auto* p18 = new_2;
                for (u32 j = 0u; j < local.field_170; ++j) {
                    if (p18) p18[j] = local.field_16C.get()[j];
                }
                auto* child_16C2 = local.field_16C.get();
                if (child_16C2) exe::free_BF6989(child_16C2);
                local.field_16C.address = addressOf(new_2);
            }
            auto* p19 = as<Ref<Object_6>>(local.field_16C.get() + s32(local.field_170));
            if (p19) (*p19).address = addressOf(&local.field_194);
            ++local.field_170;
        }
    }
    EntityPose* child_184 = pointer<EntityPose>(self->forceStaging.field_18);
    if (child_184->worldValid == 0) exe::EntityPose_RefreshWorld(child_184, self);
    exe::function_C336C0(&local.field_108, &child_184->world);
    EntityPose* child_185 = pointer<EntityPose>(self->forceStaging.field_18);
    local.field_F8 = child_185->field_538->field_B0;
    local.field_FC = 0.0f;
    local.field_100 = 0.0f;
    local.field_104 = 0.0f;
    local.field_158 = 1.0f;
    local.entityPose_168.address = addressOf(child_185);
    local.field_164.address = addressOf(&self->forceStaging.field_1C);
    if (1e+02f > local.field_F8) local.field_F4 = 1;
    auto* body = exe::Dyn_World_CreateBody(g_E188A8->dyn_18, &local.field_F4);
    self->forceStaging.field_28 = addressOf(body);
    Vec3 place{};
    Vec3 place2{};
    exe::function_C31F90(body, &place2, &place);
    local.field_B8 = place.x - place2.x;
    local.field_94 = local.field_B8;
    local.field_BC = place.y - place2.y;
    const s32 value_BC = bitsOf(local.field_BC);
    local.field_98 = floatOf(value_BC);
    local.field_C0 = place.z - place2.z;
    const float x_B8 = local.field_B8;
    local.field_9C = local.field_C0;
    local.field_94 = x_B8 * x_B8;
    const float x_98 = local.field_98;
    local.field_98 = x_98 * x_98;
    const float x_9C = local.field_9C;
    local.field_9C = x_9C * x_9C;
    auto* singleton6 = exe::GameSettings_GetSingleton(value_BC);
    const float x_9C2 = local.field_9C;
    const float x_982 = local.field_98;
    EntityPose* child_186 = pointer<EntityPose>(self->forceStaging.field_18);
    auto* p20 = as<Vec3>(advance(singleton6, local.field_88 * 56 + 1280));
    local.field_6C = x_9C2 + x_982;
    const float x_94 = local.field_94;
    local.field_70 = x_9C2 + x_94;
    local.field_74 = x_94 + x_982;
    Dyn* child_28 = pointer<Dyn>(self->forceStaging.field_28);
    local.field_18 = bitsOf(child_186->field_538->field_B0 / 12.0f);
    const float x_18 = floatOf(local.field_18);
    local.field_6C = x_18 * local.field_6C;
    local.field_70 = x_18 * local.field_70;
    local.field_74 = x_18 * local.field_74;
    local.field_6C = p20->x * local.field_6C;
    local.field_70 = p20->y * local.field_70;
    local.field_74 = p20->z * local.field_74;
    exe::Dyn_Body_SetInertia(child_28, &local.field_6C);
    auto* child_16C3 = local.field_16C.get();
    if (child_16C3) exe::free_BF6989(child_16C3);
    const s32 value_A83 = local.field_A8;
    if (value_A83 != 0) exe::free(value_A83);
    auto* child_308 = local.field_30.get();
    local.field_A8 = 0;
    local.field_AC.address = 0;
    local.field_B0 = 0;
    if (child_308) exe::free(child_308);
    auto* child_D44 = local.field_D4.get();
    local.field_30.address = 0;
    local.field_34 = 0;
    local.field_38 = 0;
    if (child_D44) exe::free(child_D44);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_UnitController_BuildSubObjectsAndHullBody), "lanec_ships", "UnitController_BuildSubObjectsAndHullBody", GAME_MEMBER(UnitController_BuildSubObjectsAndHullBody)},
};
const bool installed = install(rows);
}  // namespace
}
