// xscript5586b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript5586b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript5586b0 {
namespace {
// 5586B0
// to polish: 2 places without a name
String* STL_StringSensitivityPair_Construct(String* self, String* string, Object_4* object) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = object->field_0;
    exe::STL_CheckedWordVector_CopyConstruct(advance(self, 12), &object->field_4);
    return self;
}

// 55A9A0
s32 STL_Tree_MapIndex_StringSensitivity_N2C(Object_5* self, s32 arg1) {
    s32 n2C = exe::STL_Tree_Lbound_StringSensitivity_N2C(self, arg1);
    checked::checkIterator(addressOf(self) != 0);
    u32 local[2]{};
    Object_6 local2{};
    Object_7 local3{};
    if (n2C == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, n2C + 12)) {
        local2.field_8 = 0;
        local2.field_C = 0;
        local2.field_10 = 0;
        auto* n2C2 = exe::STL_Tree_InsertHint_StringSensitivity_N2C(self, local, self, n2C, exe::STL_StringSensitivityPair_Construct(&local3, arg1, &local2));
        self = n2C2->field_0.get();
        n2C = n2C2->field_4;
        const s32 value_10 = local3.field_10;
        if (value_10 != 0) exe::free(value_10);
        auto* sizedStoragePool_4 = local3.sizedStoragePool_4.get();
        local3.field_10 = 0;
        local3.field_14 = 0;
        local3.field_18 = 0;
        if (sizedStoragePool_4) {
            const s32 value = local3.field_0 + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value, 1);
        }
        const s32 value_8 = local2.field_8;
        if (value_8 != 0) exe::free(value_8);
    }
    checked::checkIteratorNode(addressOf(self), n2C);
    return n2C + 20;
}

// 69B360
s32 STL_allocator_allocate(Bad_alloc_std* self) {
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

// 69B6F0
void STL_Fill20(Object_12* object, Object_12* object2, Object_13* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
}

// 69C930
Object_14* function_69C930(Object_14* self, Object_14* object, Object_14* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 20)) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// 69E680
s32* STL_IntStringPair_Construct(s32* self, s32* to, String* string) {
    auto* string2 = as<String>(self + 1);
    *self = *to;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// 69E6E0
// to polish: 5 places without a name
String* STL_StringPresetPair_Construct(String* self, String* string, Object_15* object) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = object->field_0;
    at<s32>(self, 12) = object->field_4.address;
    at<s32>(self, 16) = object->field_8;
    at<s32>(self, 20) = object->field_C;
    at<s32>(self, 24) = object->field_10;
    return self;
}

// 69F1A0
void STL_xlen_throw() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 69FF40
// to polish: 5 places without a name
void STL_CheckedInputDescriptorVector_InsertCount(Object_18* self, u32, Object_14* object, u32 arg3, Object_19* object2) {
    const s32 value_4 = object2->field_4;
    Object_20 local{};
    local.field_0 = object2->field_0;
    const s32 value_8 = object2->field_8;
    local.field_4 = value_4;
    const s32 value_C = object2->field_C;
    const s32 value_10 = object2->field_10;
    local.field_8 = value_8;
    auto* child_4 = self->field_4.get();
    local.field_C = value_C;
    local.field_10 = value_10;
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 20;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (!child_4) {
        value3 = 0;
    }
    else {
        const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 20;
        value3 = value4;
    }
    if (u32(s32(maxItems(20)) - value3) < arg3) exe::function_556D50();
    s32 value5{};
    if (!child_4) {
        value5 = 0;
    }
    else {
        const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 20;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 20;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 20;
            Object_14* object3 = pointer<Object_14>(s32(addressOf(child_8)) - value8);
            self->field_8.address = addressOf(exe::function_69E900(self, object3, child_8, child_8));
            exe::function_69DCE0(object, object3, child_8);
            exe::STL_Fill20(object, advance(object, value8), &local);
            return;
        }
        const s32 value9 = arg3 * 20;
        exe::function_69E900(self, object, child_8, advance(object, value9));
        auto* child_82 = self->field_8.get();
        const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 20;
        exe::function_69E1F0(self, child_82, s32(arg3) - value10, &local);
        self->field_8.address = addressOf(advance(self->field_8.get(), value9));
        exe::STL_Fill20(object, s32(self->field_8.address) - value9, &local);
        return;
    }
    const s32 value11 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
    s32 value12{};
    if (!child_4) {
        value12 = 0;
    }
    else {
        const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 20;
        value12 = value13;
    }
    if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_552F00(self) + s32(arg3));
    }
    auto* result = exe::function_5536A0(bad_alloc_std);
    const u32 value14 = arg3 & 0xFFFFFF00u;
    auto* result2 = exe::function_69E1F0(self, exe::function_69C930(self->field_4, object, result, self, result, value14), arg3, &local);
    exe::function_69C930(object, self->field_8, result2, self, result, value14 & 0xFFFFFF00u);
    auto* child_42 = self->field_4.get();
    s32 value15{};
    if (!child_42) {
        value15 = 0;
    }
    else {
        const s32 value16 = s32(self->field_8.address - addressOf(child_42)) / 20;
        value15 = value16;
    }
    const s32 value17 = s32(arg3) + value15;
    if (child_42) exe::free(child_42);
    self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 20));
    self->field_8.address = addressOf(advance(result, value17 * 20));
    self->field_4.address = addressOf(result);
}

