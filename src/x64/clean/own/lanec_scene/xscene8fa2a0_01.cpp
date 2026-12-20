// xscene8fa2a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8fa2a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8fa2a0 {
namespace {
// 8FA2A0
void STL_RefPtrVector_InsertN_8FA2A0(Object_1* self, u32, u32 arg2, u32 arg3, Ref<Object_2>* to) {
    auto* to2 = (*to).get();
    Ref<Object_2> local{};
    local.address = 0;
    if (to2) {
        local.address = addressOf(to2);
        hold(to2);
    }
    const u32 value_4 = self->field_4;
    const u32 value = value_4 != 0u ? u32(self->field_C - s32(value_4) >> 2) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_4D0490();
        const s32 value3 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const u32 value_8 = self->field_8;
            if (u32(s32(value_8 - arg2) >> 2) >= arg3) {
                const s32 value4 = arg3 * 4;
                const u32 value5 = s32(value_8) - value4;
                self->field_8 = exe::function_8FA0D0(self, value5, value_8, value_8);
                exe::function_8F99D0(arg2, value5, value_8);
                exe::STL_RefPtrRange_Fill(arg2, value4 + s32(arg2), &local);
            }
            else {
                const s32 value6 = arg3 * 4;
                exe::function_8FA0D0(self, arg2, value_8, value6 + s32(arg2));
                const u32 value_82 = self->field_8;
                exe::function_8F9EA0(self, value_82, s32(arg3) - (s32(value_82 - arg2) >> 2), &local);
                self->field_8 = s32(self->field_8) + value6;
                exe::STL_RefPtrRange_Fill(arg2, s32(self->field_8) - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const u32 result = exe::function_4B8FA0(bad_alloc_std);
            const u32 result2 = exe::function_8F9EA0(self, exe::function_8F9AC0(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
            exe::function_8F9AC0(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
            const u32 value_42 = self->field_4;
            const s32 value10 = value_42 != 0u ? s32(self->field_8 - value_42) >> 2 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_42 != 0u) {
                exe::TMPL_RefPtrRange_Release(value_42, self->field_8, self, arg3);
                exe::free(self->field_4);
            }
            self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 4;
            self->field_8 = s32(result) + value11 * 4;
            self->field_4 = result;
        }
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
}

// 8FA740
void STL_RefPtrVector_InsertN_8FA740(Object_4* self, u32, u32 arg2, u32 arg3, Ref<Object_5>* to) {
    auto* to2 = (*to).get();
    Ref<Object_5> local{};
    local.address = 0;
    if (to2) {
        local.address = addressOf(to2);
        hold(to2);
    }
    const u32 value_4 = self->field_4;
    const u32 value = value_4 != 0u ? u32(self->field_C - s32(value_4) >> 2) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_4D0500();
        const s32 value3 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const u32 value_8 = self->field_8;
            if (u32(s32(value_8 - arg2) >> 2) >= arg3) {
                const s32 value4 = arg3 * 4;
                const u32 value5 = s32(value_8) - value4;
                self->field_8 = exe::function_8FA560(self, value5, value_8, value_8);
                exe::function_8F9B30(arg2, value5, value_8);
                exe::STL_RefPtrRange_Fill_8F9360(arg2, value4 + s32(arg2), &local);
            }
            else {
                const s32 value6 = arg3 * 4;
                exe::function_8FA560(self, arg2, value_8, value6 + s32(arg2));
                const u32 value_82 = self->field_8;
                exe::function_8FA050(self, value_82, s32(arg3) - (s32(value_82 - arg2) >> 2), &local);
                self->field_8 = s32(self->field_8) + value6;
                exe::STL_RefPtrRange_Fill_8F9360(arg2, s32(self->field_8) - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const u32 result = exe::function_4B9000(bad_alloc_std);
            const u32 result2 = exe::function_8FA050(self, exe::function_8F9C20(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
            exe::function_8F9C20(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
            const u32 value_42 = self->field_4;
            const s32 value10 = value_42 != 0u ? s32(self->field_8 - value_42) >> 2 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_42 != 0u) {
                exe::TMPL_RefPtrRange_Release_4CE5C0(value_42, self->field_8, self, arg3);
                exe::free(self->field_4);
            }
            self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 4;
            self->field_8 = s32(result) + value11 * 4;
            self->field_4 = result;
        }
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
}

// 8FAA00
void STL_RefPtrVector_InsertN_8FAA00(Object_6* self, u32, u32 arg2, u32 arg3, Ref<Object_7>* to) {
    auto* to2 = (*to).get();
    Ref<Object_7> local{};
    local.address = 0;
    if (to2) {
        local.address = addressOf(to2);
        hold(to2);
    }
    const u32 value_4 = self->field_4;
    const u32 value = value_4 != 0u ? u32(self->field_C - s32(value_4) >> 2) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_4D0570();
        const s32 value3 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const u32 value_8 = self->field_8;
            if (u32(s32(value_8 - arg2) >> 2) >= arg3) {
                const s32 value4 = arg3 * 4;
                const u32 value5 = s32(value_8) - value4;
                self->field_8 = exe::function_8FA590(self, value5, value_8, value_8);
                exe::function_8F9A20(arg2, value5, value_8);
                exe::STL_RefPtrRange_Fill_8F93C0(arg2, value4 + s32(arg2), &local);
            }
            else {
                const s32 value6 = arg3 * 4;
                exe::function_8FA590(self, arg2, value_8, value6 + s32(arg2));
                const u32 value_82 = self->field_8;
                exe::function_8FA090(self, value_82, s32(arg3) - (s32(value_82 - arg2) >> 2), &local);
                self->field_8 = s32(self->field_8) + value6;
                exe::STL_RefPtrRange_Fill_8F93C0(arg2, s32(self->field_8) - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0u ? s32(self->field_8 - value_4) >> 2 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const u32 result = exe::function_4B9060(bad_alloc_std);
            const u32 result2 = exe::function_8FA090(self, exe::function_8F9C90(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
            exe::function_8F9C90(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
            const u32 value_42 = self->field_4;
            const s32 value10 = value_42 != 0u ? s32(self->field_8 - value_42) >> 2 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_42 != 0u) {
                exe::TMPL_RefPtrRange_Release_4CE600(value_42, self->field_8, self, arg3);
                exe::free(self->field_4);
            }
            self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 4;
            self->field_8 = s32(result) + value11 * 4;
            self->field_4 = result;
        }
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
}

// A4D4B2
s32 function_A4D4B2(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_5356), 0, {arg1, arg2, arg3, arg4});
}

// A4D4E8
s32 XSocketWSAGetLastError() {
    return call<s32>(imported(kImport_xlive_27), 0);
}

// A4D542
void XSocketHTONS(s32 value) {
    call(imported(kImport_xlive_40), 0, {value});
}

// A4D54E
s32 XSocketRecvFrom(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return call<s32>(imported(kImport_xlive_20), 0, {arg1, arg2, arg3, arg4, arg5, arg6});
}

// A4D55A
s32 XSocketSendTo(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return call<s32>(imported(kImport_xlive_24), 0, {arg1, arg2, arg3, arg4, arg5, arg6});
}

// AC3490
Object_8* function_AC3490(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_8>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// B6C480
Object_9* STL_NativeStringRange_Mismatch(Object_9* object, Object_10* object2, Object_10* object3, Object_11* object4) {
    for (; object2 != object3; ++object2) {
        const s32 value_0 = object2->field_0;
        const s32 value_02 = object4->field_0;
        if (value_0 != value_02) break;
        s32 stricmp{};
        if (value_0 == 0) {
            stricmp = value_02 != 0 ? -1 : 0;
        }
        else if (value_02 == 0) {
            stricmp = 1;
        }
        else {
            stricmp = exe::stricmp(object2->field_4, object4->field_4);
        }
        if (stricmp != 0) break;
        object4 = advance(object4, 8);
    }
    object->field_4.address = addressOf(object4);
    object->field_0.address = addressOf(object2);
    return object;
}

// B6C4E0
Object_13* function_B6C4E0(Object_12* self, Object_12* object, Object_13* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 12);
    }
    return object2;
}

// B6C5D0
Object_14* function_B6C5D0(Object_14* object, Object_14* object2, Object_15* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
    }
    return object;
}

// B6C7B0
bool STL_NativeStringRange_EqualChecked(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_16& local = argumentObject<Object_16>(3);
    const s32 count = s32(u32(arg2) - u32(arg1)) >> 3;
    if (arg3 == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = local.field_4;
    const u32 point = u32(value_4) + (u32(count) << 3);
    if (point > at<u32>(u32(arg3), 8) || point < at<u32>(u32(arg3), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* mismatch = exe::STL_NativeStringRange_Mismatch(&local, arg1, arg2, value_4);
    return *mismatch == arg2;
}

// B6C850
s32 function_B6C850(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_B6C600(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 12;
}

// B6C990
bool STL_NativeStringVector_Equal(Object_17* self, Object_18* right) {
    const s32 value_4 = self->field_4;
    const s32 value = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
    const s32 value_42 = right->field_4;
    const s32 value2 = value_42 != 0 ? right->field_8 - value_42 >> 3 : 0;
    if (value == value2) {
        if (u32(value_42) > u32(right->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value_8 = self->field_8;
        if (u32(self->field_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value_43 = self->field_4;
        if (u32(value_43) > u32(self->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (exe::STL_NativeStringRange_EqualChecked(value_43, value_8, right, value_42)) return true;
    }
    return false;
}

// BC9570
s32 function_BC9570(s32 value, u32* to, s32 arg1, s32 arg2, s32 arg3) {
    struct { Vtable_D65570 part; u8 rest[4]; } vtable_D65570_{};
    Vtable_D65570& vtable_D65570 = vtable_D65570_.part;
    vtable_D65570.field_0 = arg1;
    const u32 to2 = *to;
    vtable_D65570.field_4 = arg2;
    vtable_D65570.field_C = value;
    vtable_D65570.field_10 = to2;
    vtable_D65570.field_20 = 0;
    vtable_D65570.field_24 = 0;
    vtable_D65570.field_28 = 0;
    const s32 result = exe::function_BCCD40(&vtable_D65570, arg3, kText__1_2_1, 56);
    if (result != 0) return result;
    const s32 result2 = exe::function_BCB270(&vtable_D65570, result + 4);
    if (result2 == 1) {
        *to = vtable_D65570.field_14;
        const s32 result3 = exe::function_BCB690(&vtable_D65570);
        return result3;
    }
    exe::function_BCB690(&vtable_D65570);
    if (result2 == 0) return -5;
    return result2;
}

// BC9610
void function_BC9610(s32 value, u32* to, s32 arg1, s32 arg2) {
    exe::function_BC9570(value, to, arg1, arg2, -1);
}

// BCB1F0
void putShortMSB(u32 value, Object_20* object) {
    object->field_8->items_0[s32(object->field_14)] = value >> 8;
    ++object->field_14;
    object->field_8->items_0[s32(object->field_14)] = value;
    ++object->field_14;
}

// BCB220
Object_20* function_BCB220(Vtable_D65570* vtable_D65570) {
    auto* child_1C = vtable_D65570->field_1C.get();
    const u32 value_10 = vtable_D65570->field_10;
    const u32 value_14 = child_1C->field_14;
    const u32 value = value_14 > value_10 ? value_10 : value_14;
    if (value == 0u) return child_1C;
    std::memcpy(pointer<void>(vtable_D65570->field_C), child_1C->field_10.get(), value);
    auto* child_1C2 = vtable_D65570->field_1C.get();
    vtable_D65570->field_C += s32(value);
    child_1C2->field_10.address = addressOf(&child_1C2->field_10->items_0[s32(value)]);
    vtable_D65570->field_14 += value;
    vtable_D65570->field_10 -= value;
    auto* child_1C3 = vtable_D65570->field_1C.get();
    child_1C3->field_14 -= value;
    auto* child_1C4 = vtable_D65570->field_1C.get();
    if (child_1C4->field_14 == 0u) child_1C4->field_10.address = child_1C4->field_8.address;
    return child_1C3;
}

// BCB270
// to polish: block left with break, long
s32 function_BCB270(Vtable_D65570* self, s32 extra) {
    if (self) {
        auto* child_1C = self->field_1C.get();
        if (child_1C && u32(extra) <= 4u) {
            if (self->field_C != 0 && (self->field_0 != 0 || self->field_4 == 0)) {
                const s32 value_4 = child_1C->field_4;
                if (value_4 != 666 || extra == 4) {
                    if (self->field_10 == 0u) {
                        self->field_18 = kText_buffer_error;
                        return -5;
                    }
                    const s32 value_20 = child_1C->field_20;
                    child_1C->vtable_D65570_0.address = addressOf(self);
                    child_1C->field_20 = extra;
                    if (value_4 == 42) {
                        s32 result{};
                        if (child_1C->field_18 == 2) {
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 31;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 139;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 8;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 0;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 0;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 0;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 0;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 0;
                            ++child_1C->field_14;
                            const s32 value_7C = child_1C->field_7C;
                            const u32 value_14 = child_1C->field_14;
                            s32 value{};
                            if (value_7C == 9) {
                                value = 2;
                            }
                            else {
                                value = child_1C->field_80 < 2 && value_7C >= 2 ? 0 : 4;
                            }
                            child_1C->field_8->items_0[s32(value_14)] = value;
                            ++child_1C->field_14;
                            child_1C->field_8->items_0[s32(child_1C->field_14)] = 255;
                            ++child_1C->field_14;
                            child_1C->field_4 = 113;
                            result = exe::function_BCDDF0(0, 0, 0);
                        }
                        else {
                            u32 value2{};
                            s32 value3{};
                            do {
                                value2 = (child_1C->field_28 - 8) * 4096 + 2048;
                                if (child_1C->field_80 < 2) {
                                    const s32 value_7C2 = child_1C->field_7C;
                                    if (value_7C2 >= 2) {
                                        if (value_7C2 >= 6) {
                                            value3 = (value_7C2 != 6) + 2;
                                            break;
                                        }
                                        value3 = 1;
                                        break;
                                    }
                                }
                                value3 = 0;
                            } while (false);
                            u32 value4 = value2 | value3 * 64;
                            if (child_1C->field_64 != 0) value4 |= 0x20u;
                            const s32 value5 = highProductUnsigned(0x8421085u, value4);
                            child_1C->field_4 = 113;
                            exe::putShortMSB(((u32(s32(u32(s32(value4) - value5) >> 1) + value5) >> 4) + 1) * 31, child_1C);
                            if (child_1C->field_64 != 0) {
                                exe::putShortMSB(self->field_32, child_1C);
                                exe::putShortMSB(self->field_30, child_1C);
                            }
                            result = exe::adler32(0, 0, 0);
                        }
                        at<s32>(self, 48) = result;
                    }
                    if (child_1C->field_14 == 0u) {
                        if (self->field_4 == 0 && extra <= value_20 && extra != 4) {
                            self->field_18 = kText_buffer_error;
                            return -5;
                        }
                    }
                    else {
                        exe::function_BCB220(self);
                        if (self->field_10 == 0u) {
                            child_1C->field_20 = -1;
                            return 0;
                        }
                    }
                    s32 value_18{};
                    bool leave{};
                    s32 value_182{};
                    do {
                        const s32 value_42 = child_1C->field_4;
                        leave = false;
                        if (value_42 == 666) {
                            if (self->field_4 != 0) {
                                self->field_18 = kText_buffer_error;
                                return -5;
                            }
                        }
                        else if (self->field_4 != 0) break;
                        if (child_1C->field_6C == 0 && (extra == 0 || value_42 == 666)) {
                            if (extra != 4) return 0;
                            value_18 = child_1C->field_18;
                            if (value_18 <= 0) return 1;
                            if (value_18 != 2) {
                                exe::putShortMSB(self->field_32, child_1C);
                                exe::putShortMSB(self->field_30, child_1C);
                                exe::function_BCB220(self);
                                value_182 = child_1C->field_18;
                                if (value_182 > 0) child_1C->field_18 = -value_182;
                                return child_1C->field_14 == 0u;
                            }
                            leave = true;
                        }
                    } while (false);
                    if (!leave) {
                        const s32 result2 = callRegisters<s32>(u32(at<s32>(game::exe::var::rdata::rdata_D65570, child_1C->field_7C * 12)), child_1C, extra);
                        if (result2 == 2 || result2 == 3) child_1C->field_4 = 666;
                        if (result2 == 0 || result2 == 2) {
                            if (self->field_10 == 0u) child_1C->field_20 = -1;
                            return 0;
                        }
                        if (result2 == 1) {
                            if (extra == 1) {
                                exe::tr_align(child_1C);
                            }
                            else {
                                exe::function_BCF490(child_1C, 0, 0, 0);
                                if (extra == 3) {
                                    at<u16>(child_1C->field_3C, child_1C->field_44 * 2 + -2) = 0;
                                    std::memset(child_1C->field_3C.get(), 0, u32(child_1C->field_44 * 2 - 2));
                                }
                            }
                            exe::function_BCB220(self);
                            if (self->field_10 == 0u) {
                                child_1C->field_20 = -1;
                                return 0;
                            }
                            if (extra != 4) return 0;
                            value_18 = child_1C->field_18;
                            if (value_18 <= 0) return 1;
                            if (value_18 != 2) {
                                exe::putShortMSB(self->field_32, child_1C);
                                exe::putShortMSB(self->field_30, child_1C);
                                exe::function_BCB220(self);
                                value_182 = child_1C->field_18;
                                if (value_182 > 0) child_1C->field_18 = -value_182;
                                return child_1C->field_14 == 0u;
                            }
                        }
                        else {
                            if (extra != 4) return 0;
                            value_18 = child_1C->field_18;
                            if (value_18 <= 0) return 1;
                            if (value_18 != 2) {
                                exe::putShortMSB(self->field_32, child_1C);
                                exe::putShortMSB(self->field_30, child_1C);
                                exe::function_BCB220(self);
                                value_182 = child_1C->field_18;
                                if (value_182 > 0) child_1C->field_18 = -value_182;
                                return child_1C->field_14 == 0u;
                            }
                        }
                    }
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = part<u8>(self->field_30, 0);
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = part<u8>(self->field_30, 1);
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = part<u8>(self->field_32, 0);
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = part<u8>(self->field_32, 1);
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = self->field_8;
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = self->field_9;
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = self->field_A;
                    ++child_1C->field_14;
                    child_1C->field_8->items_0[s32(child_1C->field_14)] = self->field_B;
                    ++child_1C->field_14;
                    exe::function_BCB220(self);
                    value_182 = child_1C->field_18;
                    if (value_182 > 0) child_1C->field_18 = -value_182;
                    return child_1C->field_14 == 0u;
                }
            }
            self->field_18 = kText_stream_error;
        }
    }
    return -2;
}

// BCB690
s32 function_BCB690(Vtable_D65570* self) {
    if (self) {
        auto* child_1C = self->field_1C.get();
        if (child_1C) {
            const s32 value_4 = child_1C->field_4;
            if (value_4 == 42 || value_4 == 113 || value_4 == 666) {
                auto* child_8 = child_1C->field_8.get();
                if (child_8) callRegisters(u32(self->field_24), self->field_28, child_8);
                if (self->field_1C->field_3C) callRegisters(u32(self->field_24), self->field_28, self->field_1C->field_3C);          // zfree(opaque, head/prev/window): the block in edx
                if (self->field_1C->field_38 != 0) callRegisters(u32(self->field_24), self->field_28, self->field_1C->field_38);
                if (self->field_1C->field_30 != 0) callRegisters(u32(self->field_24), self->field_28, self->field_1C->field_30);
                callRegisters(u32(self->field_24), self->field_28, self->field_1C);
                self->field_1C.address = 0;
                return ((value_4 != 113) - 1) & 0xFFFFFFFDu;
            }
        }
    }
    return -2;
}

// BCB940
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BCB940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    eax = memory<u32>(esi + 0x24);
    ecx = memory<u32>(esi + 0x44);
    edx = memory<u32>(esi + 0x3C);
    word4 = edi;
    eax += eax;
    memory<u32>(esi + 0x34) = eax;
    edi = 0;
    memory<u16>(edx + ecx * 2 - 2) = u16(u16(edi));
    eax = memory<u32>(esi + 0x44);
    edx = memory<u32>(esi + 0x3C);
    ecx = eax + eax - 2;
    word8 = ecx;
    wordC = edi;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::memset, game::exe::fn::shared::fn_BCB940 + 0x28);  // _memset
    eax = memory<u32>(esi + 0x7C);
    eax = eax + eax * 2;
    eax += eax;
    ecx = memory<u16>(eax + eax + game::exe::var::rdata::rdata_D6556A);
    eax += eax;
    memory<u32>(esi + 0x78) = ecx;
    edx = memory<u16>(eax + game::exe::var::rdata::rdata_D65568);
    memory<u32>(esi + 0x84) = edx;
    ecx = memory<u16>(eax + game::exe::var::rdata::rdata_D6556C);
    memory<u32>(esi + 0x88) = ecx;
    edx = memory<u16>(eax + game::exe::var::rdata::rdata_D6556E);
    eax = 2;
    memory<u32>(esi + 0x64) = edi;
    memory<u32>(esi + 0x54) = edi;
    memory<u32>(esi + 0x6C) = edi;
    memory<u32>(esi + 0x60) = edi;
    memory<u32>(esi + 0x40) = edi;
    memory<u32>(esi + 0x74) = edx;
    memory<u32>(esi + 0x70) = eax;
    memory<u32>(esi + 0x58) = eax;
    edi = word4;
    c.esp = entry + 4; return;
}

// BCC720
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BCC720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edi = ecx;
    ebx = 0;
    if (edi == ebx) goto atBCC7A1;
    esi = memory<u32>(edi + 0x1C);
    if (esi == ebx) goto atBCC7A1;
    if (memory<u32>(edi + 0x20) == ebx) goto atBCC7A1;
    if (memory<u32>(edi + 0x24) == ebx) goto atBCC7A1;
    memory<u32>(edi + 0x14) = ebx;
    memory<u32>(edi + 8) = ebx;
    memory<u32>(edi + 0x18) = ebx;
    memory<u32>(edi + 0x2C) = 2;
    eax = memory<u32>(esi + 8);
    memory<u32>(esi + 0x10) = eax;
    eax = memory<u32>(esi + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x14) = ebx;
    if (!less) goto atBCC761;
    eax = 0 - eax;
    memory<u32>(esi + 0x18) = eax;
atBCC761:
    eax = memory<u32>(esi + 0x18);
    ecx = eax;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    ecx &= 0xFFFFFFB9u;
    ecx += 0x71u;
    memory<u32>(esi + 4) = ecx;
    edx = 0;
    ecx = 0;
    { const u32 left = eax, right = 2, result = u32(left - right); zero = result == 0; }
    word10 = ebx;
    if (!zero) goto atBCC784;
    enter(c, entry - 0x10, game::exe::fn::scene::fn_BCDDF0, game::exe::fn::shared::fn_BCC720 + 0x62);
    goto atBCC789;
atBCC784:
    enter(c, entry - 0x10, game::exe::fn::scene::adler32, game::exe::fn::shared::fn_BCC720 + 0x69);  // adler32
atBCC789:
    memory<u32>(edi + 0x30) = eax;
    ecx = esi;
    memory<u32>(esi + 0x20) = ebx;
    enter(c, entry - 0xC, game::exe::fn::shared::fn_BCF0D0, game::exe::fn::shared::fn_BCC720 + 0x76);
    enter(c, entry - 0xC, game::exe::fn::shared::fn_BCB940, game::exe::fn::shared::fn_BCC720 + 0x7B);
    edi = wordC;
    esi = word8;
    eax = 0;
    ebx = word4;
    c.esp = entry + 4; return;
atBCC7A1:
    edi = wordC;
    esi = word8;
    eax = u32(-2);
    ebx = word4;
    c.esp = entry + 4; return;
}

// BCCB20
s32 function_BCCB20(Vtable_D65570* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8* to, s32 arg6) {
    if (!to || *to != 49 || arg6 != 56) return -6;
    if (self) {
        self->field_18 = 0;
        if (self->field_20 == 0) {
            self->field_20 = kFunction_BCCDA0;
            self->field_28 = 0;
        }
        if (self->field_24 == 0) self->field_24 = kFunction_BCCDC0;
        if (extra == -1) extra = 6;
        s32 value{};
        if (arg2 >= 0) {
            if (arg2 <= 15) {
                value = 1;
            }
            else {
                arg2 -= 16;
                value = 2;
            }
        }
        else {
            arg2 = -arg2;
            value = 0;
        }
        if (u32(arg3 - 1) <= 8u && arg1 == 8 && u32(arg2 - 8) <= 7u && u32(extra) <= 9u && u32(arg4) <= 3u) {
            if (arg2 == 8) arg2 = 9;
            auto* result = callRegisters<Object_20*>(u32(self->field_20), self->field_28, 1, {5816});
            if (!result) return -4;
            self->field_1C.address = addressOf(result);
            result->field_18 = value;
            const s32 value2 = 1u << s32(arg2 & 0x1Fu);
            result->field_28 = arg2;
            result->field_2C = value2 - 1;
            const u32 value3 = arg3 + 7;
            const s32 value4 = 1u << s32(value3 & 0x1Fu);
            result->field_48 = value3;
            result->vtable_D65570_0.address = addressOf(self);
            result->field_44 = value4;
            result->field_4C = value4 - 1;
            result->field_50 = highProductUnsigned(0xAAAAAAABu, value3 + 2) >> 1;
            result->field_24 = value2;
            result->field_30 = callRegisters<s32>(u32(self->field_20), self->field_28, value2, {2});
            result->field_38 = callRegisters<s32>(u32(self->field_20), self->field_28, result->field_24, {2});
            result->field_3C.address = addressOf(callRegisters<Object_22*>(u32(self->field_20), self->field_28, result->field_44, {2}));
            result->field_1694 = 1u << s32((arg3 + 6) & 0x1Fu);
            auto* result2 = callRegisters<Object_21*>(u32(self->field_20), self->field_28, result->field_1694, {4});      // zalloc(opaque, lit_bufsize, 4): items in edx (lane C 16.12: was 0 -> malloc(0), the deflate overlay overran the heap)
            const u32 value_1694 = result->field_1694;
            result->field_8.address = addressOf(result2);
            result->field_C = value_1694 * 4;
            if (result->field_30 == 0 || result->field_38 == 0 || !result->field_3C || !result2) {
                result->field_4 = 666;
                self->field_18 = kText_insufficient_memory;
                exe::function_BCB690(self);
                return -4;
            }
            result->field_169C.address = addressOf(result2 + s32(value_1694 >> 1));
            result->field_7C = extra;
            result->field_1690.address = addressOf(advance(result2, s32(value_1694) * 2 + s32(value_1694)));
            result->field_80 = arg4;
            result->field_1D = 8;
            return exe::function_BCC720(self);
        }
    }
    return -2;
}

// BCCD40
s32 function_BCCD40(Vtable_D65570* self, s32 extra, u8* to, s32 arg2) {
    return exe::function_BCCB20(self, extra, 8, 15, 8, 0, to, arg2);
}

// ---- functions whose arguments come in registers
void enter_BCB1F0(Cpu& c) { enterPrivate(c, 0, [&] { return putShortMSB(incoming<u32>(c.ecx), incoming<Object_20*>(c.eax)); }); }
void enter_BCB220(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCB220(incoming<Vtable_D65570*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_RefPtrVector_InsertN_008FA2A0), "lanec_scene", "STL_RefPtrVector_InsertN_8FA2A0", GAME_MEMBER(STL_RefPtrVector_InsertN_8FA2A0)},
    {EXE_ROW(fn::other::STL_RefPtrVector_InsertN_008FA740), "lanec_scene", "STL_RefPtrVector_InsertN_8FA740", GAME_MEMBER(STL_RefPtrVector_InsertN_8FA740)},
    {EXE_ROW(fn::other::STL_RefPtrVector_InsertN_008FAA00), "lanec_scene", "STL_RefPtrVector_InsertN_8FAA00", GAME_MEMBER(STL_RefPtrVector_InsertN_8FAA00)},
    {EXE_ROW(fn::shared::fn_A4D4B2), "lanec_scene", "function_A4D4B2", GAME_STDCALL(function_A4D4B2)},
    {EXE_ROW(fn::other::XSocketWSAGetLastError), "lanec_scene", "XSocketWSAGetLastError", GAME_STDCALL(XSocketWSAGetLastError)},
    {EXE_ROW(fn::other::XSocketHTONS), "lanec_scene", "XSocketHTONS", GAME_STDCALL(XSocketHTONS)},
    {EXE_ROW(fn::other::XSocketRecvFrom), "lanec_scene", "XSocketRecvFrom", GAME_STDCALL(XSocketRecvFrom)},
    {EXE_ROW(fn::other::XSocketSendTo), "lanec_scene", "XSocketSendTo", GAME_STDCALL(XSocketSendTo)},
    {EXE_ROW(fn::script::fn_AC3490), "lanec_scene", "function_AC3490", GAME_STDCALL(function_AC3490)},
    {EXE_ROW(fn::other::STL_NativeStringRange_Mismatch_00b6c480), "lanec_scene", "STL_NativeStringRange_Mismatch", GAME_CDECL(STL_NativeStringRange_Mismatch)},
    {EXE_ROW(fn::script::fn_B6C4E0), "lanec_scene", "function_B6C4E0", GAME_REGISTERS(function_B6C4E0)},
    {EXE_ROW(fn::script::fn_B6C5D0), "lanec_scene", "function_B6C5D0", GAME_CDECL(function_B6C5D0)},
    {EXE_ROW(fn::other::STL_NativeStringRange_EqualChecked_00b6c7b0), "lanec_scene", "STL_NativeStringRange_EqualChecked", GAME_CDECL(STL_NativeStringRange_EqualChecked)},
    {EXE_ROW(fn::script::fn_B6C850), "lanec_scene", "function_B6C850", GAME_MEMBER(function_B6C850)},
    {EXE_ROW(fn::other::STL_NativeStringVector_Equal_00b6c990), "lanec_scene", "STL_NativeStringVector_Equal", GAME_REGISTERS(STL_NativeStringVector_Equal)},
    {EXE_ROW(fn::script::fn_BC9570), "lanec_scene", "function_BC9570", GAME_REGISTERS(function_BC9570)},
    {EXE_ROW(fn::mission::pack), "lanec_scene", "function_BC9610", GAME_REGISTERS(function_BC9610)},
    {s32(game::exe::fn::other::putShortMSB), "lanec_scene", "putShortMSB", enter_BCB1F0},
    {s32(game::exe::fn::script::fn_BCB220), "lanec_scene", "function_BCB220", enter_BCB220},
    {EXE_ROW(fn::script::fn_BCB270), "lanec_scene", "function_BCB270", GAME_REGISTERS(function_BCB270)},
    {EXE_ROW(fn::script::fn_BCB690), "lanec_scene", "function_BCB690", GAME_MEMBER(function_BCB690)},
    {s32(game::exe::fn::shared::fn_BCB940), "lanec_scene", "sub_BCB940", enter_BCB940},
    {s32(game::exe::fn::shared::fn_BCC720), "lanec_scene", "sub_BCC720", enter_BCC720},
    {EXE_ROW(fn::script::fn_BCCB20), "lanec_scene", "function_BCCB20", GAME_REGISTERS(function_BCCB20)},
    {EXE_ROW(fn::script::fn_BCCD40), "lanec_scene", "function_BCCD40", GAME_REGISTERS(function_BCCD40)},
};
extern "C" const x32::Fn k3a_008FA2A0 = GAME_MEMBER(STL_RefPtrVector_InsertN_8FA2A0); extern "C" void k3_008FA2A0(x32::Cpu& c) { k3a_008FA2A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FA740 = GAME_MEMBER(STL_RefPtrVector_InsertN_8FA740); extern "C" void k3_008FA740(x32::Cpu& c) { k3a_008FA740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FAA00 = GAME_MEMBER(STL_RefPtrVector_InsertN_8FAA00); extern "C" void k3_008FAA00(x32::Cpu& c) { k3a_008FAA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC3490 = GAME_STDCALL(function_AC3490); extern "C" void k3_00AC3490(x32::Cpu& c) { k3a_00AC3490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C480 = GAME_CDECL(STL_NativeStringRange_Mismatch); extern "C" void k3_00B6C480(x32::Cpu& c) { k3a_00B6C480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C5D0 = GAME_CDECL(function_B6C5D0); extern "C" void k3_00B6C5D0(x32::Cpu& c) { k3a_00B6C5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C7B0 = GAME_CDECL(STL_NativeStringRange_EqualChecked); extern "C" void k3_00B6C7B0(x32::Cpu& c) { k3a_00B6C7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C850 = GAME_MEMBER(function_B6C850); extern "C" void k3_00B6C850(x32::Cpu& c) { k3a_00B6C850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C990 = GAME_REGISTERS(STL_NativeStringVector_Equal); extern "C" void k3_00B6C990(x32::Cpu& c) { k3a_00B6C990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC9570 = GAME_REGISTERS(function_BC9570); extern "C" void k3_00BC9570(x32::Cpu& c) { k3a_00BC9570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC9610 = GAME_REGISTERS(function_BC9610); extern "C" void k3_00BC9610(x32::Cpu& c) { k3a_00BC9610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCB270 = GAME_REGISTERS(function_BCB270); extern "C" void k3_00BCB270(x32::Cpu& c) { k3a_00BCB270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCB690 = GAME_MEMBER(function_BCB690); extern "C" void k3_00BCB690(x32::Cpu& c) { k3a_00BCB690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCCB20 = GAME_REGISTERS(function_BCCB20); extern "C" void k3_00BCCB20(x32::Cpu& c) { k3a_00BCCB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCCD40 = GAME_REGISTERS(function_BCCD40); extern "C" void k3_00BCCD40(x32::Cpu& c) { k3a_00BCCD40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BCC720 = &::game::xscene8fa2a0::enter_BCC720; extern "C" void k3_00BCC720(x32::Cpu& c) { k3a_00BCC720(c); }   // K3 direct target (batch 6: adapter of this module)
