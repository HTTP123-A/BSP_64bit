// xscene41c760_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene41c760_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene41c760 {
namespace {
// 41C760
void STL_Pod8Range_UninitializedFillN(Object_15* self, s32 i, Object_16* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 59FB60
s32 function_59FB60(Object_11* self) {
    if (at<u32>(self, 0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (at<u32>(self, 4) == at<u32>(at<u32>(self, 0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return self->field_4 + 8;
}

// 614060
Object_37* STL_IntMap_Find(Object_36* self, Object_37* result, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_38 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_38 local2{};
    Object_38* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    result->field_0.address = object->field_0.address;
    result->field_4.address = addressOf(child_44);
    return result;
}

// 6171B0
void* STL_Map_Subscript(Object_40* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_41 part; u8 rest[4]; } local_{};
    Object_41& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_616640(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    if (!addressOf(self)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(child_4) == at<u32>(u32(addressOf(self)), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return &child_4->field_10;
}

// 658B50
s32 function_658B50(Object_12* self) {
    if (at<u32>(self, 0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (at<u32>(self, 4) == at<u32>(at<u32>(self, 0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return self->field_4 + 8;
}

// 69D610
void STL_UninitFillN20(Object_13* self, s32 i, Object_14* object, u32, u32, u32) {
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

// 724810
s32 STL_MoveWords(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = value2 + arg3;
    if (value != 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 725AA0
void STL_VectorU16_Reserve(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x7FFFFFFF)) exe::function_589620();
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 1) : 0u;
    if (value >= addressOf(bad_alloc_std)) return;
    const s32 result = exe::function_5804B0(bad_alloc_std);
    const s32 value_8 = self->field_8;
    if (at<u32>(self, 4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_42 = self->field_4;
    if (u32(value_42) > at<u32>(self, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value2 = value_8 - value_42 >> 1;
    if (value2 != 0) {
        const s32 value3 = value2 * 2;
        exe::memmove_s(result, value3, value_42, value3);
    }
    const s32 value_43 = self->field_4;
    const s32 value4 = value_43 != 0 ? self->field_8 - value_43 >> 1 : 0;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 2;
    self->field_8 = result + value4 * 2;
}

// 726180
Object_3* STL_Vector_Assign_Words(Object_3* self, Object_3* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 1;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 1) : 0u;
                if (value <= value2) {
                    exe::STL_MoveWords(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 1) * 2;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 1) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 1 : 0;
                    const s32 value6 = value_4 + value5 * 2;
                    exe::STL_MoveWords(value_4, value6, value_42);
                    self->field_8 = exe::STL_MoveWords_724810(value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 1 : 0;
                if (exe::TMPL_Vector_ConstructN(self, value7)) {
                    self->field_8 = exe::STL_MoveWords_724810(object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_725620(self);
    }
    return self;
}

// 731C10
Object_18* GunLoopedEffectTree_LowerBound(GunLoopedEffectTree* self, Object_18* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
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
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_19 local{};
    local.field_4.address = addressOf(child_4);
    local.gunLoopedEffectTree_0.address = addressOf(self);
    Object_19 local2{};
    Object_19* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.gunLoopedEffectTree_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->gunLoopedEffectTree_0.address = object2->gunLoopedEffectTree_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 731EF0
void Gun_StopLoopedEffect(Gun* self, u32 arg1) {
    u32 local2{};
    local2 = arg1;
    auto* gunLoopedEffectTree = &self->parent;
    Object_18 local{};
    exe::GunLoopedEffectTree_LowerBound(gunLoopedEffectTree, &local, &local2);
    auto* gunLoopedEffectTree_0 = local.gunLoopedEffectTree_0.get();
    auto* child_4 = gunLoopedEffectTree->field_4.get();
    if (!addressOf(gunLoopedEffectTree_0) || addressOf(gunLoopedEffectTree_0) != addressOf(gunLoopedEffectTree)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* child_42 = local.field_4.get();
    if (child_42 != child_4) {
        exe::function_4414B0(gunLoopedEffectTree, &local, gunLoopedEffectTree_0, child_42);
        if (self->next == 0) {
            auto* effectReference = &self->field_38;
            auto* pointEffect_0 = effectReference->pointEffect_0.get();
            exe::PointEffect_StopChildren(pointEffect_0);
            pointEffect_0->field_9 = 1;
            exe::EffectReference_AdoptWithoutRetain(effectReference, 0);
        }
    }
}

// 7AE330
Vector3* Vector3_ComponentMin(Vector3* self, Vec3* a, Vec3* b) {
    const float z = a->z;
    float z2 = b->z;
    if (z2 > z) z2 = z;
    const float y = a->y;
    float y2 = b->y;
    if (y2 > y) y2 = y;
    const float x = a->x;
    const float x2 = b->x;
    if (!(x2 > x)) {
        self->field_0 = x2;
        self->field_4 = y2;
        self->field_8 = z2;
        return self;
    }
    self->field_0 = x;
    self->field_4 = y2;
    self->field_8 = z2;
    return self;
}

// 7AE3E0
Vector3* Vector3_ComponentMax(Vector3* self, Vec3* a, Vec3* b) {
    const float z = a->z;
    float z2 = b->z;
    if (z > z2) z2 = z;
    const float y = a->y;
    float y2 = b->y;
    if (y > y2) y2 = y;
    const float x = a->x;
    const float x2 = b->x;
    if (!(x > x2)) {
        self->field_0 = x2;
        self->field_4 = y2;
        self->field_8 = z2;
        return self;
    }
    self->field_0 = x;
    self->field_4 = y2;
    self->field_8 = z2;
    return self;
}

// 804E10
void ReconList_CopyAppend(ReconList* self, Object_32* object) {
    auto* child_4 = object->field_4.get();
    while (child_4) {
        const s32 value_8 = child_4->field_8;
        auto* allocate2 = as<Object_34>(allocate(12u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0.address = 0;
            allocate2->field_4.address = 0;
            allocate2->field_8 = 0;
        }
        allocate2->field_8 = value_8;
        allocate2->field_0.address = self->tail.address;
        if (self->count == 0) {
            self->head.address = addressOf(allocate2);
        }
        else {
            self->tail->field_4.address = addressOf(allocate2);
        }
        self->tail.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->count;
        child_4 = child_4->field_4.get();
    }
}

// 828870
s32 function_828870(Bad_alloc_std* self) {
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

// 82E660
// to polish: 5 places without a name
void STL_FillIdleRecords(Object_25* object, Object_25* object2, Object_25* object3) {
    auto* object4 = as<Object_26>(advance(object, 12));
    u32 local[2]{};
    u32 local2[2]{};
    for (; object != object2; ++object) {
        if (object != object3) {
            s32* p = pointer<s32>(at<s32>(object4, -8));
            exe::function_492A00(object, local, object, *p, object, p);
            exe::function_48D080(object, object3);
        }
        if (addressOf(object4) != addressOf(advance(object3, 12))) {
            auto* child_4 = object4->field_4.get();
            exe::STL_StringScalarTree_EraseRange_N1C(object4, local2, object4, *child_4, object4, child_4);
            exe::function_499680(object4, advance(object3, 12));
        }
        object4->field_C = object3->field_18;
        object4 = advance(object4, 28);
    }
}

// 82EF40
// to polish: 2 places without a name
void STL_UninitializedFillNIdleRecords(Object_27* self, s32 extra, Object_28* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            exe::STL_Tree_CopyConstruct(self, object);
            exe::STL_Tree_CopyConstruct_49DEC0(advance(self, 12), advance(object, 12));
            self->field_18 = object->field_18;
        }
        --extra;
        self = advance(self, 28);
    }
}

// 82F290
s32 STL_UninitializedFillNIdleRecordsWrap(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNIdleRecords(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 28;
}

// 82F560
void STL_Vector_InsertN(Object_29* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { ShipIdleRecord part; u8 rest[4]; } shipIdleRecord_{};
    ShipIdleRecord& shipIdleRecord = shipIdleRecord_.part;
    shipIdleRecord.field_20.address = addressOf(self);
    exe::ShipIdleRecord_CopyConstruct(&shipIdleRecord, arg4);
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
        if (u32(s32(maxItems(28)) - value_42) < arg3) exe::function_82B970();
        s32 value_43 = self->field_4;
        if (value_43 != 0) {
            const s32 value6 = self->field_8 - value_43;
            const s32 value7 = value6 / 28;
            value_43 = value7;
        }
        if (value >= u32(value_43 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const s32 value8 = value_8 - arg2;
            shipIdleRecord.field_1C = value_8;
            const u32 value9 = value8 / 28;
            const s32 value10 = arg3 * 8;
            if (value9 >= arg3) {
                const s32 value11 = (value10 - s32(arg3)) * 4;
                const s32 value12 = value_8 - value11;
                self->field_8 = exe::function_82F480(self, value12, value_8, value_8);
                exe::function_82EDB0(arg2, value12, shipIdleRecord.field_1C);
                exe::STL_FillIdleRecords(arg2, value11 + arg2, &shipIdleRecord);
            }
            else {
                const s32 value13 = (value10 - s32(arg3)) * 4;
                exe::function_82F480(self, arg2, value_8, value13 + arg2);
                const s32 value14 = self->field_8 - arg2;
                const s32 value15 = value14 / 28;
                exe::STL_UninitializedFillNIdleRecordsWrap(self, self->field_8, s32(arg3) - value15, &shipIdleRecord);
                self->field_8 += value13;
                exe::STL_FillIdleRecords(arg2, self->field_8 - value13, &shipIdleRecord);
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
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_47C090(self) + s32(arg3));
            }
            const s32 result = exe::function_828870(bad_alloc_std);
            const s32 value_45 = self->field_4;
            part<u8>(shipIdleRecord.field_1C, 0) = 0;
            const s32 result2 = exe::STL_UninitializedFillNIdleRecordsWrap(self, exe::STL_UninitializedCopyIdleRecords(value_45, arg2, result, self, result, shipIdleRecord.field_1C), arg3, &shipIdleRecord);
            const s32 value_82 = self->field_8;
            part<u8>(shipIdleRecord.field_1C, 0) = 0;
            exe::STL_UninitializedCopyIdleRecords(arg2, value_82, result2, self, result2, shipIdleRecord.field_1C);
            s32 value_46 = self->field_4;
            if (value_46 != 0) {
                const s32 value19 = self->field_8 - value_46;
                const s32 value20 = value19 / 28;
                value_46 = value20;
            }
            const s32 value21 = s32(arg3) + value_46;
            const s32 value_47 = self->field_4;
            if (value_47 != 0) {
                exe::function_82F260(value_47, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
            self->field_8 = result + value21 * 28;
            self->field_4 = result;
        }
    }
    exe::ShipIdleRecord_Destruct(&shipIdleRecord);
}

// 85BF90
float Aabb_PointDistanceSquared(Aabb* self, Vec3* to, Vec3* to2) {
    const float lo = self->lo;
    const float x = to->x - lo;
    float x2{};
    if (x > 0.0f) {
        x2 = x * x;
    }
    else {
        const float x3 = lo - to2->x;
        x2 = !(x3 > 0.0f) ? 0.0f : x3 * x3;
    }
    const float x_4 = self->field_4;
    const float x4 = to->y - x_4;
    float x5{};
    if (x4 > 0.0f) {
        x5 = x4 * x4;
    }
    else {
        const float x6 = x_4 - to2->y;
        x5 = !(x6 > 0.0f) ? 0.0f : x6 * x6;
    }
    const float x_8 = self->field_8;
    float x7 = to->z - x_8;
    float x8{};
    if (!(x7 > 0.0f)) {
        x7 = x_8 - to2->z;
        if (!(x7 > 0.0f)) {
            x8 = 0.0f;
            return x5 + x2 + x8;
        }
    }
    x8 = x7 * x7;
    return x5 + x2 + x8;
}

// 8E9790
String* STL_PowerupRandomNameMapValue_Construct(String* self, String* string, s32 arg2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_CheckedNativeStringVector_CopyConstruct(advance(self, 8), arg2);
    return self;
}

// B40E00
void MaterialPassPairs_Resize(MaterialPassPairs* self, s32 arg1) {
    if (arg1 > self->field_8) exe::MaterialPassPairs_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        Object_45* object = pointer<Object_45>(self->field_0 + i * 8);
        if (object) {
            object->field_0 = 0;
            object->field_4 = 0;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// B47A30
void VertexElementArray_Reserve(VertexElementArray* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    auto* new_ = exe::operator_new(capacity * 20);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_9>(&child_0->items_0[i]);
            object->items_0[i].field_0 = child_0->items_0[i].field_0;
            object->items_0[i].field_4 = object2->field_4;
            object->items_0[i].field_8 = object2->field_8;
            object->items_0[i].field_C = object2->field_C;
            object->items_0[i].field_10 = object2->field_10;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = capacity;
}

// B47D90
void NativeVertexElementArray_Append(VertexElementArray* self, Object_10* actualRecord) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::VertexElementArray_Reserve(self, value);
    }
    auto* object = &self->field_0->items_0[self->field_4];
    if (object) {
        object->field_0 = actualRecord->field_0;
        object->field_4 = actualRecord->field_4;
        object->field_8 = actualRecord->field_8;
        object->field_C = actualRecord->field_C;
        object->field_10 = actualRecord->field_10;
    }
    ++self->field_4;
}

// B79010
s32 STL_AnimationNameTree_NewNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_AnimationNameTree_InitializeNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::STL_Pod8Range_UninitializedFillN), "lanec_scene", "STL_Pod8Range_UninitializedFillN", GAME_REGISTERS(STL_Pod8Range_UninitializedFillN)},
    {EXE_ROW(fn::menu::fn_59FB60), "lanec_scene", "function_59FB60", GAME_MEMBER(function_59FB60)},
    {EXE_ROW(fn::other::STL_IntMap_Find), "lanec_scene", "STL_IntMap_Find", GAME_MEMBER(STL_IntMap_Find)},
    {EXE_ROW(fn::script::STL_Map_Subscript_006171B0), "lanec_scene", "STL_Map_Subscript", GAME_MEMBER(STL_Map_Subscript)},
    {EXE_ROW(fn::menu::fn_658B50), "lanec_scene", "function_658B50", GAME_MEMBER(function_658B50)},
    {EXE_ROW(fn::app::STL_UninitFillN20_0069d610), "lanec_scene", "STL_UninitFillN20", GAME_REGISTERS(STL_UninitFillN20)},
    {EXE_ROW(fn::other::STL_MoveWords_00724810), "lanec_scene", "STL_MoveWords", GAME_STDCALL(STL_MoveWords)},
    {EXE_ROW(fn::other::STL_VectorU16_Reserve_00725aa0), "lanec_scene", "STL_VectorU16_Reserve", GAME_MEMBER(STL_VectorU16_Reserve)},
    {EXE_ROW(fn::other::STL_Vector_Assign_Words_00726180), "lanec_scene", "STL_Vector_Assign_Words", GAME_MEMBER(STL_Vector_Assign_Words)},
    {EXE_ROW(fn::weapons::BSP_GunLoopedEffectTree_LowerBound), "lanec_scene", "GunLoopedEffectTree_LowerBound", GAME_MEMBER(GunLoopedEffectTree_LowerBound)},
    {EXE_ROW(fn::gun::stopLoopedEffect), "lanec_scene", "Gun_StopLoopedEffect", GAME_MEMBER(Gun_StopLoopedEffect)},
    {EXE_ROW(fn::other::BSP_Vector3_ComponentMin_007ae330), "lanec_scene", "Vector3_ComponentMin", GAME_REGISTERS(Vector3_ComponentMin)},
    {EXE_ROW(fn::other::BSP_Vector3_ComponentMax_007ae3e0), "lanec_scene", "Vector3_ComponentMax", GAME_REGISTERS(Vector3_ComponentMax)},
    {EXE_ROW(fn::scene::ReconList_CopyAppend), "lanec_scene", "ReconList_CopyAppend", GAME_MEMBER(ReconList_CopyAppend)},
    {EXE_ROW(fn::ships::fn_828870), "lanec_scene", "function_828870", GAME_MEMBER(function_828870)},
    {EXE_ROW(fn::other::STL_FillIdleRecords_0082E660), "lanec_scene", "STL_FillIdleRecords", GAME_CDECL(STL_FillIdleRecords)},
    {EXE_ROW(fn::app::STL_UninitializedFillNIdleRecords_0082EF40), "lanec_scene", "STL_UninitializedFillNIdleRecords", GAME_REGISTERS(STL_UninitializedFillNIdleRecords)},
    {EXE_ROW(fn::app::STL_UninitializedFillNIdleRecordsWrap_0082F290), "lanec_scene", "STL_UninitializedFillNIdleRecordsWrap", GAME_MEMBER(STL_UninitializedFillNIdleRecordsWrap)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0082F560), "lanec_scene", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::BSP_Aabb_PointDistanceSquared), "lanec_scene", "Aabb_PointDistanceSquared", GAME_REGISTERS(Aabb_PointDistanceSquared)},
    {EXE_ROW(fn::other::STL_PowerupRandomNameMapValue_Construct_008E9790), "lanec_scene", "STL_PowerupRandomNameMapValue_Construct", GAME_MEMBER(STL_PowerupRandomNameMapValue_Construct)},
    {EXE_ROW(fn::scene::MaterialPassPairs_Resize), "lanec_scene", "MaterialPassPairs_Resize", GAME_MEMBER(MaterialPassPairs_Resize)},
    {EXE_ROW(fn::render::BSP_VertexElementArray_Reserve), "lanec_scene", "VertexElementArray_Reserve", GAME_MEMBER(VertexElementArray_Reserve)},
    {EXE_ROW(fn::scene::NativeVertexElementArray_Append), "lanec_scene", "NativeVertexElementArray_Append", GAME_MEMBER(NativeVertexElementArray_Append)},
    {EXE_ROW(fn::scene::STL_AnimationNameTree_NewNode), "lanec_scene", "STL_AnimationNameTree_NewNode", GAME_STDCALL(STL_AnimationNameTree_NewNode)},
};
extern "C" const x32::Fn k3a_0082EF40 = GAME_REGISTERS(STL_UninitializedFillNIdleRecords); extern "C" void k3_0082EF40(x32::Cpu& c) { k3a_0082EF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059FB60 = GAME_MEMBER(function_59FB60); extern "C" void k3_0059FB60(x32::Cpu& c) { k3a_0059FB60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00614060 = GAME_MEMBER(STL_IntMap_Find); extern "C" void k3_00614060(x32::Cpu& c) { k3a_00614060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006171B0 = GAME_MEMBER(STL_Map_Subscript); extern "C" void k3_006171B0(x32::Cpu& c) { k3a_006171B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00658B50 = GAME_MEMBER(function_658B50); extern "C" void k3_00658B50(x32::Cpu& c) { k3a_00658B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0069D610 = GAME_REGISTERS(STL_UninitFillN20); extern "C" void k3_0069D610(x32::Cpu& c) { k3a_0069D610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00724810 = GAME_STDCALL(STL_MoveWords); extern "C" void k3_00724810(x32::Cpu& c) { k3a_00724810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725AA0 = GAME_MEMBER(STL_VectorU16_Reserve); extern "C" void k3_00725AA0(x32::Cpu& c) { k3a_00725AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726180 = GAME_MEMBER(STL_Vector_Assign_Words); extern "C" void k3_00726180(x32::Cpu& c) { k3a_00726180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AE330 = GAME_REGISTERS(Vector3_ComponentMin); extern "C" void k3_007AE330(x32::Cpu& c) { k3a_007AE330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AE3E0 = GAME_REGISTERS(Vector3_ComponentMax); extern "C" void k3_007AE3E0(x32::Cpu& c) { k3a_007AE3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828870 = GAME_MEMBER(function_828870); extern "C" void k3_00828870(x32::Cpu& c) { k3a_00828870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E660 = GAME_CDECL(STL_FillIdleRecords); extern "C" void k3_0082E660(x32::Cpu& c) { k3a_0082E660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F290 = GAME_MEMBER(STL_UninitializedFillNIdleRecordsWrap); extern "C" void k3_0082F290(x32::Cpu& c) { k3a_0082F290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F560 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0082F560(x32::Cpu& c) { k3a_0082F560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E9790 = GAME_MEMBER(STL_PowerupRandomNameMapValue_Construct); extern "C" void k3_008E9790(x32::Cpu& c) { k3a_008E9790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B47A30 = GAME_MEMBER(VertexElementArray_Reserve); extern "C" void k3_00B47A30(x32::Cpu& c) { k3a_00B47A30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
