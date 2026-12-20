// xphysics4080d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xphysics4080d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysics4080d0 {
namespace {
// 4080D0
// to polish: 2 places without a name
Object_3* DYN_EdgeHashMap_CopyKeyValue(DYN* self, Object_3* src) {
    src->field_0 = self->field_0;
    src->field_2 = self->field_2;
    auto* object = &self->field_4;
    auto* object2 = &src->field_4;
    const s32 value = s32(addressOf(object) - addressOf(object2));
    auto* object3 = object2;
    for (s32 i = 0; i < object->field_4; ++i) at<u16>(object3, i * 2) = at<u16>(object3, i * 2 + value);
    object2->field_4 = object->field_4;
    return src;
}

// 408340
// to polish: 3 places without a name
void DYN_EdgeHashMap_Clear(Object_5* object) {
    const s32 global_CE2218 = g_CE2218;
    s32 value = 0;
    Object_6* child_10{};
    s32 value_14{};
    s32 value2{};
    Object_7* object3{};
    for (;;) {
        Object_6* object2 = pointer<Object_6>(at<s32>(object, value * 4));
        if (object2) {
            for (;;) {
                child_10 = object2->field_10.get();
                call(u32(global_CE2218), 0, {game::exe::var::data::data_109ED34});
                ++g_109ED4C;
                value_14 = object2->field_14;
                object3 = g_109ED50.get()[value_14].get();
                value2 = s32(addressOf(object2) - addressOf(object3)) / 24;
                at<u16>(object3, object3->field_D00 * 2 + 3072) = u16(value2);
                object3->field_D00 = u16(object3->field_D00 + 1);
                if (u32(value_14) < u32(g_109ED5C)) g_109ED5C = value_14;
                --g_109ED4C;
                call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_109ED34});
                if (!child_10) break;
                object2 = child_10;
            }
        }
        ++value;
        if (value >= 128) {
            std::memset(object, 0, 512u);
            object->field_200 = 0;
            return;
        }
    }
}

// 408470
// to polish: 3 places without a name
Object_8* DYN_EdgeHashMap_CopyValue(DYN* self, Object_8* src) {
    src->field_0 = at<s32>(self, 0);
    auto* object = &self->field_4;
    auto* object2 = &src->field_4;
    const s32 value = s32(addressOf(object) - addressOf(object2));
    auto* object3 = object2;
    for (s32 i = 0; i < object->field_4; ++i) at<u16>(object3, i * 2) = at<u16>(object3, i * 2 + value);
    object2->field_4 = object->field_4;
    return src;
}

// 40DA40
Object_10* Mit_PoolAllocator_20_128_PageConstruct(Object_10* page, s32 pageIndex) {
    page->field_D00 = 128;
    auto* object = &page->field_14;
    auto* object2 = as<Object_12>(page->items_C00);
    s32 value = 0;
    for (;;) {
        object2->field_0 = u16(127 - value);
        object->field_0 = pageIndex;
        ++value;
        object2 = advance(object2, 2);
        object = advance(object, 24);
        if (value >= 128) return page;
    }
}

// 4857F0
Object_13* function_4857F0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_13>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 55A3A0
void STL_StringVectorRange_Destroy(Object_14* self, Object_14* object, u32, u32) {
    for (auto* object2 = self; object2 != object; ++object2) {
        const s32 value_4 = object2->field_4;
        if (value_4 != 0) {
            exe::STL_NativeStringRange_Destroy(value_4, object2->field_8, object2, self);
            exe::free_BF65AC(object2->field_4);
        }
        object2->field_4 = 0;
        object2->field_8 = 0;
        object2->field_C = 0;
    }
}

