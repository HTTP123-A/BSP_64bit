// xmenuaa4550_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaa4550_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaa4550 {
namespace {
// AA4550
// to polish: 3 places without a name
void STL_SortHeap_WidgetByName_AA4550(Object_1* self, s32 extra, s32 arg1) {
    for (s32 i = extra - s32(addressOf(self)); i >> 2 > 1; i -= 4) {
        const s32 value = at<s32>(self, i + -4);
        at<s32>(self, i + -4) = self->field_0;
        exe::STL_AdjustHeap_WidgetByName(self, 0, i - 4 >> 2, value, arg1);
    }
}

// AA4C50
Object_2* STL_PointerVector_CopyConstruct(Object_2* self, Object_3* object) {
    const s32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(object->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_51BA70();
    const s32 result = exe::function_51A520(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// AA4E00
void STL_sort_loop_AA4E00(s32 value, s32 extra, s32 arg1, s32 arg2) {
    s32 value2 = extra - value >> 2;
    Object_5 local{};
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
            exe::STL_UnguardedPartition_WidgetByName(&local, value, extra, arg2);
            const s32 value_4 = local.field_4;
            const s32 value3 = arg1 - (arg1 >> 31) >> 1;
            const s32 value_0 = local.field_0;
            arg1 = value3 + (value3 - (value3 >> 31) >> 1);
            if (s32((value_0 - value) & 0xFFFFFFFCu) >= s32((extra - value_4) & 0xFFFFFFFCu)) {
                exe::STL_sort_loop(value_4, extra, arg1, arg2);
                extra = local.field_0;
            }
            else {
                exe::STL_sort_loop(value, value_0, arg1, arg2);
                value = value_4;
            }
            value2 = extra - value >> 2;
        } while (value2 > 32);
        if (!leave) {
            if (value2 <= 1) return;
        }
        else {
            if (value2 > 32) {
                if (s32((extra - value) & 0xFFFFFFFCu) > 4) exe::STL_MakeHeap_WidgetByName(value, extra, arg2, 0, 0);
                exe::STL_SortHeap_WidgetByName(value, extra, arg2);
                return;
            }
            if (value2 <= 1) return;
        }
    }
    exe::STL_insertion_sort(value, extra, arg2);
}

// AA5390
void GuiManager_ShowOnlyWidgets(GuiManager* self, Object_8* object) {
    Object_9 local{};
    local.guiManager_0.address = addressOf(self);
    local.field_20.address = 0;
    local.field_24 = 0;
    local.field_28 = 0;
    auto* child_4 = object->field_4.get();
    const s32 value = child_4 ? object->field_8 - s32(addressOf(child_4)) >> 2 : 0;
    exe::STL_CheckedDwordVector_Resize(&local.field_1C, value, 0);
    for (u32 i = 0u; i < exe::function_519D50(object); ++i) {
        Object_11* object2 = pointer<Object_11>(i * 4);
        checked::checkIndex<4>(object, i);
        const float x = at<float>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(object->field_4, s32(addressOf(object2)))), 76)), 172);
        auto* child_20 = local.field_20.get();
        checked::checkIterator(child_20 && i < u32(s32(u32(local.field_24) - addressOf(child_20)) >> 2));
        at<s32>(object2, s32(addressOf(child_20))) = s32(x);
    }
    local.field_10.address = 0;
    local.field_14.address = 0;
    local.field_18 = 0;
    auto* guiManager_0 = local.guiManager_0.get();
    auto* child_42 = guiManager_0->pages.field_4.get();
    auto* object3 = &guiManager_0->pages;
    Ref<Object_13>* child_10{};
    Object_14* child_14{};
    checked::checkIteratorRange(addressOf(child_42), object3->field_8.address);
    for (;;) {
        auto* child_8 = object3->field_8.get();
        checked::checkIteratorRange(object3->field_4.address, addressOf(child_8));
        checked::checkIterator(object3 == object3);
        if (child_42 == child_8) break;
        checked::checkIterator(addressOf(child_42) < object3->field_8.address);
        auto* guiManager_02 = child_42->guiManager_0.get();
        local.guiManager_0.address = addressOf(guiManager_02);
        if (child_10 && u32(s32(addressOf(child_14) - addressOf(child_10)) >> 2) < u32(local.field_18 - s32(addressOf(child_10)) >> 2)) {
            child_14->guiManager_0.address = addressOf(guiManager_02);
            child_14 = advance(child_14, 4);
            local.field_14.address = addressOf(child_14);
        }
        else {
            checked::checkIteratorRange(addressOf(child_10), addressOf(child_14));
            exe::function_52EB90(&local.field_C, &local.field_4, &local.field_C, child_14, &local);
            child_14 = local.field_14.get();
        }
        checked::checkIterator(addressOf(child_42) < object3->field_8.address);
        child_42 = advance(child_42, 4);
        child_10 = local.field_10.get();
    }
    Object_9* object4{};
    Object_15* child_43{};
    Ref<Object_13>* child_102{};
    for (u32 j = 0u; child_10 && j < u32(s32(addressOf(child_14) - addressOf(child_10)) >> 2); ++j) {
        auto* child_103 = advance(child_10, s32(j * 4))->get();
        exe::SceneNode_SetVisibilityFactor(child_103->sceneNode_4C, 0, 0);
        auto* child_0 = child_103->field_64.field_4->field_0.get();
        child_14 = local.field_14.get();
        auto* guiManager_03 = &child_103->field_64;
        local.guiManager_0.address = addressOf(guiManager_03);
        for (;;) {
            child_43 = guiManager_03->field_4.get();
            checked::checkIterator(guiManager_03 == guiManager_03);
            if (child_0 == child_43) break;
            checked::checkIterator(child_0 != guiManager_03->field_4.get());
            child_102 = local.field_10.get();
            object4 = as<Object_9>(advance(child_0, 8));
            if (child_102 && u32(s32(addressOf(child_14) - addressOf(child_102)) >> 2) < u32(local.field_18 - s32(addressOf(child_102)) >> 2)) {
                child_14->guiManager_0.address = object4->guiManager_0.address;
                child_14 = advance(child_14, 4);
                local.field_14.address = addressOf(child_14);
            }
            else {
                checked::checkIteratorRange(addressOf(child_102), addressOf(child_14));
                exe::function_52EB90(&local.field_C, &local.field_4, &local.field_C, child_14, object4);
                child_14 = local.field_14.get();
                guiManager_03 = local.guiManager_0.get();
            }
            checked::checkIterator(child_0 != guiManager_03->field_4.get());
            child_0 = child_0->field_0.get();
        }
        child_10 = local.field_10.get();
    }
    if (exe::function_519D50(object) != 0u) {
        u32 value2 = 0u;
        s32* child_202{};
        do {
            checked::checkIndex<4>(object, value2);
            auto* child_02 = advance(object->field_4, s32(value2 * 4))->items_0[0].get();
            while (child_02) {
                child_202 = local.field_20.get();
                checked::checkIterator(child_202 && value2 < u32(s32(u32(local.field_24) - addressOf(child_202)) >> 2));
                exe::SceneNode_SetVisibilityFactor(child_02->sceneNode_4C, float(*advance(child_202, s32(value2 * 4))), 0);
                child_02 = child_02->field_70.get();
            }
            ++value2;
        } while (value2 < exe::function_519D50(object));
        child_10 = local.field_10.get();
    }
    if (child_10) exe::free(child_10);
    auto* child_203 = local.field_20.get();
    local.field_10.address = 0;
    local.field_14.address = 0;
    local.field_18 = 0;
    if (child_203) exe::free(child_203);
}

