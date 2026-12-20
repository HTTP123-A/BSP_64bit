// xships4b4b40_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships4b4b40_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4b4b40 {
namespace {
// 4B4B40
s32 function_4B4B40(s32 value) {
    return table_E08214[value];
}

// 58BCD0
void STL_MissionObjectiveTree_EraseSubtree(s32 value, Object_17* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::STL_MissionObjectiveTree_EraseSubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::STL_MissionObjectivePair_DestroyStrings(&object->field_C);
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 61D5C0
void STL_PushHeap_Int(s32* self, s32 extra, s32 arg1, s32 arg2) {
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    if (arg1 >= extra) {
        self[extra] = arg2;
        return;
    }
    for (;;) {
        const s32 value3 = self[value2];
        if (value3 >= arg2) break;
        self[extra] = value3;
        const s32 value4 = value2 - 1;
        const s32 value5 = value4 - (value4 >> 31) >> 1;
        if (arg1 >= value2) {
            self[value2] = arg2;
            return;
        }
        extra = value2;
        value2 = value5;
    }
    value2 = extra;
    self[value2] = arg2;
}

// 61E900
// to polish: 21 places without a name
void STL_Median_Int(Object_20* self, Object_21* object, s32* to) {
    const s32 value = s32(addressOf(to) - addressOf(self)) >> 2;
    if (value <= 40) {
        const s32 value_0 = object->field_0;
        const s32 value_02 = self->field_0;
        if (value_0 < value_02) {
            object->field_0 = value_02;
            self->field_0 = value_0;
        }
        const s32 to2 = *to;
        const s32 value_03 = object->field_0;
        if (to2 < value_03) {
            *to = value_03;
            object->field_0 = to2;
        }
        const s32 value_04 = object->field_0;
        const s32 value_05 = self->field_0;
        if (value_04 < value_05) {
            object->field_0 = value_05;
            self->field_0 = value_04;
        }
    }
    else {
        const s32 value2 = value + 1;
        const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
        const s32 value_06 = self->field_0;
        const s32 value4 = value3 * 8;
        const s32 value5 = value3 * 4;
        const s32 value6 = at<s32>(self, value5);
        if (value6 < value_06) {
            at<s32>(self, value5) = value_06;
            self->field_0 = value6;
        }
        const s32 value7 = at<s32>(self, value4);
        const s32 value8 = at<s32>(self, value5);
        if (value7 < value8) {
            at<s32>(self, value4) = value8;
            at<s32>(self, value5) = value7;
        }
        const s32 value9 = at<s32>(self, value5);
        const s32 value_07 = self->field_0;
        if (value9 < value_07) {
            at<s32>(self, value5) = value_07;
            self->field_0 = value9;
        }
        const s32 value_08 = object->field_0;
        s32* p = pointer<s32>(s32(addressOf(object)) - value5);
        const s32 p2 = *p;
        if (value_08 < p2) {
            object->field_0 = p2;
            *p = value_08;
        }
        const s32 value10 = at<s32>(object, value5);
        const s32 value_09 = object->field_0;
        if (value10 < value_09) {
            at<s32>(object, value5) = value_09;
            object->field_0 = value10;
        }
        const s32 value_010 = object->field_0;
        const s32 p3 = *p;
        if (value_010 < p3) {
            object->field_0 = p3;
            *p = value_010;
        }
        s32* p4 = pointer<s32>(s32(addressOf(to)) - value5);
        const s32 p42 = *p4;
        s32* p5 = pointer<s32>(s32(addressOf(to)) - value4);
        const s32 p52 = *p5;
        if (p42 < p52) {
            *p4 = p52;
            *p5 = p42;
        }
        const s32 to3 = *to;
        const s32 p43 = *p4;
        if (to3 < p43) {
            *to = p43;
            *p4 = to3;
        }
        const s32 p44 = *p4;
        const s32 p53 = *p5;
        if (p44 < p53) {
            *p4 = p53;
            *p5 = p44;
        }
        const s32 value_011 = object->field_0;
        const s32 value11 = at<s32>(self, value5);
        if (value_011 < value11) {
            object->field_0 = value11;
            at<s32>(self, value5) = value_011;
        }
        const s32 p45 = *p4;
        const s32 value_012 = object->field_0;
        if (p45 < value_012) {
            *p4 = value_012;
            object->field_0 = p45;
        }
        const s32 value_013 = object->field_0;
        const s32 value12 = at<s32>(self, value5);
        if (value_013 < value12) {
            object->field_0 = value12;
            at<s32>(self, value5) = value_013;
        }
    }
}

// 61EA30
// to polish: 4 places without a name
void STL_MakeHeap_Int(Object_22* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    s32 value2 = value - (value >> 31) >> 1;
    s32 value3 = value2 * 2 + 2;
    s32 value4{};
    while (value2 > 0) {
        const s32 value5 = at<s32>(self, value2 * 4 + -4);
        --value2;
        value3 -= 2;
        s32 value6{};
        if (value3 >= value) {
            value6 = value3;
            value4 = value2;
        }
        else {
            value6 = value3;
            s32 value7 = value2;
            for (;;) {
                if (self->items_0[value6] >= at<s32>(self, value6 * 4 + -4)) {
                    value4 = value6;
                }
                else {
                    value4 = value6 - 1;
                }
                self->items_0[value7] = self->items_0[value4];
                value6 = value4 * 2 + 2;
                if (value6 >= value) break;
                value7 = value4;
            }
        }
        if (value6 == value) {
            self->items_0[value4] = at<s32>(self, value * 4 + -4);
            value4 = value - 1;
        }
        exe::STL_PushHeap_Int(self, value4, value2, value5);
    }
}

// 61EAB0
// to polish: 8 places without a name
void STL_InsertionSort_Int(Object_23* self, Object_23* object, u32) {
    if (self != object) {
        const s32 value = 4 - s32(addressOf(self));
        Object_23* object2{};
        for (auto* object3 = advance(self, 4); object3 != object; ++object3) {
            const s32 value_0 = object3->field_0;
            if (value_0 >= self->field_0) {
                s32 value2 = at<s32>(object3, -4);
                auto* object4 = advance(object3, -4);
                if (value_0 >= value2) {
                    object4 = object3;
                }
                else {
                    auto* object5 = object3;
                    for (;;) {
                        object5->field_0 = value2;
                        value2 = at<s32>(object4, -4);
                        object2 = advance(object4, -4);
                        if (value_0 >= value2) break;
                        object5 = object4;
                        object4 = object2;
                    }
                }
                object4->field_0 = value_0;
            }
            else {
                const s32 value3 = s32(addressOf(advance(object3, value + -4))) >> 2;
                if (value3 > 0) {
                    const s32 value4 = value3 * 4;
                    exe::memmove_s(s32(addressOf(object3)) - value4 + 4, value4, self, value4);
                }
                self->field_0 = value_0;
            }
        }
    }
}

// 61EF80
// to polish: 13 places without a name
Object_24* STL_UnguardedPartition_Int(Object_24* self, Object_25* object, Object_26* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 2;
    auto* object3 = advance(object, (value - (value >> 31) >> 1) * 4);
    exe::STL_Median_Int(object, object3, advance(object2, -4));
    auto* object4 = as<Object_26>(&object3->field_4);
    for (; object < object3; object3 = advance(object3, -4)) {
        const s32 value2 = at<s32>(object3, -4);
        const s32 value_0 = object3->field_0;
        if (value_0 > value2 || value_0 < value2) break;
    }
    if (object4 < object2) {
        const s32 value_02 = object3->field_0;
        do {
            const s32 value_03 = object4->field_0;
            if (value_02 > value_03 || value_02 < value_03) break;
            ++object4;
        } while (object4 < object2);
    }
    auto* object5 = object4;
    auto* object6 = object3;
    s32 value_04{};
    s32 value_05{};
    s32 value3{};
    s32 value4{};
    s32 value_06{};
    s32 value_07{};
    for (;;) {
        for (; object4 < object2; ++object4) {
            value_07 = object4->field_0;
            value_05 = object3->field_0;
            if (value_07 <= value_05) {
                if (value_07 < value_05) break;
                value_06 = object5->field_0;
                object5->field_0 = value_07;
                object4->field_0 = value_06;
                ++object5;
            }
        }
        bool yes = object6 != object;
        if (object6 > object) {
            do {
                value4 = at<s32>(object6, -4);
                value_04 = object3->field_0;
                if (value_04 <= value4) {
                    if (value_04 < value4) break;
                    value3 = at<s32>(object3, -4);
                    object3 = advance(object3, -4);
                    object3->field_0 = at<s32>(object6, -4);
                    at<s32>(object6, -4) = value3;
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
                    const s32 value_08 = object6->field_0;
                    object6->field_0 = object3->field_0;
                    object3->field_0 = value_08;
                }
                const s32 value_09 = object3->field_0;
                auto* object7 = advance(object5, -4);
                object3->field_0 = at<s32>(object5, -4);
                object7->field_0 = value_09;
                object5 = object7;
            }
            else {
                const s32 value_010 = object4->field_0;
                object4->field_0 = object6->field_0;
                object6->field_0 = value_010;
                ++object4;
            }
        }
        else {
            if (object4 == object2) {
                self->field_4.address = addressOf(object5);
                self->field_0.address = addressOf(object3);
                return self;
            }
            if (object5 != object4) {
                const s32 value_011 = object3->field_0;
                object3->field_0 = object5->field_0;
                object5->field_0 = value_011;
            }
            const s32 value_012 = object3->field_0;
            object3->field_0 = object4->field_0;
            ++object5;
            object3 = advance(object3, 4);
            auto* object8 = advance(object4, 4);
            object4->field_0 = value_012;
            object4 = object8;
        }
    }
}

// 61F7E0
// to polish: 5 places without a name
void STL_SortHeap_Int(Object_27* self, s32 extra) {
    s32 value{};
    for (s32 i = extra - s32(addressOf(self)); i >> 2 > 1; i -= 4) {
        const s32 value2 = at<s32>(self, i + -4);
        at<s32>(self, i + -4) = self->items_0[0];
        const s32 value3 = i - 4 >> 2;
        bool yes = value3 != 2;
        if (value3 <= 2) {
            value = 0;
        }
        else {
            s32 value4 = 2;
            s32 value5 = 0;
            for (;;) {
                if (self->items_0[value4] >= at<s32>(self, value4 * 4 + -4)) {
                    value = value4;
                }
                else {
                    value = value4 - 1;
                }
                self->items_0[value5] = self->items_0[value];
                value4 = value * 2 + 2;
                yes = value4 != value3;
                if (value4 >= value3) break;
                value5 = value;
            }
        }
        if (!yes) {
            self->items_0[value] = at<s32>(self, value3 * 4 + -4);
            value = value3 - 1;
        }
        exe::STL_PushHeap_Int(self, value, 0, value2);
    }
}

// 623170
void STL_IntroSortLoop(s32 value, s32 extra, s32 arg1) {
    s32 value2 = extra - value >> 2;
    Object_28 local{};
    if (value2 <= 32) {
        if (value2 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::STL_UnguardedPartition_Int(&local, value, extra);
            const s32 value_4 = local.field_4;
            const s32 value3 = arg1 - (arg1 >> 31) >> 1;
            const s32 value_0 = local.field_0;
            arg1 = value3 + (value3 - (value3 >> 31) >> 1);
            if (s32((value_0 - value) & 0xFFFFFFFCu) >= s32((extra - value_4) & 0xFFFFFFFCu)) {
                exe::STL_IntroSortLoop(value_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::STL_IntroSortLoop(value, value_0, arg1);
                value = value_4;
            }
            value2 = extra - value >> 2;
        } while (value2 > 32);
        if (!leave) {
            if (value2 <= 1) return;
        }
        else {
            if (value2 > 32) {
                if (s32((extra - value) & 0xFFFFFFFCu) > 4) exe::STL_MakeHeap_Int(value, extra, 0, 0);
                exe::STL_SortHeap_Int(value, extra);
                return;
            }
            if (value2 <= 1) return;
        }
    }
    exe::STL_InsertionSort_Int(value, extra, 0);
}

// 625F50
s32 STL_StringIntMap_Subscript(Object_29* self, s32 arg1) {
    s32 result = exe::function_61E650(self, arg1);
    u32 local[2]{};
    Object_30 local2{};
    u32 local3[5]{};
    checked::checkIterator(self != nullptr);
    if (result == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, result + 12)) {
        local2.field_0 = 0;
        local2.field_4 = 0;
        local2.field_8 = 0;
        auto* result2 = exe::function_625AB0(self, local, self, result, exe::NativeStringPairInt_Construct(local3, arg1, &local2));
        self = result2->field_0.get();
        result = result2->field_4;
        exe::STL_MissionObjectivePair_DestroyStrings(local3);
    }
    checked::checkIteratorNode(addressOf(self), result);
    return result + 20;
}

// 62C170
void* STL_Map_Subscript(Object_8* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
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
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_9 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        auto* result = exe::function_582E10();
        local3.field_4.address = addressOf(result);
        result->field_1D = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *key;
        exe::function_591E20(&local3.field_10, &local3);
        auto* result2 = exe::function_62BFB0(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_MissionNestedCounterTree_EraseRange(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_MissionNestedCounterTree_EraseRange(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 74FAB0
void Visitor_Forward04(Visitor* self, Object_41* trigger) {
    callVirtual(trigger, 1, {self});
}

// 750910
void STL_inst_750910(ZMemoryPooledObject_iostdnet* self) {
    exe::function_A53210(advance(self, 12));
    exe::function_A53210(self);
}

// 751310
IHashable_iostdnet* STL_inst_751310(IHashable_iostdnet* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    ZMemoryPooledObject_iostdnet& zMemoryPooledObject_iostdnet = argumentObject<ZMemoryPooledObject_iostdnet>(1);
    ZMemoryPooledObject_iostdnet& zMemoryPooledObject_iostdnet2 = argumentObject<ZMemoryPooledObject_iostdnet>(4);
    exe::function_A53170(self);
    auto* iHashable_iostdnet = advance(self, 12);
    exe::function_A53170(iHashable_iostdnet);
    exe::function_A53330(self, &zMemoryPooledObject_iostdnet);
    exe::function_A53330(iHashable_iostdnet, &zMemoryPooledObject_iostdnet2);
    exe::function_A53210(&zMemoryPooledObject_iostdnet);
    exe::function_A53210(&zMemoryPooledObject_iostdnet2);
    return self;
}

// 752C80
void STL_inst_752C80(s32 value, s32 arg1, s32 arg2) {
    exe::STL_inst(arg1, arg2, value, arg2);
}

// 7534D0
Object_35* STL_inst_7534D0(Object_34* self, Object_35* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 inst = exe::STL_inst_7521C0(arg5, self->field_8, arg3);
        exe::STL_inst(inst, self->field_8, self, object);
        self->field_8 = inst;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 754220
void STL_inst_754220(Object_36* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::STL_inst_7534D0(self, local, self, value_4, self, value_8);
}

// 754330
bool STL_inst_754330(Object_37* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0xAAAAAAAu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 24);
    return true;
}

// 7547F0
Object_38* STL_inst_7547F0(Object_38* self, Object_38* src) {
    if (self != src) {
        const s32 value_4 = src->field_4;
        if (value_4 != 0) {
            const u32 value = (src->field_8 - value_4) / 24;
            const u32 value2 = value;
            if (value2 != 0u) {
                const s32 value_42 = self->field_4;
                u32 value3{};
                if (value_42 == 0) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = (self->field_8 - value_42) / 24;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    const s32 inst = exe::STL_inst_7521C0(value_4, src->field_8, value_42);
                    exe::STL_inst(inst, self->field_8, self, src);
                    const s32 value_43 = src->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4 + value_43 * 24;
                        return self;
                    }
                    const s32 value5 = (src->field_8 - value_43) / 24;
                    self->field_8 = self->field_4 + value5 * 24;
                    return self;
                }
                u32 value6{};
                if (value_42 == 0) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - value_42) / 24;
                    value6 = value7;
                }
                if (value2 <= value6) {
                    const s32 value8 = value_4 + exe::STL_Vector_Size(self) * 24;
                    exe::STL_inst_7521C0(value_4, value8, value_42);
                    self->field_8 = exe::STL_inst_752AB0(self, value8, src->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::STL_inst_752C80(self, value_42, self->field_8);
                    exe::free(self->field_4);
                }
                if (exe::STL_inst_754330(self, exe::STL_Vector_Size(src))) {
                    self->field_8 = exe::STL_inst_752AB0(self, src->field_4, src->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::STL_inst_754220(self);
    }
    return self;
}

// 8490C0
Object_2* STL_UninitializedCopyShipyardStock(ShipyardStockRecord* self, ShipyardStockRecord* shipyardStockRecord, Object_2* object, u32, u32, u32) {
    for (;;) {
        if (self == shipyardStockRecord) return object;
        if (object) {
            object->field_0 = kTable_ShipyardStockRecord;
            object->field_4 = self->count;
            object->field_8 = self->field_8;
            exe::function_8484A0(&object->field_C, &self->field_C);
            object->field_1C = self->field_1C;
        }
        object = advance(object, 32);
        self = advance(self, 32);
    }
}

// 8493F0
void STL_FillShipyardStock(Object_3* object, Object_3* object2, Object_4* object3) {
    const s32 value = addressOf(advance(object3, 12));
    for (; object != object2; ++object) {
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        exe::STL_Vector_Assign(&object->field_C, value);
        object->field_1C = object3->field_1C;
    }
}

// 849660
void STL_Vector_InsertN(ShipyardStockRecord* self, u32, s32 arg2, u32 arg3, Object_5* object) {
    const s32 value_4 = object->field_4;
    Object_6 local{};
    local.field_8 = object->field_8;
    local.shipyardStockRecord_24.address = addressOf(self);
    local.field_0 = kTable_ShipyardStockRecord;
    local.field_4 = value_4;
    exe::function_8484A0(&local.field_C, &object->field_C);
    local.field_1C = object->field_1C;
    const s32 count = self->count;
    const u32 value = count != 0 ? u32(self->field_C - count >> 5) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = count == 0 ? 0 : self->field_8 - count >> 5;
        if (u32(s32(maxItems(32)) - value2) < arg3) exe::function_8470C0();
        const s32 value3 = count != 0 ? self->field_8 - count >> 5 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_20 = value_8;
            if (u32(value_8 - arg2 >> 5) >= arg3) {
                const s32 value4 = arg3 * 32;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_849630(self, value5, value_8, value_8);
                exe::function_8495B0(arg2, value5, local.field_20);
                exe::STL_FillShipyardStock(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 32;
                exe::function_849630(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_849570(self, value_82, s32(arg3) - (value_82 - arg2 >> 5), &local);
                self->field_8 += value6;
                exe::STL_FillShipyardStock(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(32)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = count != 0 ? self->field_8 - count >> 5 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = count != 0 ? self->field_8 - count >> 5 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_843020(bad_alloc_std);
            const s32 count2 = self->count;
            part<u8>(local.field_20, 0) = 0;
            const u32 result2 = exe::function_849570(self, exe::STL_UninitializedCopyShipyardStock(count2, arg2, result, self, result, local.field_20), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_20, 0) = 0;
            exe::STL_UninitializedCopyShipyardStock(arg2, value_83, result2, self, result2, local.field_20);
            const s32 count3 = self->count;
            const s32 value10 = count3 != 0 ? self->field_8 - count3 >> 5 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (count3 != 0) {
                exe::STL_DestroyRangeShipyardStock(count3, self->field_8);
                exe::free(self->count);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 32 + result;
            self->field_8 = value11 * 32 + result;
            self->count = result;
            arg3 = result2;
        }
    }
    const s32 value_10 = local.field_10;
    local.field_0 = kTable_ShipyardStockRecord;
    if (value_10 != 0) {
        exe::STL_StringRange_Destroy_1C(value_10, local.field_14, &local.field_C, arg3);
        exe::free(local.field_10);
    }
}

// 90C170
Object_14* STL_EntityIntMap_Find(Object_13* self, Object_14* object, u32* to) {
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
    Object_15 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_15 local2{};
    Object_15* object2{};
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

// BA7180
s32 TaggedLeaf_ReadDword0030(TaggedLeaf* self) {
    return self->field_30;
}

// BE62E0
BSP* CopyNativeFileStorePendingPair(BSP* self, String* string) {
    self->model = 0;
    self->order = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_4B4B40), "lanec_ships", "function_4B4B40", GAME_MEMBER(function_4B4B40)},
    {EXE_ROW(fn::script::STL_MissionObjectiveTree_EraseSubtree), "lanec_ships", "STL_MissionObjectiveTree_EraseSubtree", GAME_MEMBER(STL_MissionObjectiveTree_EraseSubtree)},
    {EXE_ROW(fn::other::STL_PushHeap_Int_0061D5C0), "lanec_ships", "STL_PushHeap_Int", GAME_REGISTERS(STL_PushHeap_Int)},
    {EXE_ROW(fn::other::STL_Median_Int_0061E900), "lanec_ships", "STL_Median_Int", GAME_REGISTERS(STL_Median_Int)},
    {EXE_ROW(fn::other::STL_MakeHeap_Int_0061EA30), "lanec_ships", "STL_MakeHeap_Int", GAME_REGISTERS(STL_MakeHeap_Int)},
    {EXE_ROW(fn::other::STL_InsertionSort_Int_0061EAB0), "lanec_ships", "STL_InsertionSort_Int", GAME_REGISTERS(STL_InsertionSort_Int)},
    {EXE_ROW(fn::other::STL_UnguardedPartition_Int_0061EF80), "lanec_ships", "STL_UnguardedPartition_Int", GAME_REGISTERS(STL_UnguardedPartition_Int)},
    {EXE_ROW(fn::other::STL_SortHeap_Int_0061F7E0), "lanec_ships", "STL_SortHeap_Int", GAME_REGISTERS(STL_SortHeap_Int)},
    {EXE_ROW(fn::other::STL_IntroSortLoop_00623170), "lanec_ships", "STL_IntroSortLoop", GAME_REGISTERS(STL_IntroSortLoop)},
    {EXE_ROW(fn::script::STL_StringIntMap_Subscript_00625f50), "lanec_ships", "STL_StringIntMap_Subscript", GAME_MEMBER(STL_StringIntMap_Subscript)},
    {EXE_ROW(fn::script::STL_Map_Subscript_0062C170), "lanec_ships", "STL_Map_Subscript", GAME_MEMBER(STL_Map_Subscript)},
    {EXE_ROW(fn::visitor::forward04), "lanec_ships", "Visitor_Forward04", GAME_REGISTERS(Visitor_Forward04)},
    {EXE_ROW(fn::ships::STL_inst_750910), "lanec_ships", "STL_inst_750910", GAME_MEMBER(STL_inst_750910)},
    {EXE_ROW(fn::ships::STL_inst_751310), "lanec_ships", "STL_inst_751310", GAME_MEMBER(STL_inst_751310)},
    {EXE_ROW(fn::other::STL_inst_00752c80), "lanec_ships", "STL_inst_752C80", GAME_MEMBER(STL_inst_752C80)},
    {EXE_ROW(fn::other::STL_inst_007534d0), "lanec_ships", "STL_inst_7534D0", GAME_MEMBER(STL_inst_7534D0)},
    {EXE_ROW(fn::other::STL_inst_00754220), "lanec_ships", "STL_inst_754220", GAME_MEMBER(STL_inst_754220)},
    {EXE_ROW(fn::other::STL_inst_00754330), "lanec_ships", "STL_inst_754330", GAME_MEMBER(STL_inst_754330)},
    {EXE_ROW(fn::ships::STL_inst_7547F0), "lanec_ships", "STL_inst_7547F0", GAME_MEMBER(STL_inst_7547F0)},
    {EXE_ROW(fn::ships::STL_UninitializedCopyShipyardStock_008490C0), "lanec_ships", "STL_UninitializedCopyShipyardStock", GAME_REGISTERS(STL_UninitializedCopyShipyardStock)},
    {EXE_ROW(fn::ships::STL_FillShipyardStock_008493F0), "lanec_ships", "STL_FillShipyardStock", GAME_CDECL(STL_FillShipyardStock)},
    {EXE_ROW(fn::ships::STL_Vector_InsertN_849660), "lanec_ships", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::ships::STL_EntityIntMap_Find), "lanec_ships", "STL_EntityIntMap_Find", GAME_MEMBER(STL_EntityIntMap_Find)},
    {EXE_ROW(fn::other::BSP_TaggedLeaf_ReadDword0030_00ba7180), "lanec_ships", "TaggedLeaf_ReadDword0030", GAME_MEMBER(TaggedLeaf_ReadDword0030)},
    {EXE_ROW(fn::ships::CopyNativeFileStorePendingPair), "lanec_ships", "CopyNativeFileStorePendingPair", GAME_MEMBER(CopyNativeFileStorePendingPair)},
};
extern "C" const x32::Fn k3a_00625F50 = GAME_MEMBER(STL_StringIntMap_Subscript); extern "C" void k3_00625F50(x32::Cpu& c) { k3a_00625F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA7180 = GAME_MEMBER(TaggedLeaf_ReadDword0030); extern "C" void k3_00BA7180(x32::Cpu& c) { k3a_00BA7180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0058BCD0 = GAME_MEMBER(STL_MissionObjectiveTree_EraseSubtree); extern "C" void k3_0058BCD0(x32::Cpu& c) { k3a_0058BCD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061D5C0 = GAME_REGISTERS(STL_PushHeap_Int); extern "C" void k3_0061D5C0(x32::Cpu& c) { k3a_0061D5C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061E900 = GAME_REGISTERS(STL_Median_Int); extern "C" void k3_0061E900(x32::Cpu& c) { k3a_0061E900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EA30 = GAME_REGISTERS(STL_MakeHeap_Int); extern "C" void k3_0061EA30(x32::Cpu& c) { k3a_0061EA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EAB0 = GAME_REGISTERS(STL_InsertionSort_Int); extern "C" void k3_0061EAB0(x32::Cpu& c) { k3a_0061EAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EF80 = GAME_REGISTERS(STL_UnguardedPartition_Int); extern "C" void k3_0061EF80(x32::Cpu& c) { k3a_0061EF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F7E0 = GAME_REGISTERS(STL_SortHeap_Int); extern "C" void k3_0061F7E0(x32::Cpu& c) { k3a_0061F7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00623170 = GAME_REGISTERS(STL_IntroSortLoop); extern "C" void k3_00623170(x32::Cpu& c) { k3a_00623170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0062C170 = GAME_MEMBER(STL_Map_Subscript); extern "C" void k3_0062C170(x32::Cpu& c) { k3a_0062C170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00752C80 = GAME_MEMBER(STL_inst_752C80); extern "C" void k3_00752C80(x32::Cpu& c) { k3a_00752C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007534D0 = GAME_MEMBER(STL_inst_7534D0); extern "C" void k3_007534D0(x32::Cpu& c) { k3a_007534D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00754220 = GAME_MEMBER(STL_inst_754220); extern "C" void k3_00754220(x32::Cpu& c) { k3a_00754220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00754330 = GAME_MEMBER(STL_inst_754330); extern "C" void k3_00754330(x32::Cpu& c) { k3a_00754330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008493F0 = GAME_CDECL(STL_FillShipyardStock); extern "C" void k3_008493F0(x32::Cpu& c) { k3a_008493F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
