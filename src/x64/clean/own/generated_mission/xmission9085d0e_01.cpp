// xmission9085d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission9085d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission9085d0e {
namespace {
// 9085D0
// to polish: 14 places without a name, long
void function_9085D0(Object_1* self, Object_2* object, Object_2* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 2;
    auto* object3 = advance(object, (value - (value >> 31) >> 1) * 4);
    exe::function_907EB0(object, object3, advance(object2, -4));
    auto* object4 = as<Object_2>(&object3->field_4);
    for (; object < object3; object3 = advance(object3, -4)) {
        const float x = at<float>(object3, -4);
        const float x_0 = object3->field_0;
        if (x_0 > x || x > x_0) break;
    }
    bool leave = false;
    const s32 value2 = s32(addressOf(object2) - addressOf(object4)) + 3;
    if (value2 + s32((value2 >> 31) & 3) >> 2 >= 4) {
        const float x_02 = object3->field_0;
        bool leave2 = false;
        for (;;) {
            const float x_03 = object4->field_0;
            if (x_02 > x_03 || x_03 > x_02) {
                leave = true;
                break;
            }
            const float x_4 = object4->field_4;
            if (x_02 > x_4 || x_4 > x_02) {
                object4 = advance(object4, 4);
                leave = true;
                break;
            }
            const float x_8 = object4->field_8;
            if (x_02 > x_8 || x_8 > x_02) {
                object4 = advance(object4, 8);
                leave = true;
                break;
            }
            const float x_C = object4->field_C;
            if (x_02 > x_C || x_C > x_02) break;
            object4 = advance(object4, 16);
            if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -12)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave2 && !leave) {
            object4 = advance(object4, 12);
            leave = true;
        }
    }
    if (!leave && object4 < object2) {
        const float x_04 = object3->field_0;
        do {
            const float x_05 = object4->field_0;
            if (x_04 > x_05 || x_05 > x_04) break;
            object4 = advance(object4, 4);
        } while (object4 < object2);
    }
    auto* object5 = object4;
    auto* object6 = object3;
    float x_42{};
    float x2{};
    float x_06{};
    float x_07{};
    float x_08{};
    float x_09{};
    float x_010{};
    float x_011{};
    float x_C2{};
    float x_012{};
    float x_013{};
    float x_014{};
    float x_82{};
    float x_015{};
    float x_016{};
    float x_017{};
    float x3{};
    float x_018{};
    for (;;) {
        bool leave3 = false;
        const s32 value3 = s32(addressOf(object2) - addressOf(object4)) + 3;
        if (value3 + s32((value3 >> 31) & 3) >> 2 >= 4) {
            bool leave4 = false;
            for (;;) {
                x_010 = object4->field_0;
                x_011 = object3->field_0;
                if (!(x_010 > x_011)) {
                    if (x_011 > x_010) {
                        leave3 = true;
                        break;
                    }
                    x_013 = object5->field_0;
                    object5->field_0 = x_010;
                    object5 = advance(object5, 4);
                    object4->field_0 = x_013;
                }
                x_42 = object4->field_4;
                x_08 = object3->field_0;
                if (!(x_42 > x_08)) {
                    if (x_08 > x_42) {
                        object4 = advance(object4, 4);
                        leave3 = true;
                        break;
                    }
                    x_09 = object5->field_0;
                    object5->field_0 = x_42;
                    object5 = advance(object5, 4);
                    object4->field_4 = x_09;
                }
                x_82 = object4->field_8;
                x_016 = object3->field_0;
                if (!(x_82 > x_016)) {
                    if (x_016 > x_82) {
                        object4 = advance(object4, 8);
                        leave3 = true;
                        break;
                    }
                    x_07 = object5->field_0;
                    object5->field_0 = x_82;
                    object5 = advance(object5, 4);
                    object4->field_8 = x_07;
                }
                x_C2 = object4->field_C;
                x_012 = object3->field_0;
                if (!(x_C2 > x_012)) {
                    if (x_012 > x_C2) break;
                    x_017 = object5->field_0;
                    object5->field_0 = x_C2;
                    object5 = advance(object5, 4);
                    object4->field_C = x_017;
                }
                object4 = advance(object4, 16);
                if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -12)))) {
                    leave4 = true;
                    break;
                }
            }
            if (!leave3 && !leave4) {
                object4 = advance(object4, 12);
                leave3 = true;
            }
        }
        if (!leave3 && object4 < object2) {
            do {
                x_014 = object4->field_0;
                x_015 = object3->field_0;
                if (!(x_014 > x_015)) {
                    if (x_015 > x_014) break;
                    x_06 = object5->field_0;
                    object5->field_0 = x_014;
                    object5 = advance(object5, 4);
                    object4->field_0 = x_06;
                }
                object4 = advance(object4, 4);
            } while (object4 < object2);
        }
        bool yes = object6 != object;
        if (object6 > object) {
            do {
                x3 = at<float>(object6, -4);
                x_018 = object3->field_0;
                if (!(x_018 > x3)) {
                    if (x3 > x_018) break;
                    x2 = at<float>(object3, -4);
                    object3 = advance(object3, -4);
                    object3->field_0 = at<float>(object6, -4);
                    at<float>(object6, -4) = x2;
                }
                object6 = advance(object6, -4);
            } while (object < object6);
            yes = object6 != object;
        }
        if (yes) {
            object6 = advance(object6, -4);
            if (object4 == object2) {
                object3 = advance(object3, -4);
                if (object6 != object3) {
                    const float x_019 = object6->field_0;
                    object6->field_0 = object3->field_0;
                    object3->field_0 = x_019;
                }
                const float x_020 = object3->field_0;
                auto* object7 = advance(object5, -4);
                object3->field_0 = at<float>(object5, -4);
                object7->field_0 = x_020;
                object5 = object7;
            }
            else {
                const float x_021 = object4->field_0;
                object4->field_0 = object6->field_0;
                object6->field_0 = x_021;
                object4 = advance(object4, 4);
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object3);
                self->field_4.address = addressOf(object5);
                return;
            }
            if (object5 != object4) {
                const float x_022 = object3->field_0;
                object3->field_0 = object5->field_0;
                object5->field_0 = x_022;
            }
            const float x_023 = object3->field_0;
            object3->field_0 = object4->field_0;
            object5 = advance(object5, 4);
            object3 = advance(object3, 4);
            auto* object8 = as<Object_2>(&object4->field_4);
            object4->field_0 = x_023;
            object4 = object8;
        }
    }
}

