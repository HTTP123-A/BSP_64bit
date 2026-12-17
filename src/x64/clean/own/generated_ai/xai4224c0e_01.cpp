// xai4224c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai4224c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai4224c0e {
namespace {
// 4224C0
void AvoidZoneSegmentList_RefillFromManager(AvoidZoneSegmentList* self, Geometry* geometry) {
    if (self->field_0 != 0) exe::AvoidZoneSegmentList_Clear(self);
    auto* singleton = exe::AvoidZoneManager_GetSingleton(0);
    auto* groupForLayerOrBelow = exe::AvoidZoneManager_GroupForLayerOrBelow(singleton, self->field_4);
    if (groupForLayerOrBelow) self->field_0 = exe::AvoidZoneGroup_SelectSegmentRunsInBox(groupForLayerOrBelow, geometry);
}

// 423190
void AvoidZone_EnsureCornerClearanceScale(s32 value, Object_7* object) {
    const float x_20 = object->field_20;
    Object_8 local{};
    local.field_8 = floatOf(value);
    if (x_20 > 0.0f) return;
    auto* singleton = exe::AvoidZoneManager_GetSingleton(value);
    auto* criticalSection = singleton->criticalSection.get();
    struct { Object_10 part; u8 rest[4]; } local3_{};
    Object_10& local3 = local3_.part;
    local3.field_18 = kTable_WarningManager;
    local3.field_1C.address = addressOf(criticalSection);
    if (criticalSection) {
        call(imported(kImport_EnterCriticalSection), 0, {criticalSection});
        ++criticalSection->field_18;
    }
    const float x = object->field_10 + object->field_0;
    const float x2 = object->field_14 + object->field_4;
    local.field_0 = object->field_10 * 8e+02f;
    const float x3 = object->field_14 * 8e+02f;
    local.field_0 += x;
    const float x_0 = local.field_0;
    local3.field_0 = x_0;
    const float x4 = x3 + x2;
    local3.field_4 = x4;
    Object_9 local2{};
    local2.field_0 = x_0 - 8e+02f;
    local2.field_4 = x4 - 8e+02f;
    local.field_0 = x_0 + 8e+02f;
    local.field_4 = 8e+02f + x4;
    const float x_02 = local2.field_0;
    local3.field_20.field_0 = x_02;
    const float x_4 = local2.field_4;
    local3.field_24 = x_4;
    local3.field_2C = x_4;
    local3.field_28 = x_02;
    exe::Geometry_IncludePoint(&local3.field_20, &local);
    AvoidZoneSegmentList avoidZoneSegmentList{};
    avoidZoneSegmentList.field_0 = 0;
    avoidZoneSegmentList.field_4 = 0;
    const s32 value_8 = bitsOf(local.field_8);
    const s32 value_C = pointer<AvoidZone>(value_8)->field_C;
    if (value_C != 0) exe::AvoidZoneSegmentList_Clear(&avoidZoneSegmentList);
    avoidZoneSegmentList.field_4 = value_C;
    if (avoidZoneSegmentList.field_0 != 0) exe::AvoidZoneSegmentList_Clear(&avoidZoneSegmentList);
    auto* singleton2 = exe::AvoidZoneManager_GetSingleton(0);
    auto* groupForLayerOrBelow = exe::AvoidZoneManager_GroupForLayerOrBelow(singleton2, avoidZoneSegmentList.field_4);
    if (groupForLayerOrBelow) {
        avoidZoneSegmentList.field_0 = exe::AvoidZoneGroup_SelectSegmentRunsInBox(groupForLayerOrBelow, &local3.field_20);
    }
    local.field_8 = object->field_10 * 1.6e+03f;
    local2.field_0 = x;
    local.field_C = 1.6e+03f * object->field_14;
    local2.field_4 = x2;
    local.field_0 = local.field_8 + x;
    local.field_4 = local.field_C + x2;
    float x_03{};
    if (exe::AvoidZoneSegmentList_NearestHit(&avoidZoneSegmentList, &local2, &local, &local3.field_10) == 0) {
        x_03 = 8e+02f;
    }
    else {
        local3.field_8.field_0 = local2.field_0 - local3.field_10;
        local3.field_C = local2.field_4 - local3.field_14;
        x_03 = exe::Vector2f_LengthWithCutoff(&local3.field_8) * 0.5f;
        local.field_8 = object->field_10 * x_03;
        local.field_C = x_03 * object->field_14;
        local.field_0 = local.field_8 + x;
        local.field_4 = local.field_C + x2;
        local3.field_0 = local.field_0;
        local3.field_4 = local.field_4;
    }
    float pointDistance = exe::AvoidZoneSegmentList_PointDistance(&avoidZoneSegmentList, &local3);
    if (x_03 - 1.0f > pointDistance) {
        bool leave = false;
        do {
            local.field_0 = x_03 - 5e+01f;
            x_03 = (pointDistance + x_03) * 0.5f;
            if (!(local.field_0 > x_03)) x_03 = local.field_0;
            if (25.0f > x_03) {
                leave = true;
                break;
            }
            local.field_8 = x_03 * object->field_10;
            local.field_C = x_03 * object->field_14;
            local3.field_8.field_0 = local.field_8 + x;
            local3.field_C = local.field_C + x2;
            local3.field_0 = local3.field_8.field_0;
            local3.field_4 = local3.field_C;
            pointDistance = exe::AvoidZoneSegmentList_PointDistance(&avoidZoneSegmentList, &local3);
        } while (x_03 - 1.0f > pointDistance);
        if (!leave) {
            object->field_20 = x_03;
            exe::AvoidZoneSegmentList_Clear(&avoidZoneSegmentList);
            if (!criticalSection) return;
        }
        else {
            x_03 = 2e+01f;
            object->field_20 = x_03;
            exe::AvoidZoneSegmentList_Clear(&avoidZoneSegmentList);
            if (!criticalSection) return;
        }
    }
    else {
        object->field_20 = x_03;
        exe::AvoidZoneSegmentList_Clear(&avoidZoneSegmentList);
        if (!criticalSection) return;
    }
    --criticalSection->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {criticalSection});
}

