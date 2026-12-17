// xai80b310_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai80b310_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai80b310 {
namespace {
// 80B310
// to polish: block left with break
float TurnPathPlanner_PathLength(TurnPathPlanner* self) {
    s32 value_0 = self->field_0;
    const s32 value = value_0 + self->field_4 * 68;
    if (value_0 == value) return 0.0f;
    Object_2* object = pointer<Object_2>(value_0 + 16);
    float x = 0.0f;
    TurnPathPlanner turnPathPlanner{};
    float x_C{};
    float x_0{};
    s32 model{};
    float x_4{};
    float x2{};
    float x_02{};
    for (;;) {
        do {
            model = pointer<BSP>(value_0)->model[0];
            object->field_2C = x;
            if (model == 1) {
                turnPathPlanner.field_4 = bitsOf(object->field_4 - at<float>(object, -8));
                turnPathPlanner.field_C = object->field_C - object->field_0;
                x_C = turnPathPlanner.field_C;
                x_4 = floatOf(turnPathPlanner.field_4);
                turnPathPlanner.field_0 = bitsOf(x_C * x_C + x_4 * x_4);
                x_0 = floatOf(turnPathPlanner.field_0);
                if (x_0 > 1e-10) {
                    turnPathPlanner.field_0 = bitsOf(std::sqrt(x_0));
                    x_02 = floatOf(turnPathPlanner.field_0);
                }
                else {
                    x_02 = 0.0f;
                }
            }
            else {
                if (model != 2) break;
                if (object->field_28 == 0) {
                    x2 = object->field_20 - object->field_24;
                }
                else {
                    x2 = object->field_24 - object->field_20;
                }
                turnPathPlanner.field_0 = bitsOf(x2);
                exe::TurnPathPlanner_WrapAngle(&turnPathPlanner);
                x_02 = object->field_1C * floatOf(turnPathPlanner.field_0);
            }
            x = x_02 + x;
        } while (false);
        object->field_30 = x;
        value_0 += 68;
        object = advance(object, 68);
        if (value_0 == value) return x;
    }
}

// 80B530
u8 TurnPathCircleReachesGoal(BSP* self, Object_5* object) {
    const float global_F87518 = g_F87518;
    const float x = g_F87514 - floatOf(self->model[0]);
    const float x2 = g_F8751C - floatOf(self->order.field_0);
    const float x3 = global_F87518 - global_F87518;
    const float x4 = x3 * x3 + x * x + x2 * x2;
    const float x5 = !(x4 > 1e-10) ? 0.0f : std::sqrt(x4);
    const float x_0 = floatOf(self->field_8.field_0);
    if (x_0 - 3e+02f > x5 || x5 > x_0 + 5e+02f) return 0;
    if (g_F87520 == 0) return 1;
    const float x6 = float(std::atan2(double(x2), double(x)));
    object->field_0 = bitsOf(x6);
    float subtractWrappedAngle{};
    if (part<u8>(self->field_8.field_4, 0) == 0) {
        subtractWrappedAngle = exe::Math_SubtractWrappedAngle(x6, 0x3fc90fdb);
    }
    else {
        subtractWrappedAngle = exe::Math_AddWrappedAngle(x6, 0x3fc90fdb);
    }
    return exe::GunBot_AngleWithinTolerance(subtractWrappedAngle, g_F87524, 0x3eb2b8c3);
}

// 80B690
void TurnPathApplyClimb(s32 value) {
    const float pathLength = exe::TurnPathPlanner_PathLength(value);
    pointer<BSP>(value)->field_8.field_4 = bitsOf(pathLength);
    const float x = (g_F87518 - g_F87504) / pathLength;
    const float x2 = std::atan(x);
    const bool yes = g_E0B518 > x2 || x2 > g_E0B514;
    part<u8>(pointer<BSP>(value)->field_8.field_8, 0) = yes;
    if (!yes) {
        s32 i = pointer<BSP>(value)->model[0];
        const s32 value2 = i + pointer<BSP>(value)->order.field_0 * 68;
        for (; i != value2; i += 68) {
            const s32 model = pointer<BSP>(i)->model[0];
            const s32 value3 = model - 1;
            if (model == 1) {
                pointer<BSP>(i)->field_8.field_4 = bitsOf(pointer<BSP>(i)->field_8.field_34 * x + g_F87504);
                pointer<BSP>(i)->field_8.field_10 = pointer<BSP>(i)->field_8.field_38 * x + g_F87504;
            }
            else if (value3 == 1) pointer<BSP>(i)->field_8.field_1C = pointer<BSP>(i)->field_8.field_38 * x + g_F87504;
        }
    }
}

// 80B7D0
void AlignedBufferReserve(BSP* self, s32 arg1) {
    const s32 model = self->model[0];
    const s32 value = model == 0 ? 0 : pointer<BSP>(model)->field_8.field_0;
    if (arg1 <= value) {
        pointer<BSP>(model)->field_8.field_0 = arg1;
        return;
    }
    const s32 new_ = exe::operator_new(arg1 * 4 + 24);
    const s32 model2 = self->model[0];
    const s32 value2 = (new_ + 24) & 0xFFFFFFF0u;
    if (model2 != 0) {
        const s32 value_0 = pointer<BSP>(model2)->field_8.field_0;
        if (value_0 != 0) std::memcpy(pointer<void>(value2), pointer<void>(pointer<BSP>(model2)->model[0]), u32(value_0 * 4));
    }
    pointer<BSP>(new_)->model[0] = value2;
    const s32 model3 = self->model[0];
    const s32 value3 = model3 == 0 ? 0 : pointer<BSP>(model3)->order.field_0;
    pointer<BSP>(new_)->order.field_0 = value3;
    pointer<BSP>(new_)->field_8.field_0 = arg1;
    exe::free(self->model[0]);
    self->model[0] = new_;
}

// 80B890
TurnPathSegment* TurnPathSegment_Copy(TurnPathSegment* self, Object_7* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    self->field_40 = object->field_40;
    return self;
}

// 80BA00
BSP* TurnPathTangentPoints(BSP* self, float x1, float x2, float x3, u32, float x5, float x6, float x7, float x8, u32, float x10) {
    self->model[0] = 0;
    self->order.field_0 = 0;
    self->field_8.field_0 = 0;
    self->field_8.field_4 = 0;
    self->field_8.field_8 = 0.0f;
    self->field_8.field_C = 0.0f;
    float x = std::fmod(x5, 6.2831855f);
    if (-3.1415927f >= x) {
        x += 6.2831855f;
    }
    else if (x > 3.1415927f) x -= 6.2831855f;
    float x4 = std::fmod(x10, 6.2831855f);
    if (-3.1415927f >= x4) {
        x4 += 6.2831855f;
    }
    else if (x4 > 3.1415927f) x4 -= 6.2831855f;
    self->model[0] = bitsOf(float(std::cos(double(x))) * x3 + x1);
    self->order.field_0 = bitsOf(x3 * float(std::sin(double(x))) + x2);
    self->field_8.field_4 = bitsOf(x6);
    self->field_8.field_8 = x7;
    self->field_8.field_0 = bitsOf(x);
    self->field_8.field_C = x4;
    self->field_8.field_4 = bitsOf(float(std::cos(double(x4))) * x8 + floatOf(self->field_8.field_4));
    self->field_8.field_8 = x8 * float(std::sin(double(x4))) + self->field_8.field_8;
    return self;
}

// 80BC20
void TMPL_Array44_Reserve(Object_8* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    const s32 new_ = exe::operator_new(capacity * 68);
    const s32 value = new_;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (value + i * 68 != 0) exe::TurnPathSegment_Copy(value + i * 68, self->field_0 + i * 68);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = capacity;
}

// 80BCB0
void AlignedBufferPush(BSP* self, Object_5* object) {
    const s32 model = self->model[0];
    const s32 value = model == 0 ? 0 : pointer<BSP>(model)->order.field_0;
    const s32 value2 = model == 0 ? 0 : pointer<BSP>(model)->field_8.field_0;
    if (value == value2) {
        const s32 value3 = model == 0 ? 0 : pointer<BSP>(model)->field_8.field_0;
        const s32 value4 = model == 0 ? 0 : pointer<BSP>(model)->field_8.field_0;
        s32 value5 = (value4 + s32((value4 >> 31) & 3) >> 2) + value3;
        if (value5 <= 32) value5 = 32;
        exe::AlignedBufferReserve(self, value5);
    }
    const s32 model2 = self->model[0];
    const s32 model3 = pointer<BSP>(model2)->model[0];
    const s32 value6 = model2 == 0 ? 0 : pointer<BSP>(model2)->order.field_0;
    at<s32>(pointer<BSP>(model3), value6 * 4) = object->field_0;
    const s32 model4 = self->model[0];
    if (model4 == 0) {
        pointer<BSP>(model4)->order.field_0 = 1;
        return;
    }
    ++pointer<BSP>(model4)->order.field_0;
}

// 80BD40
void TMPL_DList_Clear(BSP* self) {
    while (self->model[0] != 0) {
        const s32 value_0 = self->order.field_0;
        const s32 model = pointer<BSP>(value_0)->model[0];
        if (model == 0) {
            self->order.field_0 = pointer<BSP>(value_0)->order.field_0;
        }
        else {
            pointer<BSP>(model)->order.field_0 = pointer<BSP>(value_0)->order.field_0;
        }
        if (pointer<BSP>(value_0)->order.field_0 == 0) {
            self->field_8.field_0 = pointer<BSP>(value_0)->model[0];
        }
        else {
            at<s32>(pointer<u8>(pointer<BSP>(value_0)->order.field_0), 0) = pointer<BSP>(value_0)->model[0];
        }
        --self->model[0];
        exe::free_BF65AC(value_0);
    }
}

// 80BEA0
void TurnPathCandidateListPush(BSP* self, float x1, float x2, float x3, float x4, float x5, float x6) {
    s32 allocate2 = addressOf(allocate(32u));
    if (allocate2 == 0) {
        allocate2 = 0;
    }
    else {
        pointer<BSP>(allocate2)->field_8.field_0 = 0;
        pointer<BSP>(allocate2)->field_8.field_4 = 0;
        pointer<BSP>(allocate2)->field_8.field_8 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_C = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_10 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_14 = 0.0f;
    }
    pointer<BSP>(allocate2)->field_8.field_0 = bitsOf(x1);
    pointer<BSP>(allocate2)->field_8.field_4 = bitsOf(x2);
    pointer<BSP>(allocate2)->field_8.field_8 = x3;
    pointer<BSP>(allocate2)->field_8.field_C = x4;
    pointer<BSP>(allocate2)->field_8.field_10 = x5;
    pointer<BSP>(allocate2)->field_8.field_14 = x6;
    pointer<BSP>(allocate2)->model[0] = self->field_8.field_0;
    if (self->model[0] == 0) {
        self->order.field_0 = allocate2;
        self->field_8.field_0 = allocate2;
        pointer<BSP>(allocate2)->order.field_0 = 0;
        ++self->model[0];
        return;
    }
    at<s32>(pointer<u8>(self->field_8.field_0), 4) = allocate2;
    self->field_8.field_0 = allocate2;
    pointer<BSP>(allocate2)->order.field_0 = 0;
    ++self->model[0];
}

// 80C060
// to polish: block left with break, long
void TurnPathCircleToCircleCandidates(BSP* self, float x1, float x2, float x3, s32 arg4, float x5, float x6, float x7, s32 arg8) {
    exe::TMPL_DList_Clear(self);
    const float x = x1 - x5;
    const float x4 = x2 - x6;
    const float x8 = x * x + x4 * x4;
    const float x9 = !(x8 > 1e-10) ? 0.0f : std::sqrt(x8);
    s32 value = u8(arg8);
    if (x7 + x3 > x9 && u8(arg4) != u8(value)) return;
    s32 value2{};
    u32 value3{};
    if (x3 > x7) {
        value2 = u8(value);
        value = u8(arg4);
        value3 = 0x1000000u;
    }
    else {
        value2 = arg4;
        value3 = 0u;
        const float x10 = x2;
        x2 = x6;
        x6 = x10;
        const float x11 = x1;
        x1 = x5;
        x5 = x11;
        const float x12 = x3;
        x3 = x7;
        x7 = x12;
    }
    s32 value4{};
    float x13{};
    float x14{};
    do {
        value4 = u8(value2);
        x13 = float(std::atan2(double(x2 - x6), double(x1 - x5)));
        const float x15 = x3 / x7;
        float x16{};
        if (u8(value4) == u8(value)) {
            const float x17 = x15 - 1.0f;
            if (!(x17 > 0.0f)) {
                x14 = 1.5707964f;
                break;
            }
            x16 = x7 / (x9 / x17);
        }
        else {
            x16 = x7 / (x9 / (x15 + 1.0f));
        }
        const float asinClamped = exe::Geometry_AsinClamped(x16);
        value4 = u8(value2);
        x14 = 1.5707964f - asinClamped;
    } while (false);
    Object_9 local{};
    Object_10 local2{};
    float x18{};
    bool leave{};
    do {
        const float x19 = 3.1415927f + x13;
        leave = false;
        if (u8(value4) == 0) {
            if (u8(value) == 0) {
                local2.field_C = u8(value);
                if (value3 >> 24 != u8(value)) {
                    local2.field_0 = x5;
                    local2.field_4 = x6;
                    x18 = x13 - x14;
                    local2.field_8 = x7;
                    local2.field_10 = x18;
                    local.field_0 = x1;
                    local.field_4 = x2;
                    x7 = x3;
                    break;
                }
                x18 = x13 + x14;
                local2.field_10 = x18;
            }
            else {
                if (value3 >> 24 != 0u) {
                    local2.field_0 = x5;
                    local2.field_4 = x6;
                    local2.field_8 = x7;
                    local2.field_10 = x13 - x14;
                    local2.field_C = 0;
                    local.field_0 = x1;
                    local.field_4 = x2;
                    x18 = x19 - x14;
                    local.field_8 = x3;
                    local.field_C = u8(value);
                    leave = true;
                    break;
                }
                local2.field_C = u8(value);
                local2.field_10 = x19 + x14;
                x18 = x13 + x14;
            }
            local2.field_0 = x1;
            local2.field_4 = x2;
            local2.field_8 = x3;
            local.field_0 = x5;
            local.field_4 = x6;
        }
        else {
            if (u8(value) == 0) {
                if (value3 >> 24 != 0u) {
                    local2.field_0 = x5;
                    local2.field_4 = x6;
                    local2.field_8 = x7;
                    local2.field_10 = x13 + x14;
                    local2.field_C = u8(value4);
                    local.field_0 = x1;
                    local.field_4 = x2;
                    x18 = x14 + x19;
                    x7 = x3;
                    break;
                }
                local2.field_C = 0;
                local2.field_10 = x19 - x14;
                x18 = x13 - x14;
            }
            else {
                if (value3 >> 24 != 0u) {
                    local2.field_0 = x5;
                    local2.field_4 = x6;
                    x18 = x13 + x14;
                    local2.field_8 = x7;
                    local2.field_10 = x18;
                    local2.field_C = u8(value4);
                    local.field_0 = x1;
                    local.field_4 = x2;
                    local.field_8 = x3;
                    local.field_C = u8(value);
                    leave = true;
                    break;
                }
                local2.field_C = u8(value);
                x18 = x13 - x14;
                local2.field_10 = x18;
            }
            local2.field_0 = x1;
            local2.field_4 = x2;
            local2.field_8 = x3;
            local.field_0 = x5;
            local.field_4 = x6;
            local.field_8 = x7;
            local.field_C = u8(value4);
            leave = true;
        }
    } while (false);
    if (!leave) {
        local.field_8 = x7;
        local.field_C = 0;
    }
    local.field_10 = x18;
    const s32 value_0 = bitsOf(local2.field_0);
    const s32 value_4 = bitsOf(local2.field_4);
    const s32 value_8 = bitsOf(local2.field_8);
    const s32 value5 = at<s32>(&local2, 12);
    const s32 value_10 = bitsOf(local2.field_10);
    BSP bsp{};
    exe::TurnPathTangentPoints(&bsp, local.field_0, local.field_4, local.field_8, at<s32>(&local, 12), local.field_10, value_0, value_4, value_8, value5, value_10);
    local.field_10 = floatOf(bsp.model[0]);
    exe::TurnPathCandidateListPush(self, local.field_10, bsp.order.field_0, bsp.field_8.field_0, bsp.field_8.field_4, bsp.field_8.field_8, bsp.field_8.field_C);
}

// 80C750
BSP* SegmentArrayAssign(BSP* self, s32 arg1) {
    if (self->field_8.field_0 < 0) exe::TMPL_Array44_Reserve(self, 0);
    while (self->order.field_0 > 0) --self->order.field_0;
    self->order.field_0 = 0;
    exe::TMPL_Array44_Reserve(self, pointer<BSP>(arg1)->order.field_0);
    const s32 value = 0;
    for (s32 i = 0; i < pointer<BSP>(arg1)->order.field_0; ++i) {
        const s32 value_0 = self->field_8.field_0;
        Object_7* object = pointer<Object_7>(pointer<BSP>(arg1)->model[0] + i * 68);
        if (self->order.field_0 == value_0) {
            s32 value2 = value_0 * 2;
            if (value2 <= 1) value2 = 1;
            exe::TMPL_Array44_Reserve(self, value2);
        }
        TurnPathSegment* turnPathSegment = pointer<TurnPathSegment>(self->model[0] + self->order.field_0 * 68);
        if (turnPathSegment) exe::TurnPathSegment_Copy(turnPathSegment, object);
        ++self->order.field_0;
    }
    return self;
}

// 80C830
BSP* TurnPathAssign(BSP* self, s32 arg1) {
    exe::SegmentArrayAssign(self, arg1);
    self->field_8.field_4 = pointer<BSP>(arg1)->field_8.field_4;
    part<u8>(self->field_8.field_8, 0) = part<u8>(pointer<BSP>(arg1)->field_8.field_8, 0);
    self->field_8.field_C = pointer<BSP>(arg1)->field_8.field_C;
    self->field_8.field_10 = pointer<BSP>(arg1)->field_8.field_10;
    self->field_8.field_14 = pointer<BSP>(arg1)->field_8.field_14;
    part<u8>(self->field_8.field_18, 0) = part<u8>(pointer<BSP>(arg1)->field_8.field_18, 0);
    self->field_8.field_1C = pointer<BSP>(arg1)->field_8.field_1C;
    self->field_8.field_20 = pointer<BSP>(arg1)->field_8.field_20;
    self->field_8.field_24 = pointer<BSP>(arg1)->field_8.field_24;
    self->field_8.field_28 = pointer<BSP>(arg1)->field_8.field_28;
    part<u8>(self->field_8.field_2C, 0) = part<u8>(pointer<BSP>(arg1)->field_8.field_2C, 0);
    self->field_8.field_30 = pointer<BSP>(arg1)->field_8.field_30;
    return self;
}

// 80C8C0
void TurnPathPlanner_AddCircleToPointCandidate(TurnPathPlanner* self, BSP* bsp) {
    Object_5 local{};
    if (!exe::TurnPathCircleReachesGoal(self, &local)) return;
    const s32 value = part<u8>(self->field_C, 0);
    Object_7 local2{};
    local2.field_0 = 2;
    const s32 global_F87510 = g_F87510;
    local2.field_4 = 0;
    float addWrappedAngle{};
    if (value == 0) {
        addWrappedAngle = exe::Math_AddWrappedAngle(global_F87510, 0x3fc90fdb);
    }
    else {
        addWrappedAngle = exe::Math_SubtractWrappedAngle(global_F87510, 0x3fc90fdb);
    }
    local2.field_30 = addWrappedAngle;
    const s32 value2 = part<u8>(self->field_C, 0);
    const float x_4 = floatOf(self->field_4);
    local2.field_34 = floatOf(local.field_0);
    local2.field_20 = floatOf(self->field_0);
    local2.field_24 = g_F87518;
    const float x_8 = self->field_8;
    local2.field_38 = u8(value2);
    local2.field_28 = x_4;
    local2.field_2C = x_8;
    s32 allocate2 = addressOf(allocate(60u));
    if (allocate2 == 0) {
        allocate2 = 0;
    }
    else {
        pointer<BSP>(allocate2)->model[0] = 0;
        pointer<BSP>(allocate2)->order.field_0 = 0;
        pointer<BSP>(allocate2)->field_8.field_0 = 0;
        pointer<BSP>(allocate2)->field_8.field_C = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_10 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_14 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_18 = 0;
        pointer<BSP>(allocate2)->field_8.field_1C = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_20 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_24 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_28 = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_2C = 0.0f;
        pointer<BSP>(allocate2)->field_8.field_30 = 0.0f;
    }
    const s32 value_0 = pointer<BSP>(allocate2)->field_8.field_0;
    const s32 value_02 = pointer<BSP>(allocate2)->order.field_0;
    local.field_0 = allocate2;
    if (value_02 == value_0) {
        s32 value3 = value_0 * 2;
        if (value3 <= 1) value3 = 1;
        exe::TMPL_Array44_Reserve(allocate2, value3);
    }
    TurnPathSegment* turnPathSegment = pointer<TurnPathSegment>(pointer<BSP>(allocate2)->model[0] + pointer<BSP>(allocate2)->order.field_0 * 68);
    if (turnPathSegment) exe::TurnPathSegment_Copy(turnPathSegment, &local2);
    ++pointer<BSP>(allocate2)->order.field_0;
    exe::TurnPathApplyClimb(allocate2);
    exe::AlignedBufferPush(bsp, &local);
}

// 80CA60
// to polish: long
void TurnPathPlanner_AddCircleToCircleCandidate(TurnPathPlanner* self, float x1, float x2, float x3, s32 arg4, float x5, float x6, float x7, s32 arg8) {
    Object_5 local{};
    local.turnPathPlanner_14.address = addressOf(self);
    BSP bsp{};
    bsp.field_8.field_4 = 0;
    bsp.field_8.field_8 = 0.0f;
    bsp.field_8.field_C = 0.0f;
    bsp.field_8.field_10 = 0.0f;
    bsp.field_8.field_14 = 0.0f;
    bsp.field_8.field_18 = 0;
    bsp.model[0] = 0;
    bsp.field_8.field_0 = 0;
    bsp.order.field_0 = 0;
    exe::TurnPathCircleToCircleCandidates(&bsp, x1, x2, x3, u8(arg4), x5, x6, x7, u8(arg8));
    s32 value_0 = bsp.order.field_0;
    while (value_0 != 0) {
        const s32 global_F87510 = g_F87510;
        float addWrappedAngle{};
        if (u8(arg4) == 0) {
            addWrappedAngle = exe::Math_AddWrappedAngle(global_F87510, 0x3fc90fdb);
        }
        else {
            addWrappedAngle = exe::Math_SubtractWrappedAngle(global_F87510, 0x3fc90fdb);
        }
        const float x_8 = pointer<BSP>(value_0)->field_8.field_8;
        bsp.field_98 = addWrappedAngle;
        bsp.field_9C = x_8;
        local.field_C = floatOf(pointer<BSP>(value_0)->field_8.field_0);
        local.field_10 = floatOf(pointer<BSP>(value_0)->field_8.field_4);
        local.field_4 = pointer<BSP>(value_0)->field_8.field_C;
        const s32 global_F87524 = g_F87524;
        local.field_8 = pointer<BSP>(value_0)->field_8.field_10;
        bsp.field_54 = pointer<BSP>(value_0)->field_8.field_14;
        float addWrappedAngle2{};
        if (u8(arg8) == 0) {
            addWrappedAngle2 = exe::Math_AddWrappedAngle(global_F87524, 0x3fc90fdb);
        }
        else {
            addWrappedAngle2 = exe::Math_SubtractWrappedAngle(global_F87524, 0x3fc90fdb);
        }
        bsp.field_58 = addWrappedAngle2;
        s32 allocate2 = addressOf(allocate(60u));
        if (allocate2 == 0) {
            allocate2 = 0;
        }
        else {
            pointer<BSP>(allocate2)->model[0] = 0;
            pointer<BSP>(allocate2)->order.field_0 = 0;
            pointer<BSP>(allocate2)->field_8.field_0 = 0;
            pointer<BSP>(allocate2)->field_8.field_C = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_10 = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_14 = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_18 = 0;
            pointer<BSP>(allocate2)->field_8.field_1C = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_20 = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_24 = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_28 = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_2C = 0.0f;
            pointer<BSP>(allocate2)->field_8.field_30 = 0.0f;
        }
        const s32 value_02 = pointer<BSP>(allocate2)->field_8.field_0;
        const s32 value_03 = pointer<BSP>(allocate2)->order.field_0;
        local.field_0 = allocate2;
        if (value_03 == value_02) {
            s32 value = value_02 * 2;
            if (value <= 1) value = 1;
            exe::TMPL_Array44_Reserve(allocate2, value);
        }
        Object_11* object = pointer<Object_11>(pointer<BSP>(allocate2)->model[0] + pointer<BSP>(allocate2)->order.field_0 * 68);
        if (object) {
            const float x_70 = bsp.field_70;
            object->field_0 = 2;
            object->field_4 = 0;
            object->field_8 = x_70;
            object->field_C = bsp.field_74;
            object->field_10 = bsp.field_78;
            object->field_14 = bsp.field_7C;
            object->field_18 = bsp.field_80;
            object->field_1C = bsp.field_84;
            object->field_20 = x1;
            object->field_24 = 0.0f;
            object->field_28 = x2;
            object->field_2C = x3;
            object->field_30 = bsp.field_98;
            object->field_34 = bsp.field_9C;
            object->field_3C = bsp.field_A4;
            const float x_A8 = bsp.field_A8;
            object->field_38 = u8(arg4);
            object->field_40 = x_A8;
        }
        ++pointer<BSP>(allocate2)->order.field_0;
        const s32 value_04 = pointer<BSP>(allocate2)->field_8.field_0;
        if (pointer<BSP>(allocate2)->order.field_0 == value_04) {
            s32 value2 = value_04 * 2;
            if (value2 <= 1) value2 = 1;
            exe::TMPL_Array44_Reserve(allocate2, value2);
        }
        Object_12* object2 = pointer<Object_12>(pointer<BSP>(allocate2)->model[0] + pointer<BSP>(allocate2)->order.field_0 * 68);
        if (object2) {
            const float x_C = local.field_C;
            const float x_10 = local.field_10;
            const s32 value_E4 = bsp.field_E4;
            object2->field_0 = 1;
            object2->field_4 = 0;
            object2->field_8 = x_C;
            object2->field_C = 0.0f;
            object2->field_10 = x_10;
            const float x_4 = local.field_4;
            object2->field_18 = 0.0f;
            object2->field_1C = local.field_8;
            const float x_CC = bsp.field_CC;
            object2->field_14 = x_4;
            object2->field_20 = x_CC;
            object2->field_24 = bsp.field_D0;
            object2->field_28 = bsp.field_D4;
            object2->field_2C = bsp.field_D8;
            object2->field_30 = bsp.field_DC;
            object2->field_34 = bsp.field_E0;
            object2->field_3C = bsp.field_E8;
            const float x_EC = bsp.field_EC;
            object2->field_38 = u8(value_E4);
            object2->field_40 = x_EC;
        }
        ++pointer<BSP>(allocate2)->order.field_0;
        const s32 value_05 = pointer<BSP>(allocate2)->field_8.field_0;
        if (pointer<BSP>(allocate2)->order.field_0 == value_05) {
            s32 value3 = value_05 * 2;
            if (value3 <= 1) value3 = 1;
            exe::TMPL_Array44_Reserve(allocate2, value3);
        }
        Object_13* object3 = pointer<Object_13>(pointer<BSP>(allocate2)->model[0] + pointer<BSP>(allocate2)->order.field_0 * 68);
        if (object3) {
            const float x_24 = bsp.field_8.field_24;
            object3->field_0 = 2;
            object3->field_4 = 0;
            object3->field_8 = x_24;
            object3->field_C = bsp.field_8.field_28;
            object3->field_10 = bsp.field_8.field_2C;
            object3->field_14 = bsp.field_8.field_30;
            object3->field_18 = bsp.field_8.field_34;
            object3->field_1C = bsp.field_8.field_38;
            object3->field_20 = x5;
            object3->field_24 = 0.0f;
            object3->field_28 = x6;
            object3->field_2C = x7;
            object3->field_30 = bsp.field_54;
            object3->field_34 = bsp.field_58;
            object3->field_3C = bsp.field_60;
            const float x_64 = bsp.field_64;
            object3->field_38 = u8(arg8);
            object3->field_40 = x_64;
        }
        ++pointer<BSP>(allocate2)->order.field_0;
        exe::TurnPathApplyClimb(allocate2);
        exe::AlignedBufferPush(local.turnPathPlanner_14, &local);
        value_0 = pointer<BSP>(value_0)->order.field_0;
    }
    exe::TMPL_DList_Clear(&bsp);
}

// 80D780
s32 entity_path_type_code() {
    return 18;
}

// 80DF80
s32 UnitInstance_ReturnSix() {
    return 6;
}

// 80DFC0
void Unit_ObserverNoop(u32) {

}

// 80E150
s32 UnitInstance_WeaponDirector(SubmarineUnit* self) {
    return self->field_738;
}

// 810900
void UnitHelmEstimator_RateLimitTowards(UnitHelmEstimator* self, float x1, float x2) {
    if (0.0f >= x2) return;
    const float x = !(0.2f > x2) ? x2 : 0.2f;
    float x3 = (x1 - self->field_0) / x;
    const float x_C = self->field_C;
    const float x4 = self->field_14 * x2;
    if (x3 >= x_C) {
        const float x5 = x_C + x4;
        if (x3 > x5) x3 = x5;
    }
    else {
        const float x6 = x_C - x4;
        if (x6 > x3) x3 = x6;
    }
    self->field_C = x3;
    const float x7 = -self->field_10;
    float x_C2 = self->field_C;
    if (x7 > x_C2) {
        x_C2 = x7;
    }
    else {
        const float x_10 = self->field_10;
        if (x_C2 > x_10) x_C2 = x_10;
    }
    self->field_C = x_C2;
    self->field_0 = x2 * self->field_C + self->field_0;
    exe::Math_ClampInPlace(self, &self->field_4, &self->field_8);
}

// 810F60
Object_20* Unit_InitializeDirectorAndHullDimensions(SubmarineUnit* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* allocate2 = as<WeaponDirector>(allocate(592u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::WeaponDirector_Construct(allocate2, self);
    }
    self->field_738 = construct;
    auto* child_538 = self->field_538.get();
    if (child_538) {
        auto* child_50 = child_538->field_50.get();
        float x_A0{};
        if (!child_50) {
            self->field_9CC = child_538->field_A4;
            x_A0 = child_538->field_A0;
        }
        else {
            float x = -child_50->field_28;
            const float x_34 = child_50->field_34;
            if (x_34 > x) x = x_34;
            self->field_9CC = x * 2.0f;
            const float x2 = -child_50->field_30;
            const float x_3C = child_50->field_3C;
            x_A0 = !(x_3C > x2) ? 2.0f * x2 : 2.0f * x_3C;
        }
        self->field_9C8 = x_A0;
    }
    auto* child_C0 = self->field_C0.get();
    if (!child_C0) return child_C0;
    auto* child_4 = child_C0->field_4.get();
    bool yes{};
    if (child_4 == pointer<Object_20>(0x1)) {
        exe::Unit_InstantiateClassDevices(self, 0, child_4, 0);
        child_4 = g_E188A8.get();
        yes = child_4->field_1FE4 == 2;
    }
    else {
        if (child_4 != pointer<Object_20>(0x3)) return child_4;
        yes = g_E188A8->field_1FE4 == 2;
    }
    if (yes) return child_4;
    auto* result = callVirtual<Object_20*>(self, 132 /* EnsureAiOwners */);
    return result;
}

// 813EF0
// to polish: 2 places without a name
void UnitStateMessage_Deserialize(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_28), 0, 1, s32(floatBits(2.4e+04f)), 22);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_30), 0, 1, s32(floatBits(2.4e+04f)), 22);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->entries), 0, 1, 0x40490fdb, 16);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_24), 0, 1, 1.5f, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_34), 0, 1, 5e+01f, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_3C), 0, 1, 5e+01f, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_40), 0, 1, 2.0f, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, as<Object_22>(self->items_44), 0, 1, 2.0f, 10);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_48, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_48);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_48, 1));
}

