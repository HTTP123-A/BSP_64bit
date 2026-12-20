// xai401170_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai401170_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai401170 {
namespace {
// 401170
float Math_AbsFloat(float value) {
    return std::fabs(value);
}

// 419900
Object_38* STL_Vector12_UninitializedCopy(Vec3* self, Vec3* to, Object_38* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) {
            object->field_0 = self->x;
            object->field_4 = self->y;
            object->field_8 = self->z;
        }
        object = advance(object, 12);
    }
    return object;
}

// 41C500
// to polish: 3 places without a name
void STL_Vector12_AssignFill(Object_39* object, Object_39* object2, Vec3* to) {
    while (object != object2) {
        object += 3;
        at<float>(object, -12) = to->x;
        at<float>(object, -8) = to->y;
        at<float>(object, -4) = to->z;
    }
}

// 41E310
s32 STL_Vector12_UninitializedFill(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Vector12_UninitializedFillLoop(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 12;
}

// 41FA40
void STL_CheckedVector12_InsertFill(Object_40* self, u32, s32 arg2, u32 arg3, Vec3* to) {
    const s32 value_4 = self->field_4;
    Vec3 place{};
    place.x = to->x;
    place.y = to->y;
    place.z = to->z;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 12;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_4 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_4) / 12;
        value3 = value4;
    }
    if (u32(s32(maxItems(12)) - value3) < arg3) exe::function_41F870();
    s32 value5{};
    if (value_4 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_4) / 12;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value7 = (value_8 - arg2) / 12;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 12;
            const s32 value9 = value_8 - value8;
            self->field_8 = exe::STL_Vector12_UninitializedCopyChecked(self, value9, value_8, value_8);
            exe::STL_Vector12_CopyBackwardChecked(arg2, value9, value_8);
            exe::STL_Vector12_AssignFill(arg2, value8 + arg2, &place);
            return;
        }
        const s32 value10 = arg3 * 12;
        exe::STL_Vector12_UninitializedCopyChecked(self, arg2, value_8, value10 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value11 = (value_82 - arg2) / 12;
        exe::STL_Vector12_UninitializedFill(self, value_82, s32(arg3) - value11, &place);
        self->field_8 += value10;
        exe::STL_Vector12_AssignFill(arg2, self->field_8 - value10, &place);
        return;
    }
    const s32 value12 = value >> 1;
    u32 value13 = u32(s32(maxItems(12)) - value12) >= value ? u32(s32(value) + value12) : 0u;
    s32 value14{};
    if (value_4 == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->field_8 - value_4) / 12;
        value14 = value15;
    }
    if (value13 < u32(value14 + s32(arg3))) value13 = exe::STL_CheckedVector12_Size(self) + s32(arg3);
    const s32 allocate2 = exe::STL_Vector12_Allocate(value13);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 uninitializedFill = exe::STL_Vector12_UninitializedFill(self, exe::STL_Vector12_UninitializedCopy(self->field_4, arg2, allocate2, self, allocate2, value16), arg3, &place);
    exe::STL_Vector12_UninitializedCopy(arg2, self->field_8, uninitializedFill, self, allocate2, value16 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    s32 value17{};
    if (value_42 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->field_8 - value_42) / 12;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = allocate2 + s32(value13 * 12);
    self->field_8 = allocate2 + value19 * 12;
    self->field_4 = allocate2;
}

// 4B8410
// to be polished: plain form, because: takes a list of arguments
void enter_4B8410(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0xFFu;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_FormatString255 + 0x19);
    c.esp = entry + 4; return;
}

// 4C7070
// to be polished: plain form, because: takes a list of arguments
void enter_4C7070(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &word204 = memory<u32>(entry - 0x204), &word208 = memory<u32>(entry - 0x208), &word20C = memory<u32>(entry - 0x20C);
    u32 &word210 = memory<u32>(entry - 0x210), &word214 = memory<u32>(entry - 0x214), &word218 = memory<u32>(entry - 0x218), &word21C = memory<u32>(entry - 0x21C);
    ecx = arg4;
    eax = entry + 0x14;
    word204 = eax;
    word208 = ecx;
    edx = entry - 0x200;
    word20C = 0xFFu;
    word210 = edx;
    enter(c, entry - 0x210, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_DiagnosticPrintf + 0x22);
    eax = entry - 0x200;
    word214 = eax;
    ecx = entry - 0x100;
    word218 = game::exe::var::rdata::rdata_CE3A30;
    word21C = ecx;
    enter(c, entry - 0x21C, game::exe::fn::other::BSP_FormatString255, game::exe::fn::other::BSP_DiagnosticPrintf + 0x39);  // FormatString255
    enter(c, entry - 0x200, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, game::exe::fn::other::BSP_DiagnosticPrintf + 0x41);  // DiagnosticSink_GetOrCreate
    c.esp = entry + 4; return;
}

// 4CDBE0
LegacySboString* STL_LegacySboString_ConstructSubstring(s32 value, LegacySboString* legacySboString, s32 arg2, s32 arg3) {
    legacySboString->field_14 = 0;
    legacySboString->field_18 = 15;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, value, arg2, arg3);
    return legacySboString;
}