// AA57C0
Object_17* STL_WidgetList_CopyConstruct(Object_17* self, Object_18* object) {
    auto* allocateSentinel = exe::GuiList_AllocateSentinel();
    self->field_4.address = addressOf(allocateSentinel);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::STL_List_InsertRange(self, self, *allocateSentinel, object, *child_4, object, child_4, object);
    return self;
}

// AA7810
bool GuiWidget_NameLess(Ref<Object_19>* to, Ref<Object_19>* to2) {
    auto* result = callVirtual<Object_20*>((*to2).get(), 10);
    auto* result2 = callVirtual<Object_21*>((*to).get(), 10);
    if (result2->field_0 == 0) return (result->field_0 != 0 ? -1 : 0) < 0;
    if (result->field_0 != 0) return exe::stricmp(result2->field_4, result->field_4) < 0;
    return false;
}

// AA7BF0
void STL_Med3_WidgetByName(Ref<Object_19>* self, Ref<Object_19>* to, Ref<Object_19>* to2, s32 arg2) {
    s32 local{};
    local = arg2;
    if (exe::GuiWidget_NameLess(to, self)) {
        auto* to3 = (*to).get();
        (*to).address = (*self).address;
        (*self).address = addressOf(to3);
    }
    if (exe::GuiWidget_NameLess(to2, to)) {
        auto* to22 = (*to2).get();
        (*to2).address = (*to).address;
        (*to).address = addressOf(to22);
    }
    if (exe::GuiWidget_NameLess(to, self)) {
        auto* to4 = (*to).get();
        (*to).address = (*self).address;
        (*self).address = addressOf(to4);
    }
}

// AA7F70
// to polish: 4 places without a name, block left with break
void STL_insertion_sort(Object_22* self, Object_22* object, u32) {
    if (self != object) {
        auto* object2 = as<Object_22>(&self->field_4);
        auto* object3 = as<Object_22>(&object2->field_4);
        Object_23* result{};
        Object_24* result2{};
        Object_25* result3{};
        s32 stricmp{};
        s32 stricmp2{};
        Object_22* object4{};
        Object_22* object5{};
        Object_26* result4{};
        for (; object2 != object; object2 = advance(object2, 4)) {
            bool leave = false;
            do {
                result2 = callVirtual<Object_24*>(self->field_0.get(), 10);
                result3 = callVirtual<Object_25*>(object2->field_0.get(), 10);
                if (result3->field_0 == 0) {
                    stricmp2 = result2->field_0 != 0 ? -1 : 0;
                }
                else {
                    if (result2->field_0 == 0) {
                        object5 = object2;
                        break;
                    }
                    stricmp2 = exe::stricmp(result3->field_4, result2->field_4);
                }
                if (stricmp2 < 0) {
                    if (self == object2 || object2 == object3) {
                        leave = true;
                        break;
                    }
                    exe::STL_rotate_ptr(self, object2, object3, 0, 0);
                    leave = true;
                    break;
                }
                object5 = object2;
            } while (false);
            if (!leave) {
                for (;;) {
                    object4 = advance(object5, -4);
                    result4 = callVirtual<Object_26*>(pointer<void>(at<s32>(object5, -4)), 10);
                    result = callVirtual<Object_23*>(object2->field_0.get(), 10);
                    if (result->field_0 == 0) {
                        stricmp = result4->field_0 != 0 ? -1 : 0;
                    }
                    else {
                        if (result4->field_0 == 0) break;
                        stricmp = exe::stricmp(result->field_4, result4->field_4);
                    }
                    if (stricmp >= 0) break;
                    object5 = object4;
                }
                if (object5 != object2 && object2 != object3) exe::STL_rotate_ptr(object5, object2, object3, 0, 0);
            }
            object3 = advance(object3, 4);
        }
    }
}

// AA8080
void STL_Median_WidgetByName(s32 value, s32 extra, s32 arg1, s32 arg2) {
    const s32 value2 = arg1 - value >> 2;
    if (value2 <= 40) {
        exe::STL_Med3_WidgetByName(value, extra, arg1, arg2);
        return;
    }
    const s32 value3 = value2 + 1;
    const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
    const s32 value5 = value4 * 8;
    const s32 value6 = value4 * 4;
    const s32 value7 = value6 + value;
    exe::STL_Med3_WidgetByName(value, value7, value5 + value, arg2);
    exe::STL_Med3_WidgetByName(extra - value6, extra, value6 + extra, arg2);
    const s32 value8 = arg1 - value6;
    exe::STL_Med3_WidgetByName(arg1 - value5, value8, arg1, arg2);
    exe::STL_Med3_WidgetByName(value7, extra, value8, arg2);
}

// AA8120
// to polish: 4 places without a name, block left with break
void STL_AdjustHeap_WidgetByName(Object_27* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        s32 stricmp{};
        Object_28* result{};
        Object_29* result2{};
        for (;;) {
            do {
                result2 = callVirtual<Object_29*>(pointer<void>(at<s32>(self, value * 4 + -4)), 10);
                result = callVirtual<Object_28*>(self->items_0[value].get(), 10);
                if (result->field_0 == 0) {
                    stricmp = result2->field_0 != 0 ? -1 : 0;
                }
                else {
                    if (result2->field_0 == 0) {
                        value2 = value;
                        break;
                    }
                    stricmp = exe::stricmp(result->field_4, result2->field_4);
                }
                value2 = stricmp >= 0 ? value : value - 1;
            } while (false);
            self->items_0[value3].address = self->items_0[value2].address;
            value = value2 * 2 + 2;
            if (value >= arg1) break;
            value3 = value2;
        }
        yes = value != arg1;
    }
    if (!yes) {
        self->items_0[value2].address = at<s32>(self, arg1 * 4 + -4);
        value2 = arg1 - 1;
    }
    exe::STL_PushHeap_WidgetByName(self, value2, extra, arg2, arg3);
}

