// xscene4193e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4193e0_calls.h"

namespace game::xscene4193e0 {
namespace {
// 4193E0
float Vector3f_LengthSquared(Vector3f* self) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    const float x_8 = self->field_8;
    return x_0 * x_0 + x_4 * x_4 + x_8 * x_8;
}

// 453F40
bool Vector3_ExactEquals(Vector3* self, Vec3* b) {
    if (self->field_0 == b->x && self->field_4 == b->y && self->field_8 == b->z) return true;
    return false;
}

// 4E7BB0
SoundSampleReference* SoundSampleReference_Assign(SoundSampleReference* self, Ref<Object_7>* to) {
    auto* to2 = (*to).get();
    auto* child_0 = self->field_0.get();
    if (child_0 != to2) {
        self->field_0.address = addressOf(to2);
        hold(to2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

// 54D4C0
VoiceSoundReference* VoiceSoundReference_Assign(VoiceSoundReference* self, Ref<Object_9>* to) {
    auto* to2 = (*to).get();
    auto* child_0 = self->field_0.get();
    if (child_0 != to2) {
        self->field_0.address = addressOf(to2);
        hold(to2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

// 58AAC0
Object_1* STL_VectorU16_CopyConstruct(Object_1* self, Object_2* src) {
    const s32 value_4 = src->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(src->field_8 - value_4 >> 1) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x7FFFFFFF)) exe::function_589620();
    const s32 result = exe::function_5804B0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 2;
    const s32 value_8 = src->field_8;
    const s32 value_42 = src->field_4;
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 59BEB0
void function_59BEB0(Ref<Object_35>* self) {
    auto* object = (*self).get();
    if (object) {
        callVirtual(object, 1, {1});
        (*self).address = 0;
    }
}

// 658A60
s32 function_658A60(Object_22* self) {
    return self->field_4 + 8;
}

// 69E810
s32* STL_IntStringPair_CopyConstruct(s32* self, s32* to) {
    auto* string = as<String>(self + 1);
    auto* string2 = as<String>(to + 1);
    *self = *to;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return self;
}

// 6A2310
Object_32* STL_DwordVectorRange_TransferToEmpty(Object_31* self, Object_31* object, Object_32* object2, u32, u32, u32) {
    Object_33 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::STL_CheckedDwordVector_CopyConstruct(object2, &local);
        const s32 value_4 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_4;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    const s32 value_42 = local.field_4;
    if (value_42 != 0) exe::free(value_42);
    return object2;
}

// 7267B0
void STL_ConstructGeomMeshElement(GeomMeshElement* self, Object_5* object) {
    if (!self) return;
    self->vtable = kTable_GeomMeshElement;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->shape = object->field_C;
    exe::STL_VectorU16_CopyConstruct(&self->field_10, &object->field_10);
    self->lows = object->field_20;
    self->highs = object->field_24;
    self->field_28 = object->field_28;
}

// 726B10
void STL_UninitFillN_GeomMeshElements(s32 value, s32 extra, s32 arg1, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        exe::STL_ConstructGeomMeshElement(value, arg1);
        --extra;
        value += 44;
    }
}

// 7E0F20
void PlaneNeighbours_AppendObserved(PlaneNeighbours* self, Observer* observer) {
    exe::Observer_RegisterPair(observer, self);
    const u32 value_1C = self->field_1C;
    if (self->field_18 == value_1C) {
        const u32 value = value_1C * 2 + 2;
        self->field_1C = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* p = new_;
        for (u32 i = 0u; i < self->field_18; ++i) {
            if (p) p[i] = self->field_14.get()[i];
        }
        auto* child_14 = self->field_14.get();
        if (child_14) exe::free_BF6989(child_14);
        self->field_14.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Observer>>(self->field_14.get() + s32(self->field_18));
    if (p2) (*p2).address = addressOf(observer);
    ++self->field_18;
}

// 876A10
s32 DamageableSection_Allocate(DamageableSection* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 48u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, 0xe03cc0);
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 48)));
}

// 87A580
void STL_xlen_throw_87A580() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, 0xd83f98);
    return;
}

// 8E9700
// to polish: 3 places without a name
void STL_PowerupRandomNameMapValue_Destroy(String* self) {
    const s32 value = at<s32>(self, 12);
    auto* pooledStringList = as<PooledStringList>(advance(self, 8));
    if (value != 0) {
        exe::STL_NativeStringRange_Destroy(value, pooledStringList->field_8, pooledStringList, self);
        exe::free(pooledStringList->field_4);
    }
    pooledStringList->field_4.address = 0;
    pooledStringList->field_8 = 0;
    pooledStringList->field_C = 0;
    self->destroy();
}

// 90CA30
// to polish: 2 places without a name
Object_25* function_90CA30(Object_24* self, Object_25* object, s32 arg2, Object_26* object2, s32 arg4, Object_26* object3) {
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = object2 + (s32(addressOf(child_8) - addressOf(object3)) >> 3);
        Object_27* object5 = pointer<Object_27>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; ++object3) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3)) + 4) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}

// 92CBF0
void function_92CBF0(Object_28* object, Object_28* object2, Object_28* object3) {
    for (; object != object2; object = advance(object, 20)) {
        object3->field_0 = object->field_0;
        object3->field_4 = object->field_4;
        object3->field_8 = object->field_8;
        object3->field_C = object->field_C;
        object3->field_10 = object->field_10;
        object3 = advance(object3, 20);
    }
}