// 423520
Object_14* AvoidZone_CornerOffsetPoint(s32 value, Object_14* object, s32 arg2, float x3) {
    auto* object2 = pointer<AvoidZone>(value)->corners.get()[arg2 % pointer<AvoidZone>(value)->count].get();
    exe::AvoidZone_EnsureCornerClearanceScale(value, object2);
    float x_20 = object2->field_20;
    if (x_20 > x3) x_20 = x3;
    const float x = x_20 * object2->field_14;
    object->field_0 = x_20 * object2->field_10 + object2->field_0;
    object->field_4 = object2->field_4 + x;
    return object;
}

// 4235A0
void AvoidZoneDraftScratch_Destruct(AvoidZoneDraftScratch* self) {
    const s32 value_58 = self->field_58;
    if (value_58 != 0) exe::free(value_58);
    auto* object = &self->field_44;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::function_41F7B0(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_30 = self->field_30;
    if (value_30 != 0) exe::free(value_30);
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    const s32 value_20 = self->field_20;
    if (value_20 != 0) exe::free(value_20);
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    const s32 value_10 = self->field_10;
    if (value_10 != 0) exe::free(value_10);
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
}

// 423AF0
void AvoidZoneRegistry_ResetLayers(AvoidZoneRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        if (child_0 == child_4) return;
        auto* child_8 = child_0->field_8.get();
        child_8->field_4 = 1.2e+04f;
        auto* object = &child_8->field_18;
        child_8->field_C = 2.4e+03f;
        child_8->field_8 = 10;
        child_8->field_10 = 2.0f;
        exe::STL_ByteVector_ResizeFill(object, 100, 0);
        const s32 value_8 = object->field_8;
        const s32 value_4 = object->field_4;
        if (value_4 != value_8) std::memset(pointer<void>(value_4), 0, u32(value_8 - value_4));
        child_0 = child_0->field_0.get();
    }
}