// AA8FB0
// to polish: 22 places without a name, block left with break, long
void STL_UnguardedPartition_WidgetByName(Object_30* self, Object_31* object, Object_32* object2, s32 arg2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 2;
    auto* object3 = advance(object, (value - (value >> 31) >> 1) * 4);
    exe::STL_Median_WidgetByName(object, object3, advance(object2, -4), arg2);
    auto* object4 = as<Object_32>(&object3->field_4);
    Object_33* result{};
    Object_34* result2{};
    s32 stricmp{};
    Object_35* result3{};
    s32 stricmp2{};
    Object_36* result4{};
    for (; object < object3; object3 = advance(object3, -4)) {
        bool leave = false;
        do {
            result = callVirtual<Object_33*>(object3->field_0.get(), 10);
            result4 = callVirtual<Object_36*>(pointer<void>(at<s32>(object3, -4)), 10);
            if (result4->field_0 == 0) {
                stricmp = result->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result->field_0 == 0) break;
                stricmp = exe::stricmp(result4->field_4, result->field_4);
            }
            if (stricmp < 0) {
                leave = true;
                break;
            }
        } while (false);
        if (leave) break;
        bool leave2 = false;
        do {
            result3 = callVirtual<Object_35*>(pointer<void>(at<s32>(object3, -4)), 10);
            result2 = callVirtual<Object_34*>(object3->field_0.get(), 10);
            if (result2->field_0 == 0) {
                stricmp2 = result3->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result3->field_0 == 0) break;
                stricmp2 = exe::stricmp(result2->field_4, result3->field_4);
            }
            if (stricmp2 < 0) {
                leave2 = true;
                break;
            }
        } while (false);
        if (leave2) break;
    }
    Object_37* result5{};
    Object_38* result6{};
    s32 stricmp3{};
    Object_39* result7{};
    Object_40* result8{};
    s32 stricmp4{};
    for (; object4 < object2; ++object4) {
        bool leave3 = false;
        do {
            result5 = callVirtual<Object_37*>(object3->field_0.get(), 10);
            result6 = callVirtual<Object_38*>(object4->field_0.get(), 10);
            if (result6->field_0 == 0) {
                stricmp3 = result5->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result5->field_0 == 0) break;
                stricmp3 = exe::stricmp(result6->field_4, result5->field_4);
            }
            if (stricmp3 < 0) {
                leave3 = true;
                break;
            }
        } while (false);
        if (leave3) break;
        bool leave4 = false;
        do {
            result7 = callVirtual<Object_39*>(object4->field_0.get(), 10);
            result8 = callVirtual<Object_40*>(object3->field_0.get(), 10);
            if (result8->field_0 == 0) {
                stricmp4 = result7->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result7->field_0 == 0) break;
                stricmp4 = exe::stricmp(result8->field_4, result7->field_4);
            }
            if (stricmp4 < 0) {
                leave4 = true;
                break;
            }
        } while (false);
        if (leave4) break;
    }
    auto* object5 = object3;
    auto* object6 = object4;
    auto* object7 = object4;
    Object_32* object8{};
    Object_41* result9{};
    Object_42* child_0{};
    Object_43* result10{};
    Object_44* result11{};
    s32 stricmp5{};
    bool leave5{};
    s32 stricmp6{};
    bool leave6{};
    Object_45* result12{};
    s32 stricmp7{};
    bool leave7{};
    bool leave8{};
    Object_46* result13{};
    s32 stricmp8{};
    Object_42* object9{};
    Object_47* result14{};
    Object_48* result15{};
    Object_49* result16{};
    for (;;) {
        if (object4 < object2) {
            do {
                leave6 = false;
                leave5 = false;
                do {
                    result14 = callVirtual<Object_47*>(object4->field_0.get(), 10);
                    result10 = callVirtual<Object_43*>(object3->field_0.get(), 10);
                    if (result10->field_0 == 0) {
                        stricmp7 = result14->field_0 != 0 ? -1 : 0;
                    }
                    else {
                        if (result14->field_0 == 0) break;
                        stricmp7 = exe::stricmp(result10->field_4, result14->field_4);
                    }
                    if (stricmp7 < 0) {
                        leave5 = true;
                        break;
                    }
                } while (false);
                if (!leave5) {
                    do {
                        result16 = callVirtual<Object_49*>(object3->field_0.get(), 10);
                        result11 = callVirtual<Object_44*>(object4->field_0.get(), 10);
                        if (result11->field_0 == 0) {
                            stricmp8 = result16->field_0 != 0 ? -1 : 0;
                        }
                        else {
                            if (result16->field_0 == 0) break;
                            stricmp8 = exe::stricmp(result11->field_4, result16->field_4);
                        }
                        if (stricmp8 < 0) {
                            leave6 = true;
                            break;
                        }
                    } while (false);
                    if (!leave6) {
                        object8 = advance(object7, 4);
                        child_0 = object7->field_0.get();
                        object7->field_0.address = object4->field_0.address;
                        object4->field_0.address = addressOf(child_0);
                        object7 = object8;
                    }
                }
                if (leave6) break;
                ++object4;
            } while (object4 < object2);
            object6 = object7;
        }
        bool yes = object5 != object;
        if (object5 > object) {
            do {
                leave7 = false;
                leave8 = false;
                do {
                    result12 = callVirtual<Object_45*>(object3->field_0.get(), 10);
                    result15 = callVirtual<Object_48*>(pointer<void>(at<s32>(object5, -4)), 10);
                    if (result15->field_0 == 0) {
                        stricmp5 = result12->field_0 != 0 ? -1 : 0;
                    }
                    else {
                        if (result12->field_0 == 0) break;
                        stricmp5 = exe::stricmp(result15->field_4, result12->field_4);
                    }
                    if (stricmp5 < 0) {
                        leave8 = true;
                        break;
                    }
                } while (false);
                if (!leave8) {
                    do {
                        result13 = callVirtual<Object_46*>(pointer<void>(at<s32>(object5, -4)), 10);
                        result9 = callVirtual<Object_41*>(object3->field_0.get(), 10);
                        if (result9->field_0 == 0) {
                            stricmp6 = result13->field_0 != 0 ? -1 : 0;
                        }
                        else {
                            if (result13->field_0 == 0) break;
                            stricmp6 = exe::stricmp(result9->field_4, result13->field_4);
                        }
                        if (stricmp6 < 0) {
                            leave7 = true;
                            break;
                        }
                    } while (false);
                    if (!leave7) {
                        object9 = pointer<Object_42>(at<s32>(object3, -4));
                        object3 = advance(object3, -4);
                        object3->field_0.address = at<s32>(object5, -4);
                        at<s32>(object5, -4) = addressOf(object9);
                    }
                }
                if (leave7) break;
                object5 = advance(object5, -4);
            } while (object < object5);
            yes = object5 != object;
            object6 = object7;
        }
        if (yes) {
            object5 = advance(object5, -4);
            if (object4 == object2) {
                object3 = advance(object3, -4);
                if (object5 != object3) {
                    auto* child_02 = object5->field_0.get();
                    object5->field_0.address = object3->field_0.address;
                    object3->field_0.address = addressOf(child_02);
                }
                auto* child_03 = object3->field_0.get();
                object7 = advance(object6, -4);
                object3->field_0.address = at<s32>(object6, -4);
                object7->field_0.address = addressOf(child_03);
                object6 = object7;
            }
            else {
                auto* child_04 = object4->field_0.get();
                object4->field_0.address = object5->field_0.address;
                object5->field_0.address = addressOf(child_04);
                ++object4;
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object3);
                self->field_4.address = addressOf(object6);
                return;
            }
            if (object6 != object4) {
                auto* child_05 = object3->field_0.get();
                object3->field_0.address = object6->field_0.address;
                object6->field_0.address = addressOf(child_05);
            }
            auto* child_06 = object3->field_0.get();
            object3->field_0.address = object4->field_0.address;
            ++object6;
            object3 = advance(object3, 4);
            auto* object10 = advance(object4, 4);
            object4->field_0.address = addressOf(child_06);
            object4 = object10;
            object7 = object6;
        }
    }
}