// 92F080
Object_28* function_92F080(Object_28* object, Object_28* object2, Object_28* object3) {
    exe::function_92CBF0(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 20;
    return advance(object3, value * 20);
}

// 92FE70
Object_30* function_92FE70(Object_29* self, Object_30* object, s32 arg2, Object_28* object2, s32 arg4, Object_28* object3) {
    if (object2 != object3) self->field_8.address = addressOf(exe::function_92F080(object3, self->field_8, object2));
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}

// 931760
void function_931760(Object_23* self, Object_23* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// A84680
// to polish: 7 places without a name
SoundResourceCacheRecord* SoundResourceCacheRecord_Assign_Provisional(SoundResourceCacheRecord* self, String* source) {
    as<String>(self)->assign(*source);
    auto* pooledStringList = as<PooledStringList>(advance(source, 8));
    auto* pooledStringList2 = &self->field_8;
    if (pooledStringList2 != pooledStringList) {
        auto* child_4 = pooledStringList->field_4.get();
        const s32 child_42 = *child_4;
        exe::PooledStringList_ClearStorage(pooledStringList2);
        exe::RenderAliasList_InsertRange(pooledStringList2, pooledStringList2, *pooledStringList2->field_4.get(), pooledStringList, child_42, pooledStringList, child_4, child_4);
    }
    self->field_8.field_C = at<s32>(source, 20);
    self->field_18 = at<s32>(source, 24);
    self->field_1C = at<s32>(source, 28);
    self->field_20 = at<s32>(source, 32);
    self->field_24 = at<s32>(source, 36);
    self->field_28 = at<s32>(source, 40);
    return self;
}

// ACEF10
s32 STL_allocator_allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 44u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, 0xe03cc0);
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 44)));
}

// AD1810
void STL_xlen_throw_AD1810() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, 0xd83f98);
    return;
}

// AF4110
void ParticleParameterBuilder_ReleaseKeys(ParticleParameterBuilder* self) {
    exe::free_BF6989(self->field_0);
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
}

// B7F220
// to polish: 2 places without a name
ResourceNameTree* ResourceNameTree_ConstructNode(ResourceNameTree* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = &self->field_C;
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

x32::Rep rows[] = {
    {0x4193E0, "lanec_scene", "Vector3f_LengthSquared", GAME_MEMBER(Vector3f_LengthSquared)},
    {0x453F40, "lanec_scene", "Vector3_ExactEquals", GAME_MEMBER(Vector3_ExactEquals)},
    {0x4E7BB0, "lanec_scene", "SoundSampleReference_Assign", GAME_MEMBER(SoundSampleReference_Assign)},
    {0x54D4C0, "lanec_scene", "VoiceSoundReference_Assign", GAME_MEMBER(VoiceSoundReference_Assign)},
    {0x58AAC0, "lanec_scene", "STL_VectorU16_CopyConstruct", GAME_MEMBER(STL_VectorU16_CopyConstruct)},
    {0x59BEB0, "lanec_scene", "function_59BEB0", GAME_MEMBER(function_59BEB0)},
    {0x658A60, "lanec_scene", "function_658A60", GAME_MEMBER(function_658A60)},
    {0x69E810, "lanec_scene", "STL_IntStringPair_CopyConstruct", GAME_MEMBER(STL_IntStringPair_CopyConstruct)},
    {0x6A2310, "lanec_scene", "STL_DwordVectorRange_TransferToEmpty", GAME_REGISTERS(STL_DwordVectorRange_TransferToEmpty)},
    {0x7267B0, "lanec_scene", "STL_ConstructGeomMeshElement", GAME_REGISTERS(STL_ConstructGeomMeshElement)},
    {0x726B10, "lanec_scene", "STL_UninitFillN_GeomMeshElements", GAME_REGISTERS(STL_UninitFillN_GeomMeshElements)},
    {0x7E0F20, "lanec_scene", "PlaneNeighbours_AppendObserved", GAME_MEMBER(PlaneNeighbours_AppendObserved)},
    {0x876A10, "lanec_scene", "DamageableSection_Allocate", GAME_MEMBER(DamageableSection_Allocate)},
    {0x87A580, "lanec_scene", "STL_xlen_throw_87A580", GAME_STDCALL(STL_xlen_throw_87A580)},
    {0x8E9700, "lanec_scene", "STL_PowerupRandomNameMapValue_Destroy", GAME_MEMBER(STL_PowerupRandomNameMapValue_Destroy)},
    {0x90CA30, "lanec_scene", "function_90CA30", GAME_MEMBER(function_90CA30)},
    {0x92CBF0, "lanec_scene", "function_92CBF0", GAME_CDECL(function_92CBF0)},
    {0x92F080, "lanec_scene", "function_92F080", GAME_CDECL(function_92F080)},
    {0x92FE70, "lanec_scene", "function_92FE70", GAME_MEMBER(function_92FE70)},
    {0x931760, "lanec_scene", "function_931760", GAME_REGISTERS(function_931760)},
    {0xA84680, "lanec_scene", "SoundResourceCacheRecord_Assign_Provisional", GAME_MEMBER(SoundResourceCacheRecord_Assign_Provisional)},
    {0xACEF10, "lanec_scene", "STL_allocator_allocate", GAME_MEMBER(STL_allocator_allocate)},
    {0xAD1810, "lanec_scene", "STL_xlen_throw_AD1810", GAME_STDCALL(STL_xlen_throw_AD1810)},
    {0xAF4110, "lanec_scene", "ParticleParameterBuilder_ReleaseKeys", GAME_MEMBER(ParticleParameterBuilder_ReleaseKeys)},
    {0xB7F220, "lanec_scene", "ResourceNameTree_ConstructNode", GAME_MEMBER(ResourceNameTree_ConstructNode)},
};
const bool installed = install(rows);
}  // namespace
}