// 55B520
Object_15* STL_InputDevice_ConstructEmpty(Object_15* self) {
    auto* result = exe::function_554BE0();
    self->field_4.address = addressOf(result);
    result->field_25 = 1;
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_8 = 0;
    auto* object = &self->field_C;
    auto* result2 = exe::function_554C30();
    object->field_4.address = addressOf(result2);
    result2->field_25 = 1;
    auto* child_44 = object->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object->field_8 = 0;
    auto* object2 = &self->field_18;
    auto* result3 = exe::function_554C80();
    object2->field_4.address = addressOf(result3);
    result3->field_29 = 1;
    auto* child_47 = object2->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object2->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object2->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object2->field_8 = 0;
    auto* object3 = &self->field_24;
    auto* allocateBlankNode = exe::STL_StringFloatMap_AllocateBlankNode();
    object3->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_410 = object3->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object3->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object3->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object3->field_8 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    auto* object4 = &self->field_50;
    auto* n20 = exe::STL_IntScalarTreeMap_AllocateHead_N20();
    object4->field_4.address = addressOf(n20);
    n20->field_1D = 1;
    auto* child_413 = object4->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object4->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object4->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object4->field_8 = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    auto* object5 = &self->field_6C;
    auto* result4 = exe::function_554D20();
    object5->field_4.address = addressOf(result4);
    result4->field_29 = 1;
    auto* child_416 = object5->field_4.get();
    child_416->field_4.address = addressOf(child_416);
    auto* child_417 = object5->field_4.get();
    child_417->field_0.address = addressOf(child_417);
    auto* child_418 = object5->field_4.get();
    child_418->field_8.address = addressOf(child_418);
    object5->field_8 = 0;
    auto* object6 = &self->field_78;
    auto* allocateBlank = exe::STL_GameTree_AllocateBlank();
    object6->field_4.address = addressOf(allocateBlank);
    allocateBlank->field_11 = 1;
    auto* child_419 = object6->field_4.get();
    child_419->field_4.address = addressOf(child_419);
    auto* child_420 = object6->field_4.get();
    child_420->field_0.address = addressOf(child_420);
    auto* child_421 = object6->field_4.get();
    child_421->field_8.address = addressOf(child_421);
    object6->field_8 = 0;
    return self;
}

// 55B690
void STL_InputDeviceRecord_Destroy(Object_29* self) {
    auto* child_4 = self->field_78.field_4.get();
    auto* object = &self->field_78;
    u32 local[2]{};
    exe::STL_IntOnlyTree_EraseRange_N14(object, local, object, *child_4, object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_6C.field_4.get();
    auto* object2 = &self->field_6C;
    exe::STL_StringBitVectorTree_EraseRange_N2C(object2, local, object2, *child_42, object2, child_42);
    exe::free_BF65AC(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    const s32 value_4 = self->field_5C.field_4;
    auto* object3 = &self->field_5C;
    if (value_4 != 0) {
        exe::STL_StringVectorRange_Destroy(value_4, object3->field_8, object3, self);
        exe::free_BF65AC(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    auto* child_43 = self->field_50.field_4.get();
    auto* object4 = &self->field_50;
    exe::STL_IntIntTreeTree_EraseRange_N20(object4, local, object4, *child_43, object4, child_43);
    exe::free_BF65AC(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    const s32 value_42 = self->field_40.field_4;
    auto* object5 = &self->field_40;
    if (value_42 != 0) {
        exe::STL_NativeStringRange_Destroy(value_42, object5->field_8, object5, self);
        exe::free_BF65AC(object5->field_4);
    }
    object5->field_4 = 0;
    object5->field_8 = 0;
    object5->field_C = 0;
    const s32 value_43 = self->field_30.field_4;
    auto* object6 = &self->field_30;
    if (value_43 != 0) {
        exe::STL_NativeStringRange_Destroy(value_43, object6->field_8, object6, self);
        exe::free_BF65AC(object6->field_4);
    }
    object6->field_4 = 0;
    object6->field_8 = 0;
    object6->field_C = 0;
    auto* child_44 = self->field_24.field_4.get();
    auto* object7 = &self->field_24;
    exe::STL_StringScalarTree_EraseRange_N1C(object7, local, object7, *child_44, object7, child_44);
    exe::free_BF65AC(object7->field_4);
    object7->field_4.address = 0;
    object7->field_8 = 0;
    auto* child_45 = self->field_18.field_4.get();
    auto* object8 = &self->field_18;
    exe::STL_StringSensitivityTree_EraseRange_N2C(object8, local, object8, *child_45, object8, child_45);
    exe::free_BF65AC(object8->field_4);
    object8->field_4.address = 0;
    object8->field_8 = 0;
    auto* child_46 = self->field_C.field_4.get();
    auto* object9 = &self->field_C;
    exe::STL_StringDescriptorVectorTree_EraseRange_N28(object9, local, object9, *child_46, object9, child_46);
    exe::free_BF65AC(object9->field_4);
    object9->field_4.address = 0;
    object9->field_8 = 0;
    auto* child_47 = self->field_4.get();
    exe::STL_StringWordVectorTree_EraseRange_N28(self, local, self, *child_47, self, child_47);
    exe::free_BF65AC(self->field_4);
    self->field_4.address = 0;
    self->field_8 = 0;
}

// 55B8B0
void STL_InputDevicePair_Destroy(String* self) {
    exe::STL_InputDeviceRecord_Destroy(advance(self, 8));
    self->destroy();
}

// 55B920
s32 STL_InputDeviceRecord_CopyConstruct(s32 value, s32 arg1) {
    exe::function_559F30(value, arg1);
    exe::function_55A770(value + 12, arg1 + 12);
    exe::function_55A800(value + 24, arg1 + 24);
    exe::STL_Tree_CopyConstruct(value + 36, arg1 + 36);
    exe::STL_CheckedNativeStringVector_CopyConstruct(value + 48, arg1 + 48);
    exe::STL_CheckedNativeStringVector_CopyConstruct(value + 64, arg1 + 64);
    exe::STL_IntScalarTreeMap_CopyConstruct_N20(value + 80, arg1 + 80);
    exe::STL_CheckedStringVectorVector_CopyConstruct(value + 92, arg1 + 92);
    exe::function_55ABD0(value + 108, arg1 + 108);
    exe::STL_Tree_CopyConstruct_557670(value + 120, arg1 + 120);
    return value;
}

// 55BA80
String* STL_InputDevicePair_Construct(String* self, String* string, s32 arg2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_InputDeviceRecord_CopyConstruct(advance(self, 8), arg2);
    return self;
}

// 55C110
s32 STL_InputDeviceMap_Index_N9C(Object_40* self, s32 arg1) {
    s32 lowerBound = exe::STL_InputDeviceMap_LowerBound(self, arg1);
    u32 local[2]{};
    struct { Object_41 part; u8 rest[136]; } local2_{};
    Object_41& local2 = local2_.part;
    checked::checkIterator(self != nullptr);
    if (lowerBound == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, lowerBound + 12)) {
        auto* insertHint = exe::STL_InputDeviceMap_InsertHint(self, local, self, lowerBound, exe::STL_InputDevicePair_Construct(&local2.field_84, arg1, exe::STL_InputDevice_ConstructEmpty(&local2)));
        self = insertHint->field_0.get();
        lowerBound = insertHint->field_4;
        exe::STL_InputDevicePair_Destroy(&local2.field_84);
        exe::STL_InputDeviceRecord_Destroy(&local2);
    }
    checked::checkIteratorNode(addressOf(self), lowerBound);
    return lowerBound + 20;
}

// 5804B0
s32 function_5804B0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 2u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 2)));
}