// AA92E0
void STL_MakeHeap_WidgetByName(Object_50* self, s32 extra, s32 arg1, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        for (;;) {
            const s32 value3 = value2 - 1;
            exe::STL_AdjustHeap_WidgetByName_AA8120(self, value3, value, at<s32>(self, value2 * 4 + -4), arg1);
            if (value3 <= 0) break;
            value2 = value3;
        }
    }
}

// AAA260
// to polish: 3 places without a name
void STL_SortHeap_WidgetByName_AAA260(Object_51* self, s32 extra, s32 arg1) {
    for (s32 i = extra - s32(addressOf(self)); i >> 2 > 1; i -= 4) {
        const s32 value = at<s32>(self, i + -4);
        at<s32>(self, i + -4) = self->field_0;
        exe::STL_AdjustHeap_WidgetByName_AA8120(self, 0, i - 4 >> 2, value, arg1);
    }
}

// AAA480
void STL_sort_loop_AAA480(s32 value, s32 extra, s32 arg1, s32 arg2) {
    s32 value2 = extra - value >> 2;
    Object_52 local{};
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
            exe::STL_UnguardedPartition_WidgetByName_AA8FB0(&local, value, extra, arg2);
            const s32 value_4 = local.field_4;
            const s32 value3 = arg1 - (arg1 >> 31) >> 1;
            const s32 value_0 = local.field_0;
            arg1 = value3 + (value3 - (value3 >> 31) >> 1);
            if (s32((value_0 - value) & 0xFFFFFFFCu) >= s32((extra - value_4) & 0xFFFFFFFCu)) {
                exe::STL_sort_loop_AAA480(value_4, extra, arg1, arg2);
                extra = local.field_0;
            }
            else {
                exe::STL_sort_loop_AAA480(value, value_0, arg1, arg2);
                value = value_4;
            }
            value2 = extra - value >> 2;
        } while (value2 > 32);
        if (!leave) {
            if (value2 <= 1) return;
        }
        else {
            if (value2 > 32) {
                if (s32((extra - value) & 0xFFFFFFFCu) > 4) exe::STL_MakeHeap_WidgetByName_AA92E0(value, extra, arg2, 0, 0);
                exe::STL_SortHeap_WidgetByName_AAA260(value, extra, arg2);
                return;
            }
            if (value2 <= 1) return;
        }
    }
    exe::STL_insertion_sort_AA7F70(value, extra, arg2);
}

