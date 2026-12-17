// xsound472ff0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound472ff0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound472ff0 {
namespace {
// 472FF0
BulletVisualClass* BulletVisualClass_ConstructFromBulletClass(BulletVisualClass* self, Object_16* object) {
    exe::NamedClassBase_Construct(self);
    self->field_0 = kTable_BulletVisualClass;
    self->field_28.address = addressOf(object);
    s32 value_14 = object->field_14;
    if (value_14 == 0) value_14 = game::exe::var::data::data_E18694;
    auto* string = &self->field_4;
    s32 value{};
    if (value_14 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(value_14))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value_14), u32(string->length));
    return self;
}

// 5B77F0
void function_5B77F0(Object_1* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 664940
s32 STL_TagDispatch(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy_LegacySboString(arg1, arg2, arg3);
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    return arg3 + value2 * 28;
}

// 669CF0
Object_18* STL_Vector_Assign(Object_18* self, Object_18* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value = object->field_8 - value_4;
            const u32 value2 = value / 28;
            const u32 value3 = value2;
            if (value3 != 0u) {
                const s32 value_42 = self->field_4;
                u32 value4{};
                if (value_42 == 0) {
                    value4 = 0u;
                }
                else {
                    const s32 value5 = self->field_8 - value_42;
                    const u32 value6 = value5 / 28;
                    value4 = value6;
                }
                if (value3 <= value4) {
                    const s32 tagDispatch = exe::STL_TagDispatch(object->field_4, object->field_8, value_42);
                    exe::STL_StringRange_Destroy_1C(tagDispatch, self->field_8, self, addressOf(object) & 0xFFFFFF00u);
                    s32 value_43 = object->field_4;
                    if (value_43 != 0) {
                        const s32 value7 = object->field_8 - value_43;
                        const s32 value8 = value7 / 28;
                        value_43 = value8;
                    }
                    self->field_8 = self->field_4 + value_43 * 28;
                    return self;
                }
                u32 value9{};
                if (value_42 == 0) {
                    value9 = 0u;
                }
                else {
                    const s32 value10 = self->field_C - value_42;
                    const u32 value11 = value10 / 28;
                    value9 = value11;
                }
                if (value3 <= value9) {
                    const s32 result = exe::function_541250(self);
                    const s32 value_44 = object->field_4;
                    const s32 value12 = value_44 + result * 28;
                    exe::function_665CC0(value_44, value12, value_42);
                    self->field_8 = exe::function_665CF0(self, value12, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::function_4D1CE0(self, value_42, self->field_8);
                    exe::free(self->field_4);
                }
                if (exe::STL_Vector_Buy(self, exe::function_541250(object))) {
                    self->field_8 = exe::function_665CF0(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_669490(self);
    }
    return self;
}

// 6F7B60
void function_6F7B60() {

}

// 71BE80
void WeaponDirector_SetFireStance(WeaponDirector* self, u32 arg1) {
    const s32 result = callVirtual<s32>(self, 9 /* StanceAllowsFire */, {arg1});
    const s32 result2 = callVirtual<s32>(self, 10 /* StanceAllowsMove */, {arg1});
    callVirtual(self, 16 /* SendSubKind0Message */, {(arg1 & 0xFFFFFF00u) | u8(result)});
    callVirtual(self, 17 /* SendSubKind1Message */, {(addressOf(self) & 0xFFFFFF00u) | u8(result2)});
}

// 7499B0
s32 function_7499B0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 76u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 76)));
}

// 74A760
// to polish: 19 places without a name
void STL_Fill4C(Object_6* object, Object_6* object2, Object_7* object3) {
    auto* object4 = as<Object_8>(advance(object, 12));
    while (object != object2) {
        object->field_0 = object3->field_0;
        at<float>(object4, -8) = object3->field_4;
        object = advance(object, 76);
        object4 = advance(object4, 76);
        at<float>(object4, -80) = object3->field_8;
        at<float>(object4, -76) = object3->field_C;
        at<float>(object4, -72) = object3->field_10;
        at<float>(object4, -68) = object3->field_14;
        at<float>(object4, -64) = object3->field_18;
        at<float>(object4, -60) = object3->field_1C;
        at<float>(object4, -56) = object3->field_20;
        at<float>(object4, -52) = object3->field_24;
        at<float>(object4, -48) = object3->field_28;
        at<float>(object4, -44) = object3->field_2C;
        at<float>(object4, -40) = object3->field_30;
        at<float>(object4, -36) = object3->field_34;
        at<float>(object4, -32) = object3->field_38;
        at<float>(object4, -28) = object3->field_3C;
        at<float>(object4, -24) = object3->field_40;
        at<float>(object4, -20) = object3->field_44;
        at<float>(object4, -16) = object3->field_48;
    }
}