// 423C50
// to polish: block left with break, long
void AvoidZoneManager_BuildDraftPhysicsForExistingGroup(AvoidZoneManager* self, s32 arg1, s32 arg2) {
    struct { Object_22 part; u8 rest[4]; } local_{};
    Object_22& local = local_.part;
    local.avoidZoneManager_4C.address = addressOf(self);
    auto* groupForLayerOrBelow = exe::AvoidZoneManager_GroupForLayerOrBelow(self, arg1);
    const s32 value_10 = groupForLayerOrBelow->field_10;
    local.avoidZoneGroup_58.address = addressOf(groupForLayerOrBelow);
    struct { Object_24 part; u8 rest[4]; } local2_{};
    Object_24& local2 = local2_.part;
    CharacterString characterString{};
    u32 local3[2]{};
    struct { PolygonPartition part; u8 rest[128]; } polygonPartition_{};
    PolygonPartition& polygonPartition = polygonPartition_.part;
    if (value_10 == arg1) {
        auto* colour = groupForLayerOrBelow->colour.get();
        auto* object = advance(groupForLayerOrBelow->colour.get(), groupForLayerOrBelow->names * 4);
        local.field_44.address = addressOf(colour);
        if (colour != object) {
            s32 value_C{};
            u32 value{};
            s32 value2{};
            u32 value3{};
            s32* child_02{};
            Object_29* child_8{};
            u32 value4{};
            s32 value5{};
            Object_29* child_82{};
            Vec3* p{};
            s32 value6{};
            float x{};
            s32 value_4{};
            Object_30* child_84{};
            s32 value7{};
            AvoidZoneManager* avoidZoneManager_4C{};
            s32 value8{};
            Object_31* child_4{};
            s32 value9{};
            Length_error_std* length_error_std{};
            Object_32* hullHandle{};
            u32* child_28{};
            u32 value10{};
            Object_31* child_42{};
            Object_32* child_43{};
            u32 value11{};
            Object_33* object3{};
            s32 value_C2{};
            u32* child_282{};
            u32 child_2822{};
            s32 value_42{};
            s32 value12{};
            u32 value13{};
            s32* new_{};
            s32 value_2C{};
            s32* p2{};
            s32 value_38{};
            s32 value14{};
            Object_30* child_85{};
            u32 i{};
            Object_34* object4{};
            float* p3{};
            Object_27* object5{};
            s32 value15{};
            u32 value16{};
            s32* child_D8{};
            s32* child_D82{};
            float x2{};
            u32 value17{};
            float x_0{};
            Ref<Object_24>* p4{};
            Object_30* child_86{};
            u32 value18{};
            u32* child_283{};
            s32 value_0{};
            Object_30* child_87{};
            s32 body{};
            s32 value19{};
            AvoidZoneManager* avoidZoneManager_4C2{};
            s32 value_43{};
            u32* child_284{};
            u32 value20{};
            Object_4* object2{};
            u32 child_2842{};
            s32 value21{};
            Object_30* child_88{};
            u32* child_285{};
            Object_30* child_89{};
            s32 value_382{};
            s32 value22{};
            Object_35* object6{};
            u32 value23{};
            Object_30* child_83{};
            do {
                auto* child_0 = colour->field_0.get();
                if (child_0->field_4 >= 3u) {
                    local.field_38 = 0;
                    local.field_3C = 0;
                    local.field_40 = 0;
                    for (child_02 = child_0->field_0.get(); child_02 != child_0->field_0.get() + s32(child_0->field_4); ++child_02) {
                        exe::function_4222C0(&local.field_34, *child_02);
                    }
                    exe::PolygonPartition_ConstructOrderedPieces(&polygonPartition, &local.field_34, 0x3c8efa35);
                    const s32 result = exe::function_4F4130(&polygonPartition);
                    local.field_5C = result;
                    local.field_48 = 0;
                    if (result > 0) {
                        s32 value24 = 0;
                        do {
                            do {
                                exe::function_4F62C0(&polygonPartition, &local.field_24, value24);
                                child_28 = local.field_28.get();
                                if (child_28) {
                                    value11 = local.field_2C - s32(addressOf(child_28)) >> 2;
                                    if (value11 >= 3u) {
                                        local.field_8.address = 0;
                                        local.field_C = 0;
                                        local.field_10 = 0;
                                        exe::function_421AE0(&local.field_4, value11 * 2, local.field_18, local.field_1C, local.field_20);
                                        value_C = local.field_C;
                                        child_83 = local.field_8.get();
                                        local.field_18 = 0.0f;
                                        local.field_20 = 0.0f;
                                        local.field_14 = 0;
                                        local.field_0 = 0;
                                        value18 = 0u;
                                        for (;;) {
                                            child_282 = local.field_28.get();
                                            value_2C = local.field_2C;
                                            value14 = child_282 ? value_2C - s32(addressOf(child_282)) >> 2 : 0;
                                            if (local.field_14 >= value14) break;
                                            if (!child_282 || u32(local.field_14) >= u32(value_2C - s32(addressOf(child_282)) >> 2)) {
                                                child_282 = local.field_28.get();
                                                value_C = local.field_C;
                                                child_83 = local.field_8.get();
                                            }
                                            child_2822 = child_282[local.field_14];
                                            value_38 = local.field_38;
                                            if (value_38 == 0 || child_2822 >= u32(local.field_3C - value_38 >> 3)) {
                                                value_38 = local.field_38;
                                                value_C = local.field_C;
                                                child_83 = local.field_8.get();
                                            }
                                            do {
                                                p3 = pointer<float>(value_38 + s32(child_2822 * 8));
                                                if (child_83) {
                                                    value16 = (value_C - s32(addressOf(child_83))) / 12;
                                                    if (value18 < value16) break;
                                                }
                                                child_83 = local.field_8.get();
                                            } while (false);
                                            at<float>(pointer<u8>(local.field_0), s32(addressOf(child_83))) = *p3;
                                            child_284 = local.field_28.get();
                                            if (!child_284 || u32(local.field_14) >= u32(local.field_2C - s32(addressOf(child_284)) >> 2)) child_284 = local.field_28.get();
                                            child_2842 = child_284[local.field_14];
                                            value_382 = local.field_38;
                                            if (value_382 == 0 || child_2842 >= u32(local.field_3C - value_382 >> 3)) value_382 = local.field_38;
                                            do {
                                                object6 = pointer<Object_35>(value_382 + s32(child_2842 * 8));
                                                child_84 = local.field_8.get();
                                                if (child_84) {
                                                    value4 = (local.field_C - s32(addressOf(child_84))) / 12;
                                                    if (value18 < value4) break;
                                                }
                                                child_84 = local.field_8.get();
                                            } while (false);
                                            do {
                                                at<float>(pointer<u8>(local.field_0), s32(addressOf(child_84)) + 8) = object6->field_4;
                                                child_85 = local.field_8.get();
                                                if (child_85) {
                                                    value_C2 = local.field_C;
                                                    value10 = (value_C2 - s32(addressOf(child_85))) / 12;
                                                    if (value18 < value10) break;
                                                }
                                                value_C2 = local.field_C;
                                                child_85 = local.field_8.get();
                                            } while (false);
                                            do {
                                                object3 = pointer<Object_33>(s32(addressOf(child_85)) + local.field_0);
                                                if (child_85) {
                                                    value13 = (value_C2 - s32(addressOf(child_85))) / 12;
                                                    if (value18 + 1 < value13) break;
                                                }
                                                child_85 = local.field_8.get();
                                            } while (false);
                                            do {
                                                object4 = pointer<Object_34>(s32(addressOf(child_85)) + local.field_0 + 12);
                                                object4->field_0 = object3->field_0;
                                                object4->field_4 = object3->field_4;
                                                object4->field_8 = object3->field_8;
                                                child_87 = local.field_8.get();
                                                if (child_87) {
                                                    value17 = (local.field_C - s32(addressOf(child_87))) / 12;
                                                    if (value18 < value17) break;
                                                }
                                                child_87 = local.field_8.get();
                                            } while (false);
                                            do {
                                                value_0 = local.field_0;
                                                at<float>(child_87, value_0 + 4) = -5e+02f;
                                                child_89 = local.field_8.get();
                                                if (child_89) {
                                                    value20 = (local.field_C - s32(addressOf(child_89))) / 12;
                                                    if (value18 + 1 < value20) break;
                                                }
                                                child_89 = local.field_8.get();
                                            } while (false);
                                            do {
                                                at<float>(child_89, value_0 + 16) = 5e+02f;
                                                child_83 = local.field_8.get();
                                                if (child_83) {
                                                    value_C = local.field_C;
                                                    value3 = (value_C - s32(addressOf(child_83))) / 12;
                                                    if (value18 < value3) break;
                                                }
                                                value_C = local.field_C;
                                                child_83 = local.field_8.get();
                                            } while (false);
                                            x = at<float>(child_83, value_0);
                                            ++local.field_14;
                                            value8 = value_0 + 24;
                                            value18 += 2;
                                            local.field_0 = value8;
                                            local.field_18 = x + local.field_18;
                                            local.field_20 = at<float>(child_83, value8 + -16) + local.field_20;
                                        }
                                        value15 = child_282 ? value_2C - s32(addressOf(child_282)) >> 2 : 0;
                                        local.field_0 = value15;
                                        x2 = float(local.field_0);
                                        if (value15 < 0) x2 += 4.2949673e+09f;
                                        local.field_0 = bitsOf(x2);
                                        x_0 = floatOf(local.field_0);
                                        local.field_18 /= x_0;
                                        local.field_20 /= x_0;
                                        value2 = 0;
                                        value12 = 0;
                                        for (;;) {
                                            if (!child_83) {
                                                value21 = 0;
                                            }
                                            else {
                                                value19 = (value_C - s32(addressOf(child_83))) / 12;
                                                value21 = value19;
                                            }
                                            if (value2 >= value21) break;
                                            do {
                                                if (child_83) {
                                                    value = (value_C - s32(addressOf(child_83))) / 12;
                                                    if (u32(value2) < value) break;
                                                }
                                                child_83 = local.field_8.get();
                                            } while (false);
                                            p = as<Vec3>(advance(child_83, value12));
                                            ++value2;
                                            value7 = value12 + 12;
                                            p->x = at<float>(child_83, value12) - local.field_18;
                                            p->y -= 0.0f;
                                            p->z -= local.field_20;
                                            value_C = local.field_C;
                                            child_83 = local.field_8.get();
                                            value12 = value7;
                                        }
                                        do {
                                            if (child_83) {
                                                value22 = (value_C - s32(addressOf(child_83))) / 12;
                                                if (value22 != 0) break;
                                            }
                                            value_C = local.field_C;
                                            child_83 = local.field_8.get();
                                        } while (false);
                                        if (!child_83) {
                                            value6 = 0;
                                        }
                                        else {
                                            value5 = (value_C - s32(addressOf(child_83))) / 12;
                                            value6 = value5;
                                        }
                                        exe::DYN_ConvexHull_Construct(&local.field_50, value6, child_83);
                                        if (exe::DYN_ConvexHull_VertexCount(&local.field_50) < 4) {
                                            exe::DYN_ConvexHull_Destroy(&local.field_50);
                                            child_88 = local.field_8.get();
                                            if (child_88) exe::free(child_88);
                                            child_285 = local.field_28.get();
                                            local.field_8.address = 0;
                                            local.field_C = 0;
                                            local.field_10 = 0;
                                            if (!child_285) break;
                                            exe::free(child_285);
                                            break;
                                        }
                                        avoidZoneManager_4C = local.avoidZoneManager_4C.get();
                                        child_4 = avoidZoneManager_4C->field_6C.field_4.get();
                                        length_error_std = &avoidZoneManager_4C->field_6C;
                                        hullHandle = exe::STL_List_BuyNode_HullHandle(child_4, child_4->field_4, &local.field_50);
                                        exe::function_420030(length_error_std, 1);
                                        child_4->field_4.address = addressOf(hullHandle);
                                        (*hullHandle->field_4.get()).address = addressOf(hullHandle);
                                        child_42 = length_error_std->field_4.get();
                                        child_43 = child_42->field_4.get();
                                        local2.field_14 = addressOf(advance(child_43, 8));
                                        local2.field_38 = 1.0f;
                                        local2.field_28 = 1.0f;
                                        local2.field_18 = 1.0f;
                                        local.field_64 = 1.0f;
                                        local.field_68 = 1.0f;
                                        local.field_6C = 1.0f;
                                        local.field_70 = 1.0f;
                                        local.field_94 = 1.0f;
                                        local.field_84 = 1.0f;
                                        local.field_74 = 1.0f;
                                        local2.field_10 = 4;
                                        local2.field_0 = 0.0f;
                                        local2.field_4 = 0.0f;
                                        local2.field_34 = 0.0f;
                                        local2.field_30 = 0.0f;
                                        local2.field_2C = 0.0f;
                                        local2.field_24 = 0.0f;
                                        local2.field_20 = 0.0f;
                                        local2.field_1C = 0.0f;
                                        local2.field_44 = 0.0f;
                                        local2.field_40 = 0.0f;
                                        local2.field_3C = 0.0f;
                                        local2.field_8 = arg2;
                                        local2.field_C = 0;
                                        local.field_D8.address = 0;
                                        local.field_DC = 0u;
                                        local.field_60 = 0;
                                        local.field_90 = 0.0f;
                                        local.field_8C = 0.0f;
                                        local.field_88 = 0.0f;
                                        local.field_80 = 0.0f;
                                        local.field_7C = 0.0f;
                                        local.field_78 = 0.0f;
                                        local.field_AC = 0.0f;
                                        local.field_A8 = 0.0f;
                                        local.field_A4 = 0.0f;
                                        local.field_B8 = 0.0f;
                                        local.field_B4 = 0.0f;
                                        local.field_B0 = 0.0f;
                                        local.field_BC = 0u;
                                        local.field_C0 = 0.0f;
                                        local.field_C4 = 0.0f;
                                        local.field_C8 = 1e+03f;
                                        local.field_CC = 1e+03f;
                                        local.field_D4 = 0;
                                        local.field_D0 = 0;
                                        local.field_9C = 0.0f;
                                        local.field_98 = local.field_18;
                                        local.field_A0 = local.field_20;
                                        local.field_E0 = 2;
                                        new_ = exe::operator_new(8);
                                        p2 = new_;
                                        for (i = 0u; i < local.field_DC; ++i) {
                                            if (p2) p2[i] = local.field_D8.get()[i];
                                        }
                                        child_D8 = local.field_D8.get();
                                        if (child_D8) exe::free_BF6989(child_D8);
                                        p4 = as<Ref<Object_24>>(new_ + s32(local.field_DC));
                                        local.field_D8.address = addressOf(new_);
                                        if (p4) (*p4).address = addressOf(&local2);
                                        ++local.field_DC;
                                        local.field_BC |= 1;
                                        body = exe::Dyn_World_CreateBody(g_E188A8->dyn_18, &local.field_60);
                                        avoidZoneManager_4C2 = local.avoidZoneManager_4C.get();
                                        value_43 = avoidZoneManager_4C2->field_5C.field_4;
                                        object2 = &avoidZoneManager_4C2->field_5C;
                                        local.field_0 = body;
                                        value23 = value_43 != 0 ? u32(s32(object2->field_8.address) - value_43 >> 2) : 0u;
                                        if (value_43 != 0 && value23 < u32(object2->field_C - value_43 >> 2)) {
                                            child_82 = object2->field_8.get();
                                            child_82->field_0 = body;
                                            object2->field_8.address = addressOf(&child_82->field_4);
                                        }
                                        else {
                                            child_8 = object2->field_8.get();
                                            exe::function_420830(object2, local3, object2, child_8, &local);
                                        }
                                        value_4 = object2->field_4;
                                        value9 = value_4 != 0 ? s32(object2->field_8.address) - value_4 >> 2 : 0;
                                        exe::sprintf(&polygonPartition.field_68, kText_aimap_d, value9);
                                        characterString.field_18 = 15u;
                                        characterString.field_14 = 0;
                                        characterString.field_4 = 0;
                                        exe::CharacterString_AssignCounted(&characterString, &polygonPartition.field_68, s32(std::strlen(as<char>(&polygonPartition.field_68))));
                                        value_42 = object2->field_4;
                                        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
                                        child_D82 = local.field_D8.get();
                                        if (child_D82) exe::free_BF6989(child_D82);
                                        exe::DYN_ConvexHull_Destroy(&local.field_50);
                                        child_86 = local.field_8.get();
                                        if (child_86) exe::free(child_86);
                                        child_283 = local.field_28.get();
                                        local.field_8.address = 0;
                                        local.field_C = 0;
                                        local.field_10 = 0;
                                        if (!child_283) break;
                                        exe::free(child_283);
                                        break;
                                    }
                                }
                                if (child_28) exe::free(child_28);
                            } while (false);
                            local.field_28.address = 0;
                            local.field_2C = 0;
                            local.field_30 = 0;
                            value24 = local.field_48 + 1;
                            local.field_48 = value24;
                        } while (value24 < local.field_5C);
                    }
                    exe::AvoidZoneDraftScratch_Destruct(&polygonPartition);
                    const s32 value_383 = local.field_38;
                    if (value_383 != 0) exe::free(value_383);
                    groupForLayerOrBelow = local.avoidZoneGroup_58.get();
                    colour = local.field_44.get();
                    local.field_38 = 0;
                    local.field_3C = 0;
                    local.field_40 = 0;
                }
                colour = advance(colour, 4);
                object5 = advance(groupForLayerOrBelow->colour.get(), groupForLayerOrBelow->names * 4);
                local.field_44.address = addressOf(colour);
            } while (colour != object5);
        }
    }
}