// 6A0DB0
void STL_CheckedInputDescriptorVector_Resize(Object_21* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Object_22& local = argumentObject<Object_22>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 20;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::STL_CheckedInputDescriptorVector_InsertCount(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 20;
        if (arg1 < value5) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value6 = s32(u32(value_42) + arg1 * 20);
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value6);
            exe::function_69E750(self, &local, self, value6, self, value_82);
        }
    }
}

// 6A1E70
s32 STL_Tree_MapIndex_StrKeyCI_N2C(Object_23* self, s32 arg1) {
    s32 n2C = exe::STL_Tree_Lbound_StrKeyCI_N2C(self, arg1);
    checked::checkIterator(addressOf(self) != 0);
    u32 local[2]{};
    Object_24 local2{};
    struct { String part; u8 rest[20]; } string_{};
    String& string = string_.part;
    if (n2C == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, n2C + 12)) {
        local2.field_0 = -1;
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        local2.field_10 = 0;
        auto* n2C2 = exe::STL_Tree_InsertHint_StrKeyCI_N2C(self, local, self, n2C, exe::STL_StringPresetPair_Construct(&string, arg1, &local2));
        self = n2C2->field_0.get();
        n2C = n2C2->field_4;
        string.destroy();
    }
    checked::checkIteratorNode(addressOf(self), n2C);
    return n2C + 20;
}

// 6A1F80
void* STL_Tree_MapIndex_IntKey_N1C(Object_26* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_19 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_19 == 0);
    }
    Object_27 local{};
    u32 local2[2]{};
    Object_28 local3{};
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = 0;
        local.field_4 = 0;
        auto* n1C = exe::STL_Tree_InsertHint_IntKey_N1C(self, local2, self, child_4, exe::STL_IntStringPair_Construct(&local3, to, &local));
        self = n1C->field_0.get();
        child_4 = n1C->field_4.get();
        local3.field_4.destroy();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 6A29C0
s32 STL_CopyStringVectors(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::StringVector_Assign(i + value2, i);
    return value;
}

// 6A2A00
void STL_FillStringVectors(StringVector* stringVector, StringVector* stringVector2, s32 arg3) {
    for (; stringVector != stringVector2; stringVector += 4) exe::StringVector_Assign(stringVector, arg3);
}

// 6A2BB0
// to polish: 3 places without a name
void STL_ControllerNamePair_Destroy(String* self) {
    s32* p = pointer<s32>(at<s32>(self, 12));
    auto* object = as<Object_32>(advance(self, 8));
    u32 local[2]{};
    exe::STL_IntStringTree_EraseRange_N1C(object, local, object, *p, object, p);
    exe::free(object->field_4);
    object->field_4 = 0;
    object->field_8 = 0;
    self->destroy();
}