// 74B780
void STL_Vector_InsertN_74B780(Object_9* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    u32 local[20]{};
    std::memcpy(local, pointer<void>(arg4), 76u);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 76;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_4 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_4) / 76;
        value3 = value4;
    }
    if (u32(s32(maxItems(76)) - value3) < arg3) exe::function_74B6C0();
    s32 value5{};
    if (value_4 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_4) / 76;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value7 = (value_8 - arg2) / 76;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 76;
            const s32 value9 = value_8 - value8;
            self->field_8 = exe::function_74AF20(self, value9, value_8, value_8);
            exe::function_74AD30(arg2, value9, value_8);
            exe::STL_Fill4C(arg2, value8 + arg2, local);
            return;
        }
        const s32 value10 = arg3 * 76;
        exe::function_74AF20(self, arg2, value_8, value10 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value11 = (value_82 - arg2) / 76;
        exe::function_74ACF0(self, value_82, s32(arg3) - value11, local);
        self->field_8 += value10;
        exe::STL_Fill4C(arg2, self->field_8 - value10, local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(76)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_4 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_4) / 76;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_749830(self) + s32(arg3));
    }
    const s32 result = exe::function_7499B0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_74ACF0(self, exe::function_74A160(self->field_4, arg2, result, self, result, value15), arg3, local);
    exe::function_74A160(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    s32 value16{};
    if (value_42 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_42) / 76;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 76 + result;
    self->field_8 = value18 * 76 + result;
    self->field_4 = result;
}

// 843080
s32 function_843080(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 8430E0
s32 function_8430E0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 76u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 76)));
}

// 844040
Object_20* STL_UninitializedCopyShipyardHangars(Shipyard* self, Shipyard* shipyard, Object_20* object, u32, u32, u32) {
    for (; self != shipyard; self = advance(self, 16)) {
        if (object) {
            object->field_0 = kTable_Shipyard;
            object->field_4 = self->field_4;
            object->field_8 = self->field_8;
            object->field_C = self->field_C;
        }
        object = advance(object, 16);
    }
    return object;
}

// 8444A0
// to polish: 2 places without a name
void STL_FillShipyardHangars(s32 arg1, s32 arg2, Object_21* object) {
    for (Object_22* object2 = pointer<Object_22>(arg1 + 8); addressOf(advance(object2, -8)) != u32(arg2); object2 += 2) {
        at<s32>(object2, -4) = object->field_4;
        object2->field_0 = object->field_8;
        object2->field_4 = object->field_C;
    }
}

// 845A00
void STL_DestroyRangeShipyardStock(Object_23* object, Object_23* object2) {
    for (; object != object2; object += 8) callVirtual(object, 0, {0});
}

// 845A30
void STL_DestroyRangeShipyardHangars(Object_24* object, Object_24* object2) {
    for (; object != object2; object += 4) callVirtual(object, 0, {0});
}

// 845A60
void STL_DestroyRangeShipyardSlots(Object_25* object, Object_25* object2) {
    for (; object != object2; object += 19) callVirtual(object, 0, {0});
}

// 847570
ShipyardSlot* STL_UninitializedCopyShipyardSlots(s32 value, s32 extra, ShipyardSlot* shipyardSlot, u32, u32, u32) {
    for (;;) {
        if (value == extra) return shipyardSlot;
        if (shipyardSlot) exe::ShipyardSlot_CopyConstruct(shipyardSlot, value);
        shipyardSlot = advance(shipyardSlot, 76);
        value += 76;
    }
}