// 6002B0
s32 STL_StringMapCI_Subscript(Object_28* self, s32 arg1) {
    s32 result = exe::function_5FD120(self, arg1);
    u32 local[2]{};
    PooledStringList pooledStringList{};
    struct { StringMapCI part; u8 rest[16]; } stringMapCI_{};
    StringMapCI& stringMapCI = stringMapCI_.part;
    checked::checkIterator(addressOf(self) != 0);
    if (result == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, result + 12)) {
        pooledStringList.field_4 = exe::PooledStringList_AllocateSentinel();
        pooledStringList.field_8 = 0;
        auto* result2 = exe::function_6000B0(self, local, self, result, exe::StringMapCI_NodeValue_Construct(&stringMapCI, arg1, &pooledStringList));
        self = result2->field_0.get();
        result = result2->field_4;
        exe::PooledStringList_Destruct(&stringMapCI);
        exe::PooledStringList_ClearStorage(&pooledStringList);
        exe::free(pooledStringList.field_4);
        pooledStringList.field_4 = 0;
    }
    checked::checkIteratorNode(addressOf(self), result);
    return result + 20;
}

// 665210
void STL_List_ClearNested(Object_3* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        Object_5* child_03{};
        for (;;) {
            auto* child_10 = child_0->field_10.get();
            auto* child_02 = child_10->field_0.get();
            auto* child_04 = child_0->field_0.get();
            child_10->field_0.address = addressOf(child_10);
            auto* child_102 = child_0->field_10.get();
            child_102->field_4.address = addressOf(child_102);
            child_0->field_14 = 0;
            if (child_02 != child_0->field_10.get()) {
                for (;;) {
                    child_03 = child_02->field_0.get();
                    exe::free(child_02);
                    if (child_03 == child_0->field_10.get()) break;
                    child_02 = child_03;
                }
            }
            exe::free(child_0->field_10);
            child_0->field_10.address = 0;
            exe::free(child_0);
            if (child_04 == self->field_4.get()) break;
            child_0 = child_04;
        }
    }
}