// AAC210
Object_53* STL_ButtonList_BuyNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_53>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// AAC310
void STL_ButtonList_Remove(Object_54* self, s32* to) {
    auto* child_4 = self->field_4.get();
    const s32 to2 = *to;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        if (child_0->field_8 == to2) {
            checked::checkIterator(child_0 != self->field_4.get());
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            checked::checkIterator(child_0 != self->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// AB6A50
s32 function_AB6A50() {
    return g_F8BE28;
}

// AB6CB0
void GuiFrameBox_GetBorderIconLayout(GuiFrameBox* self, Object_57* object, s32* to, float* to2, Object_58* object2) {
    object->field_0 = self->field_15C;
    *to = self->field_160;
    *to2 = self->field_164;
    object2->field_0 = self->field_168;
    object2->field_4 = self->field_16C;
    object2->field_8 = self->field_170;
    object2->field_C = self->field_174;
}

// ABE630
void GuiSection_Loaded(GuiSection* self) {
    exe::GuiWidget_DeactivateAndRefreshBounds(self);
}

// ABE640
s32 GuiSection_GetFirstVertexStream(GuiSection* self) {
    auto* generatedModel_4C = self->generatedModel_4C.get();
    if (generatedModel_4C) {
        auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel_4C, 0);
        if (geometry && exe::Geometry_GetVertexStreamCount(geometry) != 0) return exe::Geometry_GetVertexStream(geometry, 0);
    }
    return 0;
}

// AC0610
// to polish: 3 places without a name
void GuiFrameBox_PlaceBorderIcon(GuiFrameBox* self, s32 arg1, u32) {
    u32 local[3]{};
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(at<s32>(pointer<u8>(self->container08), 112), local);
    u32 local2[3]{};
    auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(arg1, local2);
    const float x = resolvedPosition2->field_0 - resolvedPosition->field_0;
    Object_64* object = pointer<Object_64>(at<s32>(pointer<u8>(self->container08), 0));
    const float x2 = resolvedPosition2->field_4 - resolvedPosition->field_4;
    const s32 size = exe::GuiWidget_GetSize(arg1);
    call(u32(object->field_58), self->container08, {size});
    callVirtual(pointer<void>(self->container08), 12, {arg1 + 24});
    exe::GuiWidget_SetLocalXYAndBounds(self->container08, x - 0.5f * self->position, x2 - self->pieces14 * 0.5f);
}

// AC0970
void GuiFrameBox_SetIconExtent(s32 arg1, float x2, float x3) {
    if ((0.0 > x2 && x2 != -1.0) || (0.0 > x3 && x3 != -1.0)) {
        callVirtual(pointer<void>(arg1), 13, {0});
        return;
    }
    callVirtual(pointer<void>(arg1), 13, {1});
    auto* result = callVirtual<LogicalVertexStream*>(pointer<void>(arg1), 40);
    callVirtual(result, 4, {0, 0, 0});
    struct { Object_65 part; u8 rest[12]; } local_{};
    Object_65& local = local_.part;
    if (x2 > 0.0) {
        auto* position = exe::LogicalVertexStream_ReadPosition(result, &local, 1);
        if (x2 != position->field_0) {
            exe::LogicalVertexStream_ReadPosition(result, &local, 1);
            Vec3* p = pointer<Vec3>(result->field_10 + result->mapped + result->field_C);
            p->x = x2;
            p->y = local.field_4;
            p->z = local.field_8;
            exe::LogicalVertexStream_ReadPosition(result, &local, 3);
            Vec3* p2 = pointer<Vec3>(result->field_C * 3 + result->field_10 + result->mapped);
            p2->x = x2;
            p2->y = local.field_4;
            p2->z = local.field_8;
        }
    }
    if (x3 > 0.0) {
        at<double>(&local, 0) = x3;
        auto* position2 = exe::LogicalVertexStream_ReadPosition(result, advance(&local, 12), 2);
        if (at<double>(&local, 0) != position2->field_4) {
            exe::LogicalVertexStream_ReadPosition(result, &local, 2);
            const double value_0 = local.field_0;
            const s32 value = result->field_10 + result->field_C * 2;
            local.field_4 = float(double(g_E12FF0) * x3);
            Vec3* p3 = pointer<Vec3>(value + result->mapped);
            p3->y = local.field_4;
            p3->x = float(value_0);
            p3->z = local.field_8;
            exe::LogicalVertexStream_ReadPosition(result, &local, 3);
            const s32 value2 = result->field_C * 3 + result->field_10;
            local.field_4 = float(double(g_E12FF0) * x3);
            const double value_4 = local.field_4;
            Vec3* p4 = pointer<Vec3>(value2 + result->mapped);
            p4->x = local.field_0;
            p4->y = float(value_4);
            p4->z = local.field_8;
        }
    }
    callVirtual(result, 5);
    auto* sceneNode = pointer<GuiWidget>(arg1)->sceneNode.get();
    auto* geometry = exe::GeneratedModel_GetGeometry(sceneNode, 0);
    exe::DrawSection_RebuildVertexLayout(exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(sceneNode, 0), 0), geometry);
}

// AC0C90
GuiNineSliceTemplate* GuiNineSliceTemplate_Construct_Unreferenced(GuiNineSliceTemplate* self, s32 arg1, Object_71* object) {
    self->field_C = object->field_0;
    self->extraHeight = object->field_4;
    self->vtable = kTable_GuiNineSliceTemplate;
    self->icon = arg1;
    const s32 cloneSubtree = exe::GuiWidget_CloneSubtree(arg1, 0);
    self->field_8 = cloneSubtree;
    callVirtual(pointer<void>(cloneSubtree), 13, {0});
    self->vtable = kTable_GuiNineSliceTemplate_;
    String string{};
    string.construct(pointer<char>(kText_UL_Icon));
    self->field_14 = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_U_Icon));
    self->field_18 = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_UR_Icon));
    self->field_1C = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_L_Icon));
    self->field_20 = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_R_Icon));
    self->field_24 = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_BL_Icon));
    self->field_28 = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_B_Icon));
    self->field_2C = exe::GuiWidget_FindChildByName(arg1, &string, 1);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_BR_Icon));
    self->field_30 = exe::GuiWidget_FindChildByName(arg1, &string2, 1);
    string2.destroy();
    return self;
}