// 6A3300
// to polish: 4 places without a name
void STL_SwapBackward_Vector16(Object_33* object, Object_33* object2, Object_34* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 6A3CB0
String* STL_StringControllerNamesPair_Construct(String* self, String* string, s32 arg2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_IntStringTree_CopyConstruct_N1C(advance(self, 8), arg2);
    return self;
}

// 6A4B80
void STL_MoveBackward_Vector16(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_SwapBackward_Vector16(arg1, arg2, arg3);
}

// 6A5170
s32 STL_TagDispatch(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_StringVector16(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 6A5BF0
Object_36* STL_CheckedStringVectorVector_EraseRange(Object_35* self, Object_36* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 copyStringVectors = exe::STL_CopyStringVectors(arg5, self->field_8, arg3);
        exe::STL_StringVectorRange_Destroy(copyStringVectors, self->field_8, self, object);
        self->field_8 = copyStringVectors;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 6A5C50
void STL_CheckedStringVectorVector_InsertCount(Object_37* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    Object_38 local{};
    local.field_14.address = addressOf(self);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::STL_xlen_throw();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::STL_StringVectorRange_TransferToEmpty_Thunk(self, value5, value_8, value_8);
                exe::STL_MoveBackward_Vector16(arg2, value5, local.field_10);
                exe::STL_FillStringVectors(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::STL_StringVectorRange_TransferToEmpty_Thunk(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::STL_TagDispatch(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::STL_FillStringVectors(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            u32 value8 = u32(s32(maxItems(16)) - value7) >= value ? u32(s32(value) + value7) : 0u;
            const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (value8 < u32(value9 + s32(arg3))) {
                const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                value8 = value10 + s32(arg3);
            }
            const s32 allocate2 = exe::STL_allocator_allocate(value8);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const u32 tagDispatch = exe::STL_TagDispatch(self, exe::STL_StringVectorRange_TransferToEmpty(value_42, arg2, allocate2, self, allocate2, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::STL_StringVectorRange_TransferToEmpty(arg2, value_83, tagDispatch, self, tagDispatch, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value11 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value12 = s32(arg3) + value11;
            if (value_43 != 0) {
                exe::STL_StringVectorRange_Destroy(value_43, self->field_8, self, tagDispatch);
                exe::free(self->field_4);
            }
            self->field_C = s32(value8 * 16) + allocate2;
            self->field_8 = value12 * 16 + allocate2;
            self->field_4 = allocate2;
            arg3 = tagDispatch;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) {
        exe::STL_NativeStringRange_Destroy(value_44, local.field_8, &local, arg3);
        exe::free(value_44);
    }
}

// 6A6310
void STL_CheckedStringVectorVector_Clear(Object_39* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::STL_CheckedStringVectorVector_EraseRange(self, local, self, value_4, self, value_8);
}

// 6A6350
void STL_CheckedStringVectorVector_Resize(Object_40* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_42& local2 = argumentObject<Object_42>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 4) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 4)) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, self->field_8);
                const s32 value2 = s32(arg1 * 16 + u32(value_42));
                Object_41 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, value2);
                exe::STL_CheckedStringVectorVector_EraseRange(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::STL_CheckedStringVectorVector_InsertCount(self, self, value_82, s32(arg1) - value3, &local2);
    }
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) {
        exe::STL_NativeStringRange_Destroy(value_43, local2.field_8, &local2, arg1);
        exe::free(value_43);
    }
}

// 6A6680
Object_43* STL_Vector_Assign_StringVector16(Object_43* self, Object_43* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 4;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 4) : 0u;
                if (value <= value2) {
                    const s32 copyStringVectors = exe::STL_CopyStringVectors(value_4, value_8, value_42);
                    exe::STL_StringVectorRange_Destroy(copyStringVectors, self->field_8, self, object);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = (object->field_8 - value_43 >> 4) * 16 + self->field_4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 4) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 4 : 0;
                    const s32 value6 = value5 * 16 + value_4;
                    exe::STL_CopyStringVectors(value_4, value6, value_42);
                    self->field_8 = exe::STL_TagDispatch_6A4C00(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::TMPL_StringVectorRange_DestroyWrap(self, value_42, self->field_8);
                    exe::free(self->field_4);
                }
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 4 : 0;
                if (exe::TMPL_Vector_ConstructN(self, value7)) {
                    self->field_8 = exe::STL_TagDispatch_6A4C00(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::STL_CheckedStringVectorVector_Clear(self);
    }
    return self;
}

// 958F70
Object_1* function_958F70(Object_1* self, Object_3* object) {
    self->field_0 = object->field_0;
    auto* string = &self->field_8;
    auto* string2 = &object->field_8;
    self->field_4 = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_10 = object->field_10;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_StringSensitivityPair_Construct_005586B0), "lanec_script", "STL_StringSensitivityPair_Construct", GAME_MEMBER(STL_StringSensitivityPair_Construct)},
    {EXE_ROW(fn::other::STL_Tree_MapIndex_StringSensitivity_N2C_0055A9A0), "lanec_script", "STL_Tree_MapIndex_StringSensitivity_N2C", GAME_MEMBER(STL_Tree_MapIndex_StringSensitivity_N2C)},
    {EXE_ROW(fn::script::STL_allocator_allocate), "lanec_script", "STL_allocator_allocate", GAME_MEMBER(STL_allocator_allocate)},
    {EXE_ROW(fn::other::STL_Fill20_0069b6f0), "lanec_script", "STL_Fill20", GAME_CDECL(STL_Fill20)},
    {EXE_ROW(fn::camera_and_input::fn_69C930), "lanec_script", "function_69C930", GAME_REGISTERS(function_69C930)},
    {EXE_ROW(fn::other::STL_IntStringPair_Construct_0069E680), "lanec_script", "STL_IntStringPair_Construct", GAME_MEMBER(STL_IntStringPair_Construct)},
    {EXE_ROW(fn::other::STL_StringPresetPair_Construct_0069E6E0), "lanec_script", "STL_StringPresetPair_Construct", GAME_MEMBER(STL_StringPresetPair_Construct)},
    {EXE_ROW(fn::script::STL_xlen_throw), "lanec_script", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::camera::STL_CheckedInputDescriptorVector_InsertCount_006), "lanec_script", "STL_CheckedInputDescriptorVector_InsertCount", GAME_MEMBER(STL_CheckedInputDescriptorVector_InsertCount)},
    {EXE_ROW(fn::script::STL_CheckedInputDescriptorVector_Resize), "lanec_script", "STL_CheckedInputDescriptorVector_Resize", GAME_MEMBER(STL_CheckedInputDescriptorVector_Resize)},
    {EXE_ROW(fn::script::STL_Tree_MapIndex_StrKeyCI_N2C), "lanec_script", "STL_Tree_MapIndex_StrKeyCI_N2C", GAME_MEMBER(STL_Tree_MapIndex_StrKeyCI_N2C)},
    {EXE_ROW(fn::script::STL_Tree_MapIndex_IntKey_N1C), "lanec_script", "STL_Tree_MapIndex_IntKey_N1C", GAME_MEMBER(STL_Tree_MapIndex_IntKey_N1C)},
    {EXE_ROW(fn::other::STL_CopyStringVectors_006a29c0), "lanec_script", "STL_CopyStringVectors", GAME_CDECL(STL_CopyStringVectors)},
    {EXE_ROW(fn::other::STL_FillStringVectors_006a2a00), "lanec_script", "STL_FillStringVectors", GAME_CDECL(STL_FillStringVectors)},
    {EXE_ROW(fn::other::STL_ControllerNamePair_Destroy_006A2BB0), "lanec_script", "STL_ControllerNamePair_Destroy", GAME_MEMBER(STL_ControllerNamePair_Destroy)},
    {EXE_ROW(fn::other::STL_SwapBackward_Vector16_006a3300), "lanec_script", "STL_SwapBackward_Vector16", GAME_CDECL(STL_SwapBackward_Vector16)},
    {EXE_ROW(fn::other::STL_StringControllerNamesPair_Construct_006A3CB0), "lanec_script", "STL_StringControllerNamesPair_Construct", GAME_MEMBER(STL_StringControllerNamesPair_Construct)},
    {EXE_ROW(fn::other::STL_MoveBackward_Vector16_006a4b80), "lanec_script", "STL_MoveBackward_Vector16", GAME_CDECL(STL_MoveBackward_Vector16)},
    {EXE_ROW(fn::other::STL_TagDispatch_006a5170), "lanec_script", "STL_TagDispatch", GAME_MEMBER(STL_TagDispatch)},
    {EXE_ROW(fn::other::STL_CheckedStringVectorVector_EraseRange_006A5BF), "lanec_script", "STL_CheckedStringVectorVector_EraseRange", GAME_MEMBER(STL_CheckedStringVectorVector_EraseRange)},
    {EXE_ROW(fn::other::STL_CheckedStringVectorVector_InsertCount_006A5C), "lanec_script", "STL_CheckedStringVectorVector_InsertCount", GAME_MEMBER(STL_CheckedStringVectorVector_InsertCount)},
    {EXE_ROW(fn::other::STL_CheckedStringVectorVector_Clear_006A6310), "lanec_script", "STL_CheckedStringVectorVector_Clear", GAME_MEMBER(STL_CheckedStringVectorVector_Clear)},
    {EXE_ROW(fn::script::STL_CheckedStringVectorVector_Resize), "lanec_script", "STL_CheckedStringVectorVector_Resize", GAME_MEMBER(STL_CheckedStringVectorVector_Resize)},
    {EXE_ROW(fn::other::STL_Vector_Assign_StringVector16_006a6680), "lanec_script", "STL_Vector_Assign_StringVector16", GAME_MEMBER(STL_Vector_Assign_StringVector16)},
    {EXE_ROW(fn::script::fn_958F70), "lanec_script", "function_958F70", GAME_MEMBER(function_958F70)},
};
extern "C" const x32::Fn k3a_005586B0 = GAME_MEMBER(STL_StringSensitivityPair_Construct); extern "C" void k3_005586B0(x32::Cpu& c) { k3a_005586B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069E6E0 = GAME_MEMBER(STL_StringPresetPair_Construct); extern "C" void k3_0069E6E0(x32::Cpu& c) { k3a_0069E6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069FF40 = GAME_MEMBER(STL_CheckedInputDescriptorVector_InsertCount); extern "C" void k3_0069FF40(x32::Cpu& c) { k3a_0069FF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055A9A0 = GAME_MEMBER(STL_Tree_MapIndex_StringSensitivity_N2C); extern "C" void k3_0055A9A0(x32::Cpu& c) { k3a_0055A9A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069B6F0 = GAME_CDECL(STL_Fill20); extern "C" void k3_0069B6F0(x32::Cpu& c) { k3a_0069B6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069C930 = GAME_REGISTERS(function_69C930); extern "C" void k3_0069C930(x32::Cpu& c) { k3a_0069C930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069E680 = GAME_MEMBER(STL_IntStringPair_Construct); extern "C" void k3_0069E680(x32::Cpu& c) { k3a_0069E680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A29C0 = GAME_CDECL(STL_CopyStringVectors); extern "C" void k3_006A29C0(x32::Cpu& c) { k3a_006A29C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A2A00 = GAME_CDECL(STL_FillStringVectors); extern "C" void k3_006A2A00(x32::Cpu& c) { k3a_006A2A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A2BB0 = GAME_MEMBER(STL_ControllerNamePair_Destroy); extern "C" void k3_006A2BB0(x32::Cpu& c) { k3a_006A2BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A3300 = GAME_CDECL(STL_SwapBackward_Vector16); extern "C" void k3_006A3300(x32::Cpu& c) { k3a_006A3300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A3CB0 = GAME_MEMBER(STL_StringControllerNamesPair_Construct); extern "C" void k3_006A3CB0(x32::Cpu& c) { k3a_006A3CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A4B80 = GAME_CDECL(STL_MoveBackward_Vector16); extern "C" void k3_006A4B80(x32::Cpu& c) { k3a_006A4B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A5170 = GAME_MEMBER(STL_TagDispatch); extern "C" void k3_006A5170(x32::Cpu& c) { k3a_006A5170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A5BF0 = GAME_MEMBER(STL_CheckedStringVectorVector_EraseRange); extern "C" void k3_006A5BF0(x32::Cpu& c) { k3a_006A5BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A5C50 = GAME_MEMBER(STL_CheckedStringVectorVector_InsertCount); extern "C" void k3_006A5C50(x32::Cpu& c) { k3a_006A5C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A6310 = GAME_MEMBER(STL_CheckedStringVectorVector_Clear); extern "C" void k3_006A6310(x32::Cpu& c) { k3a_006A6310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A6680 = GAME_MEMBER(STL_Vector_Assign_StringVector16); extern "C" void k3_006A6680(x32::Cpu& c) { k3a_006A6680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