// 424730
AvoidZoneRegistry* AvoidZoneRegistry_Construct(AvoidZoneRegistry* self) {
    Object_37 local{};
    local.avoidZoneRegistry_4.address = addressOf(self);
    auto* object = &self->field_4;
    self->vtable = kTable_AvoidZoneRegistry;
    object->field_4.address = addressOf(exe::STL_List_BuyHeadNode());
    object->field_8 = 0;
    auto* allocate2 = as<TerrainGridLayer>(allocate(40u));
    local.terrainGridLayer_0.address = addressOf(allocate2);
    TerrainGridLayer* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::TerrainGridLayer_Construct(allocate2, 0x3e32b8c3);
    }
    auto* child_4 = object->field_4.get();
    auto* child_42 = child_4->field_4.get();
    local.terrainGridLayer_0.address = addressOf(construct);
    auto* buyNode = exe::STL_List_BuyNode(child_4, child_42, &local);
    exe::STL_List_IncrementSizeChecked(object, 1);
    child_4->field_4.address = addressOf(buyNode);
    (*buyNode->field_4.get()).address = addressOf(buyNode);
    auto* allocate3 = as<TerrainGridLayer>(allocate(40u));
    local.terrainGridLayer_0.address = addressOf(allocate3);
    TerrainGridLayer* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::TerrainGridLayer_Construct(allocate3, 0x3eb2b8c3);
    }
    auto* child_43 = object->field_4.get();
    local.terrainGridLayer_0.address = addressOf(construct2);
    auto* buyNode2 = exe::STL_List_BuyNode(child_43, child_43->field_4, &local);
    exe::STL_List_IncrementSizeChecked(object, 1);
    child_43->field_4.address = addressOf(buyNode2);
    (*buyNode2->field_4.get()).address = addressOf(buyNode2);
    auto* allocate4 = as<TerrainGridLayer>(allocate(40u));
    local.terrainGridLayer_0.address = addressOf(allocate4);
    TerrainGridLayer* construct3{};
    if (!allocate4) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::TerrainGridLayer_Construct(allocate4, 0x3f9c61ab);
    }
    auto* child_44 = object->field_4.get();
    auto* child_45 = child_44->field_4.get();
    local.terrainGridLayer_0.address = addressOf(construct3);
    auto* buyNode3 = exe::STL_List_BuyNode(child_44, child_45, &local);
    exe::STL_List_IncrementSizeChecked(object, 1);
    child_44->field_4.address = addressOf(buyNode3);
    (*buyNode3->field_4.get()).address = addressOf(buyNode3);
    return self;
}