// 847720
void STL_Vector_InsertN_847720(Shipyard* self, u32, s32 arg2, u32 arg3, Object_28* object) {
    const s32 value_8 = object->field_8;
    const s32 value_4 = object->field_4;
    const s32 value_C = object->field_C;
    Object_29 local{};
    local.shipyard_14.address = addressOf(self);
    local.field_0 = kTable_Shipyard;
    local.field_4 = value_4;
    local.field_8 = value_8;
    local.field_C = value_C;
    const s32 value_42 = self->field_4;
    const u32 value = value_42 != 0 ? u32(self->field_C - value_42 >> 4) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_42 == 0 ? 0 : self->field_8 - value_42 >> 4;
    if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_847130();
    const s32 value3 = value_42 != 0 ? self->field_8 - value_42 >> 4 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        local.field_10 = value_82;
        if (u32(value_82 - arg2 >> 4) >= arg3) {
            const s32 value4 = arg3 * 16;
            const s32 value5 = value_82 - value4;
            self->field_8 = exe::function_846940(self, value5, value_82, value_82);
            exe::function_844980(arg2, value5, local.field_10);
            exe::STL_FillShipyardHangars(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 16;
        exe::function_846940(self, arg2, value_82, value6 + arg2);
        const s32 value_83 = self->field_8;
        exe::function_8459C0(self, value_83, s32(arg3) - (value_83 - arg2 >> 4), &local);
        self->field_8 += value6;
        exe::STL_FillShipyardHangars(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_42 != 0 ? self->field_8 - value_42 >> 4 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_42 != 0 ? self->field_8 - value_42 >> 4 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_843080(bad_alloc_std);
    const s32 value_43 = self->field_4;
    part<u8>(local.field_10, 0) = 0;
    const s32 result2 = exe::function_8459C0(self, exe::STL_UninitializedCopyShipyardHangars(value_43, arg2, result, self, result, local.field_10), arg3, &local);
    const s32 value_84 = self->field_8;
    part<u8>(local.field_10, 0) = 0;
    exe::STL_UninitializedCopyShipyardHangars(arg2, value_84, result2, self, result2, local.field_10);
    const s32 value_44 = self->field_4;
    const s32 value10 = value_44 != 0 ? self->field_8 - value_44 >> 4 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_44 != 0) {
        exe::STL_DestroyRangeShipyardHangars(value_44, self->field_8);
        exe::free(self->field_4);
    }
    self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
    self->field_8 = value11 * 16 + result;
    self->field_4 = result;
}

// 847A50
void STL_UninitializedFillNShipyardSlots(ShipyardSlot* self, s32 extra, s32 arg1, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) exe::ShipyardSlot_CopyConstruct(self, arg1);
        --extra;
        self = advance(self, 76);
    }
}

// 847B50
// to polish: 8 places without a name
void STL_FillShipyardSlots(s32 i, s32 arg2, Object_30* object) {
    Object_31* object2 = pointer<Object_31>(i + 72);
    for (; i != arg2; i += 76) {
        at<s32>(object2, -68) = object->field_4;
        at<s32>(object2, -64) = object->field_8;
        at<s32>(object2, -60) = object->field_C;
        exe::LegacySboString_AssignSubstring(advance(object2, -56), &object->field_10, 0, -1);
        at<s32>(object2, -28) = object->field_2C;
        at<s32>(object2, -24) = object->field_30;
        auto* observer_48 = object->observer_48.get();
        auto* observer_0 = object2->observer_0.get();
        if (observer_0 != observer_48) {
            if (observer_0) exe::Observer_UnregisterPair(observer_0, advance(object2, -20));
            object2->observer_0.address = addressOf(observer_48);
            if (observer_48) exe::Observer_RegisterPair(observer_48, advance(object2, -20));
        }
        object2 = advance(object2, 76);
    }
}

// 848A10
void STL_Vector_InsertN_848A10(Object_33* self, u32, u32 arg2, u32 arg3, s32 arg4) {
    struct { ShipyardSlot part; u8 rest[4]; } shipyardSlot_{};
    ShipyardSlot& shipyardSlot = shipyardSlot_.part;
    shipyardSlot.field_50.address = addressOf(self);
    exe::ShipyardSlot_CopyConstruct(&shipyardSlot, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 76;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 76;
            value3 = value4;
        }
        if (u32(s32(maxItems(76)) - value3) < arg3) exe::function_8471A0();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 76;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - s32(arg2)) / 76;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 76;
                const u32 value9 = value_8 - value8;
                self->field_8 = exe::function_8485C0(self, value9, value_8, value_8);
                exe::function_848290(arg2, value9, value_8);
                exe::STL_FillShipyardSlots(arg2, value8 + s32(arg2), &shipyardSlot);
            }
            else {
                const s32 value10 = arg3 * 76;
                exe::function_8485C0(self, arg2, value_8, value10 + s32(arg2));
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - s32(arg2)) / 76;
                exe::function_8481E0(self, value_82, s32(arg3) - value11, &shipyardSlot);
                self->field_8 += value10;
                exe::STL_FillShipyardSlots(arg2, self->field_8 - value10, &shipyardSlot);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(76)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 76;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_6534C0(self) + s32(arg3));
            }
            const s32 result = exe::function_8430E0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            shipyardSlot.field_4C.field_0 = 0;
            shipyardSlot.field_54 = result;
            const s32 result2 = exe::function_8481E0(self, exe::STL_UninitializedCopyShipyardSlots(value_42, arg2, result, self, arg3, at<s32>(&shipyardSlot.field_4C, 0)), arg3, &shipyardSlot);
            exe::STL_UninitializedCopyShipyardSlots(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 76;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::STL_DestroyRangeShipyardSlots(value_43, self->field_8);
                exe::free(self->field_4);
            }
            const s32 value_54 = shipyardSlot.field_54;
            self->field_C = s32(addressOf(bad_alloc_std)) * 76 + value_54;
            self->field_8 = value17 * 76 + value_54;
            self->field_4 = value_54;
        }
    }
    exe::UnitSlotEntry_Destroy(&shipyardSlot);
}