// 696D40
Object_46* STL_UninitCopy(s32* self, s32* to, Object_46* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 697440
// to polish: 3 places without a name
void STL_CopyBackward(Object_47* object, Object_47* object2, s32 arg3) {
    if (object != object2) {
        Object_48* object3 = pointer<Object_48>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 697990
void STL_Vector_InsertN(Object_49* self, u32, s32 arg2, u32 arg3, Object_50* object) {
    Object_51 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::STL_xlen_throw();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::STL_TagDispatch(self, value5, value_8, value_8);
            exe::STL_CopyBackward(arg2, value5, value_8);
            exe::STL_Fill(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::STL_TagDispatch(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::STL_TagDispatch_697760(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::STL_Fill(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    u32 value8 = u32(s32(maxItems(4)) - value7) >= value ? u32(s32(value) + value7) : 0u;
    const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value8 < u32(value9 + s32(arg3))) {
        const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        value8 = value10 + s32(arg3);
    }
    const s32 allocate2 = exe::STL_allocator_allocate(value8);
    const s32 tagDispatch = exe::STL_TagDispatch_697760(self, exe::STL_UninitCopy(self->field_4, arg2, allocate2, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::STL_UninitCopy(arg2, value_83, tagDispatch, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value11 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value12 = s32(arg3) + value11;
    if (value_42 != 0) exe::free_BF65AC(value_42);
    self->field_C = allocate2 + s32(value8 * 4);
    self->field_8 = allocate2 + value12 * 4;
    self->field_4 = allocate2;
}

// 6A1A20
String* STL_StringWordVectorPair_Construct(String* self, String* string, s32 arg2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_CheckedWordVector_CopyConstruct(advance(self, 8), arg2);
    return self;
}

// 6A44B0
s32 STL_WordVectorMap_Index_N28(Object_62* self, s32 arg1) {
    s32 lowerBound = exe::STL_WordVectorMap_LowerBound(self, arg1);
    u32 local[2]{};
    Object_63 local2{};
    Object_64 local3{};
    checked::checkIterator(self != nullptr);
    if (lowerBound == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, lowerBound + 12)) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        auto* insertHint = exe::STL_WordVectorMap_InsertHint(self, local, self, lowerBound, exe::STL_StringWordVectorPair_Construct(&local3, arg1, &local2));
        self = insertHint->field_0.get();
        lowerBound = insertHint->field_4;
        const s32 value_C = local3.field_C;
        if (value_C != 0) exe::free_BF65AC(value_C);
        auto* sizedStoragePool_4 = local3.sizedStoragePool_4.get();
        local3.field_C = 0;
        local3.field_10 = 0;
        local3.field_14 = 0;
        if (sizedStoragePool_4) {
            const s32 value = local3.field_0 + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value, 1);
        }
        const s32 value_4 = local2.field_4;
        if (value_4 != 0) exe::free_BF65AC(value_4);
    }
    checked::checkIteratorNode(addressOf(self), lowerBound);
    return lowerBound + 20;
}

// 6FAD70
// to polish: 18 places without a name
void ConvexObject_ReadPayload(ConvexObject* self, StructuredNode* structuredNode) {
    Ref<StructuredNode> local2{};
    local2.address = addressOf(structuredNode);
    auto* local22 = local2.get();
    if (exe::StructuredNode_GetControlWord(local22) >= 12u) self->field_8 = exe::StructuredNodeHandle_SkipU32(local22);
    Object_54 local{};
    exe::Unknown_ConvexPayloadArrays_Read(local22, &local.field_8, &local2);
    exe::Unknown_ConvexPayloadArrays_Read_6FA910(local22, &local, &local.field_C);
    exe::ConvexObject_ReadRecord14Array(local22, &local.field_4, &local.field_10);
    auto* child_0 = local.field_0.get();
    if (child_0) {
        const s32 value = addressOf(advance(child_0, -4));
        if (at<s32>(child_0, -4) == 0) {
            exe::free(value);
        }
        else {
            callVirtual(child_0, 0, {3});
        }
    }
    exe::free(local.field_4);
    exe::ConvexObject_ReadVec3Array(local22, &local.field_4, &local.field_14);
    exe::free(local.field_4);
    auto* local23 = local2.get();
    const s32 new_ = addressOf(exe::operator_new((highProductUnsigned(addressOf(local23), 12u) != 0u ? -1 : 0) | s32(addressOf(local23)) * 12));
    auto* child_8 = local.field_8.get();
    Object_57* object = pointer<Object_57>(new_ + 8);
    auto* object2 = as<Object_58>(advance(child_8, 12));
    s32 value2 = 0;
    while (value2 < s32(local2.address)) {
        ++value2;
        at<float>(object, -8) = at<float>(object2, -8);
        object2 = advance(object2, 32);
        object = advance(object, 12);
        at<float>(object, -16) = at<float>(object2, -36);
        at<float>(object, -12) = at<float>(object2, -32);
    }
    if (child_8) {
        const s32 value3 = addressOf(advance(child_8, -4));
        if (at<s32>(child_8, -4) == 0) {
            exe::free(value3);
        }
        else {
            callVirtual(child_8, 0, {3});
        }
    }
    exe::ConvexObject_ComputeBounds(self, new_, local2);
    auto* local24 = local2.get();
    if (s32(addressOf(local24)) > 0) {
        Object_59* object3 = pointer<Object_59>(new_ + 8);
        s32 value4 = 0;
        for (;;) {
            ++value4;
            auto* object4 = advance(object3, 12);
            at<float>(object4, -20) = at<float>(object3, -8) - floatOf(self->field_C.field_4.field_4);
            at<float>(object4, -16) -= self->field_18;
            at<float>(object4, -12) -= self->field_1C;
            local24 = local2.get();
            if (value4 >= s32(addressOf(local24))) break;
            object3 = object4;
        }
    }
    exe::DYN_ConvexHull_Replace(&self->field_C, local24, new_);
    exe::free(new_);
}

// 715B20
Object_68* STL_UninitCopy8(Object_67* self, Object_67* object, Object_68* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 7178C0
// to polish: 4 places without a name
void STL_CopyBackward8(Object_69* object, Object_69* object2, s32 arg3) {
    if (object != object2) {
        Object_70* object3 = pointer<Object_70>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 82A280
// to polish: 8 places without a name
void STL_UninitializedFillN24(Object_43* self, s32 i, Object_44* object, u32, u32, u32) {
    auto* object2 = as<Object_45>(advance(self, 32));
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            at<float>(object2, -28) = object->field_4;
            at<float>(object2, -24) = object->field_8;
            at<float>(object2, -20) = object->field_C;
            at<float>(object2, -16) = object->field_10;
            at<float>(object2, -12) = object->field_14;
            at<float>(object2, -8) = object->field_18;
            at<float>(object2, -4) = object->field_1C;
            object2->field_0 = object->field_20;
        }
        self = advance(self, 36);
        object2 = advance(object2, 36);
    }
}

// BE9A10
s32 StructuredNodeHandle_SkipU32(StructuredNodeHandle* self) {
    auto* child_0 = self->field_0.get();
    return exe::StreamReader_ReadDwordAndDebit(child_0->streamReader_8, &child_0->field_20);
}

// ---- functions whose arguments come in registers
void enter_4080D0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_EdgeHashMap_CopyKeyValue(incoming<DYN*>(c.ecx), incoming<Object_3*>(c.eax)); }); }
void enter_408470(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_EdgeHashMap_CopyValue(incoming<DYN*>(c.ecx), incoming<Object_8*>(c.eax)); }); }
void enter_40DA40(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_PoolAllocator_20_128_PageConstruct(incoming<Object_10*>(c.eax), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::DYN_EdgeHashMap_CopyKeyValue_004080D0), "lanec_physics", "DYN_EdgeHashMap_CopyKeyValue", enter_4080D0},
    {EXE_ROW(fn::other::DYN_EdgeHashMap_Clear_00408340), "lanec_physics", "DYN_EdgeHashMap_Clear", GAME_STDCALL(DYN_EdgeHashMap_Clear)},
    {s32(game::exe::fn::other::DYN_EdgeHashMap_CopyValue_00408470), "lanec_physics", "DYN_EdgeHashMap_CopyValue", enter_408470},
    {s32(game::exe::fn::other::Mit_PoolAllocator_20_128_PageConstruct_0040DA40), "lanec_physics", "Mit_PoolAllocator_20_128_PageConstruct", enter_40DA40},
    {EXE_ROW(fn::shared::makeValueNode), "lanec_physics", "function_4857F0", GAME_STDCALL(function_4857F0)},
    {EXE_ROW(fn::other::STL_StringVectorRange_Destroy_0055A3A0), "lanec_physics", "STL_StringVectorRange_Destroy", GAME_REGISTERS(STL_StringVectorRange_Destroy)},
    {EXE_ROW(fn::camera::STL_InputDevice_ConstructEmpty_0055B520), "lanec_physics", "STL_InputDevice_ConstructEmpty", GAME_MEMBER(STL_InputDevice_ConstructEmpty)},
    {EXE_ROW(fn::camera::STL_InputDeviceRecord_Destroy_0055B690), "lanec_physics", "STL_InputDeviceRecord_Destroy", GAME_MEMBER(STL_InputDeviceRecord_Destroy)},
    {EXE_ROW(fn::camera::STL_InputDevicePair_Destroy_0055B8B0), "lanec_physics", "STL_InputDevicePair_Destroy", GAME_MEMBER(STL_InputDevicePair_Destroy)},
    {EXE_ROW(fn::camera::STL_InputDeviceRecord_CopyConstruct_0055b920), "lanec_physics", "STL_InputDeviceRecord_CopyConstruct", GAME_MEMBER(STL_InputDeviceRecord_CopyConstruct)},
    {EXE_ROW(fn::camera::STL_InputDevicePair_Construct_0055BA80), "lanec_physics", "STL_InputDevicePair_Construct", GAME_MEMBER(STL_InputDevicePair_Construct)},
    {EXE_ROW(fn::inputSettings::ofDevice), "lanec_physics", "STL_InputDeviceMap_Index_N9C", GAME_MEMBER(STL_InputDeviceMap_Index_N9C)},
    {EXE_ROW(fn::scene::fn_5804B0), "lanec_physics", "function_5804B0", GAME_MEMBER(function_5804B0)},
    {EXE_ROW(fn::app::STL_UninitCopy_00696d40), "lanec_physics", "STL_UninitCopy", GAME_REGISTERS(STL_UninitCopy)},
    {EXE_ROW(fn::other::STL_CopyBackward_00697440), "lanec_physics", "STL_CopyBackward", GAME_CDECL(STL_CopyBackward)},
    {EXE_ROW(fn::physics::STL_Vector_InsertN), "lanec_physics", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::STL_StringWordVectorPair_Construct_006A1A20), "lanec_physics", "STL_StringWordVectorPair_Construct", GAME_MEMBER(STL_StringWordVectorPair_Construct)},
    {EXE_ROW(fn::other::STL_WordVectorMap_Index_N28_006A44B0), "lanec_physics", "STL_WordVectorMap_Index_N28", GAME_MEMBER(STL_WordVectorMap_Index_N28)},
    {EXE_ROW(fn::physics::ConvexObject_ReadPayload), "lanec_physics", "ConvexObject_ReadPayload", GAME_MEMBER(ConvexObject_ReadPayload)},
    {EXE_ROW(fn::physics::STL_UninitCopy8), "lanec_physics", "STL_UninitCopy8", GAME_REGISTERS(STL_UninitCopy8)},
    {EXE_ROW(fn::physics::STL_CopyBackward8), "lanec_physics", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::app::STL_UninitializedFillN24_0082A280), "lanec_physics", "STL_UninitializedFillN24", GAME_REGISTERS(STL_UninitializedFillN24)},
    {EXE_ROW(fn::other::BSP_StructuredNodeHandle_SkipU32), "lanec_physics", "StructuredNodeHandle_SkipU32", GAME_MEMBER(StructuredNodeHandle_SkipU32)},
};
extern "C" const x32::Fn k3a_00408340 = GAME_STDCALL(DYN_EdgeHashMap_Clear); extern "C" void k3_00408340(x32::Cpu& c) { k3a_00408340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004857F0 = GAME_STDCALL(function_4857F0); extern "C" void k3_004857F0(x32::Cpu& c) { k3a_004857F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055A3A0 = GAME_REGISTERS(STL_StringVectorRange_Destroy); extern "C" void k3_0055A3A0(x32::Cpu& c) { k3a_0055A3A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055B520 = GAME_MEMBER(STL_InputDevice_ConstructEmpty); extern "C" void k3_0055B520(x32::Cpu& c) { k3a_0055B520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055B690 = GAME_MEMBER(STL_InputDeviceRecord_Destroy); extern "C" void k3_0055B690(x32::Cpu& c) { k3a_0055B690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055B8B0 = GAME_MEMBER(STL_InputDevicePair_Destroy); extern "C" void k3_0055B8B0(x32::Cpu& c) { k3a_0055B8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055B920 = GAME_MEMBER(STL_InputDeviceRecord_CopyConstruct); extern "C" void k3_0055B920(x32::Cpu& c) { k3a_0055B920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055BA80 = GAME_MEMBER(STL_InputDevicePair_Construct); extern "C" void k3_0055BA80(x32::Cpu& c) { k3a_0055BA80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055C110 = GAME_MEMBER(STL_InputDeviceMap_Index_N9C); extern "C" void k3_0055C110(x32::Cpu& c) { k3a_0055C110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005804B0 = GAME_MEMBER(function_5804B0); extern "C" void k3_005804B0(x32::Cpu& c) { k3a_005804B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696D40 = GAME_REGISTERS(STL_UninitCopy); extern "C" void k3_00696D40(x32::Cpu& c) { k3a_00696D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00697440 = GAME_CDECL(STL_CopyBackward); extern "C" void k3_00697440(x32::Cpu& c) { k3a_00697440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A1A20 = GAME_MEMBER(STL_StringWordVectorPair_Construct); extern "C" void k3_006A1A20(x32::Cpu& c) { k3a_006A1A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A44B0 = GAME_MEMBER(STL_WordVectorMap_Index_N28); extern "C" void k3_006A44B0(x32::Cpu& c) { k3a_006A44B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082A280 = GAME_REGISTERS(STL_UninitializedFillN24); extern "C" void k3_0082A280(x32::Cpu& c) { k3a_0082A280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A10 = GAME_MEMBER(StructuredNodeHandle_SkipU32); extern "C" void k3_00BE9A10(x32::Cpu& c) { k3a_00BE9A10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