// 90C090
Object_4* function_90C090(Object_3* self, Object_4* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_3D == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_3D == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_5 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_5 local2{};
    Object_5* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 90C100
Object_8* function_90C100(Object_7* self, Object_8* object, s32 arg2) {
    const s32 result = exe::function_582460(self, arg2);
    Object_9 local{};
    local.field_4 = result;
    checked::checkIterator(addressOf(self) != 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_9 local2{};
    Object_9* object2{};
    if (result != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, result + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 90C430
// to polish: 3 places without a name
s32 function_90C430(Object_2* self, Object_2* object) {
    s32 value = s32(addressOf(object) - addressOf(self));
    const s32 value2 = value >> 2;
    if (value2 <= 1) return value2;
    for (;;) {
        const s32 value3 = at<s32>(self, value + -4);
        at<float>(self, value + -4) = self->field_0;
        exe::function_907750(self, 0, value - 4 >> 2, value3);
        value -= 4;
        const s32 value4 = value >> 2;
        if (value4 <= 1) return value4;
    }
}

// 90D220
void function_90D220(Object_2* self, Object_2* last, s32 ideal) {
    s32 value = s32(addressOf(last) - addressOf(self)) >> 2;
    Object_1 local{};
    if (value <= 32) {
        if (value <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (ideal <= 0) {
                leave = true;
                break;
            }
            exe::function_9085D0(&local, self, last);
            auto* child_4 = local.field_4.get();
            const s32 value2 = ideal - (ideal >> 31) >> 1;
            auto* child_0 = local.field_0.get();
            ideal = value2 + (value2 - (value2 >> 31) >> 1);
            if (s32(s32(addressOf(child_0) - addressOf(self)) & 0xFFFFFFFCu) >= s32(s32(addressOf(last) - addressOf(child_4)) & 0xFFFFFFFCu)) {
                exe::function_90D220(child_4, last, ideal);
                last = local.field_0.get();
            }
            else {
                exe::function_90D220(self, child_0, ideal);
                self = child_4;
            }
            value = s32(addressOf(last) - addressOf(self)) >> 2;
        } while (value > 32);
        if (!leave) {
            if (value <= 1) return;
        }
        else {
            if (value > 32) {
                if (s32(s32(addressOf(last) - addressOf(self)) & 0xFFFFFFFCu) > 4) exe::function_907F40(self, last, 0, 0);
                exe::function_90C430(self, last);
                return;
            }
            if (value <= 1) return;
        }
    }
    exe::function_907F80(self, last, 0);
}

// 90D9D0
Object_11* function_90D9D0(Length_error_std* self, Object_11* out, u16* entry) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value = part<u8>(child_42->field_14, 1);
    struct { Object_12 part; u8 rest[7]; } local_{};
    Object_12& local = local_.part;
    local.field_0 = 1;
    if (value == 0) {
        const s32 entry2 = *entry;
        for (;;) {
            const bool yes = u16(entry2) < child_42->field_C;
            local.field_0 = yes;
            auto* object = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (part<u8>(object->field_14, 1) != 0) break;
            child_42 = object;
        }
    }
    else {
        child_42 = child_4;
    }
    auto* result = exe::function_90D590(self, &local, at<s32>(&local, 0), child_42, entry);
    const s32 value_4 = result->field_4;
    out->field_0 = result->field_0;
    out->field_4 = value_4;
    out->field_8 = 1;
    return out;
}

// 90E290
Object_15* function_90E290(Object_15* self, Object_16* object) {
    const s32 value_4 = object->field_4;
    const u32 value = value_4 != 0 ? u32(object->field_8 - value_4 >> 2) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x3FFFFFFFu) exe::function_41FCF0();
    const s32 allocate2 = exe::STL_FloatVector_Allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 4);
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value_43 = self->field_4;
    const s32 value2 = value_8 - value_42 >> 2;
    const s32 value3 = value2 * 4;
    const s32 value4 = value3 + value_43;
    if (value2 != 0) exe::memmove_s(value_43, value3, value_42, value3);
    self->field_8 = value4;
    return self;
}

// 90E330
// to polish: block left with break, long
Object_18* function_90E330(Out_of_range_std* self, Object_18* object, Length_error_std* length_error_std, Object_13* object2) {
    Object_21& local = argumentObject<Object_21>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_21 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_13* child_43{};
    Object_13* child_8{};
    do {
        exe::function_907240(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_21 == 0) {
            if (child_4->field_8->field_21 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_20 = child_42->field_20;
                    child_42->field_20 = child_4->field_20;
                    child_4->field_20 = u8(value_20);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_13* result{};
            if (child_8->field_21 == 0) {
                result = exe::function_9058F0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_21 == 0) {
                child_48->field_8.address = addressOf(exe::function_905DB0(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_20 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_20 = 1;
        }
        else {
            bool leave = false;
            Object_13* child_02{};
            while (child_8->field_20 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_907410(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_0->field_20 != 1 || child_02->field_8->field_20 != 1) {
                            if (child_02->field_8->field_20 == 1) {
                                child_02->field_0->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_905920(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_8->field_20 = 1;
                            exe::function_907410(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_905920(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_8->field_20 != 1 || child_02->field_0->field_20 != 1) {
                            if (child_02->field_0->field_20 == 1) {
                                child_02->field_8->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_907410(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_0->field_20 = 1;
                            exe::function_905920(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_20 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_20 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_20 = 1;
        }
    }
    const s32 value_14 = child_4->field_14;
    if (value_14 != 0) exe::free(value_14);
    child_4->field_14 = 0;
    child_4->field_18 = 0;
    child_4->field_1C = 0;
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->length_error_std_0.address = local.length_error_std_0.address;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 90F4A0
Object_24* function_90F4A0(s32 arg1, s32 arg2, s32 arg3, Object_23* object, s32 arg5) {
    auto* allocate2 = as<Object_24>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_90E290(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// 910210
Object_25* function_910210(Length_error_std* self, Object_25* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_21 == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u16(to2) < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_21 != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_21 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_26* result{};
    Object_13* child_43{};
    Object_13* child_44{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_90FF50(self, &local, value, child_42, to);
            child_44 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_44);
            object->field_8 = 1;
            return object;
        }
        exe::function_905EB0(&local);
        child_43 = local.field_4.get();
    }
    if (child_43->field_C >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_90FF50(self, &local, value, child_42, to);
    child_44 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_44);
    object->field_8 = 1;
    return object;
}

// 9105F0
// to polish: 6 places without a name, long
void ObjectiveListsMessage_Apply(ObjectiveListsMessage* self) {
    Object_28 local{};
    local.field_4.length = 0;
    local.field_4.characters.address = 0;
    u32 value_18 = self->field_18;
    switch (s32(value_18)) {
    case 0: {
        exe::NativeString_AssignCString(&local.field_4, &self->field_1C);
        exe::STL_CheckedNativeStringVector_Append(game::exe::var::mission::objectiveLists, &local.field_4);
        break;
    }
    case 1: {
        exe::NativeString_AssignCString(&local.field_4, &self->field_1C);
        exe::STL_CheckedNativeStringVector_Append(game::exe::var::data::data_E196DC, &local.field_4);
        break;
    }
    case 2: {
        exe::NativeString_AssignCString(&local.field_4, &self->field_1C);
        exe::STL_CheckedNativeStringVector_Append(game::exe::var::data::data_E196EC, &local.field_4);
        break;
    }
    case 3: {
        exe::NativeString_AssignCString(&local.field_4, &self->field_1C);
        exe::STL_CheckedNativeStringVector_Append(game::exe::var::data::data_E19768, &local.field_4);
        break;
    }
    case 4: {
        exe::NativeString_AssignCString(&local.field_4, &self->field_1C);
        exe::STL_CheckedNativeStringVector_Append(game::exe::var::data::data_E19778, &local.field_4);
        break;
    }
    case 5: {
        exe::NativeString_AssignCString(&local.field_4, &self->field_1C);
        exe::STL_CheckedNativeStringVector_Append(game::exe::var::data::data_E19788, &local.field_4);
        break;
    }
    case 6: {
        const s32 value = self->field_11C - 1;
        self->field_11C = value;
        s32 value2{};
        if (value < 0) {
            value2 = 0;
        }
        else {
            value2 = 0;
            s32 value3{};
            do {
                const u32 value4 = (value_18 & 0xFFFFFF00u) | at<u8>(&self->field_1C, value2);
                ++value2;
                const s32 value5 = u8(value4) == 0 ? s32(value4 & 0xFFFFFF00u) : s32((value4 & 0xFFFFFF00u) | 1);
                value_18 = exe::function_49F2D0(game::exe::var::data::data_E196FC, value5);
                value3 = self->field_11C - 1;
                self->field_11C = value3;
            } while (value3 >= 0);
        }
        const s32 value6 = self->field_120 - 1;
        self->field_120 = value6;
        s32 value7{};
        if (value6 < 0) {
            value7 = value2;
        }
        else {
            for (;;) {
                value7 = value2 + 1;
                s32 value8{};
                if (at<u8>(&self->field_1C, value2) == 0) {
                    value8 = value_18 & 0xFFFFFF00u;
                }
                else {
                    value8 = (value_18 & 0xFFFFFF00u) | 1;
                }
                value_18 = exe::function_49F2D0(game::exe::var::data::data_E19710, value8);
                const s32 value9 = self->field_120 - 1;
                self->field_120 = value9;
                if (value9 < 0) break;
                value2 = value7;
            }
        }
        const s32 value10 = self->field_124 - 1;
        self->field_124 = value10;
        s32 value11{};
        if (value10 < 0) {
            value11 = value7;
        }
        else {
            for (;;) {
                value11 = value7 + 1;
                s32 value12{};
                if (at<u8>(&self->field_1C, value7) == 0) {
                    value12 = value_18 & 0xFFFFFF00u;
                }
                else {
                    value12 = (value_18 & 0xFFFFFF00u) | 1;
                }
                value_18 = exe::function_49F2D0(game::exe::var::data::data_E19724, value12);
                const s32 value13 = self->field_124 - 1;
                self->field_124 = value13;
                if (value13 < 0) break;
                value7 = value11;
            }
        }
        const s32 value14 = self->field_128 - 1;
        self->field_128 = value14;
        if (value14 >= 0) {
            s32 value15{};
            do {
                local.field_0 = s8(at<u8>(&self->field_1C, value11));
                ++value11;
                exe::function_6257D0(game::exe::var::data::data_E19738, &local);
                value15 = self->field_128 - 1;
                self->field_128 = value15;
            } while (value15 >= 0);
        }
        const s32 value16 = self->field_12C - 1;
        self->field_12C = value16;
        if (value16 >= 0) {
            s32 value17{};
            do {
                local.field_0 = s8(at<u8>(&self->field_1C, value11));
                ++value11;
                exe::function_6257D0(game::exe::var::data::data_E19748, &local);
                value17 = self->field_12C - 1;
                self->field_12C = value17;
            } while (value17 >= 0);
        }
        const s32 value18 = self->field_130 - 1;
        self->field_130 = value18;
        if (value18 >= 0) {
            auto* object = as<Object_30>(advance(self, value11 + 28));
            s32 value19{};
            do {
                local.field_0 = s8(object->field_0);
                object = advance(object, 1);
                exe::function_6257D0(game::exe::var::data::data_E19758, &local);
                value19 = self->field_130 - 1;
                self->field_130 = value19;
            } while (value19 >= 0);
        }
        break;
    }
    case 7: {
        const s32 value_134 = self->field_134;
        if (u8(value_134) == 0) {
            exe::STL_CheckedNativeStringVector_Clear(game::exe::var::mission::objectiveLists);
            exe::STL_CheckedNativeStringVector_Clear(game::exe::var::data::data_E196DC);
            exe::STL_CheckedNativeStringVector_Clear(game::exe::var::data::data_E196EC);
            exe::STL_BitVector_Clear(game::exe::var::data::data_E196FC);
            exe::STL_BitVector_Clear(game::exe::var::data::data_E19710);
            exe::STL_BitVector_Clear(game::exe::var::data::data_E19724);
            exe::function_622F50(game::exe::var::data::data_E19738);
            exe::function_622F50(game::exe::var::data::data_E19748);
            exe::function_622F50(game::exe::var::data::data_E19758);
        }
        else if (u8(value_134) == 1) exe::LuaOptionTables_ApplyDefaultStrings();
        break;
    }
    }
    local.field_4.destroy();
}

// 910920
Object_21* function_910920(Length_error_std* self, Object_21* object, Length_error_std* length_error_std, Object_13* object2, u16* to) {
    Object_21& local2 = argumentObject<Object_21>(2);
    if (self->field_8 == 0) {
        exe::function_90FF50(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_25 local{};
    u16* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (*child_8 < child_4->field_C) {
            exe::function_90FF50(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            auto* child_82 = self->field_4->field_8.get();
            if (child_82->field_C < *child_8) {
                exe::function_90FF50(self, object, 0, child_82, child_8);
                return object;
            }
        }
        else {
            const u32 child_83 = *child_8;
            const u32 value_C = child_4->field_C;
            bool yes = value_C >= u16(child_83);
            if (value_C > u16(child_83)) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_905EB0(&local2);
                const u32 child_84 = *child_8;
                auto* child_43 = local2.field_4.get();
                if (child_43->field_C < u16(child_84)) {
                    if (child_43->field_8->field_21 == 0) {
                        exe::function_90FF50(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_90FF50(self, object, 0, child_43, child_8);
                    return object;
                }
                yes = child_4->field_C >= u16(child_84);
            }
            if (!yes) {
                local.field_4.address = self->field_4.address;
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.length_error_std_0.address = addressOf(self);
                exe::function_907240(&local2);
                const bool result = exe::function_905510(&local2, &local);
                auto* child_44 = local2.field_4.get();
                if (result || *child_8 < child_44->field_C) {
                    if (child_4->field_8->field_21 == 0) {
                        exe::function_90FF50(self, object, 1, child_44, child_8);
                        return object;
                    }
                    exe::function_90FF50(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_910210(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_9085D0), "auto_mission", "function_9085D0", GAME_REGISTERS(function_9085D0)},
    {EXE_ROW(fn::mission::function_90C090), "auto_mission", "function_90C090", GAME_MEMBER(function_90C090)},
    {EXE_ROW(fn::mission::function_90C100), "auto_mission", "function_90C100", GAME_MEMBER(function_90C100)},
    {EXE_ROW(fn::mission::fn_90C430), "auto_mission", "function_90C430", GAME_REGISTERS(function_90C430)},
    {EXE_ROW(fn::mission::fn_90D220), "auto_mission", "function_90D220", GAME_REGISTERS(function_90D220)},
    {EXE_ROW(fn::mission::function_90D9D0), "auto_mission", "function_90D9D0", GAME_MEMBER(function_90D9D0)},
    {EXE_ROW(fn::mission::fn_90E290), "auto_mission", "function_90E290", GAME_MEMBER(function_90E290)},
    {EXE_ROW(fn::mission::function_90E330), "auto_mission", "function_90E330", GAME_MEMBER(function_90E330)},
    {EXE_ROW(fn::mission::function_90F4A0), "auto_mission", "function_90F4A0", GAME_STDCALL(function_90F4A0)},
    {EXE_ROW(fn::mission::fn_910210), "auto_mission", "function_910210", GAME_MEMBER(function_910210)},
    {EXE_ROW(fn::script::BSP_ObjectiveListsMessage_Apply), "auto_mission", "ObjectiveListsMessage_Apply", GAME_MEMBER(ObjectiveListsMessage_Apply)},
    {EXE_ROW(fn::mission::fn_910920), "auto_mission", "function_910920", GAME_MEMBER(function_910920)},
};
extern "C" const x32::Fn k3a_009105F0 = GAME_MEMBER(ObjectiveListsMessage_Apply); extern "C" void k3_009105F0(x32::Cpu& c) { k3a_009105F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009085D0 = GAME_REGISTERS(function_9085D0); extern "C" void k3_009085D0(x32::Cpu& c) { k3a_009085D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090C430 = GAME_REGISTERS(function_90C430); extern "C" void k3_0090C430(x32::Cpu& c) { k3a_0090C430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090D220 = GAME_REGISTERS(function_90D220); extern "C" void k3_0090D220(x32::Cpu& c) { k3a_0090D220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090E290 = GAME_MEMBER(function_90E290); extern "C" void k3_0090E290(x32::Cpu& c) { k3a_0090E290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00910210 = GAME_MEMBER(function_910210); extern "C" void k3_00910210(x32::Cpu& c) { k3a_00910210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00910920 = GAME_MEMBER(function_910920); extern "C" void k3_00910920(x32::Cpu& c) { k3a_00910920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