// 814000
void SessionMessage_SHIP_GUNS_SYNC_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    self->entries[2] = 0;
    auto* turningGun_48 = self->direction->turningGun_48.get();
    while (turningGun_48) {
        if (callVirtual<bool>(turningGun_48, 23, {34})) self->entries[2] = s32(self->entries[2]) + 1;
        turningGun_48 = turningGun_48->turningGun_44.get();
    }
    exe::BitCursor_WriteByteBits(bitCursor, self->entries[2], 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->entries[0]);
    exe::BitCursor_WriteBoolean(bitCursor, self->entries[1]);
    const s32 value = bitCursor->field_C + (bitCursor->field_8 - bitCursor->field_0) * 8;
    self->items_40[0] = self->entries[0];
    self->items_40[1] = self->entries[1];
    auto* turningGun_482 = self->direction->turningGun_48.get();
    while (turningGun_482) {
        if (callVirtual<bool>(turningGun_482, 23, {34})) {
            exe::TurningGun_WriteSnapshotFields(turningGun_482, as<Object_22>(self->items_24), bitCursor);
            if (s32(self->entries[0]) != 0) {
                const s32 value2 = (bitCursor->field_8 - bitCursor->field_0) * 8 - value + bitCursor->field_C;
                if (value2 > 3600) break;
            }
        }
        turningGun_482 = turningGun_482->turningGun_44.get();
    }
}