// 4248A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4248A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_AvoidZoneRegistry_LoadFromStream);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x14u;
    push(c, ebx);
    push(c, ebp);
    ebp = ecx;
    push(c, edi);
    memory<u32>(esp + 0x14) = ebp;
    enter(c, esp, game::exe::fn::ai::BSP_AvoidZoneRegistry_ClearLayers, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0x26);  // AvoidZoneRegistry_ClearLayers
    edi = memory<u32>(esp + 0x30);
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x60);
    ebx = 0;
    push(c, ebx);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0x3B);
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    push(c, ebx);
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, eax, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0x49);
    if (s32(eax) <= s32(ebx)) goto at424973;
    push(c, esi);
    ebp += 4;
    memory<u32>(esp + 0x10) = eax;
    goto at424904;
at424900:
    edi = memory<u32>(esp + 0x34);
at424904:
    push(c, 0x28u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0x6B);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    memory<u32>(esp + 0x14) = esi;
    if (esi == ebx) goto at424936;
    memory<u32>(esi) = game::exe::var::rdata::rdata_CE38CC;
    memory<u32>(esi + 0x1C) = ebx;
    memory<u32>(esi + 0x20) = ebx;
    memory<u32>(esi + 0x24) = ebx;
    push(c, edi);
    ecx = esi;
    memory<u8>(esp + 0x30) = u8(2);
    enter(c, esp, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0x94);  // TerrainGridLayer_Deserialize
    goto at424938;
at424936:
    esi = 0;