// A4D446
s32 function_A4D446(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5365), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D44C
s32 function_A4D44C(s32 user) {
    return call<s32>(imported(kImport_xlive_5215), 0, {user});
}

// B228B0
// to polish: 6 places without a name
void RendererRecords16_Reserve(RendererRecords16* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 16);
    Object_11* object = pointer<Object_11>(new_ + 8);
    const s32 value = -8 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 16) != pointer<Object_11>(0x8)) {
            auto* object2 = as<Object_12>(advance(object, i * 16 + value + self->field_0));
            at<float>(object, i * 16 + -8) = object2->field_0;
            at<float>(object, i * 16 + -4) = object2->field_4;
            at<float>(object, i * 16) = object2->field_8;
            at<s32>(object, i * 16 + 4) = object2->field_C;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BulletVisualClass_ConstructFromBulletClass), "lanec_sound", "BulletVisualClass_ConstructFromBulletClass", GAME_MEMBER(BulletVisualClass_ConstructFromBulletClass)},
    {EXE_ROW(fn::sound::fn_5B77F0), "lanec_sound", "function_5B77F0", GAME_MEMBER(function_5B77F0)},
    {EXE_ROW(fn::other::STL_TagDispatch_00664940), "lanec_sound", "STL_TagDispatch", GAME_CDECL(STL_TagDispatch)},
    {EXE_ROW(fn::other::STL_Vector_Assign_00669CF0), "lanec_sound", "STL_Vector_Assign", GAME_MEMBER(STL_Vector_Assign)},
    {EXE_ROW(fn::scene::fn_6F7B60), "lanec_sound", "function_6F7B60", GAME_STDCALL(function_6F7B60)},
    {EXE_ROW(fn::planes::setFireStance), "lanec_sound", "WeaponDirector_SetFireStance", GAME_MEMBER(WeaponDirector_SetFireStance)},
    {EXE_ROW(fn::ships::fn_7499B0), "lanec_sound", "function_7499B0", GAME_MEMBER(function_7499B0)},
    {EXE_ROW(fn::other::STL_Fill4C_0074a760), "lanec_sound", "STL_Fill4C", GAME_CDECL(STL_Fill4C)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0074b780), "lanec_sound", "STL_Vector_InsertN_74B780", GAME_MEMBER(STL_Vector_InsertN_74B780)},
    {EXE_ROW(fn::ships::fn_843080), "lanec_sound", "function_843080", GAME_MEMBER(function_843080)},
    {EXE_ROW(fn::ships::fn_8430E0), "lanec_sound", "function_8430E0", GAME_MEMBER(function_8430E0)},
    {EXE_ROW(fn::ships::STL_UninitializedCopyShipyardHangars_00844040), "lanec_sound", "STL_UninitializedCopyShipyardHangars", GAME_REGISTERS(STL_UninitializedCopyShipyardHangars)},
    {EXE_ROW(fn::ships::STL_FillShipyardHangars_008444A0), "lanec_sound", "STL_FillShipyardHangars", GAME_CDECL(STL_FillShipyardHangars)},
    {EXE_ROW(fn::ships::STL_DestroyRangeShipyardStock_00845A00), "lanec_sound", "STL_DestroyRangeShipyardStock", GAME_STDCALL(STL_DestroyRangeShipyardStock)},
    {EXE_ROW(fn::ships::STL_DestroyRangeShipyardHangars_00845A30), "lanec_sound", "STL_DestroyRangeShipyardHangars", GAME_STDCALL(STL_DestroyRangeShipyardHangars)},
    {EXE_ROW(fn::ships::STL_DestroyRangeShipyardSlots_00845A60), "lanec_sound", "STL_DestroyRangeShipyardSlots", GAME_STDCALL(STL_DestroyRangeShipyardSlots)},
    {EXE_ROW(fn::ships::STL_UninitializedCopyShipyardSlots_00847570), "lanec_sound", "STL_UninitializedCopyShipyardSlots", GAME_REGISTERS(STL_UninitializedCopyShipyardSlots)},
    {EXE_ROW(fn::sound::STL_Vector_InsertN_847720), "lanec_sound", "STL_Vector_InsertN_847720", GAME_MEMBER(STL_Vector_InsertN_847720)},
    {EXE_ROW(fn::ships::STL_UninitializedFillNShipyardSlots_00847A50), "lanec_sound", "STL_UninitializedFillNShipyardSlots", GAME_REGISTERS(STL_UninitializedFillNShipyardSlots)},
    {EXE_ROW(fn::ships::STL_FillShipyardSlots_00847B50), "lanec_sound", "STL_FillShipyardSlots", GAME_CDECL(STL_FillShipyardSlots)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_00848A10), "lanec_sound", "STL_Vector_InsertN_848A10", GAME_MEMBER(STL_Vector_InsertN_848A10)},
    {EXE_ROW(fn::menu::fn_A4D446), "lanec_sound", "function_A4D446", GAME_STDCALL(function_A4D446)},
    {EXE_ROW(fn::menu::fn_A4D44C), "lanec_sound", "function_A4D44C", GAME_STDCALL(function_A4D44C)},
    {EXE_ROW(fn::render::BSP_RendererRecords16_Reserve), "lanec_sound", "RendererRecords16_Reserve", GAME_MEMBER(RendererRecords16_Reserve)},
};
extern "C" const x32::Fn k3a_0074A760 = GAME_CDECL(STL_Fill4C); extern "C" void k3_0074A760(x32::Cpu& c) { k3a_0074A760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B77F0 = GAME_MEMBER(function_5B77F0); extern "C" void k3_005B77F0(x32::Cpu& c) { k3a_005B77F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00664940 = GAME_CDECL(STL_TagDispatch); extern "C" void k3_00664940(x32::Cpu& c) { k3a_00664940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00669CF0 = GAME_MEMBER(STL_Vector_Assign); extern "C" void k3_00669CF0(x32::Cpu& c) { k3a_00669CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F7B60 = GAME_STDCALL(function_6F7B60); extern "C" void k3_006F7B60(x32::Cpu& c) { k3a_006F7B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007499B0 = GAME_MEMBER(function_7499B0); extern "C" void k3_007499B0(x32::Cpu& c) { k3a_007499B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074B780 = GAME_MEMBER(STL_Vector_InsertN_74B780); extern "C" void k3_0074B780(x32::Cpu& c) { k3a_0074B780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00843080 = GAME_MEMBER(function_843080); extern "C" void k3_00843080(x32::Cpu& c) { k3a_00843080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008430E0 = GAME_MEMBER(function_8430E0); extern "C" void k3_008430E0(x32::Cpu& c) { k3a_008430E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00844040 = GAME_REGISTERS(STL_UninitializedCopyShipyardHangars); extern "C" void k3_00844040(x32::Cpu& c) { k3a_00844040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008444A0 = GAME_CDECL(STL_FillShipyardHangars); extern "C" void k3_008444A0(x32::Cpu& c) { k3a_008444A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00845A00 = GAME_STDCALL(STL_DestroyRangeShipyardStock); extern "C" void k3_00845A00(x32::Cpu& c) { k3a_00845A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00845A30 = GAME_STDCALL(STL_DestroyRangeShipyardHangars); extern "C" void k3_00845A30(x32::Cpu& c) { k3a_00845A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00845A60 = GAME_STDCALL(STL_DestroyRangeShipyardSlots); extern "C" void k3_00845A60(x32::Cpu& c) { k3a_00845A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847A50 = GAME_REGISTERS(STL_UninitializedFillNShipyardSlots); extern "C" void k3_00847A50(x32::Cpu& c) { k3a_00847A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847B50 = GAME_CDECL(STL_FillShipyardSlots); extern "C" void k3_00847B50(x32::Cpu& c) { k3a_00847B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00848A10 = GAME_MEMBER(STL_Vector_InsertN_848A10); extern "C" void k3_00848A10(x32::Cpu& c) { k3a_00848A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B228B0 = GAME_MEMBER(RendererRecords16_Reserve); extern "C" void k3_00B228B0(x32::Cpu& c) { k3a_00B228B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