// 814390
s32 UnitInstance_CountOwnTorpedoesThreatening(UnitInstance* self, Object_27* object) {
    auto* child_19CC = g_E188A8->field_19CC.get();
    auto* child_220 = child_19CC->field_220.get();
    s32 value_21C = child_19CC->field_21C;
    if (value_21C <= 0) return 0;
    s32 value = 0;
    for (;;) {
        auto* child_8 = child_220->field_8.get();
        if (call<bool>(u32(child_8->field_310->field_38), &child_8->field_310) && child_8->unitInstance_4F8.get() == self && (!object || callVirtual<bool>(object, 116, {child_8}))) {
            ++value;
        }
        const s32 value2 = value_21C - 1;
        child_220 = child_220->field_4.get();
        if (value_21C == 1) return value;
        value_21C = value2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_TurnPathPlanner_PathLength), "lanec_ai", "TurnPathPlanner_PathLength", GAME_MEMBER(TurnPathPlanner_PathLength)},
    {EXE_ROW(fn::other::BSP_TurnPathCircleReachesGoal), "lanec_ai", "TurnPathCircleReachesGoal", GAME_REGISTERS(TurnPathCircleReachesGoal)},
    {EXE_ROW(fn::other::BSP_TurnPathApplyClimb), "lanec_ai", "TurnPathApplyClimb", GAME_MEMBER(TurnPathApplyClimb)},
    {EXE_ROW(fn::other::BSP_AlignedBufferReserve), "lanec_ai", "AlignedBufferReserve", GAME_MEMBER(AlignedBufferReserve)},
    {EXE_ROW(fn::other::BSP_TurnPathSegment_Copy), "lanec_ai", "TurnPathSegment_Copy", GAME_MEMBER(TurnPathSegment_Copy)},
    {EXE_ROW(fn::other::BSP_TurnPathTangentPoints), "lanec_ai", "TurnPathTangentPoints", GAME_MEMBER(TurnPathTangentPoints)},
    {EXE_ROW(fn::other::TMPL_Array44_Reserve_0080BC20), "lanec_ai", "TMPL_Array44_Reserve", GAME_MEMBER(TMPL_Array44_Reserve)},
    {EXE_ROW(fn::other::BSP_AlignedBufferPush), "lanec_ai", "AlignedBufferPush", GAME_MEMBER(AlignedBufferPush)},
    {EXE_ROW(fn::other::TMPL_DList_Clear_0080BD40), "lanec_ai", "TMPL_DList_Clear", GAME_MEMBER(TMPL_DList_Clear)},
    {EXE_ROW(fn::other::BSP_TurnPathCandidateListPush), "lanec_ai", "TurnPathCandidateListPush", GAME_MEMBER(TurnPathCandidateListPush)},
    {EXE_ROW(fn::other::BSP_TurnPathCircleToCircleCandidates), "lanec_ai", "TurnPathCircleToCircleCandidates", GAME_MEMBER(TurnPathCircleToCircleCandidates)},
    {EXE_ROW(fn::other::BSP_SegmentArrayAssign), "lanec_ai", "SegmentArrayAssign", GAME_MEMBER(SegmentArrayAssign)},
    {EXE_ROW(fn::other::BSP_TurnPathAssign), "lanec_ai", "TurnPathAssign", GAME_MEMBER(TurnPathAssign)},
    {EXE_ROW(fn::ai::BSP_TurnPathPlanner_AddCircleToPointCandidate), "lanec_ai", "TurnPathPlanner_AddCircleToPointCandidate", GAME_REGISTERS(TurnPathPlanner_AddCircleToPointCandidate)},
    {EXE_ROW(fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate), "lanec_ai", "TurnPathPlanner_AddCircleToCircleCandidate", GAME_MEMBER(TurnPathPlanner_AddCircleToCircleCandidate)},
    {EXE_ROW(fn::ai::entity_path_type_code), "lanec_ai", "entity_path_type_code", GAME_STDCALL(entity_path_type_code)},
    {EXE_ROW(fn::ai::UnitInstance_ReturnSix), "lanec_ai", "UnitInstance_ReturnSix", GAME_STDCALL(UnitInstance_ReturnSix)},
    {EXE_ROW(fn::ai::Unit_ObserverNoop), "lanec_ai", "Unit_ObserverNoop", GAME_STDCALL(Unit_ObserverNoop)},
    {EXE_ROW(fn::ai::UnitInstance_WeaponDirector), "lanec_ai", "UnitInstance_WeaponDirector", GAME_MEMBER(UnitInstance_WeaponDirector)},
    {EXE_ROW(fn::math::approach), "lanec_ai", "UnitHelmEstimator_RateLimitTowards", GAME_MEMBER(UnitHelmEstimator_RateLimitTowards)},
    {EXE_ROW(fn::ai::Unit_InitializeDirectorAndHullDimensions), "lanec_ai", "Unit_InitializeDirectorAndHullDimensions", GAME_MEMBER(Unit_InitializeDirectorAndHullDimensions)},
    {EXE_ROW(fn::ai::UnitStateMessage_Deserialize), "lanec_ai", "UnitStateMessage_Deserialize", GAME_MEMBER(UnitStateMessage_Deserialize)},
    {EXE_ROW(fn::ai::SessionMessage_SHIP_GUNS_SYNC_Write), "lanec_ai", "SessionMessage_SHIP_GUNS_SYNC_Write", GAME_MEMBER(SessionMessage_SHIP_GUNS_SYNC_Write)},
    {EXE_ROW(fn::weapons::BSP_UnitInstance_CountOwnTorpedoesThreatening), "lanec_ai", "UnitInstance_CountOwnTorpedoesThreatening", GAME_MEMBER(UnitInstance_CountOwnTorpedoesThreatening)},
};
extern "C" const x32::Fn k3a_0080C060 = GAME_MEMBER(TurnPathCircleToCircleCandidates); extern "C" void k3_0080C060(x32::Cpu& c) { k3a_0080C060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B310 = GAME_MEMBER(TurnPathPlanner_PathLength); extern "C" void k3_0080B310(x32::Cpu& c) { k3a_0080B310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B530 = GAME_REGISTERS(TurnPathCircleReachesGoal); extern "C" void k3_0080B530(x32::Cpu& c) { k3a_0080B530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B690 = GAME_MEMBER(TurnPathApplyClimb); extern "C" void k3_0080B690(x32::Cpu& c) { k3a_0080B690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B7D0 = GAME_MEMBER(AlignedBufferReserve); extern "C" void k3_0080B7D0(x32::Cpu& c) { k3a_0080B7D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080B890 = GAME_MEMBER(TurnPathSegment_Copy); extern "C" void k3_0080B890(x32::Cpu& c) { k3a_0080B890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080BA00 = GAME_MEMBER(TurnPathTangentPoints); extern "C" void k3_0080BA00(x32::Cpu& c) { k3a_0080BA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080BC20 = GAME_MEMBER(TMPL_Array44_Reserve); extern "C" void k3_0080BC20(x32::Cpu& c) { k3a_0080BC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080BCB0 = GAME_MEMBER(AlignedBufferPush); extern "C" void k3_0080BCB0(x32::Cpu& c) { k3a_0080BCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080BD40 = GAME_MEMBER(TMPL_DList_Clear); extern "C" void k3_0080BD40(x32::Cpu& c) { k3a_0080BD40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080BEA0 = GAME_MEMBER(TurnPathCandidateListPush); extern "C" void k3_0080BEA0(x32::Cpu& c) { k3a_0080BEA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080C750 = GAME_MEMBER(SegmentArrayAssign); extern "C" void k3_0080C750(x32::Cpu& c) { k3a_0080C750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080C8C0 = GAME_REGISTERS(TurnPathPlanner_AddCircleToPointCandidate); extern "C" void k3_0080C8C0(x32::Cpu& c) { k3a_0080C8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080CA60 = GAME_MEMBER(TurnPathPlanner_AddCircleToCircleCandidate); extern "C" void k3_0080CA60(x32::Cpu& c) { k3a_0080CA60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
