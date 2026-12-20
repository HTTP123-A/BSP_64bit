// xscene499700_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene499700_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene499700 {
namespace {
// 499700
s32 STL_BitVector_Erase(Object_31* self, s32 arg1, Object_31* object, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Object_35& local4 = argumentObject<Object_35>(2);
    const s32 value_8 = self->field_8;
    if (u32(value_8) > at<u32>(self, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (!addressOf(self)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = local4.field_4;
    const s32 value_82 = local4.field_8;
    auto* child_0 = local4.field_0.get();
    const s32 value = (value_4 - value_8 >> 2) * 32 + value_82;
    Object_34 local3{};
    local3.field_0.address = 0;
    local3.field_4 = value_4;
    local3.field_8 = value_82;
    if (!addressOf(child_0)) call(::game::exe::fn::crt::invalidParameter, 0);
    local3.field_0.address = addressOf(child_0);
    const s32 value_83 = self->field_8;
    if (u32(value_83) > at<u32>(self, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
    Object_33 local2{};
    local2.field_0.address = 0;
    local2.field_4 = value_83;
    local2.field_8 = 0;
    if (!addressOf(self)) call(::game::exe::fn::crt::invalidParameter, 0);
    local2.field_0.address = addressOf(self);
    const s32 value_0 = self->field_0;
    if (value_0 != 0) exe::STL_BitIterator_Advance(&local2, value_0);
    const s32 value_C = local4.field_C;
    Object_32 local{};
    local.field_0 = 0;
    local.field_4 = local4.field_10;
    local.field_8 = local4.field_14;
    if (!value_C) call(::game::exe::fn::crt::invalidParameter, 0);
    local.field_0 = value_C;
    auto* child_02 = local3.field_0.get();
    const s32 value_42 = local3.field_4;
    const s32 value_84 = local3.field_8;
    exe::function_496670(&local4, local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, child_02, value_42, value_84);
    const s32 value_85 = self->field_8;
    if (u32(value_85) > at<u32>(self, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
    exe::function_492E50(self, (local4.field_4 - value_85 >> 2) * 32 + local4.field_8);
    const s32 value_86 = self->field_8;
    if (u32(value_86) > at<u32>(self, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
    local4.field_0.address = addressOf(self);
    local4.field_4 = value_86;
    local4.field_8 = 0;
    exe::STL_CheckedBitIterator_CopyAdvance(&local4, arg1, value);
    return arg1;
}

// 49E050
void STL_CheckedNativeStringVector_Resize(Object_39* self, u32 arg1, s32 arg2, char* to) {
    String& string = argumentObject<String>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 3) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 3)) {
                if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value_42 = self->field_4;
                if (u32(value_42) > at<u32>(self, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
                Object_40 local{};
                local.field_4 = value_42;
                const s32 value2 = value_42 + s32(arg1 * 8);
                if (u32(value2) > at<u32>(self, 8) || u32(value2) < at<u32>(self, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
                exe::STL_CheckedNativeStringVector_EraseRange(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 3;
        const s32 value_82 = self->field_8;
        if (u32(value_4) > u32(value_82)) call(::game::exe::fn::crt::invalidParameter, 0);
        exe::STL_CheckedNativeStringVector_InsertCount(self, self, value_82, s32(arg1) - value3, &string);
    }
    string.destroy();
}

// 4B4C50
s32 function_4B4C50(Object_10* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 4BF8E0
void ParentList_ClearRawHeaderStorage(ParentList* self) {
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

// 4F7AC0
void function_4F7AC0(s32* to, s32* to2, s32 arg3) {
    Object_3* object = pointer<Object_3>(arg3 - s32(addressOf(to)));
    for (; to != to2; ++to) at<s32>(object, s32(addressOf(to))) = *to;
}

// 4F7DB0
Object_5* function_4F7DB0(Object_4* self, Object_5* object, Object_4* object2, s32* to, Object_4* object3, s32* to2) {
    if (!addressOf(object2) || addressOf(object2) != addressOf(object3)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (to != to2) {
        auto* child_8 = self->field_8.get();
        auto* p = advance(to, s32((addressOf(child_8) - addressOf(to2)) & ~3u));
        Object_6* object4 = pointer<Object_6>(s32(addressOf(to) - addressOf(to2)));
        for (; to2 != child_8; to2 = advance(to2, 4)) at<s32>(object4, s32(addressOf(to2))) = *to2;
        self->field_8.address = addressOf(p);
    }
    object->field_4.address = addressOf(to);
    object->field_0.address = addressOf(object2);
    return object;
}

// 4F7E80
void function_4F7E80(Object_4* self) {
    auto* child_8 = self->field_8.get();
    if (at<u32>(self, 4) > addressOf(child_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_4 = self->field_4.get();
    if (addressOf(child_4) > at<u32>(self, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
    Object_5 local{};
    exe::function_4F7DB0(self, &local, self, child_4, self, child_8);
}

// 541250
s32 function_541250(Object_21* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

// 655670
s32 function_655670(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 28u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 28)));
}

// 6E3FE0
bool MBombPlatform_HasRoundOfKind(MBombPlatform* self, s32 arg1, s32 arg2) {
    auto* child_48 = self->field_48.get();
    while (child_48) {
        if (callVirtual<bool>(child_48, 23, {arg1})) return true;
        child_48 = child_48->field_44.get();
    }
    if (u8(arg2) != 0 && callVirtual<bool>(self->field_3F0.get(), 121)) {
        auto* child_3F8 = self->field_3F8.get();
        if (child_3F8 && child_3F8->field_34 && callVirtual<bool>(child_3F8->field_34.get(), 2, {arg1})) return true;
    }
    return false;
}

// 79D540
// to polish: 2 places without a name
String* STL_StringArrayPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* podPointerArray = as<PodPointerArray>(advance(self, 8));
    podPointerArray->data = 0;
    podPointerArray->size = 0;
    podPointerArray->capacity = 0;
    exe::PodPointerArray_Assign(podPointerArray, 0, advance(string, 8));
    return self;
}

// 79DD50
String* STL_StringArrayPair_Construct(String* self, String* string, PodPointerArray* podPointerArray) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* podPointerArray2 = as<PodPointerArray>(advance(self, 8));
    podPointerArray2->data = 0;
    podPointerArray2->size = 0;
    podPointerArray2->capacity = 0;
    exe::PodPointerArray_Assign(podPointerArray2, 0, podPointerArray);
    return self;
}

// 7BB9A0
bool Plane_IsLocalInputEnabled(Plane* self) {
    if (self->field_C0C != 0 && !(self->field_AA0 > 0.0f)) {
        Object_29* object = pointer<Object_29>(self->field_DEC + 68);
        if (object->field_0 == 0 || object->field_4 == 1.0f) {
            auto* squadron = self->squadron.get();
            if (!squadron || squadron->field_3B0 == 0) {
                const bool allowsInput = exe::InGameInterface_AllowsInput(self);
                if (!allowsInput && self->dead == allowsInput) return true;
            }
        }
    }
    return false;
}

// 814870
// to polish: 4 places without a name
s32 STL_String_Find(Object_11* self, u8* text2, s32 pos, u32 count) {
    if (count == 0u && u32(pos) <= self->field_14) return pos;
    const u32 value_14 = self->field_14;
    if (u32(pos) >= value_14) return -1;
    const u32 value = s32(value_14) - pos;
    if (count > value) return -1;
    s32 value2 = s32(value) + 1 - s32(count);
    Object_12* object2{};
    Object_12* object{};
    if (self->field_18 < 16u) {
        object2 = &self->field_4;
        object = object2;
    }
    else {
        object = &self->field_4;
        object2 = pointer<Object_12>(at<s32>(object, 0));
    }
    void* p = as<void>(&object2->items_0[pos]);
    s32 memchr = exe::memchr(p, s8(*text2), value2);
    if (memchr == 0) return -1;
    while (exe::STL_UnsignedByteSequence_Compare(memchr, text2, count) != 0) {
        value2 = value2 + s32(addressOf(p)) - memchr - 1;
        p = pointer<void>(memchr + 1);
        memchr = exe::memchr(p, s8(*text2), value2);
        if (memchr == 0) return -1;
    }
    if (self->field_18 >= 16u) object = pointer<Object_12>(at<s32>(object, 0));
    return memchr - s32(addressOf(object));
}

// 81C980
void STL_DestroyRangeRefPtrPair(Object_17* self, Object_17* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 8);
        } while (self != object);
    }
}

// 81E350
ReferencePointerRange* STL_RefPtrVector_Assign(ReferencePointerRange* self, ReferencePointerRange* source) {
    if (self != source) {
        const s32 value_4 = source->field_4;
        if (value_4 != 0) {
            const s32 value_8 = source->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    auto* result = exe::function_4C8CD0(value_4, value_8, value_42);
                    exe::ReferencePointerRange_Release(result, self->field_8, self, source);
                    const s32 value_43 = source->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (source->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_4C8CD0(value_4, value6, value_42);
                    self->field_8 = exe::function_81CF90(self, value6, source->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::ReferencePointerRange_Release_Forward(self, value_42, self->field_8);
                    exe::free(self->field_4);
                }
                const s32 value_44 = source->field_4;
                const s32 value7 = value_44 != 0 ? source->field_8 - value_44 >> 2 : 0;
                if (exe::function_4D1840(self, value7)) {
                    self->field_8 = exe::function_81CF90(self, source->field_4, source->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_4D3A70(self);
    }
    return self;
}

// 829B40
Object_44* STL_CopyRefPtr(Ref<Object_43>* to, Ref<Object_43>* to2, Object_44* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}

// 834690
s32 function_834690(s32 extra) {
    return extra;
}

// 8479F0
void STL_FillShipyardNames(LegacySboString* legacySboString, LegacySboString* legacySboString2, Object_26* object) {
    for (; legacySboString != legacySboString2; legacySboString = advance(legacySboString, 28)) {
        exe::LegacySboString_AssignSubstring(legacySboString, object, 0, -1);
    }
}

// 847CF0
s32 STL_UninitializedFillNShipyardNamesWrap(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNShipyardNames(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 28;
}

// 847EB0
LegacySboString* STL_UninitializedCopyShipyardNames(Object_27* self, Object_27* object, LegacySboString* legacySboString, u32, u32, u32) {
    struct { Object_26 part; u8 rest[4]; } local_{};
    Object_26& local = local_.part;
    local.field_38.address = addressOf(object);
    local.legacySboString_34.address = addressOf(legacySboString);
    local.field_18 = 15u;
    local.field_14 = 0;
    local.field_4 = 0;
    for (; self != local.field_38.get(); ++self) {
        local.legacySboString_30.address = addressOf(legacySboString);
        local.legacySboString_2C.address = addressOf(legacySboString);
        if (legacySboString) {
            legacySboString->field_14 = 0;
            legacySboString->field_18 = 15u;
            part<u8>(legacySboString->field_4, 0) = 0;
            exe::LegacySboString_AssignSubstring(legacySboString, &local, 0, -1);
        }
        const s32 value_4 = legacySboString->field_4;
        const s32 value_8 = legacySboString->field_8;
        const s32 value_C = legacySboString->field_C;
        local.field_28 = legacySboString->field_10;
        legacySboString->field_4 = self->field_4;
        legacySboString->field_8 = self->field_8;
        legacySboString->field_C = self->field_C;
        legacySboString->field_10 = self->field_10;
        self->field_4 = value_4;
        self->field_8 = value_8;
        const s32 value_28 = local.field_28;
        self->field_C = value_C;
        self->field_10 = value_28;
        const s32 value_14 = legacySboString->field_14;
        legacySboString->field_14 = self->field_14;
        self->field_14 = value_14;
        const u32 value_18 = legacySboString->field_18;
        legacySboString->field_18 = self->field_18;
        self->field_18 = value_18;
        legacySboString = advance(legacySboString, 28);
    }
    if (local.field_18 >= 16u) exe::free(at<s32>(&local, 4));
    return legacySboString;
}

// 8486F0
void STL_Vector_InsertN(Object_21* self, u32, s32 arg2, u32 arg3, Object_26* object) {
    struct { LegacySboString part; u8 rest[4]; } legacySboString_{};
    LegacySboString& legacySboString = legacySboString_.part;
    legacySboString.field_20.address = addressOf(self);
    legacySboString.field_18 = 15u;
    legacySboString.field_14 = 0;
    part<u8>(legacySboString.field_4, 0) = 0;
    exe::LegacySboString_AssignSubstring(&legacySboString, object, 0, -1);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 != 0u) {
        s32 value_42 = self->field_4;
        if (value_42 != 0) {
            const s32 value4 = self->field_8 - value_42;
            const s32 value5 = value4 / 28;
            value_42 = value5;
        }
        if (u32(s32(maxItems(28)) - value_42) < arg3) exe::function_662A00();
        s32 value_43 = self->field_4;
        if (value_43 != 0) {
            const s32 value6 = self->field_8 - value_43;
            const s32 value7 = value6 / 28;
            value_43 = value7;
        }
        if (value >= u32(value_43 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const s32 value8 = value_8 - arg2;
            legacySboString.field_1C.field_0 = value_8;
            const u32 value9 = value8 / 28;
            const s32 value10 = arg3 * 8;
            if (value9 >= arg3) {
                const s32 value11 = (value10 - s32(arg3)) * 4;
                const s32 value12 = value_8 - value11;
                self->field_8 = exe::function_848560(self, value12, value_8, value_8);
                exe::function_848590(arg2, value12, legacySboString.field_1C.field_0);
                exe::STL_FillShipyardNames(arg2, value11 + arg2, &legacySboString);
            }
            else {
                const s32 value13 = (value10 - s32(arg3)) * 4;
                exe::function_848560(self, arg2, value_8, value13 + arg2);
                const s32 value14 = self->field_8 - arg2;
                const s32 value15 = value14 / 28;
                exe::STL_UninitializedFillNShipyardNamesWrap(self, self->field_8, s32(arg3) - value15, &legacySboString);
                self->field_8 += value13;
                exe::STL_FillShipyardNames(arg2, self->field_8 - value13, &legacySboString);
            }
        }
        else {
            const s32 value16 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(28)) - value16) >= value ? pointer<Bad_alloc_std>(s32(value) + value16) : nullptr;
            s32 value_44 = self->field_4;
            if (value_44 != 0) {
                const s32 value17 = self->field_8 - value_44;
                const s32 value18 = value17 / 28;
                value_44 = value18;
            }
            if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_541250(self) + s32(arg3));
            }
            const s32 result = exe::function_655670(bad_alloc_std);
            const s32 value_45 = self->field_4;
            part<u8>(legacySboString.field_1C.field_0, 0) = 0;
            const s32 result2 = exe::STL_UninitializedFillNShipyardNamesWrap(self, exe::STL_UninitializedCopyShipyardNames(value_45, arg2, result, self, result, legacySboString.field_1C.field_0), arg3, &legacySboString);
            const s32 value_82 = self->field_8;
            part<u8>(legacySboString.field_1C.field_0, 0) = 0;
            exe::STL_UninitializedCopyShipyardNames(arg2, value_82, result2, self, result2, legacySboString.field_1C.field_0);
            s32 value_46 = self->field_4;
            if (value_46 != 0) {
                const s32 value19 = self->field_8 - value_46;
                const s32 value20 = value19 / 28;
                value_46 = value20;
            }
            const s32 value21 = s32(arg3) + value_46;
            if (self->field_4 != 0) {
                exe::STL_StringRange_Destroy_1C(self->field_4, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
            self->field_8 = result + value21 * 28;
            self->field_4 = result;
        }
    }
    if (legacySboString.field_18 >= 16u) exe::free(legacySboString.field_4);
}

// 9E48A0
void STL_List_Destroy(s32 value) {
    Object_19* object = pointer<Object_19>(value + 5280);
    auto* child_4 = object->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    object->field_8 = 0;
    if (child_0 != object->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == object->field_4.get()) break;
            child_0 = child_02;
        }
    }
    auto* child_43 = object->field_4.get();
    auto* child_03 = child_43->field_0.get();
    child_43->field_0.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    object->field_8 = 0;
    if (child_03 != object->field_4.get()) {
        for (;;) {
            auto* child_04 = child_03->field_0.get();
            exe::free(child_03);
            if (child_04 == object->field_4.get()) break;
            child_03 = child_04;
        }
    }
    exe::free(object->field_4);
    object->field_4.address = 0;
}

// B9DED0
// to polish: 3 places without a name
bool OceanPtrVector_EraseValueSwapLast(OceanPtrVector* self, s32* value) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value2 = addressOf(advance(child_0, value_4 * 4));
    s32 value3{};
    if (addressOf(child_0) >= value2) {
        value3 = -1;
    }
    else {
        const s32 value4 = *value;
        auto* object = child_0;
        while (object->items_0[0] != value4) {
            object = advance(object, 4);
            if (addressOf(object) >= value2) return false;
        }
        value3 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value3 != -1) {
            if (value3 != value_4 - 1) at<s32>(child_0, value3 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value3 != -1;
}

// ---- functions whose arguments come in registers
void enter_834690(Cpu& c) { enterPrivate(c, 0, [&] { return function_834690(incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_BitVector_Erase_00499700), "lanec_scene", "STL_BitVector_Erase", GAME_MEMBER(STL_BitVector_Erase)},
    {EXE_ROW(fn::other::STL_CheckedNativeStringVector_Resize_0049E050), "lanec_scene", "STL_CheckedNativeStringVector_Resize", GAME_MEMBER(STL_CheckedNativeStringVector_Resize)},
    {EXE_ROW(fn::camera_and_input::fn_4B4C50), "lanec_scene", "function_4B4C50", GAME_MEMBER(function_4B4C50)},
    {EXE_ROW(fn::mission::clearUnitLinks), "lanec_scene", "ParentList_ClearRawHeaderStorage", GAME_MEMBER(ParentList_ClearRawHeaderStorage)},
    {EXE_ROW(fn::menu::fn_4F7AC0), "lanec_scene", "function_4F7AC0", GAME_CDECL(function_4F7AC0)},
    {EXE_ROW(fn::menu::fn_4F7DB0), "lanec_scene", "function_4F7DB0", GAME_MEMBER(function_4F7DB0)},
    {EXE_ROW(fn::menu::fn_4F7E80), "lanec_scene", "function_4F7E80", GAME_MEMBER(function_4F7E80)},
    {EXE_ROW(fn::ships::fn_541250), "lanec_scene", "function_541250", GAME_MEMBER(function_541250)},
    {EXE_ROW(fn::ships::fn_655670), "lanec_scene", "function_655670", GAME_MEMBER(function_655670)},
    {EXE_ROW(fn::rack::hasRound), "lanec_scene", "MBombPlatform_HasRoundOfKind", GAME_MEMBER(MBombPlatform_HasRoundOfKind)},
    {EXE_ROW(fn::scene::STL_StringArrayPair_CopyConstruct), "lanec_scene", "STL_StringArrayPair_CopyConstruct", GAME_MEMBER(STL_StringArrayPair_CopyConstruct)},
    {EXE_ROW(fn::other::STL_StringArrayPair_Construct_0079dd50), "lanec_scene", "STL_StringArrayPair_Construct", GAME_MEMBER(STL_StringArrayPair_Construct)},
    {EXE_ROW(fn::planes::BSP_Plane_IsLocalInputEnabled), "lanec_scene", "Plane_IsLocalInputEnabled", GAME_MEMBER(Plane_IsLocalInputEnabled)},
    {EXE_ROW(fn::other::STL_String_Find_00814870), "lanec_scene", "STL_String_Find", GAME_MEMBER(STL_String_Find)},
    {EXE_ROW(fn::other::STL_DestroyRangeRefPtrPair_0081C980), "lanec_scene", "STL_DestroyRangeRefPtrPair", GAME_REGISTERS(STL_DestroyRangeRefPtrPair)},
    {EXE_ROW(fn::other::STL_RefPtrVector_Assign_0081e350), "lanec_scene", "STL_RefPtrVector_Assign", GAME_MEMBER(STL_RefPtrVector_Assign)},
    {EXE_ROW(fn::other::STL_CopyRefPtr_00829B40), "lanec_scene", "STL_CopyRefPtr", GAME_CDECL(STL_CopyRefPtr)},
    {s32(game::exe::fn::ships::fn_834690), "lanec_scene", "function_834690", enter_834690},
    {EXE_ROW(fn::ships::STL_FillShipyardNames_008479F0), "lanec_scene", "STL_FillShipyardNames", GAME_CDECL(STL_FillShipyardNames)},
    {EXE_ROW(fn::ships::STL_UninitializedFillNShipyardNamesWrap_00847CF0), "lanec_scene", "STL_UninitializedFillNShipyardNamesWrap", GAME_MEMBER(STL_UninitializedFillNShipyardNamesWrap)},
    {EXE_ROW(fn::ships::STL_UninitializedCopyShipyardNames_00847EB0), "lanec_scene", "STL_UninitializedCopyShipyardNames", GAME_REGISTERS(STL_UninitializedCopyShipyardNames)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_008486F0), "lanec_scene", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::STL_List_Destroy_009e48a0), "lanec_scene", "STL_List_Destroy", GAME_MEMBER(STL_List_Destroy)},
    {EXE_ROW(fn::scene::OceanPtrVector_EraseValueSwapLast), "lanec_scene", "OceanPtrVector_EraseValueSwapLast", GAME_MEMBER(OceanPtrVector_EraseValueSwapLast)},
};
extern "C" const x32::Fn k3a_00847CF0 = GAME_MEMBER(STL_UninitializedFillNShipyardNamesWrap); extern "C" void k3_00847CF0(x32::Cpu& c) { k3a_00847CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847EB0 = GAME_REGISTERS(STL_UninitializedCopyShipyardNames); extern "C" void k3_00847EB0(x32::Cpu& c) { k3a_00847EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499700 = GAME_MEMBER(STL_BitVector_Erase); extern "C" void k3_00499700(x32::Cpu& c) { k3a_00499700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049E050 = GAME_MEMBER(STL_CheckedNativeStringVector_Resize); extern "C" void k3_0049E050(x32::Cpu& c) { k3a_0049E050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B4C50 = GAME_MEMBER(function_4B4C50); extern "C" void k3_004B4C50(x32::Cpu& c) { k3a_004B4C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BF8E0 = GAME_MEMBER(ParentList_ClearRawHeaderStorage); extern "C" void k3_004BF8E0(x32::Cpu& c) { k3a_004BF8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7AC0 = GAME_CDECL(function_4F7AC0); extern "C" void k3_004F7AC0(x32::Cpu& c) { k3a_004F7AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7DB0 = GAME_MEMBER(function_4F7DB0); extern "C" void k3_004F7DB0(x32::Cpu& c) { k3a_004F7DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7E80 = GAME_MEMBER(function_4F7E80); extern "C" void k3_004F7E80(x32::Cpu& c) { k3a_004F7E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00541250 = GAME_MEMBER(function_541250); extern "C" void k3_00541250(x32::Cpu& c) { k3a_00541250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00655670 = GAME_MEMBER(function_655670); extern "C" void k3_00655670(x32::Cpu& c) { k3a_00655670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079DD50 = GAME_MEMBER(STL_StringArrayPair_Construct); extern "C" void k3_0079DD50(x32::Cpu& c) { k3a_0079DD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00814870 = GAME_MEMBER(STL_String_Find); extern "C" void k3_00814870(x32::Cpu& c) { k3a_00814870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081C980 = GAME_REGISTERS(STL_DestroyRangeRefPtrPair); extern "C" void k3_0081C980(x32::Cpu& c) { k3a_0081C980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081E350 = GAME_MEMBER(STL_RefPtrVector_Assign); extern "C" void k3_0081E350(x32::Cpu& c) { k3a_0081E350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00829B40 = GAME_CDECL(STL_CopyRefPtr); extern "C" void k3_00829B40(x32::Cpu& c) { k3a_00829B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008479F0 = GAME_CDECL(STL_FillShipyardNames); extern "C" void k3_008479F0(x32::Cpu& c) { k3a_008479F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008486F0 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_008486F0(x32::Cpu& c) { k3a_008486F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E48A0 = GAME_MEMBER(STL_List_Destroy); extern "C" void k3_009E48A0(x32::Cpu& c) { k3a_009E48A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
