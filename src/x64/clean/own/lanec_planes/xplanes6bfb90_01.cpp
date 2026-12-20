// xplanes6bfb90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes6bfb90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes6bfb90 {
namespace {
// 6BFB90
void STL_List_Clear(Object_1* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 6C0240
s32 function_6C0240(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// 6C02F0
void STL_UninitFillN20_6C02F0(Object_3* self, s32 i, Object_4* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
        }
        self = advance(self, 20);
    }
}

// 6C03F0
void STL_UninitFillN20_6C03F0(Object_5* self, s32 i, Object_6* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
        }
        self = advance(self, 20);
    }
}

// 6C06A0
Object_8* STL_RemoveCopy20(Object_7* self, Object_7* object, Object_8* object2, s32 arg2, u32) {
    for (; self != object; ++self) {
        if (self->field_0 != arg2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
            object2 = advance(object2, 20);
        }
    }
    return object2;
}

// 6C06E0
AirOpsBlock* function_6C06E0(AirOpsBlock* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free_BF6989(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6C4C40
s32 function_6C4C40(Object_10* self, s32 arg1, u32 arg2, Object_11* object) {
    exe::STL_UninitFillN20(arg1, arg2, object, self, object, addressOf(self) & 0xFFFFFF00u);
    return arg1 + s32(arg2 * 20);
}

// 6C4D00
s32 function_6C4D00(Object_12* self, s32 arg1, u32 arg2, Object_13* object) {
    exe::function_6C03B0(arg1, arg2, object, self, object, addressOf(self) & 0xFFFFFF00u);
    return arg1 + s32(arg2 * 12);
}

// 6C4D40
s32 function_6C4D40(Object_14* self, s32 arg1, u32 arg2, Object_15* object) {
    exe::STL_UninitFillN20_6C03F0(arg1, arg2, object, self, object, addressOf(self) & 0xFFFFFF00u);
    return arg1 + s32(arg2 * 20);
}

// 6C6BB0
Object_17* function_6C6BB0(Object_16* self, Object_17* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_6BE920(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 6C6C10
Object_19* function_6C6C10(Object_18* self, Object_19* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_6C0240(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 6C6F90
Object_20* STL_ListIter_RemoveCopy(Object_20* self, s32* to, u32, Object_21* child_02, u32, Object_21* object, s32 arg5, Object_22* object2, u32) {
    for (;;) {
        if (child_02 == object) {
            self->field_0 = arg5;
            self->field_4.address = addressOf(object2);
            return self;
        }
        if (child_02->field_8 != *to) {
            checked::checkIteratorNode(arg5, addressOf(object2));
            auto* child_03 = object2->field_0.get();
            checked::checkIteratorNode(arg5, addressOf(object2));
            object2->field_8 = child_02->field_8;
            object2 = child_03;
        }
        child_02 = child_02->field_0.get();
    }
}

// 6C71E0
AirOpsCallbackList8888* function_6C71E0(AirOpsCallbackList8888* self, u32 arg1) {
    exe::STL_List_Clear(&self->field_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6C9500
void STL_Vector_InsertN_6C9500(Object_10* self, u32, s32 arg2, u32 arg3, Object_26* object) {
    const s32 value_4 = object->field_4;
    Object_11 local{};
    local.field_0 = object->field_0;
    const s32 value_8 = object->field_8;
    local.field_4 = value_4;
    const s32 value_C = object->field_C;
    const s32 value_10 = object->field_10;
    local.field_8 = value_8;
    const s32 value_42 = self->field_4;
    local.field_C = value_C;
    local.field_10 = value_10;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_42) / 20;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_42 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_42) / 20;
        value3 = value4;
    }
    if (u32(s32(maxItems(20)) - value3) < arg3) exe::function_6C8A70();
    s32 value5{};
    if (value_42 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_42) / 20;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value7 = (value_82 - arg2) / 20;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 20;
            const s32 value9 = value_82 - value8;
            self->field_8 = exe::function_6C6D80(self, value9, value_82, value_82);
            exe::STL_CopyBackward_Thunk(arg2, value9, value_82);
            exe::STL_Fill20(arg2, value8 + arg2, &local);
            return;
        }
        const s32 value10 = arg3 * 20;
        exe::function_6C6D80(self, arg2, value_82, value10 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value11 = (value_83 - arg2) / 20;
        exe::function_6C4C40(self, value_83, s32(arg3) - value11, &local);
        self->field_8 += value10;
        exe::STL_Fill20(arg2, self->field_8 - value10, &local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_42 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_42) / 20;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_6BA790(self) + s32(arg3));
    }
    const s32 result = exe::function_6BB7F0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_6C4C40(self, exe::function_6BEC70(self->field_4, arg2, result, self, result, value15), arg3, &local);
    exe::function_6BEC70(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value16{};
    if (value_43 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_43) / 20;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    self->field_8 = result + value18 * 20;
    self->field_4 = result;
}

// 6C97B0
s32 STL_Vector_InsertN_6C97B0(Object_12* self, u32, s32 arg2, u32 arg3, Object_28* object) {
    const s32 value_4 = object->field_4;
    s32 value_8 = object->field_8;
    Object_13 local{};
    local.field_0 = object->field_0;
    const s32 value_42 = self->field_4;
    local.field_4 = value_4;
    local.field_8 = value_8;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_42;
        value_8 = value2 * 0x2aaaaaab;
        const u32 value3 = value2 / 12;
        value = value3;
    }
    if (arg3 == 0u) return value_8;
    s32 value4{};
    if (value_42 == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - value_42) / 12;
        value4 = value5;
    }
    if (u32(s32(maxItems(12)) - value4) < arg3) exe::function_6C8AE0();
    s32 value6{};
    if (value_42 == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - value_42) / 12;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value8 = (value_82 - arg2) / 12;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 12;
            const s32 value10 = value_82 - value9;
            self->field_8 = exe::function_6C6DB0(self, value10, value_82, value_82);
            exe::function_6C1790(arg2, value10, value_82);
            const s32 result = exe::function_6C0210(arg2, value9 + arg2, &local);
            return result;
        }
        const s32 value11 = arg3 * 12;
        exe::function_6C6DB0(self, arg2, value_82, value11 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value12 = (value_83 - arg2) / 12;
        exe::function_6C4D00(self, value_83, s32(arg3) - value12, &local);
        self->field_8 += value11;
        return exe::function_6C0210(arg2, self->field_8 - value11, &local);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(12)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (value_42 == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->field_8 - value_42) / 12;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_6BA830(self) + s32(arg3));
    }
    const s32 result2 = exe::function_6BB850(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 result3 = exe::function_6C4D00(self, exe::function_6BECB0(self->field_4, arg2, result2, self, result2, value16), arg3, &local);
    exe::function_6BECB0(arg2, self->field_8, result3, self, result2, value16 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value17{};
    if (value_43 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->field_8 - value_43) / 12;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result2 + s32(addressOf(bad_alloc_std)) * 12;
    self->field_8 = result2 + value19 * 12;
    self->field_4 = result2;
    return result2;
}

// 6C9A50
s32 STL_Vector_InsertN_6C9A50(Object_14* self, u32, s32 arg2, u32 arg3, Object_29* object) {
    const s32 value_4 = object->field_4;
    Object_15 local{};
    local.field_0 = object->field_0;
    const s32 value_8 = object->field_8;
    local.field_4 = value_4;
    const s32 value_C = object->field_C;
    s32 value_10 = object->field_10;
    local.field_8 = value_8;
    const s32 value_42 = self->field_4;
    local.field_C = value_C;
    local.field_10 = value_10;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_42;
        value_10 = value2 * 0x66666667;
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 == 0u) return value_10;
    s32 value4{};
    if (value_42 == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - value_42) / 20;
        value4 = value5;
    }
    if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_6C8B50();
    s32 value6{};
    if (value_42 == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - value_42) / 20;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value8 = (value_82 - arg2) / 20;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 20;
            const s32 value10 = value_82 - value9;
            self->field_8 = exe::function_6C6DE0(self, value10, value_82, value_82);
            exe::function_6C17D0(arg2, value10, value_82);
            const s32 fill20 = exe::STL_Fill20_6BBCA0(arg2, value9 + arg2, &local);
            return fill20;
        }
        const s32 value11 = arg3 * 20;
        exe::function_6C6DE0(self, arg2, value_82, value11 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value12 = (value_83 - arg2) / 20;
        exe::function_6C4D40(self, value_83, s32(arg3) - value12, &local);
        self->field_8 += value11;
        return exe::STL_Fill20_6BBCA0(arg2, self->field_8 - value11, &local);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (value_42 == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->field_8 - value_42) / 20;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_6BA890(self) + s32(arg3));
    }
    const s32 result = exe::function_6BB8B0(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_6C4D40(self, exe::function_6BECF0(self->field_4, arg2, result, self, result, value16), arg3, &local);
    exe::function_6BECF0(arg2, self->field_8, result2, self, result, value16 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value17{};
    if (value_43 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->field_8 - value_43) / 20;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    self->field_8 = result + value19 * 20;
    self->field_4 = result;
    return result;
}

// 6CA5B0
s32 AirOpsBlock_VSlot14_Returns4() {
    return 4;
}

// 6CD550
// to polish: block left with break
bool AirOps_SlotStateFromSquadronCommand(AirOps* self, s32 arg1, s32 arg2) {
    auto* result = callVirtual<Object_31*>(self->field_7C.get(), 69);
    s32 result2{};
    if (!result) {
        result2 = 0;
    }
    else {
        result2 = callVirtual<s32>(result, 6);
    }
    s32 value{};
    do {
        if (arg2 == 0) {
            Object_32* object = pointer<Object_32>(arg1 * 88 + self->field_4C);
            const s32 value_2C = object->field_2C;
            if ((value_2C == 1 || value_2C == 5) && object->field_8 > 0 || value_2C == 4) {
                value = 3;
                break;
            }
        }
        else {
            if (arg2 != 1) {
                value = 0;
                break;
            }
            Object_33* object2 = pointer<Object_33>(arg1 * 88 + self->field_4C);
            const s32 value_2C2 = object2->field_2C;
            if ((value_2C2 == 1 || value_2C2 == 5) && object2->field_8 > 0 || value_2C2 == 4) {
                value = 1;
                break;
            }
        }
        value = 2;
    } while (false);
    Object_34* object3 = pointer<Object_34>(arg1 * 88 + self->field_4C);
    if (object3->field_4 == 0 || (value == 3 && result2 == 0)) return false;
    const s32 value_2C3 = object3->field_2C;
    if (value_2C3 == 5) return true;
    if (value_2C3 != 1) {
        if (value_2C3 == 2) {
            if (value == value_2C3) return true;
            const bool yes = ((object3->field_4C == 0) != (result2 == 0) ? -1 : 0) == -1;
            return yes;
        }
        if (value_2C3 == 3) {
            auto* airOps_28 = object3->airOps_28.get();
            if (value != 2) {
                if (!exe::AirOps_SquadronTargetWithinRange(airOps_28)) {
                    if (value != 1) return false;
                    return value == value;
                }
                if (value != 3) return false;
            }
            return true;
        }
        if (value_2C3 != 4) return false;
    }
    return value != 2;
}

// 6CE290
MotherShipSite* observer_scalar_delete(MotherShipSite* self, u32 arg1) {
    self->field_0 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6CE470
MotherShipSite* function_6CE470(MotherShipSite* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free_BF6989(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6CEBE0
void AirOpsSite_PlatformTickNoop(u32) {

}

// 6CEBF0
bool function_6CEBF0(u32) {
    return false;
}

// 6CEC00
bool function_6CEC00(u32) {
    return false;
}

// 6CEC10
void AirOpsSite_VSlot50_Noop(u32, u32, u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_List_Clear_006bfb90), "lanec_planes", "STL_List_Clear", GAME_MEMBER(STL_List_Clear)},
    {EXE_ROW(fn::planes::fn_6C0240), "lanec_planes", "function_6C0240", GAME_CDECL(function_6C0240)},
    {EXE_ROW(fn::app::STL_UninitFillN20_006c02f0), "lanec_planes", "STL_UninitFillN20_6C02F0", GAME_REGISTERS(STL_UninitFillN20_6C02F0)},
    {EXE_ROW(fn::app::STL_UninitFillN20_006c03f0), "lanec_planes", "STL_UninitFillN20_6C03F0", GAME_REGISTERS(STL_UninitFillN20_6C03F0)},
    {EXE_ROW(fn::planes::STL_RemoveCopy20), "lanec_planes", "STL_RemoveCopy20", GAME_REGISTERS(STL_RemoveCopy20)},
    {EXE_ROW(fn::planes::function_6C06E0), "lanec_planes", "function_6C06E0", GAME_MEMBER(function_6C06E0)},
    {EXE_ROW(fn::planes::fn_6C4C40), "lanec_planes", "function_6C4C40", GAME_MEMBER(function_6C4C40)},
    {EXE_ROW(fn::planes::fn_6C4D00), "lanec_planes", "function_6C4D00", GAME_MEMBER(function_6C4D00)},
    {EXE_ROW(fn::planes::fn_6C4D40), "lanec_planes", "function_6C4D40", GAME_MEMBER(function_6C4D40)},
    {EXE_ROW(fn::planes::fn_6C6BB0), "lanec_planes", "function_6C6BB0", GAME_MEMBER(function_6C6BB0)},
    {EXE_ROW(fn::planes::fn_6C6C10), "lanec_planes", "function_6C6C10", GAME_MEMBER(function_6C6C10)},
    {EXE_ROW(fn::other::STL_ListIter_RemoveCopy_006c6f90), "lanec_planes", "STL_ListIter_RemoveCopy", GAME_REGISTERS(STL_ListIter_RemoveCopy)},
    {EXE_ROW(fn::planes::function_6C71E0), "lanec_planes", "function_6C71E0", GAME_MEMBER(function_6C71E0)},
    {EXE_ROW(fn::planes::STL_Vector_InsertN_6C9500), "lanec_planes", "STL_Vector_InsertN_6C9500", GAME_MEMBER(STL_Vector_InsertN_6C9500)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_006c97b0), "lanec_planes", "STL_Vector_InsertN_6C97B0", GAME_MEMBER(STL_Vector_InsertN_6C97B0)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_006c9a50), "lanec_planes", "STL_Vector_InsertN_6C9A50", GAME_MEMBER(STL_Vector_InsertN_6C9A50)},
    {EXE_ROW(fn::planes::AirOpsBlock_VSlot14_Returns4), "lanec_planes", "AirOpsBlock_VSlot14_Returns4", GAME_STDCALL(AirOpsBlock_VSlot14_Returns4)},
    {EXE_ROW(fn::planes::AirOps_SlotStateFromSquadronCommand), "lanec_planes", "AirOps_SlotStateFromSquadronCommand", GAME_MEMBER(AirOps_SlotStateFromSquadronCommand)},
    {EXE_ROW(fn::planes::observer_scalar_delete), "lanec_planes", "observer_scalar_delete", GAME_MEMBER(observer_scalar_delete)},
    {EXE_ROW(fn::planes::function_6CE470), "lanec_planes", "function_6CE470", GAME_MEMBER(function_6CE470)},
    {EXE_ROW(fn::planes::AirOpsSite_PlatformTickNoop), "lanec_planes", "AirOpsSite_PlatformTickNoop", GAME_STDCALL(AirOpsSite_PlatformTickNoop)},
    {EXE_ROW(fn::planes::function_6CEBF0), "lanec_planes", "function_6CEBF0", GAME_STDCALL(function_6CEBF0)},
    {EXE_ROW(fn::planes::function_6CEC00), "lanec_planes", "function_6CEC00", GAME_STDCALL(function_6CEC00)},
    {EXE_ROW(fn::planes::AirOpsSite_VSlot50_Noop), "lanec_planes", "AirOpsSite_VSlot50_Noop", GAME_STDCALL(AirOpsSite_VSlot50_Noop)},
};
extern "C" const x32::Fn k3a_006BFB90 = GAME_MEMBER(STL_List_Clear); extern "C" void k3_006BFB90(x32::Cpu& c) { k3a_006BFB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C0240 = GAME_CDECL(function_6C0240); extern "C" void k3_006C0240(x32::Cpu& c) { k3a_006C0240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C02F0 = GAME_REGISTERS(STL_UninitFillN20_6C02F0); extern "C" void k3_006C02F0(x32::Cpu& c) { k3a_006C02F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C03F0 = GAME_REGISTERS(STL_UninitFillN20_6C03F0); extern "C" void k3_006C03F0(x32::Cpu& c) { k3a_006C03F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C4C40 = GAME_MEMBER(function_6C4C40); extern "C" void k3_006C4C40(x32::Cpu& c) { k3a_006C4C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C4D00 = GAME_MEMBER(function_6C4D00); extern "C" void k3_006C4D00(x32::Cpu& c) { k3a_006C4D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C4D40 = GAME_MEMBER(function_6C4D40); extern "C" void k3_006C4D40(x32::Cpu& c) { k3a_006C4D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C6BB0 = GAME_MEMBER(function_6C6BB0); extern "C" void k3_006C6BB0(x32::Cpu& c) { k3a_006C6BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C6C10 = GAME_MEMBER(function_6C6C10); extern "C" void k3_006C6C10(x32::Cpu& c) { k3a_006C6C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C6F90 = GAME_REGISTERS(STL_ListIter_RemoveCopy); extern "C" void k3_006C6F90(x32::Cpu& c) { k3a_006C6F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C97B0 = GAME_MEMBER(STL_Vector_InsertN_6C97B0); extern "C" void k3_006C97B0(x32::Cpu& c) { k3a_006C97B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C9A50 = GAME_MEMBER(STL_Vector_InsertN_6C9A50); extern "C" void k3_006C9A50(x32::Cpu& c) { k3a_006C9A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