at424938:
    memory<u32>(esp + 0x14) = esi;
    esi = memory<u32>(ebp + 4);
    edx = memory<u32>(esi + 4);
    ecx = esp + 0x14;
    push(c, ecx);
    push(c, edx);
    push(c, esi);
    ecx = ebp;
    memory<u8>(esp + 0x38) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::STL_List_BuyNode_0041c1f0, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0xB4);  // STL_List_BuyNode_0041c1f0
    push(c, 1);
    ecx = ebp;
    edi = eax;
    enter(c, esp, game::exe::fn::other::STL_List_IncrementSizeChecked_00420140, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0xBF);  // STL_List_IncrementSizeChecked_00420140
    { const u32 left = memory<u32>(esp + 0x10), right = 1, result = u32(left - right); memory<u32>(esp + 0x10) = result; zero = result == 0; }
    memory<u32>(esi + 4) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    if (!zero) goto at424900;
    ebp = memory<u32>(esp + 0x18);
    esi = pop(c);
at424973:
    ecx = ebp;
    enter(c, esp, game::exe::fn::ai::BSP_AvoidZoneRegistry_EndLoad, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0xDA);  // AvoidZoneRegistry_EndLoad
    ecx = memory<u32>(esp + 0x1C);
    edi = pop(c);
    ebp = pop(c);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0xFFFFFFFFu;
    ebx = pop(c);
    if (zero) goto at4249A4;
    eax = memory<u32>(esp + 0xC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0xFD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream + 0x104);  // SizedStoragePool_ReturnBlock
at4249A4:
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x20u;
    c.esp = esp + 8; return;
}

// 424A00
void thunk_STL_Vector_TidyDestroy(Object_43* self) {
    auto* countedRecord_4 = self->countedRecord_4.get();
    if (countedRecord_4) {
        auto* countedRecord_8 = self->countedRecord_8.get();
        for (; countedRecord_4 != countedRecord_8; countedRecord_4 += 12) exe::CountedRecord_Destruct(countedRecord_4);
        exe::free(self->countedRecord_4);
    }
    self->countedRecord_4.address = 0;
    self->countedRecord_8.address = 0;
    self->field_C = 0;
}

