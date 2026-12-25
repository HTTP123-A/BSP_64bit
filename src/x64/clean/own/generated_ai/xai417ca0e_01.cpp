// xai417ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai417ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai417ca0e {
namespace {
// 417CA0
// to polish: 7 places without a name
Object_3* AvoidZoneManager_GroupForLayerOrCreate(AvoidZoneManager* self, s32 layer) {
    auto* object = &self->groupSlots;
    for (s32 i = 0; i < self->groupCount; ++i) {
        if (at<s32>(pointer<u8>(at<s32>(object, i * 4)), 16) == layer) return pointer<Object_3>(at<s32>(&self->groupSlots, i * 4));
    }
    if (self->groupCount >= 20) {                                            // memreview: the count itself is the next word
        x32::glog("scene: avoid zones have more than 20 layers, layer %d goes to the last one", layer);
        return pointer<Object_3>(at<s32>(&self->groupSlots, 19 * 4));
    }
    auto* allocate2 = as<Object_3>(allocate(20u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_AvoidZoneGroup;
        allocate2->field_4 = 0;
        allocate2->field_8 = 0;
        allocate2->field_C = 0;
        allocate2->field_10 = -1;
    }
    allocate2->field_10 = layer;
    const s32 groupCount = self->groupCount;
    s32 value{};
    if (groupCount <= 0) {
        value = 0;
    }
    else {
        auto* object2 = &self->groupSlots;
        value = 0;
        while (object2->items_0[0]->field_10 <= layer) {
            ++value;
            object2 = advance(object2, 4);
            if (value >= groupCount) break;
        }
    }
    if (groupCount <= value) {
        at<s32>(&self->groupSlots, groupCount * 4) = addressOf(allocate2);
        ++self->groupCount;
        return allocate2;
    }
    auto* object3 = as<Object_5>(advance(self, groupCount * 4 + 8));
    s32 value2 = groupCount - value;
    for (;;) {
        object3->field_0 = at<s32>(object3, -4);
        --object3;
        const s32 value3 = value2 - 1;
        if (value2 == 1) {
            at<s32>(&self->groupSlots, value * 4) = addressOf(allocate2);
            ++self->groupCount;
            return allocate2;
        }
        value2 = value3;
    }
}

// 417E40
s32 AvoidZoneManager_ZoneContainingPoint(AvoidZoneManager* self, s32 arg1, s32 arg2) {
    return exe::AvoidZoneGroup_ZoneContainingPoint(exe::AvoidZoneManager_GroupForLayerOrBelow(self, arg2), arg1);
}

// 417E60
s32 AvoidZoneManager_PushOutForLayer(AvoidZoneManager* self, s32 arg1, s32 arg2, float x3, s32 arg4) {
    exe::AvoidZoneGroup_OffsetPointSequential(exe::AvoidZoneManager_GroupForLayerOrBelow(self, arg4), arg1, arg2, x3, 1);
    return arg1;
}

// 417E90
u8 AvoidZoneManager_SegmentHit(AvoidZoneManager* self, s32 arg1, Object_7* object, Object_7* object2, Ref<Object_7>* to, Object_8* object3) {
    Object_9& local2 = argumentObject<Object_9>(3);
    auto* child_8 = local2.field_8.get();
    auto* child_0 = local2.field_0.get();
    Object_7 local{};
    local.field_0 = child_0->field_0;
    local.field_4 = child_0->field_4;
    local2.field_0.address = 0;
    const bool segmentHit = exe::AvoidZoneGroup_SegmentHit(exe::AvoidZoneManager_GroupForLayerOrBelow_4120D0(self, arg1), object, child_0, &local, &local2, child_8);
    if (segmentHit) (*local2.field_4.get()).address = local2.field_0.address;
    return segmentHit;
}

// 417EF0
u8 AvoidZoneManager_SegmentHitPoint(AvoidZoneManager* self, s32 arg1, Object_7* object, Object_7* object2, Object_10* object3) {
    Object_9 local2{};
    local2.field_0.address = addressOf(object);
    Object_8& local3 = argumentObject<Object_8>(3);
    auto* child_0 = local3.field_0.get();
    Object_7 local{};
    local.field_0 = child_0->field_0;
    auto* child_02 = local2.field_0.get();
    local.field_4 = child_0->field_4;
    local3.field_0.address = 0;
    const bool segmentHit = exe::AvoidZoneGroup_SegmentHit(exe::AvoidZoneManager_GroupForLayerOrBelow_4120D0(self, arg1), child_02, child_0, &local, &local2, &local3);
    if (segmentHit) {
        auto* child_4 = local3.field_4.get();
        child_4->field_0 = local.field_0;
        child_4->field_4 = local.field_4;
    }
    return segmentHit;
}

// 4192E0
Vector2f* Vector2f_Normalize(Vector2f* self, Vector2f* in) {
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(in);
    self->field_0 = in->field_0 * reciprocalLength;
    self->field_4 = reciprocalLength * in->field_4;
    return self;
}

// 4195D0
// to polish: 3 places without a name
s32 function_4195D0(Object_12* object, Object_12* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 + value * 12;
    Object_13* object3 = pointer<Object_13>(arg3 - s32(addressOf(object)));
    for (; object != object2; ++object) {
        at<s32>(object3, s32(addressOf(object))) = object->field_0;
        at<s32>(object3, s32(addressOf(object)) + 4) = object->field_4;
        at<s32>(object3, s32(addressOf(object)) + 8) = object->field_8;
    }
    return value2;
}

// 419AB0
float Segment2f_PointDistance(Segment2f* self, Object_15* object, u32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    Vector2f vector2f{};
    vector2f.field_0 = object->field_0 - self->field_0;
    vector2f.field_4 = object->field_4 - self->field_4;
    Object_16 local{};
    local.field_0 = exe::Vector2f_ReciprocalLength(&vector2f);
    const u32 local22 = bitsOf(local2);
    const float x_0 = local.field_0;
    local.field_0 = vector2f.field_0 * x_0;
    local.field_4 = x_0 * vector2f.field_4;
    Vector2f vector2f2{};
    vector2f2.field_0 = -local.field_4;
    vector2f2.field_4 = local.field_0;
    exe::Math_SegmentParameters2D(self, &vector2f, local22, &vector2f2, &local2, &local);
    const float local23 = local2;
    if (!(0.0f > local23)) {
        if (!(local23 > 1.0f)) {
            local2 = local.field_0;
            local2 = floatOf(bitsOf(local2) & 0x7FFFFFFFu);
            return local2;
        }
        vector2f2.field_0 = pointer<Object_17>(local22)->field_0 - object->field_0;
        vector2f2.field_4 = pointer<Object_17>(local22)->field_4 - object->field_4;
        return exe::Vector2f_LengthWithCutoff(&vector2f2);
    }
    vector2f.field_0 = pointer<Object_17>(local22)->field_0 - self->field_0;
    vector2f.field_4 = pointer<Object_17>(local22)->field_4 - self->field_4;
    const float x_4 = vector2f.field_4;
    const float x_02 = vector2f.field_0;
    local2 = x_4 * x_4 + x_02 * x_02;
    const float local24 = local2;
    if (!(local24 > 1e-10)) {
        local2 = 0.0f;
        return local2;
    }
    local2 = std::sqrt(local24);
    local2 = local2;
    return local2;
}

// 419FA0
void AvoidZoneSegmentList_SetLayerAndClear(AvoidZoneSegmentList* self, s32 arg1) {
    if (self->field_4 != arg1) exe::AvoidZoneSegmentList_Clear(self);
    self->field_4 = arg1;
}

// 41A540
// to polish: 36 places without a name, long
void AvoidZone_ClipWorldBoundsAndRebuildCorners(AvoidZone* self, Vec3* to, Vec3* to2) {
    const float x = to2->x;
    if (!(self->low >= x)) {
        const float x2 = to->x;
        if (!(x2 >= self->high)) {
            const float z = to2->z;
            if (!(self->field_18 >= z)) {
                const float z2 = to->z;
                if (!(z2 >= self->field_20)) {
                    Object_21 local3{};
                    local3.field_8 = -(x2 - 1e+02f);
                    local3.field_0 = 1.0f;
                    local3.field_4 = 0.0f;
                    local3.field_C = -1.0f;
                    local3.field_10 = 0.0f;
                    local3.field_14 = x + 1e+02f;
                    local3.field_18 = 0.0f;
                    local3.field_1C = 1.0f;
                    local3.field_24 = 0.0f;
                    local3.field_28 = -1.0f;
                    Object_20 local{};
                    local.field_0.address = 0;
                    local.field_4 = 0u;
                    local3.field_20 = -(z2 - 1e+02f);
                    local.field_8 = 0u;
                    local3.field_2C = z + 1e+02f;
                    const u32 count = self->count;
                    if (count != 0u) {
                        local.field_8 = count;
                        local.field_0.address = addressOf(exe::operator_new(count * 8));
                    }
                    local.field_4 = count;
                    Object_20 local2{};
                    local2.field_0.address = 0;
                    local2.field_4 = 0u;
                    local2.field_8 = 0u;
                    const u32 count2 = self->count;
                    if (count2 != 0u) {
                        local2.field_8 = count2;
                        local2.field_0.address = addressOf(exe::operator_new(count2 * 8));
                    }
                    u32 value = 0u;
                    while (value < self->count) {
                        Object_25* object = pointer<Object_25>(at<s32>(self->corners, s32(value) * 4));
                        auto* child_0 = local.field_0.get();
                        at<float>(&child_0->items_0, s32(value) * 8) = object->field_0;
                        ++value;
                        at<float>(child_0, s32(value) * 8 + -4) = object->field_4;
                    }
                    exe::AvoidZone_ClearOwnedCornerRecords(self);
                    local.field_20 = 0;
                    auto* object2 = &local2;
                    auto* object3 = &local;
                    auto* object4 = &local3;
                    bool leave = false;
                    u32 i{};
                    float x_14{};
                    Object_23* object5{};
                    Object_23* object6{};
                    float x3{};
                    float x4{};
                    Object_23* object8{};
                    float x5{};
                    float x6{};
                    float x7{};
                    u32 value2{};
                    u32 value_8{};
                    u32 value_82{};
                    Object_22* new_{};
                    Object_22* child_03{};
                    Object_22* object9{};
                    u32 value3{};
                    Object_22* child_04{};
                    u32 value_83{};
                    u32 value_4{};
                    u32 value_42{};
                    Object_22* child_05{};
                    u32 value4{};
                    Object_22* child_06{};
                    u32 value_43{};
                    u32 j{};
                    Object_22* new_2{};
                    Object_22* new_3{};
                    u32 value_44{};
                    Object_22* object10{};
                    Object_22* object11{};
                    float x_18{};
                    Object_22* child_02{};
                    Object_22* child_07{};
                    Object_22* child_08{};
                    float x8{};
                    u32 k{};
                    for (;;) {
                        const u32 value_45 = object2->field_4;
                        const u32 value_46 = object3->field_4;
                        auto* child_09 = object3->field_0.get();
                        local.field_14 = at<float>(child_09, s32(value_46) * 8 + -8);
                        const float x9 = at<float>(child_09, s32(value_46) * 8 + -4);
                        local2.field_24.address = addressOf(object2);
                        local.field_18 = x9;
                        if (value_45 != 0u) object2->field_4 = 0u;
                        const u32 value_47 = object3->field_4;
                        local.field_24.address = 0;
                        if (value_47 != 0u) {
                            local.field_C = object4->field_4;
                            local.field_10 = object4->field_0;
                            float x_10 = local.field_10;
                            float x_C = local.field_C;
                            local.field_1C = object4->field_8;
                            float x_1C = local.field_1C;
                            Object_20* object7 = nullptr;
                            for (;;) {
                                child_02 = object3->field_0.get();
                                x4 = at<float>(&child_02->items_0, s32(addressOf(object7)) * 8);
                                x5 = at<float>(&child_02->items_0, s32(addressOf(object7)) * 8 + 4);
                                x_18 = local.field_18;
                                x_14 = local.field_14;
                                x6 = x_1C + x_10 * x_14 + x_C * x_18;
                                x7 = x5 * x_C + x4 * x_10 + x_1C;
                                if (x7 > 0.0f) {
                                    if (0.0f > x6) {
                                        value_83 = object2->field_8;
                                        value_43 = object2->field_4;
                                        local2.field_C = x4 - x_14;
                                        local2.field_10 = x5 - x_18;
                                        x3 = -x6 / (x7 - x6);
                                        local2.field_30 = local2.field_C * x3;
                                        local2.field_34 = x3 * local2.field_10;
                                        local2.field_1C = x_14 + local2.field_30;
                                        local2.field_20 = bitsOf(x_18 + local2.field_34);
                                        if (value_43 == value_83) {
                                            value3 = value_83 * 2 + 2;
                                            object2->field_8 = value3;
                                            new_3 = exe::operator_new(value3 * 8);
                                            object11 = new_3;
                                            for (i = 0u; i < value_43; ++i) {
                                                if (object11) {
                                                    child_08 = object2->field_0.get();
                                                    at<float>(&object11->items_0, s32(i) * 8) = at<float>(&child_08->items_0, s32(i) * 8);
                                                    at<float>(&object11->items_0, s32(i) * 8 + 4) = at<float>(&child_08->items_0, s32(i) * 8 + 4);
                                                }
                                            }
                                            child_05 = object2->field_0.get();
                                            if (child_05) exe::free(child_05);
                                            object2->field_0.address = addressOf(new_3);
                                        }
                                        object5 = as<Object_23>(advance(object2->field_0.get(), s32(value_43) * 8));
                                        if (object5) {
                                            object5->field_0 = local2.field_1C;
                                            object5->field_4 = floatOf(local2.field_20);
                                        }
                                        object2->field_4 = value_43 + 1;
                                    }
                                    value_82 = object2->field_8;
                                    value_4 = object2->field_4;
                                    if (value_4 == value_82) {
                                        value4 = value_82 * 2 + 2;
                                        object2->field_8 = value4;
                                        new_2 = exe::operator_new(value4 * 8);
                                        object10 = new_2;
                                        for (k = 0u; k < value_4; ++k) {
                                            if (object10) {
                                                child_07 = object2->field_0.get();
                                                at<float>(&object10->items_0, s32(k) * 8) = at<float>(&child_07->items_0, s32(k) * 8);
                                                at<float>(&object10->items_0, s32(k) * 8 + 4) = at<float>(&child_07->items_0, s32(k) * 8 + 4);
                                            }
                                        }
                                        child_04 = object2->field_0.get();
                                        if (child_04) exe::free(child_04);
                                        object2->field_0.address = addressOf(new_2);
                                    }
                                    object6 = as<Object_23>(advance(object2->field_0.get(), s32(value_4) * 8));
                                    if (object6) {
                                        object6->field_0 = x4;
                                        object6->field_4 = x5;
                                    }
                                    object2->field_4 = value_4 + 1;
                                }
                                else if (x6 > 0.0f) {
                                    value_8 = object2->field_8;
                                    value_42 = object2->field_4;
                                    local2.field_38 = x4 - x_14;
                                    local2.field_3C = x5 - x_18;
                                    x8 = x6 / (x6 - x7);
                                    local2.field_28 = local2.field_38 * x8;
                                    local2.field_2C = x8 * local2.field_3C;
                                    local2.field_14 = x_14 + local2.field_28;
                                    local2.field_18 = x_18 + local2.field_2C;
                                    if (value_42 == value_8) {
                                        value2 = value_8 * 2 + 2;
                                        object2->field_8 = value2;
                                        new_ = exe::operator_new(value2 * 8);
                                        object9 = new_;
                                        for (j = 0u; j < value_42; ++j) {
                                            if (object9) {
                                                child_06 = object2->field_0.get();
                                                at<float>(&object9->items_0, s32(j) * 8) = at<float>(&child_06->items_0, s32(j) * 8);
                                                at<float>(&object9->items_0, s32(j) * 8 + 4) = at<float>(&child_06->items_0, s32(j) * 8 + 4);
                                            }
                                        }
                                        child_03 = object2->field_0.get();
                                        if (child_03) exe::free(child_03);
                                        object2->field_0.address = addressOf(new_);
                                    }
                                    object8 = as<Object_23>(advance(object2->field_0.get(), s32(value_42) * 8));
                                    if (object8) {
                                        object8->field_0 = local2.field_14;
                                        object8->field_4 = local2.field_18;
                                    }
                                    object2->field_4 = value_42 + 1;
                                }
                                object7 = advance(local.field_24.get(), 1);
                                value_44 = object3->field_4;
                                local.field_14 = x4;
                                local.field_18 = x5;
                                local.field_24.address = addressOf(object7);
                                if (addressOf(object7) >= value_44) break;
                                x_1C = local.field_1C;
                                x_C = local.field_C;
                                x_10 = local.field_10;
                            }
                        }
                        if (object2->field_4 < 3u) {
                            leave = true;
                            break;
                        }
                        const s32 value5 = local.field_20 + 1;
                        object4 = advance(object4, 12);
                        local.field_20 = value5;
                        if (value5 >= 4) break;
                        auto* child_24 = local2.field_24.get();
                        object2 = object3;
                        object3 = child_24;
                    }
                    if (!leave) {
                        u32 value_48 = object2->field_4;
                        if (value_48 != 0u) {
                            auto* child_010 = object2->field_0.get();
                            u32 m{};
                            for (;;) {
                                auto* allocate2 = as<Object_25>(allocate(36u));
                                if (!allocate2) {
                                    allocate2 = nullptr;
                                }
                                else {
                                    allocate2->field_14 = 0.0f;
                                    allocate2->field_10 = 0.0f;
                                    allocate2->field_8 = 0.0f;
                                    allocate2->field_C = allocate2->field_14;
                                    allocate2->field_0 = 0.0f;
                                    allocate2->field_18 = 0.0f;
                                    allocate2->field_1C = 0.0f;
                                    allocate2->field_4 = allocate2->field_C;
                                    allocate2->field_20 = -1.0f;
                                }
                                if (self->count == self->lo) {
                                    const u32 value6 = self->lo * 2 + 2;
                                    if (value6 > self->lo) {
                                        self->lo = value6;
                                        auto* new_4 = as<Object_24>(exe::operator_new((highProductUnsigned(value6, 4u) != 0u ? -1 : 0) | value6 * 4));
                                        if (self->corners) {
                                            for (m = 0u; m < self->count; ++m) at<s32>(new_4, s32(m) * 4) = at<s32>(self->corners, s32(m) * 4);
                                            exe::free(self->corners);
                                        }
                                        self->corners.address = addressOf(new_4);
                                    }
                                }
                                at<s32>(self->corners, s32(self->count) * 4) = addressOf(allocate2);
                                ++self->count;
                                Object_26* object12 = pointer<Object_26>(at<s32>(self->corners, s32(self->count) * 4 + -4));
                                object12->field_0 = child_010->items_0[0].field_0;
                                child_010 = advance(child_010, 8);
                                const u32 value7 = value_48 - 1;
                                object12->field_4 = at<float>(child_010, -4);
                                if (value_48 == 1u) break;
                                value_48 = value7;
                            }
                        }
                        auto* child_011 = local2.field_0.get();
                        if (child_011) exe::free(child_011);
                    }
                    else {
                        auto* child_012 = local2.field_0.get();
                        if (child_012) exe::free(child_012);
                    }
                    auto* child_013 = local.field_0.get();
                    const bool yes = !child_013;
                    if (!yes) exe::free(child_013);
                    return;
                }
            }
        }
    }
    exe::AvoidZone_ClearOwnedCornerRecords(self);
}

// 41B120
// to polish: 4 places without a name
float AvoidZone_DistanceWithinSlack(AvoidZone* self, u32 arg1, float x2) {
    const float x = self->high + x2;
    const float x3 = self->field_18 - x2;
    const float x4 = x2 + self->field_20;
    const float x_0 = pointer<Object_17>(arg1)->field_0;
    if (x_0 >= self->low - x2 && x > x_0) {
        const float x_4 = pointer<Object_17>(arg1)->field_4;
        if (x_4 >= x3 && x4 > x_4) {
            if (exe::AvoidZone_ContainsPoint(self, arg1)) return 0.0f;
            auto* corners = self->corners.get();
            Object_26* object = pointer<Object_26>(at<s32>(corners, s32(self->count) * 4 + -4));
            float x_02 = object->field_0;
            float x_42 = object->field_4;
            Segment2f segment2f{};
            Object_15 local{};
            if (corners != advance(self->corners.get(), s32(self->count) * 4)) {
                float x5 = 3.4028235e+38f;
                for (;;) {
                    auto* child_0 = as<Object_27>(corners->items_0[0].get());
                    const float x_03 = child_0->field_0;
                    const float x_43 = child_0->field_4;
                    segment2f.field_0 = x_02;
                    segment2f.field_4 = x_42;
                    local.field_0 = x_03;
                    local.field_4 = x_43;
                    const float pointDistance = exe::Segment2f_PointDistance(&segment2f, &local, arg1);
                    if (x5 > pointDistance) x5 = pointDistance;
                    corners = advance(corners, 4);
                    if (corners == advance(self->corners.get(), s32(self->count) * 4)) return x5;
                    x_02 = x_03;
                    x_42 = x_43;
                }
            }
        }
    }
    return 3.4028235e+38f;
}

// 41B4E0
u8 AvoidZoneGroup_SegmentHitThunk(AvoidZoneGroup* self, Object_7* object, Object_7* object2, Object_7* object3) {
    Object_9 local{};
    local.field_0.address = addressOf(object2);
    Object_8 local2{};
    local2.field_0.address = addressOf(object3);
    return exe::AvoidZoneGroup_SegmentHit(self, object, local.field_0, local2.field_0, &local, &local2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_GroupForLayerOrCreate), "auto_ai", "AvoidZoneManager_GroupForLayerOrCreate", GAME_MEMBER(AvoidZoneManager_GroupForLayerOrCreate)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_ZoneContainingPoint), "auto_ai", "AvoidZoneManager_ZoneContainingPoint", GAME_MEMBER(AvoidZoneManager_ZoneContainingPoint)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_PushOutForLayer), "auto_ai", "AvoidZoneManager_PushOutForLayer", GAME_MEMBER(AvoidZoneManager_PushOutForLayer)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_SegmentHit), "auto_ai", "AvoidZoneManager_SegmentHit", GAME_MEMBER(AvoidZoneManager_SegmentHit)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_SegmentHitPoint), "auto_ai", "AvoidZoneManager_SegmentHitPoint", GAME_MEMBER(AvoidZoneManager_SegmentHitPoint)},
    {EXE_ROW(fn::other::BSP_Vector2f_Normalize), "auto_ai", "Vector2f_Normalize", GAME_REGISTERS(Vector2f_Normalize)},
    {EXE_ROW(fn::AI::fn_4195D0), "auto_ai", "function_4195D0", GAME_CDECL(function_4195D0)},
    {EXE_ROW(fn::other::BSP_Segment2f_PointDistance), "auto_ai", "Segment2f_PointDistance", GAME_REGISTERS(Segment2f_PointDistance)},
    {EXE_ROW(fn::avoidZoneSegmentList::setLayerAndClear), "auto_ai", "AvoidZoneSegmentList_SetLayerAndClear", GAME_MEMBER(AvoidZoneSegmentList_SetLayerAndClear)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_ClipWorldBoundsAndRebuildCorners), "auto_ai", "AvoidZone_ClipWorldBoundsAndRebuildCorners", GAME_MEMBER(AvoidZone_ClipWorldBoundsAndRebuildCorners)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_DistanceWithinSlack), "auto_ai", "AvoidZone_DistanceWithinSlack", GAME_MEMBER(AvoidZone_DistanceWithinSlack)},
    {EXE_ROW(fn::avoidZoneGroup::segmentHitThunk), "auto_ai", "AvoidZoneGroup_SegmentHitThunk", GAME_MEMBER(AvoidZoneGroup_SegmentHitThunk)},
};
extern "C" const x32::Fn k3a_00417CA0 = GAME_MEMBER(AvoidZoneManager_GroupForLayerOrCreate); extern "C" void k3_00417CA0(x32::Cpu& c) { k3a_00417CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417E40 = GAME_MEMBER(AvoidZoneManager_ZoneContainingPoint); extern "C" void k3_00417E40(x32::Cpu& c) { k3a_00417E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417E60 = GAME_MEMBER(AvoidZoneManager_PushOutForLayer); extern "C" void k3_00417E60(x32::Cpu& c) { k3a_00417E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417E90 = GAME_MEMBER(AvoidZoneManager_SegmentHit); extern "C" void k3_00417E90(x32::Cpu& c) { k3a_00417E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417EF0 = GAME_MEMBER(AvoidZoneManager_SegmentHitPoint); extern "C" void k3_00417EF0(x32::Cpu& c) { k3a_00417EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004192E0 = GAME_REGISTERS(Vector2f_Normalize); extern "C" void k3_004192E0(x32::Cpu& c) { k3a_004192E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00419AB0 = GAME_REGISTERS(Segment2f_PointDistance); extern "C" void k3_00419AB0(x32::Cpu& c) { k3a_00419AB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00419FA0 = GAME_MEMBER(AvoidZoneSegmentList_SetLayerAndClear); extern "C" void k3_00419FA0(x32::Cpu& c) { k3a_00419FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041A540 = GAME_MEMBER(AvoidZone_ClipWorldBoundsAndRebuildCorners); extern "C" void k3_0041A540(x32::Cpu& c) { k3a_0041A540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041B120 = GAME_MEMBER(AvoidZone_DistanceWithinSlack); extern "C" void k3_0041B120(x32::Cpu& c) { k3a_0041B120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041B4E0 = GAME_MEMBER(AvoidZoneGroup_SegmentHitThunk); extern "C" void k3_0041B4E0(x32::Cpu& c) { k3a_0041B4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004195D0 = GAME_CDECL(function_4195D0); extern "C" void k3_004195D0(x32::Cpu& c) { k3a_004195D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