// 68E4C0
Object_33* AwardTracker_FindCooldown(AwardTracker* self, Object_33* object, s32 arg2) {
    const s32 lowerBound = exe::WeatherFloatMap_LowerBound(self, arg2);
    Object_34 local{};
    local.field_4 = lowerBound;
    checked::checkIterator(addressOf(self) != 0);
    const s32 blocks = self->blocks;
    local.awardTracker_0.address = addressOf(self);
    Object_34 local2{};
    Object_34* object2{};
    if (lowerBound != blocks && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->blocks;
        local2.awardTracker_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_4 = object2->field_4;
    object->awardTracker_0.address = object2->awardTracker_0.address;
    object->field_4 = value_4;
    return object;
}

// 68E8A0
// to polish: block left with break
void STL_Deque_NativeString_GrowMap(Object_35* self, u32 arg1) {
    const u32 value_8 = self->field_8;
    if (u32(s32(maxItems(16)) - s32(value_8)) < arg1) exe::function_68E7E0();
    u32 value = value_8 >> 1;
    if (value < 8u) value = 8u;
    if (arg1 >= value || value_8 > u32(s32(maxItems(16)) - s32(value))) value = arg1;
    u32 value2 = self->field_C >> 1;
    const s32 result = exe::function_68E0C0(value_8 + value);
    const s32 value_4 = self->field_4;
    const s32 value3 = value2 * 4;
    const s32 value4 = value3 + result;
    const s32 value5 = value3 + value_4;
    const s32 value6 = s32(self->field_8 * 4) - value5 + value_4 >> 2;
    const s32 value7 = value6 * 4;
    const s32 value8 = value7 + value4;
    if (value6 != 0) exe::memmove_s(value4, value7, value5, value7);
    do {
        s32 value9{};
        if (value2 > value) {
            const s32 value_42 = self->field_4;
            const s32 value10 = value * 4;
            const s32 value11 = value10 >> 2;
            if (value11 != 0) {
                const s32 value12 = value11 * 4;
                exe::memmove_s(value8, value12, value_42, value12);
            }
            const s32 value_43 = self->field_4;
            const s32 value13 = value_43 + value10;
            const s32 value14 = value3 - value13 + value_43 >> 2;
            const s32 value15 = value14 * 4;
            value9 = value15 + result;
            if (value14 != 0) exe::memmove_s(result, value15, value13, value15);
            if (value == 0u) break;
            value2 = value;
        }
        else {
            const s32 value_44 = self->field_4;
            const s32 value16 = value3 >> 2;
            const s32 value17 = value16 * 4;
            const s32 value18 = value17 + value8;
            if (value16 != 0) exe::memmove_s(value8, value17, value_44, value17);
            const s32 value19 = value - value2;
            if (value != value2) std::memset(pointer<void>(value18), 0, u32(value19 * 4));
            if (value2 == 0u) break;
            value9 = result;
        }
        std::memset(pointer<void>(value9), 0, value2 * 4);
    } while (false);
    const s32 value_45 = self->field_4;
    if (value_45 != 0) exe::free(value_45);
    self->field_8 += value;
    self->field_4 = result;
}

// 68EB90
void STL_Deque_NativeString_PushBack(Object_36* self, s32 arg1) {
    const s32 value_10 = self->field_10;
    if (!((self->field_C + value_10) & 1) && self->field_8 <= u32(value_10 + 2) >> 1) exe::STL_Deque_NativeString_GrowMap(self, 1);
    const u32 value = self->field_C + self->field_10;
    const u32 value_8 = self->field_8;
    u32 value2 = value >> 1;
    if (value_8 <= value2) value2 -= value_8;
    if (self->field_4.get()[s32(value2)] == 0) {
        const s32 allocate2 = addressOf(allocate(16u));
        self->field_4.get()[s32(value2)] = allocate2;
    }
    String* string = pointer<String>(self->field_4.get()[s32(value2)] + s32((value & 1) * 8));
    exe::NativeString_ConstructCopy(string, arg1);
    ++self->field_10;
}

// 760FD0
SessionMessage* SessionMessage_SHIP_TORPEDOGENERATE_HACK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 157;
    auto* object_9 = g_E188A8.get();
    const s32 value_18EC = object_9->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_9, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 7BB6E0
// to polish: block left with break
void Plane_QuantizeControlAxes(Plane* self, Object_27* object) {
    const s32 value = s32(object->field_0 * 127.0f + 128.5f);
    const float x = value < 255 ? (value > 1 ? float(value - 128) / 127.0f : -1.0f) : 1.0f;
    self->field_9E4 = x;
    const s32 value2 = s32(object->field_4 * 127.0f + 128.5f);
    const float x2 = value2 < 255 ? (value2 > 1 ? float(value2 - 128) / 127.0f : -1.0f) : 1.0f;
    self->field_9E8 = x2;
    const s32 value3 = s32(128.5f + object->field_8 * 127.0f);
    const float x3 = value3 < 255 ? (value3 > 1 ? float(value3 - 128) / 127.0f : -1.0f) : 1.0f;
    do {
        self->field_9EC = x3;
        float x4{};
        if (callVirtual<bool>(self, 23, {23}) && self->hasMachineGun == 0) {
            if (object->field_14 != 0 && self->field_E84 > 0.0f) {
                self->field_9F8 = 1;
            }
            else if (0.0f >= self->field_E84) self->field_9F8 = 0;
            if (self->field_9F8 == 0) {
                x4 = 0.0f;
                self->field_9F0 = x4;
                break;
            }
        }
        else {
            if (object->field_14 == 0) {
                self->field_9F8 = 0;
                self->field_E88 = 0;
                const s32 value4 = s32(object->field_C * 127.0f + 128.5f);
                const float x5 = value4 < 255 ? (value4 > 1 ? float(value4 - 128) / 127.0f : -1.0f) : 1.0f;
                self->field_9F0 = x5;
                break;
            }
            const bool yes = self->field_E84 > 0.0f && self->field_E88 == 0;
            self->field_9F8 = yes;
        }
        x4 = 1.0f;
        self->field_9F0 = x4;
    } while (false);
    const s32 value5 = s32(object->field_10 * 127.0f + 128.5f);
    const float x6 = value5 < 255 ? (value5 > 1 ? float(value5 - 128) / 127.0f : -1.0f) : 1.0f;
    self->field_9F4 = x6;
    if (self->dead == 0) {
        self->field_9FA = object->field_16;
    }
    else {
        self->field_9FA = 0;
    }
    self->field_9F9 = object->field_15;
    if (self->isInMovie == 0) return;
    self->field_9E8 = self->field_8AC;
    self->field_9F4 = 0.0f;
    self->field_9F0 = self->field_8DC;
    self->field_9EC = self->field_8C4;
    self->field_9E4 = self->field_894;
}

// 7BCA50
s32 Plane_OrdnanceIconKind(Plane* self) {
    const s32 value_96C = self->field_96C;
    if (value_96C != 0) return value_96C;
    auto* parts = self->parts.get();
    while (parts) {
        if (callVirtual<bool>(parts, 23, {32}) && parts->field_3F4->field_80 == 10) return parts->field_3F8->field_34->field_8;
        parts = parts->field_44.get();
    }
    return 0;
}

// 7BE060
// to polish: 17 places without a name, block left with break, long
void PlaneWanderer_FixedStep(PlaneWanderer* self, float x1) {
    if (g_E188A8->field_1FE4 != 0) {
        if (self->enabled == 0) return;
        self->enabled = 0;
        self->offset = g_F87574;
        self->field_4 = g_F87578;
        self->field_8 = g_F8757C;
        at<float>(self, 40) = 0.0f;
        return;
    }
    bool leave = false;
    Vector3 vector3{};
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    Vector3* vector32{};
    float lengthFloatThreshold{};
    do {
        vector32 = as<Vector3>(&self->speed.field_C);
        lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(vector32);
        if (self->enabled == 0) {
            auto* unitClass_38 = self->unitClass_38.get();
            if (unitClass_38->field_520 == 0 || unitClass_38->field_9D8 == 0) break;
        }
        auto* unitClass_382 = self->unitClass_38.get();
        if (call<bool>(u32(unitClass_382->field_72C->field_38), &unitClass_382->field_72C)) {
            const float x = at<float>(self, 36) - x1;
            at<float>(self, 36) = x;
            if (!(0.0f > x)) {
                leave = true;
                break;
            }
            float global_E0B034{};
            if (!exe::UnitClass_IsParkBomber(self->unitClass_38)) {
                global_E0B034 = g_E0B034;
            }
            else {
                global_E0B034 = 1.0f;
            }
            float global_E0B038{};
            if (!exe::UnitClass_IsParkBomber(self->unitClass_38)) {
                global_E0B038 = g_E0B038;
            }
            else {
                global_E0B038 = 1.0f;
            }
            at<float>(self, 36) = exe::Random_UniformFloatRange(1, g_E0B00C, g_E0B010) * global_E0B038;
            const float global_E0B014 = g_E0B014;
            vector3.field_C = self->offset / global_E0B014;
            vector3.field_10 = self->field_4 / global_E0B014;
            vector3.field_14 = self->field_8 / global_E0B014;
            auto* setRandomUnitDirection = exe::Vector3f_SetRandomUnitDirection(&vector3f);
            vector3.field_0 = setRandomUnitDirection->x - vector3.field_C;
            vector3.field_4 = setRandomUnitDirection->y - vector3.field_10;
            vector3.field_8 = setRandomUnitDirection->z - vector3.field_14;
            const float lengthFloatThreshold2 = exe::Vector3_LengthFloatThreshold(&vector3);
            if (lengthFloatThreshold2 > 1.5f) {
                const float x2 = 1.5f / lengthFloatThreshold2;
                vector3.field_0 *= x2;
                vector3.field_4 *= x2;
                vector3.field_8 = x2 * vector3.field_8;
            }
            const float x3 = g_E0B018 * global_E0B034;
            vector3.field_C = vector3.field_0 * x3;
            vector3.field_10 = vector3.field_4 * x3;
            vector3.field_14 = x3 * vector3.field_8;
            vector32->field_0 += vector3.field_C;
            vector32->field_4 = vector3.field_10 + vector32->field_4;
            vector32->field_8 = vector3.field_14 + vector32->field_8;
            lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(vector32);
            const float global_E0B01C = g_E0B01C;
            if (lengthFloatThreshold > global_E0B01C) {
                exe::Vector3f_ScaleInPlace(vector32, global_E0B01C / lengthFloatThreshold);
                lengthFloatThreshold = g_E0B01C;
            }
            const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
            float x4 = self->mul * g_E0B004;
            float x5{};
            s32 value{};
            s32 value2{};
            if (x4 > uniformFloatRange) {
                value2 = 0x3f800000;
                x5 = x4;
                x4 = 0.0f;
                value = floatBits(0.2f);
            }
            else {
                value2 = floatBits(0.2f);
                x5 = 0.8f;
                value = 0;
            }
            const float interpolateClamped = exe::Math_InterpolateClamped(x4, value2, x5, value, uniformFloatRange);
            if (!(interpolateClamped > 0.0f)) {
                leave = true;
                break;
            }
            const s32 value3 = s32(at<float>(self, 36) * 9999.0f) & 0x80000001u;
            bool yes = value3 == 0;
            if (value3 < 0) yes = ((value3 - 1) | 0xFFFFFFFEu) == 0xFFFFFFFFu;
            const float x6 = yes ? -1.0f : 1.0f;
            at<float>(self, 44) = g_F87274 * interpolateClamped * x6 + at<float>(self, 44);
            leave = true;
            break;
        }
    } while (false);
    if (!leave && 0.1f > lengthFloatThreshold) {
        self->offset = g_F87574;
        self->field_4 = g_F87578;
        self->field_8 = g_F8757C;
        at<float>(self, 40) = 0.0f;
        return;
    }
    if (0.001 > lengthFloatThreshold) {
        vector32->field_0 = g_F87574;
        vector32->field_4 = g_F87578;
        vector32->field_8 = g_F8757C;
    }
    else {
        float x7 = g_E0B020 * x1;
        if (x7 > lengthFloatThreshold) x7 = lengthFloatThreshold;
        vector3.field_C = vector32->field_0 / lengthFloatThreshold;
        vector3.field_10 = vector32->field_4 / lengthFloatThreshold;
        vector3.field_14 = vector32->field_8 / lengthFloatThreshold;
        vector3.field_0 = vector3.field_C * x7;
        vector3.field_4 = vector3.field_10 * x7;
        vector3.field_8 = x7 * vector3.field_14;
        vector32->field_0 -= vector3.field_0;
        vector32->field_4 -= vector3.field_4;
        vector32->field_8 -= vector3.field_8;
    }
    vector3.field_C = vector32->field_0 * x1;
    vector3.field_10 = vector32->field_4 * x1;
    auto* vector33 = &self->speed;
    vector3.field_14 = x1 * vector32->field_8;
    const float mul = self->mul;
    vector3.field_0 = vector3.field_C * mul;
    vector3.field_4 = vector3.field_10 * mul;
    vector3.field_8 = mul * vector3.field_14;
    vector33->field_0 += vector3.field_0;
    vector33->field_4 += vector3.field_4;
    vector33->field_8 += vector3.field_8;
    float lengthFloatThreshold3 = exe::Vector3_LengthFloatThreshold(vector33);
    const float global_E0B024 = g_E0B024;
    if (lengthFloatThreshold3 > global_E0B024) {
        const float x8 = global_E0B024 / lengthFloatThreshold3;
        vector33->field_0 *= x8;
        vector33->field_4 = x8 * vector33->field_4;
        vector33->field_8 = x8 * vector33->field_8;
        lengthFloatThreshold3 = g_E0B024;
    }
    const float result = callVirtualFloat(self->unitClass_38.get(), 14);
    const float interpolateClamped2 = exe::Math_InterpolateClamped(g_F87268, 0, g_F8726C, 1.0f, result);
    auto* unitClass_383 = self->unitClass_38.get();
    float x9 = exe::Math_InterpolateClamped(g_E0AFFC, 0, g_E0B000, 1.0f, unitClass_383->field_9B4) * interpolateClamped2;
    if (!callVirtual<bool>(unitClass_383, 23, {16}) && !callVirtual<bool>(unitClass_383, 23, {22})) x9 /= g_E0B030;
    const float x10 = self->enabled == 0 ? 3.0f : 1.5f / (0.5f + x9);
    if (0.001 > lengthFloatThreshold3) {
        vector33->field_0 = g_F87574;
        vector33->field_4 = g_F87578;
        vector33->field_8 = g_F8757C;
    }
    else {
        float x11 = g_E0B028 * x1 * self->mul * x10;
        if (x11 > lengthFloatThreshold3) x11 = lengthFloatThreshold3;
        vector3.field_C = vector33->field_0 / lengthFloatThreshold3;
        vector3.field_10 = vector33->field_4 / lengthFloatThreshold3;
        vector3.field_14 = vector33->field_8 / lengthFloatThreshold3;
        vector3.field_0 = vector3.field_C * x11;
        vector3.field_4 = vector3.field_10 * x11;
        vector3.field_8 = x11 * vector3.field_14;
        vector33->field_0 -= vector3.field_0;
        vector33->field_4 -= vector3.field_4;
        vector33->field_8 -= vector3.field_8;
    }
    vector3.field_C = x9 * vector33->field_0;
    vector3.field_10 = vector33->field_4 * x9;
    vector3.field_14 = x9 * vector33->field_8;
    vector3.field_0 = vector3.field_C * x1;
    vector3.field_4 = vector3.field_10 * x1;
    vector3.field_8 = x1 * vector3.field_14;
    self->offset = vector3.field_0 + self->offset;
    self->field_4 = vector3.field_4 + self->field_4;
    self->field_8 += vector3.field_8;
    float lengthFloatThreshold4 = exe::Vector3_LengthFloatThreshold(self);
    auto* unitClass_384 = self->unitClass_38.get();
    if (!callVirtual<bool>(unitClass_384, 23, {16}) && !callVirtual<bool>(unitClass_384, 23, {22})) lengthFloatThreshold4 /= g_E0B03C;
    if (0.001 > lengthFloatThreshold4) {
        self->offset = g_F87574;
        self->field_4 = g_F87578;
        self->field_8 = g_F8757C;
    }
    else {
        const float global_E0B0142 = g_E0B014;
        const float interpolateClamped3 = exe::Math_InterpolateClamped(global_E0B0142 * 0.7f, 1.0f, 3.0f * global_E0B0142, 5.0f, lengthFloatThreshold4);
        float x12 = interpolateClamped3 * x10 * g_E0B02C;
        if (x12 > lengthFloatThreshold4) x12 = lengthFloatThreshold4;
        const float offset = self->offset;
        vector3.field_C = offset / lengthFloatThreshold4;
        const float x_4 = self->field_4;
        vector3.field_10 = x_4 / lengthFloatThreshold4;
        const float x_8 = self->field_8;
        vector3.field_14 = x_8 / lengthFloatThreshold4;
        const float x13 = x12 * x1;
        vector3.field_0 = vector3.field_C * x13;
        vector3.field_4 = vector3.field_10 * x13;
        vector3.field_8 = x13 * vector3.field_14;
        self->offset = offset - vector3.field_0;
        self->field_4 = x_4 - vector3.field_4;
        self->field_8 = x_8 - vector3.field_8;
    }
    self->mul = 1.0f;
    if (exe::UnitInstance_IsLocalPlayerRole(self->unitClass_38, 1)) at<float>(self, 44) = 0.0f;
    const float x14 = at<float>(self, 40);
    const float x15 = at<float>(self, 44);
    if (x14 != x15) at<float>(self, 40) = x14 + (x15 - x14) * x1 * g_E0B008;
    auto* unitClass_385 = self->unitClass_38.get();
    float x16 = g_F87270 * x1;
    if (!callVirtual<bool>(unitClass_385, 23, {16}) && !callVirtual<bool>(unitClass_385, 23, {22})) x16 = g_E0B040 * x16;
    const float x17 = at<float>(self, 44);
    float x18{};
    float x19{};
    float x20{};
    if (x17 > 0.0f) {
        x18 = x17 - x16;
        x20 = 0.0f;
        x19 = x18;
    }
    else {
        x20 = x17 + x16;
        x18 = 0.0f;
        x19 = x20;
    }
    if (x20 > x18) x19 = 0.0f;
    at<float>(self, 44) = x19;
}

// 7CBFA0
void Plane_GroundRollStep(Plane* self, float x1) {
    exe::Plane_LandingSiteProbe(self, x1);
    if (self->field_904 == 0) {
        auto* child_DEC = self->field_DEC.get();
        if (child_DEC->field_45 != 1) {
            child_DEC->field_45 = 1;
            child_DEC->field_4C = 1;
        }
        if (child_DEC->field_4C != 0) child_DEC->field_11 = 1;
    }
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    if (self->dead != 0) {
        self->field_C44 -= x1;
        if (self->field_C0C == 0) {
            float x_C44 = self->field_C44;
            if (!(5.0f > x_C44)) x_C44 = 5.0f;
            self->field_C44 = x_C44;
        }
        if (0.0f >= self->field_C44) {
            auto* object_9 = g_E188A8.get();
            if (!object_9) return;
            const s32 value_1FE4 = object_9->field_1FE4;
            if (value_1FE4 == 0 || value_1FE4 == 1) {
                exe::NativeString_Assign(&string, kText_explosion);
                callVirtual(self, 101, {&string, 0});
                string.destroy();
            }
            return;
        }
    }
    const bool yes = self->field_904 == 0 && self->field_900 != 5;
    self->field_C0C = yes;
    auto* squadron = self->squadron.get();
    if (!squadron || squadron->field_360 == 0) {
        string.length = bitsOf(self->field_B1C);
        auto* singleton = exe::GameTuning_GetSingleton(0);
        const bool yes2 = floatOf(string.length) > singleton->field_18C;
        self->field_C0C = u8(self->field_C0C & yes2);
    }
    const u32 result = callVirtual<u32>(self, 123, {x1});
    exe::PlaneFlight_GroundRollLaw(&self->field_AB0, x1, (result & 0xFFFFFF00u) | (self->field_900 == 2));
    if (self->field_904 == 0) {
        auto* child_DEC2 = self->field_DEC.get();
        if (child_DEC2->field_45 != 1) {
            child_DEC2->field_45 = 1;
            child_DEC2->field_4C = 1;
        }
        if (child_DEC2->field_4C != 0) child_DEC2->field_11 = 1;
    }
    else {
        auto* base = self->base.get();
        if (base) {
            auto* child_4 = base->field_4.get();
            if (child_4 && callVirtual<bool>(child_4->field_3C.get(), 14, {self})) exe::Plane_ActuatorCRetract(self);
        }
    }
    if (self->field_900 != 5) {
        const float x = self->field_BFC - self->field_538->field_1FC;
        if (g_E188A8->field_1FE4 != 2 && x > 0.8f) {
            string.characters.address = bitsOf(self->lateralMotion);
            if (floatOf(string.characters.address) > 0.1f) {
                struct { SessionMessage part; u8 rest[1]; } sessionMessage_{};
                SessionMessage& sessionMessage = sessionMessage_.part;
                exe::Session_RouteMessage(self, exe::SessionMessage_ConstructPlaneTakeoff(&sessionMessage), 1, 0);
                return;
            }
        }
        if (self->hasAuxiliary == 0) {
            auto* base2 = self->base.get();
            if (base2) {
                auto* child_42 = base2->field_4.get();
                if (child_42 && callVirtual<bool>(child_42->field_7C.get(), 23, {9})) {
                    struct { SessionMessage part; u8 rest[1]; } sessionMessage2_{};
                    SessionMessage& sessionMessage2 = sessionMessage2_.part;
                    exe::Session_RouteMessage(self, exe::SessionMessage_ConstructPlaneTakeoff(&sessionMessage2), 1, 0);
                    return;
                }
            }
            if (g_E188A8->field_1FE4 == 2 || self->hasAuxiliary != 0) return;
            self->field_C01 = 2;
        }
    }
}

// 815850
s32 Unit_TorpedoStockTotal(Unit* self) {
    const s32 value_104C = self->field_104C;
    if (value_104C < 0) return value_104C;
    return exe::Ship_CountLoadedTorpedoTubes(self) + value_104C;
}

// 999F50
// to polish: 5 places without a name
void PilotBot_PrependActiveTask(PilotBot* self, s32 arg1) {
    const u32 value_60 = self->field_60;
    const u32 value_5C = self->field_5C;
    if (value_5C != value_60) {
        auto* object = as<Object_24>(advance(self->field_58.get(), s32(value_5C) * 4));
        if (object) object->field_0 = at<s32>(object, -4);
        const u32 value_5C2 = self->field_5C;
        s32 value = value_5C2 - 1;
        if (value_5C2 != 1u) {
            for (;;) {
                auto* object2 = as<Object_25>(advance(self->field_58.get(), value * 4));
                const s32 value2 = value - 1;
                object2->field_0 = at<s32>(object2, -4);
                if (value == 1) break;
                value = value2;
            }
        }
        self->field_58->items_0[0] = arg1;
        ++self->field_5C;
        return;
    }
    const u32 value3 = value_60 * 2 + 1;
    self->field_60 = value3;
    auto* new_ = exe::operator_new(value3 * 4);
    if (new_) new_->items_0[0] = arg1;
    auto* p = &new_->field_4;
    const s32 value4 = -4 - s32(addressOf(new_));
    for (u32 i = 0u; i < self->field_5C; ++i) {
        if (p) p[i] = at<s32>(self->field_58, s32(i) * 4 + value4 + s32(addressOf(p)));
    }
    auto* child_58 = self->field_58.get();
    if (child_58) exe::free_BF6989(child_58);
    ++self->field_5C;
    self->field_58.address = addressOf(new_);
}

// 99B790
// to polish: 11 places without a name
void PilotAvoidBands_Insert(PilotAvoidBands* self, float x1, float x2) {
    if (-1.0f >= x1) x1 = -5.0f;
    if (x2 >= 1.0f) x2 = 5.0f;
    const s32 value_C4 = self->field_C4;
    s32 local[24]{};
    float x{};
    float x3{};
    if (value_C4 <= 0) {
        x = x1;
        x3 = x2;
    }
    else {
        auto* object = &self->field_8;
        s32 value = 0;
        s32 value2 = 0;
        x = x1;
        x3 = x2;
        do {
            const float x4 = at<float>(object, -4);
            if (x1 >= x4) {
                float x_0 = object->field_0;
                if (x_0 >= x1) {
                    x1 = at<float>(object, -4);
                    if (object->field_0 > x2) {
                        x2 = x_0;
                    }
                    else {
                        x_0 = x3;
                    }
                    local[value2] = value;
                    ++value2;
                    x = x1;
                    x3 = x_0;
                }
            }
            else {
                float x_02{};
                if (x2 >= x4) {
                    x_02 = object->field_0;
                    if (x_02 > x2) {
                        x3 = x_02;
                    }
                    else {
                        x_02 = x2;
                    }
                    local[value2] = value;
                    ++value2;
                }
                else {
                    x_02 = x2;
                }
                x2 = x_02;
            }
            ++value;
            object = advance(object, 8);
        } while (value < value_C4);
        if (value2 > 0) {
            const s32 local2 = *local;
            at<float>(self, local2 * 8 + 4) = x;
            at<float>(&self->field_8, local2 * 8) = x3;
            if (value2 > 1) {
                s32 value3 = self->field_C4 - 1;
                if (value3 > 0) {
                    s32 value4 = 1;
                    while (value4 < value2) {
                        s32 value5 = value4;
                        do {
                            if (local[value5] == value3) {
                                --value3;
                                value5 = value4;
                            }
                            else {
                                ++value5;
                            }
                        } while (value5 < value2);
                        auto* p = as<Vec3>(advance(self, local[value4] * 8));
                        p->y = at<float>(self, value3 * 8 + 4);
                        --value3;
                        ++value4;
                        p->z = at<float>(&self->field_8.field_8, value3 * 8);
                        if (value3 <= 0) break;
                    }
                }
                self->field_C4 = self->field_C4 + 1 - value2;
            }
            return;
        }
    }
    if (value_C4 < 24) {
        at<float>(self, value_C4 * 8 + 4) = x;
        at<float>(&self->field_8, self->field_C4 * 8) = x3;
        ++self->field_C4;
    }
}

// 99BEE0
void PilotBot_EvaluatePlanSlots(PilotBot* self, Object_26* bytes, float rate, float dt) {
    exe::PilotBot_EvaluatePlanSlotAxes(advance(self, 628), bytes, rate, dt);
    bytes->field_16 = self->field_2DC;
    bytes->field_15 = self->field_2E5;
    bytes->field_14 = self->field_2E4;
}

// A9B790
Object_45* GuiWidget_ListAllocateNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_45>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// B4CEA0
float GaussianDistribution(float x1, float x2, float x3) {
    const float x = 1.0f / std::sqrt(x3 * 6.2831855f * x3) * std::exp(-((x1 * x1 + x2 * x2) / (x3 * (x3 + x3))));
    return x;
}

// B6FBF0
void Camera_SetNearPlane(Camera* self, float x1) {
    self->state &= 0xFFFFFF41u;
    self->field_1D4 = x1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Math_AbsFloat), "lanec_ai", "Math_AbsFloat", GAME_STDCALL(Math_AbsFloat)},
    {EXE_ROW(fn::app::STL_Vector12_UninitializedCopy_00419900), "lanec_ai", "STL_Vector12_UninitializedCopy", GAME_REGISTERS(STL_Vector12_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_Vector12_AssignFill_0041C500), "lanec_ai", "STL_Vector12_AssignFill", GAME_CDECL(STL_Vector12_AssignFill)},
    {EXE_ROW(fn::app::STL_Vector12_UninitializedFill_0041E310), "lanec_ai", "STL_Vector12_UninitializedFill", GAME_MEMBER(STL_Vector12_UninitializedFill)},
    {EXE_ROW(fn::other::STL_CheckedVector12_InsertFill_0041FA40), "lanec_ai", "STL_CheckedVector12_InsertFill", GAME_MEMBER(STL_CheckedVector12_InsertFill)},
    {s32(game::exe::fn::other::BSP_FormatString255), "lanec_ai", "FormatString255", enter_4B8410},
    {s32(game::exe::fn::other::BSP_DiagnosticPrintf), "lanec_ai", "DiagnosticPrintf", enter_4C7070},
    {EXE_ROW(fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0), "lanec_ai", "STL_LegacySboString_ConstructSubstring", GAME_MEMBER(STL_LegacySboString_ConstructSubstring)},
    {EXE_ROW(fn::script::STL_StringMapCI_Subscript_006002B0), "lanec_ai", "STL_StringMapCI_Subscript", GAME_MEMBER(STL_StringMapCI_Subscript)},
    {EXE_ROW(fn::other::STL_List_ClearNested_00665210), "lanec_ai", "STL_List_ClearNested", GAME_MEMBER(STL_List_ClearNested)},
    {EXE_ROW(fn::other::BSP_AwardTracker_FindCooldown), "lanec_ai", "AwardTracker_FindCooldown", GAME_MEMBER(AwardTracker_FindCooldown)},
    {EXE_ROW(fn::other::STL_Deque_NativeString_GrowMap), "lanec_ai", "STL_Deque_NativeString_GrowMap", GAME_MEMBER(STL_Deque_NativeString_GrowMap)},
    {EXE_ROW(fn::other::STL_Deque_NativeString_PushBack), "lanec_ai", "STL_Deque_NativeString_PushBack", GAME_MEMBER(STL_Deque_NativeString_PushBack)},
    {EXE_ROW(fn::ai::SessionMessage_SHIP_TORPEDOGENERATE_HACK_Constru), "lanec_ai", "SessionMessage_SHIP_TORPEDOGENERATE_HACK_Construct", GAME_MEMBER(SessionMessage_SHIP_TORPEDOGENERATE_HACK_Construct)},
    {EXE_ROW(fn::planes::roundControls), "lanec_ai", "Plane_QuantizeControlAxes", GAME_MEMBER(Plane_QuantizeControlAxes)},
    {EXE_ROW(fn::planes::BSP_Plane_OrdnanceIconKind), "lanec_ai", "Plane_OrdnanceIconKind", GAME_MEMBER(Plane_OrdnanceIconKind)},
    {EXE_ROW(fn::planes::stepWanderer), "lanec_ai", "PlaneWanderer_FixedStep", GAME_MEMBER(PlaneWanderer_FixedStep)},
    {EXE_ROW(fn::planes::rollStep), "lanec_ai", "Plane_GroundRollStep", GAME_MEMBER(Plane_GroundRollStep)},
    {EXE_ROW(fn::weapons::BSP_Unit_TorpedoStockTotal), "lanec_ai", "Unit_TorpedoStockTotal", GAME_MEMBER(Unit_TorpedoStockTotal)},
    {EXE_ROW(fn::planes::BSP_PilotBot_PrependActiveTask), "lanec_ai", "PilotBot_PrependActiveTask", GAME_MEMBER(PilotBot_PrependActiveTask)},
    {EXE_ROW(fn::planes::BSP_PilotAvoidBands_Insert), "lanec_ai", "PilotAvoidBands_Insert", GAME_MEMBER(PilotAvoidBands_Insert)},
    {EXE_ROW(fn::planes::BSP_PilotBot_EvaluatePlanSlots), "lanec_ai", "PilotBot_EvaluatePlanSlots", GAME_MEMBER(PilotBot_EvaluatePlanSlots)},
    {EXE_ROW(fn::planes::BSP_GuiWidget_ListAllocateNode), "lanec_ai", "GuiWidget_ListAllocateNode", GAME_STDCALL(GuiWidget_ListAllocateNode)},
    {EXE_ROW(fn::other::BSP_GaussianDistribution), "lanec_ai", "GaussianDistribution", GAME_STDCALL(GaussianDistribution)},
    {EXE_ROW(fn::camera::setValue1D4), "lanec_ai", "Camera_SetNearPlane", GAME_MEMBER(Camera_SetNearPlane)},
};
extern "C" const x32::Fn k3a_00419900 = GAME_REGISTERS(STL_Vector12_UninitializedCopy); extern "C" void k3_00419900(x32::Cpu& c) { k3a_00419900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C500 = GAME_CDECL(STL_Vector12_AssignFill); extern "C" void k3_0041C500(x32::Cpu& c) { k3a_0041C500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E310 = GAME_MEMBER(STL_Vector12_UninitializedFill); extern "C" void k3_0041E310(x32::Cpu& c) { k3a_0041E310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041FA40 = GAME_MEMBER(STL_CheckedVector12_InsertFill); extern "C" void k3_0041FA40(x32::Cpu& c) { k3a_0041FA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CDBE0 = GAME_MEMBER(STL_LegacySboString_ConstructSubstring); extern "C" void k3_004CDBE0(x32::Cpu& c) { k3a_004CDBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006002B0 = GAME_MEMBER(STL_StringMapCI_Subscript); extern "C" void k3_006002B0(x32::Cpu& c) { k3a_006002B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00665210 = GAME_MEMBER(STL_List_ClearNested); extern "C" void k3_00665210(x32::Cpu& c) { k3a_00665210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068E4C0 = GAME_MEMBER(AwardTracker_FindCooldown); extern "C" void k3_0068E4C0(x32::Cpu& c) { k3a_0068E4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068E8A0 = GAME_MEMBER(STL_Deque_NativeString_GrowMap); extern "C" void k3_0068E8A0(x32::Cpu& c) { k3a_0068E8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068EB90 = GAME_MEMBER(STL_Deque_NativeString_PushBack); extern "C" void k3_0068EB90(x32::Cpu& c) { k3a_0068EB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9B790 = GAME_STDCALL(GuiWidget_ListAllocateNode); extern "C" void k3_00A9B790(x32::Cpu& c) { k3a_00A9B790(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004C7070 = &::game::xai401170::enter_4C7070; extern "C" void k3_004C7070(x32::Cpu& c) { k3a_004C7070(c); }   // K3 direct target (batch 6: adapter of this module)