// 424A10
GameplayTuningSettings* GameplayTuningSettings_Construct(GameplayTuningSettings* self) {
    self->field_0 = kText_LB;
    self->field_1E0 = 0;
    self->field_1E4 = 0;
    self->field_1E8 = 0;
    auto* weaponHitAccuracy = &self->field_240;
    s32 value = 3;
    for (;;) {
        exe::WeaponHitAccuracy_ApplyDefaults(weaponHitAccuracy);
        weaponHitAccuracy = advance(weaponHitAccuracy, 88);
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    self->field_3A4 = 0;
    self->field_3A8 = 0;
    self->field_3E8 = 0;
    self->field_3EC = 0;
    self->field_3F0 = 0;
    self->dofparamsRange2 = 1e+03f;
    self->dofparamsMaxAmount = 0.5f;
    self->dofparamsDist = 1.0f;
    self->dofparamsRange1 = 1.0f;
    self->dofparamsMinAmount = 1.0f;
    self->torpedoHitLifeTime = 1.2f;
    self->torpedoHitUpthrust = 2e+06f;
    self->torpedoHitUpDist = 1.5f;
    self->torpedoHitMassRatio = 1.5e+02f;
    self->field_664 = 0;
    self->field_668 = 0;
    self->field_66C = 0;
    self->field_674 = 0;
    self->field_678 = 0;
    self->field_67C = 0;
    self->field_6B8 = 0;
    self->field_6BC = 0;
    self->field_6C0 = 0;
    self->flagWindPowerMin = 8.0f;
    self->flagWindPowerMax = 9.0f;
    self->flagWindDirMax = 1.0f;
    self->flagWindPowerChange = 0.04f;
    self->flagWindDirChange = 0.01f;
    self->flagNeedFlag = 1;
    self->flagWindDirMin = -1.0f;
    self->flagDtMul = 1.5f;
    self->flagDtStep = 0.016666668f;
    self->flagNumIteration = 10;
    exe::function_BF7CD1(&self->field_72C, 4, 2, kFunction_RefCountedHandle_InitializeSlot, kFunction_RefCountedHandle_Release);
    self->field_740 = 0;
    self->field_744 = 0;
    self->field_748 = 0;
    exe::GameSettings_LoadFromLuaGlobals(self);
    return self;
}

// 424D00
// to polish: long
void AvoidZoneManager_RebuildFromScene(AvoidZoneManager* self) {
    Object_47 local{};
    local.avoidZoneManager_4.address = addressOf(self);
    exe::AvoidZoneManager_ClearGroups(self);
    auto* child_370 = g_E188A8->field_19CC->field_370.get();
    while (child_370) {
        auto* child_8 = child_370->field_8.get();
        s32 value_158{};
        if (child_8->field_154 == 0) {
            value_158 = kText_null_name;
        }
        else {
            value_158 = child_8->field_158;
            if (value_158 == 0) value_158 = game::exe::var::data::data_E17654;
        }
        const s32 result = exe::function_BF75B3(value_158, kText_AvoidZone, 9);
        if (result == 0) {
            local.field_0 = floatOf(result);
            if (exe::function_BF75B3(value_158, kText_AvoidZoneG, 10) == 0) {
                exe::FID_conflict__sscanf(value_158, kText_AvoidZoneG_s_d_03d, &local, &local.field_8);
            }
            exe::AvoidZoneGroup_AddSceneEntity(exe::AvoidZoneManager_GroupForLayerOrCreate(self, local.field_0), child_8);
        }
        child_370 = child_370->field_4.get();
    }
    exe::AvoidZoneManager_GroupForLayerOrCreate(self, 0);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    local.field_14.address = 0;
    local.field_18.address = 0;
    local.field_1C = 0;
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
    local.field_8 = float(shipTuningBlock->field_28);
    local.field_C.address = addressOf(pointer<Object_53>(0x10));
    exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    auto* child_18 = local.field_18.get();
    auto* child_14 = local.field_14.get();
    Object_53* child_182{};
    if (child_14 <= child_18) {
        child_182 = child_18;
    }
    else {
        child_182 = local.field_18.get();
        child_14 = local.field_14.get();
    }
    if (child_14 > child_182) child_182 = local.field_18.get();
    local.field_C.address = addressOf(child_14);
    if (child_14 != child_18) {
        local.field_0 = float(shipTuningBlock->field_0);
        const float x_0 = local.field_0;
        while (at<float>(&child_14->items_0[0], 0) != x_0) {
            child_14 = advance(child_14, 8);
            if (child_14 == child_18) break;
        }
    }
    if (child_14 == child_182) {
        local.field_8 = float(shipTuningBlock->field_0);
        local.field_C.address = addressOf(pointer<Object_53>(0x20));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_14->items_0[0].field_4 |= 0x20u;
    }
    auto* child_183 = local.field_18.get();
    auto* child_142 = local.field_14.get();
    Object_53* child_184{};
    if (child_142 <= child_183) {
        child_184 = child_183;
    }
    else {
        child_184 = local.field_18.get();
        child_142 = local.field_14.get();
    }
    if (child_142 > child_184) child_184 = local.field_18.get();
    local.field_C.address = addressOf(child_142);
    if (child_142 != child_183) {
        local.field_0 = float(shipTuningBlock->field_8);
        const float x_02 = local.field_0;
        while (at<float>(&child_142->items_0[0], 0) != x_02) {
            child_142 = advance(child_142, 8);
            if (child_142 == child_183) break;
        }
    }
    if (child_142 == child_184) {
        local.field_8 = float(shipTuningBlock->field_8);
        local.field_C.address = addressOf(pointer<Object_53>(0x40));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_142->items_0[0].field_4 |= 0x40u;
    }
    auto* child_185 = local.field_18.get();
    auto* child_143 = local.field_14.get();
    Object_53* child_186{};
    if (child_143 <= child_185) {
        child_186 = child_185;
    }
    else {
        child_186 = local.field_18.get();
        child_143 = local.field_14.get();
    }
    if (child_143 > child_186) child_186 = local.field_18.get();
    local.field_C.address = addressOf(child_143);
    if (child_143 != child_185) {
        local.field_0 = float(shipTuningBlock->field_10);
        const float x_03 = local.field_0;
        while (at<float>(&child_143->items_0[0], 0) != x_03) {
            child_143 = advance(child_143, 8);
            if (child_143 == child_185) break;
        }
    }
    if (child_143 == child_186) {
        local.field_8 = float(shipTuningBlock->field_10);
        local.field_C.address = addressOf(pointer<Object_53>(0x80));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_143->items_0[0].field_4 |= 0x80u;
    }
    auto* child_187 = local.field_18.get();
    auto* child_144 = local.field_14.get();
    Object_53* child_188{};
    if (child_144 <= child_187) {
        child_188 = child_187;
    }
    else {
        child_188 = local.field_18.get();
        child_144 = local.field_14.get();
    }
    if (child_144 > child_188) child_188 = local.field_18.get();
    local.field_C.address = addressOf(child_144);
    if (child_144 != child_187) {
        local.field_0 = float(shipTuningBlock->field_20);
        const float x_04 = local.field_0;
        while (at<float>(&child_144->items_0[0], 0) != x_04) {
            child_144 = advance(child_144, 8);
            if (child_144 == child_187) break;
        }
    }
    if (child_144 == child_188) {
        local.field_8 = float(shipTuningBlock->field_20);
        local.field_C.address = addressOf(pointer<Object_53>(0x200));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_144->items_0[0].field_4 |= 0x200u;
    }
    auto* child_189 = local.field_18.get();
    auto* child_145 = local.field_14.get();
    Object_53* child_1810{};
    if (child_145 <= child_189) {
        child_1810 = child_189;
    }
    else {
        child_1810 = local.field_18.get();
        child_145 = local.field_14.get();
    }
    if (child_145 > child_1810) child_1810 = local.field_18.get();
    local.field_C.address = addressOf(child_145);
    if (child_145 != child_189) {
        local.field_0 = float(shipTuningBlock->field_30);
        const float x_05 = local.field_0;
        while (at<float>(&child_145->items_0[0], 0) != x_05) {
            child_145 = advance(child_145, 8);
            if (child_145 == child_189) break;
        }
    }
    if (child_145 == child_1810) {
        local.field_8 = float(shipTuningBlock->field_30);
        local.field_C.address = addressOf(pointer<Object_53>(0x400));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_145->items_0[0].field_4 |= 0x400u;
    }
    auto* child_1811 = local.field_18.get();
    auto* child_146 = local.field_14.get();
    Object_53* child_1812{};
    if (child_146 <= child_1811) {
        child_1812 = child_1811;
    }
    else {
        child_1812 = local.field_18.get();
        child_146 = local.field_14.get();
    }
    if (child_146 > child_1812) child_1812 = local.field_18.get();
    local.field_C.address = addressOf(child_146);
    if (child_146 != child_1811) {
        local.field_0 = float(shipTuningBlock->field_38);
        const float x_06 = local.field_0;
        while (at<float>(&child_146->items_0[0], 0) != x_06) {
            child_146 = advance(child_146, 8);
            if (child_146 == child_1811) break;
        }
    }
    if (child_146 == child_1812) {
        local.field_8 = float(shipTuningBlock->field_38);
        local.field_C.address = addressOf(pointer<Object_53>(0x800));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_146->items_0[0].field_4 |= 0x800u;
    }
    auto* child_1813 = local.field_18.get();
    auto* child_147 = local.field_14.get();
    Object_53* child_1814{};
    if (child_147 <= child_1813) {
        child_1814 = child_1813;
    }
    else {
        child_1814 = local.field_18.get();
        child_147 = local.field_14.get();
    }
    if (child_147 > child_1814) child_1814 = local.field_18.get();
    local.field_C.address = addressOf(child_147);
    if (child_147 != child_1813) {
        local.field_0 = float(shipTuningBlock->field_40);
        const float x_07 = local.field_0;
        while (at<float>(&child_147->items_0[0], 0) != x_07) {
            child_147 = advance(child_147, 8);
            if (child_147 == child_1813) break;
        }
    }
    if (child_147 == child_1814) {
        local.field_8 = float(shipTuningBlock->field_40);
        local.field_C.address = addressOf(pointer<Object_53>(0x1000));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_147->items_0[0].field_4 |= 0x1000u;
    }
    auto* child_1815 = local.field_18.get();
    auto* child_148 = local.field_14.get();
    Object_53* child_1816{};
    if (child_148 <= child_1815) {
        child_1816 = child_1815;
    }
    else {
        child_1816 = local.field_18.get();
        child_148 = local.field_14.get();
    }
    if (child_148 > child_1816) child_1816 = local.field_18.get();
    local.field_C.address = addressOf(child_148);
    if (child_148 != child_1815) {
        local.field_0 = float(shipTuningBlock->field_5C);
        const float x_08 = local.field_0;
        while (at<float>(&child_148->items_0[0], 0) != x_08) {
            child_148 = advance(child_148, 8);
            if (child_148 == child_1815) break;
        }
    }
    if (child_148 == child_1816) {
        local.field_8 = float(shipTuningBlock->field_5C);
        local.field_C.address = addressOf(pointer<Object_53>(0x2000));
        exe::STL_Pod8Vector_Append(&local.field_10, &local.field_8);
    }
    else {
        child_148->items_0[0].field_4 |= 0x2000u;
    }
    auto* avoidZoneManager_4 = local.avoidZoneManager_4.get();
    u32 value = 0u;
    for (;;) {
        auto* child_149 = local.field_14.get();
        if (!child_149) return;
        if (value >= u32(s32(local.field_18.address - addressOf(child_149)) >> 3)) {
            exe::free(child_149);
            return;
        }
        auto* object = as<Object_54>(advance(child_149, s32(value) * 8));
        exe::AvoidZoneManager_BuildDraftPhysicsForExistingGroup(avoidZoneManager_4, s32(at<float>(&child_149->items_0, s32(value) * 8)), object->field_4);
        ++value;
    }
}

// 42BCA0
void TargetObserver_Destruct(TargetObserver* self) {
    self->vtable = kTable_TargetObserver;
    auto* target = self->target.get();
    if (target) exe::Observer_UnregisterPair(target, self);
    exe::CallbackOwner_Destroy(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::avoidZoneSegmentList::refillFromManager), "auto_ai", "AvoidZoneSegmentList_RefillFromManager", GAME_MEMBER(AvoidZoneSegmentList_RefillFromManager)},
    {EXE_ROW(fn::avoidZone::ensureCornerClearanceScale), "auto_ai", "AvoidZone_EnsureCornerClearanceScale", GAME_MEMBER(AvoidZone_EnsureCornerClearanceScale)},
    {EXE_ROW(fn::avoidZone::cornerOffsetPoint), "auto_ai", "AvoidZone_CornerOffsetPoint", GAME_MEMBER(AvoidZone_CornerOffsetPoint)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneDraftScratch_Destruct), "auto_ai", "AvoidZoneDraftScratch_Destruct", GAME_MEMBER(AvoidZoneDraftScratch_Destruct)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneRegistry_ResetLayers), "auto_ai", "AvoidZoneRegistry_ResetLayers", GAME_MEMBER(AvoidZoneRegistry_ResetLayers)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_BuildDraftPhysicsForExistin), "auto_ai", "AvoidZoneManager_BuildDraftPhysicsForExistingGroup", GAME_MEMBER(AvoidZoneManager_BuildDraftPhysicsForExistingGroup)},
    {EXE_ROW(fn::ai::AvoidZoneRegistry_Construct), "auto_ai", "AvoidZoneRegistry_Construct", GAME_MEMBER(AvoidZoneRegistry_Construct)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneRegistry_LoadFromStream), "auto_ai", "AvoidZoneRegistry_LoadFromStream", enter_4248A0},
    {EXE_ROW(fn::ai::thunk_STL_Vector_TidyDestroy), "auto_ai", "thunk_STL_Vector_TidyDestroy", GAME_MEMBER(thunk_STL_Vector_TidyDestroy)},
    {EXE_ROW(fn::ai::GameplayTuningSettings_Construct), "auto_ai", "GameplayTuningSettings_Construct", GAME_MEMBER(GameplayTuningSettings_Construct)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_RebuildFromScene), "auto_ai", "AvoidZoneManager_RebuildFromScene", GAME_MEMBER(AvoidZoneManager_RebuildFromScene)},
    {EXE_ROW(fn::ai::BSP_TargetObserver_Destruct), "auto_ai", "TargetObserver_Destruct", GAME_MEMBER(TargetObserver_Destruct)},
};
extern "C" const x32::Fn k3a_00423C50 = GAME_MEMBER(AvoidZoneManager_BuildDraftPhysicsForExistingGroup); extern "C" void k3_00423C50(x32::Cpu& c) { k3a_00423C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00424D00 = GAME_MEMBER(AvoidZoneManager_RebuildFromScene); extern "C" void k3_00424D00(x32::Cpu& c) { k3a_00424D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004224C0 = GAME_MEMBER(AvoidZoneSegmentList_RefillFromManager); extern "C" void k3_004224C0(x32::Cpu& c) { k3a_004224C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00423190 = GAME_MEMBER(AvoidZone_EnsureCornerClearanceScale); extern "C" void k3_00423190(x32::Cpu& c) { k3a_00423190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00423520 = GAME_MEMBER(AvoidZone_CornerOffsetPoint); extern "C" void k3_00423520(x32::Cpu& c) { k3a_00423520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004235A0 = GAME_MEMBER(AvoidZoneDraftScratch_Destruct); extern "C" void k3_004235A0(x32::Cpu& c) { k3a_004235A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00423AF0 = GAME_MEMBER(AvoidZoneRegistry_ResetLayers); extern "C" void k3_00423AF0(x32::Cpu& c) { k3a_00423AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042BCA0 = GAME_MEMBER(TargetObserver_Destruct); extern "C" void k3_0042BCA0(x32::Cpu& c) { k3a_0042BCA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