// AC10A0
// to polish: 105 places without a name, long
void GuiFrameBox_LayoutBorderIcons(GuiNineSliceTemplate* self, s32 arg1) {
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(float(0.03999999910593033));
    string.characters.address = bitsOf(float(0.019999999552965164));
    Object_72 local{};
    Object_74 local3{};
    exe::GuiWidget_MeasurePaddedRelativeBounds(arg1, &local3, &local, &string, 0);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_14, local.field_0, local.field_4);
    const s32 size = exe::GuiWidget_GetSize(self->field_1C);
    const s32 value_14 = self->field_14;
    at<double>(&string, 0) = pointer<Object_75>(size)->field_0;
    const s32 size2 = exe::GuiWidget_GetSize(value_14);
    exe::GuiFrameBox_SetIconExtent(self->field_18, float(local3.field_0 - (pointer<Object_75>(size2)->field_0 + at<double>(&string, 0))), -1.0f);
    const s32 size3 = exe::GuiWidget_GetSize(self->field_14);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_18, float(double(local.field_0) + pointer<Object_75>(size3)->field_0), local.field_4);
    const s32 value_1C = self->field_1C;
    at<double>(&string, 32) = double(local3.field_0) + local.field_0;
    const s32 size4 = exe::GuiWidget_GetSize(value_1C);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_1C, float(at<double>(&string, 32) - pointer<Object_75>(size4)->field_0), local.field_4);
    const s32 size5 = exe::GuiWidget_GetSize(self->field_28);
    const s32 value_142 = self->field_14;
    at<double>(&string, 0) = pointer<Object_75>(size5)->field_4;
    String string2{};
    at<double>(&string2, 0) = local3.field_4;
    const s32 size6 = exe::GuiWidget_GetSize(value_142);
    exe::GuiFrameBox_SetIconExtent(self->field_20, -1.0f, float(at<double>(&string2, 0) - (pointer<Object_75>(size6)->field_4 + at<double>(&string, 0))));
    const s32 size7 = exe::GuiWidget_GetSize(self->field_14);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_20, local.field_0, float(double(pointer<Object_75>(size7)->field_4) + local.field_4));
    const s32 size8 = exe::GuiWidget_GetSize(self->field_30);
    const s32 value_1C2 = self->field_1C;
    at<double>(&string, 0) = pointer<Object_75>(size8)->field_4;
    at<double>(&string2, 0) = local3.field_4;
    const s32 size9 = exe::GuiWidget_GetSize(value_1C2);
    exe::GuiFrameBox_SetIconExtent(self->field_24, -1.0f, float(at<double>(&string2, 0) - (pointer<Object_75>(size9)->field_4 + at<double>(&string, 0))));
    const s32 size10 = exe::GuiWidget_GetSize(self->field_24);
    const s32 size11 = exe::GuiWidget_GetSize(self->field_1C);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_24, float(at<double>(&string, 32) - pointer<Object_75>(size10)->field_0), float(double(pointer<Object_75>(size11)->field_4) + local.field_4));
    const s32 value_28 = self->field_28;
    at<double>(&string, 16) = double(local3.field_4) + local.field_4;
    const s32 size12 = exe::GuiWidget_GetSize(value_28);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_28, local.field_0, float(at<double>(&string, 16) - pointer<Object_75>(size12)->field_4));
    const s32 size13 = exe::GuiWidget_GetSize(self->field_30);
    const s32 value_282 = self->field_28;
    at<double>(&string, 0) = pointer<Object_75>(size13)->field_0;
    const s32 size14 = exe::GuiWidget_GetSize(value_282);
    exe::GuiFrameBox_SetIconExtent(self->field_2C, float(local3.field_0 - (pointer<Object_75>(size14)->field_0 + at<double>(&string, 0))), -1.0f);
    const s32 size15 = exe::GuiWidget_GetSize(self->field_28);
    const s32 size16 = exe::GuiWidget_GetSize(self->field_2C);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_2C, float(double(pointer<Object_75>(size15)->field_0) + local.field_0), float(at<double>(&string, 16) - pointer<Object_75>(size16)->field_4));
    const s32 size17 = exe::GuiWidget_GetSize(self->field_30);
    const s32 size18 = exe::GuiWidget_GetSize(self->field_30);
    exe::GuiWidget_SetLocalXYAndBounds(self->field_30, float(at<double>(&string, 32) - pointer<Object_75>(size17)->field_0), float(at<double>(&string, 16) - pointer<Object_75>(size18)->field_4));
    exe::GuiFrameBox_PlaceBorderIcon(self, arg1, &local3);
    Object_73 local2{};
    struct { Object_57 part; u8 rest[3]; } local4_{};
    Object_57& local4 = local4_.part;
    struct { Object_58 part; u8 rest[4]; } local5_{};
    Object_58& local5 = local5_.part;
    s32 value{};
    s32 childByName{};
    Object_58* object{};
    if (callVirtual<s32>(pointer<void>(arg1), 23) == 3) {
        exe::GuiFrameBox_GetBorderIconLayout(arg1, &local4, &local5.field_44, &local5.field_18, &local5);
        callVirtual(pointer<void>(self->field_8), 13, {at<s32>(&local4, 0)});
        Object_64* object2 = pointer<Object_64>(at<s32>(pointer<u8>(self->field_8), 0));
        const s32 size19 = exe::GuiWidget_GetSize(self->icon);
        call(u32(object2->field_58), self->field_8, {size19});
        callVirtual(pointer<void>(self->field_8), 12, {self->icon + 24});
        const double value2 = local5.field_44 != 0 ? -0.10000000149011612 : 0.10000000149011612;
        const s32 icon = self->icon;
        local.field_8 = bitsOf(float(value2));
        auto* localPosition = exe::GuiWidget_GetLocalPosition(icon);
        const s32 value_8 = self->field_8;
        const double value3 = float(localPosition->x + 0.0);
        at<float>(&string, 28) = float(0.0 + localPosition->y);
        local.field_8 = bitsOf(float(localPosition->z + floatOf(local.field_8)));
        string.length = bitsOf(float(value3));
        string.characters.address = bitsOf(at<float>(&string, 28));
        at<float>(&string, 8) = floatOf(local.field_8);
        exe::GuiWidget_SetLocalPositionAndBounds(value_8, &string);
        if (local4.field_0 == 0) return;
        auto* child_108 = pointer<GuiWidget>(arg1)->field_108.get();
        if (!child_108) {
            local.field_8 = 0;
        }
        else {
            local.field_8 = s16(child_108->field_14);
        }
        const double value4 = float(double(local.field_8) / 720.0 * local5.field_18);
        local.field_0 = float(value4 + local.field_0);
        local.field_4 = float(value4 + local.field_4);
        exe::NativeString_Assign(&local5.field_24, kText_UL_Icon);
        local2.field_C = exe::GuiWidget_FindChildByName(self->field_8, &local5.field_24, 1);
        local5.field_24.destroy();
        exe::NativeString_Assign(&local5.field_10, kText_U_Icon);
        at<s32>(&string, 28) = exe::GuiWidget_FindChildByName(self->field_8, &local5.field_10, 1);
        local5.field_10.destroy();
        exe::NativeString_Assign(&local5.field_1C, kText_UR_Icon);
        local2.field_8 = exe::GuiWidget_FindChildByName(self->field_8, &local5.field_1C, 1);
        local5.field_1C.destroy();
        exe::NativeString_Assign(&local5.field_3C, kText_L_Icon);
        local.field_8 = exe::GuiWidget_FindChildByName(self->field_8, &local5.field_3C, 1);
        local5.field_3C.destroy();
        exe::NativeString_Assign(&local5.field_2C, kText_R_Icon);
        at<s32>(&string, 44) = exe::GuiWidget_FindChildByName(self->field_8, &local5.field_2C, 1);
        local5.field_2C.destroy();
        exe::NativeString_Assign(&string2, kText_BL_Icon);
        const s32 childByName2 = exe::GuiWidget_FindChildByName(self->field_8, &string2, 1);
        string2.destroy();
        exe::NativeString_Assign(&string, kText_B_Icon);
        const s32 childByName3 = exe::GuiWidget_FindChildByName(self->field_8, &string, 1);
        string.destroy();
        exe::NativeString_Assign(&local5.field_34, kText_BR_Icon);
        childByName = exe::GuiWidget_FindChildByName(self->field_8, &local5.field_34, 1);
        local5.field_34.destroy();
        exe::GuiWidget_SetLocalXYAndBounds(local2.field_C, local.field_0, local.field_4);
        const s32 size20 = exe::GuiWidget_GetSize(local2.field_8);
        at<double>(&string, 32) = pointer<Object_75>(size20)->field_0;
        const s32 size21 = exe::GuiWidget_GetSize(local2.field_C);
        exe::GuiFrameBox_SetIconExtent(at<s32>(&string, 28), float(local3.field_0 - (pointer<Object_75>(size21)->field_0 + at<double>(&string, 32))), -1.0f);
        const s32 size22 = exe::GuiWidget_GetSize(local2.field_C);
        exe::GuiWidget_SetLocalXYAndBounds(at<s32>(&string, 28), float(double(pointer<Object_75>(size22)->field_0) + local.field_0), local.field_4);
        at<double>(&string, 32) = double(local3.field_0) + local.field_0;
        const s32 size23 = exe::GuiWidget_GetSize(local2.field_8);
        exe::GuiWidget_SetLocalXYAndBounds(local2.field_8, float(at<double>(&string, 32) - pointer<Object_75>(size23)->field_0), local.field_4);
        const s32 size24 = exe::GuiWidget_GetSize(childByName2);
        at<double>(&string, 16) = pointer<Object_75>(size24)->field_4;
        at<double>(&local2, 0) = local3.field_4;
        const s32 size25 = exe::GuiWidget_GetSize(local2.field_C);
        exe::GuiFrameBox_SetIconExtent(local.field_8, -1.0f, float(at<double>(&local2, 0) - (pointer<Object_75>(size25)->field_4 + at<double>(&string, 16))));
        const s32 size26 = exe::GuiWidget_GetSize(local2.field_C);
        exe::GuiWidget_SetLocalXYAndBounds(local.field_8, local.field_0, float(double(pointer<Object_75>(size26)->field_4) + local.field_4));
        const s32 size27 = exe::GuiWidget_GetSize(childByName);
        at<double>(&string, 16) = pointer<Object_75>(size27)->field_4;
        at<double>(&local2, 0) = local3.field_4;
        const s32 size28 = exe::GuiWidget_GetSize(local2.field_8);
        exe::GuiFrameBox_SetIconExtent(at<s32>(&string, 44), -1.0f, float(at<double>(&local2, 0) - (pointer<Object_75>(size28)->field_4 + at<double>(&string, 16))));
        local2.field_0 = exe::GuiWidget_GetSize(at<s32>(&string, 44));
        const s32 size29 = exe::GuiWidget_GetSize(local2.field_8);
        const double value5 = float(double(pointer<Object_75>(size29)->field_4) + local.field_4);
        local2.field_0 = bitsOf(float(at<double>(&string, 32) - at<float>(pointer<u8>(local2.field_0), 0)));
        exe::GuiWidget_SetLocalXYAndBounds(at<s32>(&string, 44), local2.field_0, value5);
        at<double>(&string, 16) = double(local3.field_4) + local.field_4;
        const s32 size30 = exe::GuiWidget_GetSize(childByName2);
        local2.field_0 = bitsOf(float(at<double>(&string, 16) - pointer<Object_75>(size30)->field_4));
        exe::GuiWidget_SetLocalXYAndBounds(childByName2, local.field_0, local2.field_0);
        const s32 size31 = exe::GuiWidget_GetSize(childByName);
        at<double>(&local2, 0) = pointer<Object_75>(size31)->field_0;
        const s32 size32 = exe::GuiWidget_GetSize(childByName2);
        local2.field_0 = bitsOf(float(local3.field_0 - (pointer<Object_75>(size32)->field_0 + at<double>(&local2, 0))));
        exe::GuiFrameBox_SetIconExtent(childByName3, local2.field_0, -1.0f);
        const s32 size33 = exe::GuiWidget_GetSize(childByName2);
        const s32 size34 = exe::GuiWidget_GetSize(childByName3);
        local2.field_0 = bitsOf(float(at<double>(&string, 16) - pointer<Object_75>(size34)->field_4));
        const s32 value_0 = local2.field_0;
        local2.field_0 = bitsOf(float(double(pointer<Object_75>(size33)->field_0) + local.field_0));
        exe::GuiWidget_SetLocalXYAndBounds(childByName3, local2.field_0, value_0);
        const s32 size35 = exe::GuiWidget_GetSize(childByName);
        const s32 size36 = exe::GuiWidget_GetSize(childByName);
        local2.field_0 = bitsOf(float(at<double>(&string, 16) - pointer<Object_75>(size36)->field_4));
        const s32 value_02 = local2.field_0;
        local2.field_0 = bitsOf(float(at<double>(&string, 32) - pointer<Object_75>(size35)->field_0));
        exe::GuiWidget_SetLocalXYAndBounds(childByName, local2.field_0, value_02);
        callVirtual(pointer<void>(local2.field_C), 20, {&local5});
        callVirtual(pointer<void>(at<s32>(&string, 28)), 20, {&local5});
        callVirtual(pointer<void>(local2.field_8), 20, {&local5});
        callVirtual(pointer<void>(local.field_8), 20, {&local5});
        callVirtual(pointer<void>(at<s32>(&string, 44)), 20, {&local5});
        callVirtual(pointer<void>(childByName2), 20, {&local5});
        callVirtual(pointer<void>(childByName3), 20, {&local5});
        value = at<s32>(pointer<u8>(pointer<GuiWidget>(childByName)->table), 80);
        object = &local5;
    }
    else {
        childByName = self->field_8;
        value = at<s32>(pointer<u8>(pointer<GuiWidget>(childByName)->table), 52);
        object = nullptr;
    }
    call(u32(value), childByName, {object});
}

// AC2F00
s32 function_AC2F00() {
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::STL_SortHeap_WidgetByName_00aa4550), "lanec_menu", "STL_SortHeap_WidgetByName_AA4550", GAME_REGISTERS(STL_SortHeap_WidgetByName_AA4550)},
    {EXE_ROW(fn::other::STL_PointerVector_CopyConstruct_00aa4c50), "lanec_menu", "STL_PointerVector_CopyConstruct", GAME_MEMBER(STL_PointerVector_CopyConstruct)},
    {EXE_ROW(fn::other::STL_sort_loop_00aa4e00), "lanec_menu", "STL_sort_loop_AA4E00", GAME_REGISTERS(STL_sort_loop_AA4E00)},
    {EXE_ROW(fn::menu::GuiManager_ShowOnlyWidgets), "lanec_menu", "GuiManager_ShowOnlyWidgets", GAME_MEMBER(GuiManager_ShowOnlyWidgets)},
    {EXE_ROW(fn::hud::STL_WidgetList_CopyConstruct_00aa57c0), "lanec_menu", "STL_WidgetList_CopyConstruct", GAME_MEMBER(STL_WidgetList_CopyConstruct)},
    {EXE_ROW(fn::hud::BSP_GuiWidget_NameLess_00aa7810), "lanec_menu", "GuiWidget_NameLess", GAME_STDCALL(GuiWidget_NameLess)},
    {EXE_ROW(fn::hud::STL_Med3_WidgetByName_00aa7bf0), "lanec_menu", "STL_Med3_WidgetByName", GAME_REGISTERS(STL_Med3_WidgetByName)},
    {EXE_ROW(fn::other::STL_insertion_sort_00aa7f70), "lanec_menu", "STL_insertion_sort", GAME_REGISTERS(STL_insertion_sort)},
    {EXE_ROW(fn::hud::STL_Median_WidgetByName_00aa8080), "lanec_menu", "STL_Median_WidgetByName", GAME_REGISTERS(STL_Median_WidgetByName)},
    {EXE_ROW(fn::hud::STL_AdjustHeap_WidgetByName_00aa8120), "lanec_menu", "STL_AdjustHeap_WidgetByName", GAME_REGISTERS(STL_AdjustHeap_WidgetByName)},
    {EXE_ROW(fn::hud::STL_UnguardedPartition_WidgetByName_00aa8fb0), "lanec_menu", "STL_UnguardedPartition_WidgetByName", GAME_REGISTERS(STL_UnguardedPartition_WidgetByName)},
    {EXE_ROW(fn::hud::STL_MakeHeap_WidgetByName_00aa92e0), "lanec_menu", "STL_MakeHeap_WidgetByName", GAME_REGISTERS(STL_MakeHeap_WidgetByName)},
    {EXE_ROW(fn::hud::STL_SortHeap_WidgetByName_00aaa260), "lanec_menu", "STL_SortHeap_WidgetByName_AAA260", GAME_REGISTERS(STL_SortHeap_WidgetByName_AAA260)},
    {EXE_ROW(fn::other::STL_sort_loop_00aaa480), "lanec_menu", "STL_sort_loop_AAA480", GAME_REGISTERS(STL_sort_loop_AAA480)},
    {EXE_ROW(fn::menu::STL_ButtonList_BuyNode), "lanec_menu", "STL_ButtonList_BuyNode", GAME_STDCALL(STL_ButtonList_BuyNode)},
    {EXE_ROW(fn::stl::buttonListRemove), "lanec_menu", "STL_ButtonList_Remove", GAME_MEMBER(STL_ButtonList_Remove)},
    {EXE_ROW(fn::menu::function_AB6A50), "lanec_menu", "function_AB6A50", GAME_STDCALL(function_AB6A50)},
    {EXE_ROW(fn::hud::BSP_GuiFrameBox_GetBorderIconLayout), "lanec_menu", "GuiFrameBox_GetBorderIconLayout", GAME_MEMBER(GuiFrameBox_GetBorderIconLayout)},
    {EXE_ROW(fn::menu::GuiSection_Loaded), "lanec_menu", "GuiSection_Loaded", GAME_MEMBER(GuiSection_Loaded)},
    {EXE_ROW(fn::menu::GuiSection_GetFirstVertexStream), "lanec_menu", "GuiSection_GetFirstVertexStream", GAME_MEMBER(GuiSection_GetFirstVertexStream)},
    {EXE_ROW(fn::hud::BSP_GuiFrameBox_PlaceBorderIcon), "lanec_menu", "GuiFrameBox_PlaceBorderIcon", GAME_MEMBER(GuiFrameBox_PlaceBorderIcon)},
    {EXE_ROW(fn::hud::BSP_GuiFrameBox_SetIconExtent), "lanec_menu", "GuiFrameBox_SetIconExtent", GAME_STDCALL(GuiFrameBox_SetIconExtent)},
    {EXE_ROW(fn::menu::GuiNineSliceTemplate_Construct_Unreferenced), "lanec_menu", "GuiNineSliceTemplate_Construct_Unreferenced", GAME_MEMBER(GuiNineSliceTemplate_Construct_Unreferenced)},
    {EXE_ROW(fn::menu::GuiFrameBox_LayoutBorderIcons), "lanec_menu", "GuiFrameBox_LayoutBorderIcons", GAME_MEMBER(GuiFrameBox_LayoutBorderIcons)},
    {EXE_ROW(fn::menu::function_AC2F00), "lanec_menu", "function_AC2F00", GAME_STDCALL(function_AC2F00)},
};
extern "C" const x32::Fn k3a_00AA4550 = GAME_REGISTERS(STL_SortHeap_WidgetByName_AA4550); extern "C" void k3_00AA4550(x32::Cpu& c) { k3a_00AA4550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA4C50 = GAME_MEMBER(STL_PointerVector_CopyConstruct); extern "C" void k3_00AA4C50(x32::Cpu& c) { k3a_00AA4C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA4E00 = GAME_REGISTERS(STL_sort_loop_AA4E00); extern "C" void k3_00AA4E00(x32::Cpu& c) { k3a_00AA4E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA57C0 = GAME_MEMBER(STL_WidgetList_CopyConstruct); extern "C" void k3_00AA57C0(x32::Cpu& c) { k3a_00AA57C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA7810 = GAME_STDCALL(GuiWidget_NameLess); extern "C" void k3_00AA7810(x32::Cpu& c) { k3a_00AA7810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA7BF0 = GAME_REGISTERS(STL_Med3_WidgetByName); extern "C" void k3_00AA7BF0(x32::Cpu& c) { k3a_00AA7BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA8080 = GAME_REGISTERS(STL_Median_WidgetByName); extern "C" void k3_00AA8080(x32::Cpu& c) { k3a_00AA8080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA8120 = GAME_REGISTERS(STL_AdjustHeap_WidgetByName); extern "C" void k3_00AA8120(x32::Cpu& c) { k3a_00AA8120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA92E0 = GAME_REGISTERS(STL_MakeHeap_WidgetByName); extern "C" void k3_00AA92E0(x32::Cpu& c) { k3a_00AA92E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAA260 = GAME_REGISTERS(STL_SortHeap_WidgetByName_AAA260); extern "C" void k3_00AAA260(x32::Cpu& c) { k3a_00AAA260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAA480 = GAME_REGISTERS(STL_sort_loop_AAA480); extern "C" void k3_00AAA480(x32::Cpu& c) { k3a_00AAA480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB6CB0 = GAME_MEMBER(GuiFrameBox_GetBorderIconLayout); extern "C" void k3_00AB6CB0(x32::Cpu& c) { k3a_00AB6CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC0610 = GAME_MEMBER(GuiFrameBox_PlaceBorderIcon); extern "C" void k3_00AC0610(x32::Cpu& c) { k3a_00AC0610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC0970 = GAME_STDCALL(GuiFrameBox_SetIconExtent); extern "C" void k3_00AC0970(x32::Cpu& c) { k3a_00AC0970(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
