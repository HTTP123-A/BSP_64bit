// xshared94cf80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared94cf80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared94cf80e {
namespace {
// 94CF80
TOrderedMapElement_PBDVZString_iostdnet* function_94CF80(TOrderedMapElement_PBDVZString_iostdnet* self, Object_3* object) {
    self->field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    self->field_4 = object->field_4;
    exe::function_A529D0(&self->field_8, &object->field_8);
    return self;
}

// 94D050
void function_94D050(ZMemoryPooledObject_iostdnet* self) {
    self->field_0 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->field_4 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_;
    auto* child_10 = self->field_10.get();
    if (child_10) callVirtual(child_10, 0, {1});
    self->field_4 = kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
}

// 94D0B0
bool function_94D0B0(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self) {
    return at<s32>(self, 8) == 0;
}

// 94D0C0
bool function_94D0C0(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self) {
    return at<s32>(self, 8) != 0;
}

// 94D0D0
// to polish: 3 places without a name
s32 function_94D0D0(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self) {
    return at<s32>(self, 8) + 16;
}

// 94D0E0
ZMemoryPooledObject_iostdnet* function_94D0E0(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    auto* zMemoryPooledObject_iostdnet = as<ZMemoryPooledObject_iostdnet>(advance(self, -4));
    exe::function_94D050(zMemoryPooledObject_iostdnet);
    if (arg1 & 1) exe::function_A51E70(zMemoryPooledObject_iostdnet);
    return zMemoryPooledObject_iostdnet;
}

// 94D0F0
ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94D0F0(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    exe::function_94D050(self);
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 94D140
void function_94D140(Object_7* self, s32* to) {
    const s32 value = self->field_C + 1;
    if (value > self->field_8) {
        const s32 value2 = value + (value >> 1);
        self->field_8 = value2;
        self->field_4.address = addressOf(callVirtual<s32*>(g_F8AF18.get(), 2, {self->field_4, value2 * 4}));
    }
    self->field_4.get()[self->field_C] = *to;
    ++self->field_C;
}

// 94D190
u8 function_94D190(TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, Object_9* object, Object_10* object2) {
    auto* child_4 = self->field_4.get();
    Object_12* result{};
    if (child_4) {
        auto* result2 = exe::function_A51E50(16);
        if (!result2) {
            result = nullptr;
        }
        else {
            result = exe::function_94CE00(result2, 16);
        }
        bool leave = false;
        do {
            if (object2->field_4 == child_4->field_14) {
                leave = true;
                break;
            }
            const s32 value = result->field_C + 1;
            if (value > result->field_8) {
                const s32 value2 = value + (value >> 1);
                result->field_8 = value2;
                result->field_4.address = addressOf(callVirtual<Ref<Object_11>*>(g_F8AF18.get(), 2, {result->field_4, value2 * 4}));
            }
            result->field_4.get()[result->field_C].address = addressOf(child_4);
            ++result->field_C;
            if (object2->field_4 >= child_4->field_14) {
                child_4 = child_4->field_8.get();
            }
            else {
                child_4 = child_4->field_4.get();
            }
        } while (child_4);
        if (leave) {
            object->field_4.address = addressOf(child_4);
            object->field_8.address = addressOf(result);
            object->field_0 = kTable___TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
            return u8(addressOf(object));
        }
        callVirtual(result, 0, {1});
    }
    object->field_4.address = 0;
    result = nullptr;
    object->field_8.address = addressOf(result);
    object->field_0 = kTable___TPair_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    return u8(addressOf(object));
}

// 94D280
// to polish: 38 places without a name, block left with break, long
void function_94D280(Object_14* self, Object_14* child_0, Object_15* object2) {
    if (child_0 != self->field_4.get()) {
        Object_16* child_4{};
        Object_14* object3{};
        s32 value{};
        s32 value2{};
        Object_14* child_43{};
        Object_14* object5{};
        bool leave{};
        Object_14* object6{};
        s32 value3{};
        Object_14* object7{};
        Object_14* object8{};
        u32 value4{};
        Object_14* child_44{};
        s32 value5{};
        Object_14* child_45{};
        s32 value6{};
        u32 value_C2{};
        Object_14* child_82{};
        u32 value7{};
        Object_16* child_46{};
        Object_14* object9{};
        u32 value_C{};
        u32 value_C4{};
        Object_14* child_02{};
        s32 value8{};
        Object_14* object10{};
        s32 value9{};
        Object_16* child_42{};
        Object_16* child_48{};
        Object_14* object11{};
        Object_14* child_83{};
        Object_14* child_84{};
        Object_14* child_49{};
        Object_14* child_03{};
        Object_14* child_410{};
        Object_14* child_411{};
        u32 value10{};
        u32 value_C3{};
        Object_14* child_04{};
        Object_16* child_47{};
        Object_14* child_85{};
        u32 value11{};
        Object_14* child_86{};
        Object_14* child_87{};
        Object_14* object4{};
        Object_14* child_412{};
        s32 value12{};
        s32 value13{};
        s32 value14{};
        Object_14* child_88{};
        Object_14* child_05{};
        Object_14* child_8{};
        while (!child_0 || child_0->field_C == 1) {
            bool leave2 = false;
            do {
                child_4 = object2->field_4.get();
                object4 = pointer<Object_14>(at<s32>(child_4, s32(object2->field_C) * 4 + -4));
                child_45 = object4->field_4.get();
                if (child_0 == child_45) {
                    child_8 = object4->field_8.get();
                    if (!child_8) {
                        leave2 = true;
                        break;
                    }
                    if (child_8->field_C == 0) {
                        child_8->field_C = 1;
                        object5 = pointer<Object_14>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -4));
                        object5->field_C = 0;
                        value4 = object2->field_C - 1;
                        object2->field_C = value4;
                        value_C2 = object2->field_C;
                        child_46 = object2->field_4.get();
                        child_02 = child_46->items_0[s32(value_C2)].get();
                        child_83 = child_02->field_8.get();
                        if (value4 == 0u) {
                            child_02->field_8.address = child_83->field_4.address;
                            self->field_4.address = addressOf(child_83);
                            child_83->field_4.address = addressOf(child_02);
                        }
                        else {
                            value10 = value_C2 - 1;
                            object2->field_C = value10;
                            child_04 = child_46->items_0[s32(value10)].get();
                            child_85 = child_02->field_8.get();
                            child_02->field_8.address = child_85->field_4.address;
                            if (!child_04) {
                                self->field_4.address = addressOf(child_85);
                                child_85->field_4.address = addressOf(child_02);
                            }
                            else if (child_02 == child_04->field_4.get()) {
                                child_04->field_4.address = addressOf(child_85);
                                child_85->field_4.address = addressOf(child_02);
                            }
                            else {
                                child_04->field_8.address = addressOf(child_85);
                                child_85->field_4.address = addressOf(child_02);
                            }
                        }
                        value13 = object2->field_C + 1;
                        if (value13 > object2->field_8) {
                            value2 = value13 + (value13 >> 1);
                            object2->field_8 = value2;
                            object2->field_4.address = addressOf(callVirtual<Object_16*>(g_F8AF18.get(), 2, {object2->field_4, value2 * 4}));
                        }
                        object2->field_4->items_0[s32(object2->field_C)].address = addressOf(child_83);
                        ++object2->field_C;
                        value12 = object2->field_C + 1;
                        if (value12 > object2->field_8) {
                            value = value12 + (value12 >> 1);
                            object2->field_8 = value;
                            object2->field_4.address = addressOf(callVirtual<Object_16*>(g_F8AF18.get(), 2, {object2->field_4, value * 4}));
                        }
                        object2->field_4->items_0[s32(object2->field_C)].address = addressOf(child_02);
                        ++object2->field_C;
                        child_4 = object2->field_4.get();
                        child_8 = pointer<Object_14>(at<s32>(pointer<u8>(at<s32>(child_4, s32(object2->field_C) * 4 + -4)), 8));
                    }
                    if (child_8) {
                        child_44 = child_8->field_4.get();
                        if (!child_44 || child_44->field_C == 1) {
                            child_84 = child_8->field_8.get();
                            if (!child_84 || child_84->field_C == 1) {
                                child_8->field_C = 0;
                                --object2->field_C;
                                child_0 = object2->field_4->items_0[s32(object2->field_C)].get();
                                leave2 = true;
                                break;
                            }
                        }
                    }
                    child_86 = child_8->field_8.get();
                    if (!child_86 || child_86->field_C == 1) {
                        child_8->field_4->field_C = 1;
                        child_43 = child_8->field_4.get();
                        child_8->field_C = 0;
                        child_8->field_4.address = child_43->field_8.address;
                        if (child_8 == object4->field_8.get()) {
                            object4->field_8.address = addressOf(child_43);
                        }
                        else {
                            object4->field_4.address = addressOf(child_43);
                        }
                        child_43->field_8.address = addressOf(child_8);
                        child_4 = object2->field_4.get();
                        child_8 = pointer<Object_14>(at<s32>(pointer<u8>(at<s32>(child_4, s32(object2->field_C) * 4 + -4)), 8));
                    }
                    leave = false;
                    do {
                        value14 = at<s32>(pointer<u8>(at<s32>(child_4, s32(object2->field_C) * 4 + -4)), 12);
                        child_8->field_C = value14;
                        object7 = pointer<Object_14>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -4));
                        object7->field_C = 1;
                        child_8->field_8->field_C = 1;
                        value_C = object2->field_C;
                        child_42 = object2->field_4.get();
                        if (value_C <= 1u) {
                            object6 = pointer<Object_14>(at<s32>(child_42, s32(value_C) * 4 + -4));
                            child_88 = object6->field_8.get();
                            object6->field_8.address = child_88->field_4.address;
                        }
                        else {
                            object3 = pointer<Object_14>(at<s32>(child_42, s32(value_C) * 4 + -8));
                            object6 = pointer<Object_14>(at<s32>(child_42, s32(value_C) * 4 + -4));
                            child_88 = object6->field_8.get();
                            object6->field_8.address = child_88->field_4.address;
                            if (object3) {
                                if (object6 == object3->field_4.get()) break;
                                object3->field_8.address = addressOf(child_88);
                                child_88->field_4.address = addressOf(object6);
                                leave = true;
                                break;
                            }
                        }
                        object3 = self;
                    } while (false);
                    if (leave) break;
                    object3->field_4.address = addressOf(child_88);
                    child_88->field_4.address = addressOf(object6);
                }
                else {
                    if (!child_45) {
                        leave2 = true;
                        break;
                    }
                    if (child_45->field_C == 0) {
                        do {
                            child_45->field_C = 1;
                            object8 = pointer<Object_14>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -4));
                            object8->field_C = 0;
                            value7 = object2->field_C - 1;
                            object2->field_C = value7;
                            value_C4 = object2->field_C;
                            child_48 = object2->field_4.get();
                            child_03 = child_48->items_0[s32(value_C4)].get();
                            child_411 = child_03->field_4.get();
                            if (value7 == 0u) {
                                child_03->field_4.address = child_411->field_8.address;
                                self->field_4.address = addressOf(child_411);
                                child_411->field_8.address = addressOf(child_03);
                            }
                            else {
                                value11 = value_C4 - 1;
                                object2->field_C = value11;
                                child_05 = child_48->items_0[s32(value11)].get();
                                child_412 = child_03->field_4.get();
                                child_03->field_4.address = child_412->field_8.address;
                                if (!child_05) {
                                    child_05 = self;
                                }
                                else if (child_03 == child_05->field_8.get()) {
                                    child_05->field_8.address = addressOf(child_412);
                                    child_412->field_8.address = addressOf(child_03);
                                    break;
                                }
                                child_05->field_4.address = addressOf(child_412);
                                child_412->field_8.address = addressOf(child_03);
                            }
                        } while (false);
                        value6 = object2->field_C + 1;
                        if (value6 > object2->field_8) {
                            value9 = value6 + (value6 >> 1);
                            object2->field_8 = value9;
                            object2->field_4.address = addressOf(callVirtual<Object_16*>(g_F8AF18.get(), 2, {object2->field_4, value9 * 4}));
                        }
                        object2->field_4->items_0[s32(object2->field_C)].address = addressOf(child_411);
                        ++object2->field_C;
                        value5 = object2->field_C + 1;
                        if (value5 > object2->field_8) {
                            value8 = value5 + (value5 >> 1);
                            object2->field_8 = value8;
                            object2->field_4.address = addressOf(callVirtual<Object_16*>(g_F8AF18.get(), 2, {object2->field_4, value8 * 4}));
                        }
                        object2->field_4->items_0[s32(object2->field_C)].address = addressOf(child_03);
                        ++object2->field_C;
                        child_4 = object2->field_4.get();
                        child_45 = pointer<Object_14>(at<s32>(pointer<u8>(at<s32>(child_4, s32(object2->field_C) * 4 + -4)), 4));
                    }
                    child_410 = child_45->field_4.get();
                    if (!child_410 || child_410->field_C == 1) {
                        child_87 = child_45->field_8.get();
                        if (!child_87 || child_87->field_C == 1) {
                            child_45->field_C = 0;
                            --object2->field_C;
                            child_0 = object2->field_4->items_0[s32(object2->field_C)].get();
                            leave2 = true;
                            break;
                        }
                    }
                    if (!child_410 || child_410->field_C == 1) {
                        child_45->field_8->field_C = 1;
                        child_82 = child_45->field_8.get();
                        child_45->field_C = 0;
                        child_45->field_8.address = child_82->field_4.address;
                        if (child_45 == object4->field_4.get()) {
                            object4->field_4.address = addressOf(child_82);
                        }
                        else {
                            object4->field_8.address = addressOf(child_82);
                        }
                        child_82->field_4.address = addressOf(child_45);
                        child_4 = object2->field_4.get();
                        child_45 = pointer<Object_14>(at<s32>(pointer<u8>(at<s32>(child_4, s32(object2->field_C) * 4 + -4)), 4));
                    }
                    value3 = at<s32>(pointer<u8>(at<s32>(child_4, s32(object2->field_C) * 4 + -4)), 12);
                    child_45->field_C = value3;
                    object10 = pointer<Object_14>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -4));
                    object10->field_C = 1;
                    child_45->field_4->field_C = 1;
                    value_C3 = object2->field_C;
                    child_47 = object2->field_4.get();
                    if (value_C3 <= 1u) {
                        object11 = pointer<Object_14>(at<s32>(child_47, s32(value_C3) * 4 + -4));
                        child_49 = object11->field_4.get();
                        object11->field_4.address = child_49->field_8.address;
                    }
                    else {
                        object9 = pointer<Object_14>(at<s32>(child_47, s32(value_C3) * 4 + -8));
                        object11 = pointer<Object_14>(at<s32>(child_47, s32(value_C3) * 4 + -4));
                        child_49 = object11->field_4.get();
                        object11->field_4.address = child_49->field_8.address;
                        if (object9) {
                            if (object11 != object9->field_8.get()) {
                                object9->field_4.address = addressOf(child_49);
                                child_49->field_8.address = addressOf(object11);
                                break;
                            }
                            object9->field_8.address = addressOf(child_49);
                            child_49->field_8.address = addressOf(object11);
                            break;
                        }
                    }
                    object9 = self;
                    object9->field_4.address = addressOf(child_49);
                    child_49->field_8.address = addressOf(object11);
                }
            } while (false);
            if (!leave2) {
                child_0 = self->field_4.get();
                object2->field_C = 0u;
            }
            if (child_0 == self->field_4.get()) break;
        }
    }
    if (child_0) child_0->field_C = 1;
}

// 94D6A0
// to polish: 30 places without a name, block left with break, long
void function_94D6A0(Object_17* self, Object_17* child_0, Object_18* object2) {
    Object_17* object3{};
    Object_17* child_42{};
    Object_17* object5{};
    Object_17* object6{};
    Object_17* object7{};
    s32 value{};
    Object_17* object4{};
    Object_17* child_45{};
    Object_17* object8{};
    Object_17* child_8{};
    u32 value3{};
    Object_17* object9{};
    u32 value_C2{};
    Object_19* child_43{};
    Object_17* object10{};
    Object_17* object11{};
    Object_17* object12{};
    Object_17* child_46{};
    u32 value_C{};
    Object_17* object13{};
    Object_17* child_82{};
    Object_19* child_4{};
    bool leave{};
    Object_17* child_02{};
    Object_17* object14{};
    s32 value4{};
    u32 value2{};
    s32 value5{};
    s32 value6{};
    Object_17* child_03{};
    while (object2->field_C > 1u) {
        const u32 value_C3 = object2->field_C;
        auto* child_44 = object2->field_4.get();
        Object_17* object15 = pointer<Object_17>(at<s32>(child_44, s32(value_C3) * 4 + -4));
        if (object15->field_C != 0) break;
        do {
            object12 = pointer<Object_17>(at<s32>(child_44, s32(value_C3) * 4 + -8));
            child_46 = object12->field_4.get();
            if (object15 == child_46) {
                child_46 = object12->field_8.get();
                if (!child_46 || child_46->field_C != 0) {
                    if (child_0 == object15->field_8.get()) {
                        value3 = value_C3 - 1;
                        object2->field_C = value3;
                        child_03 = child_44->items_0[s32(value3)].get();
                        object11 = pointer<Object_17>(at<s32>(child_44, s32(value3) * 4 + -4));
                        child_82 = child_03->field_8.get();
                        child_03->field_8.address = child_82->field_4.address;
                        if (!object11) {
                            self->field_4.address = addressOf(child_82);
                        }
                        else if (child_03 == object11->field_4.get()) {
                            object11->field_4.address = addressOf(child_82);
                        }
                        else {
                            object11->field_8.address = addressOf(child_82);
                        }
                        child_82->field_4.address = addressOf(child_03);
                        value6 = object2->field_C + 1;
                        if (value6 > object2->field_8) {
                            value = value6 + (value6 >> 1);
                            object2->field_8 = value;
                            object2->field_4.address = addressOf(callVirtual<Object_19*>(g_F8AF18.get(), 2, {object2->field_4, value * 4}));
                        }
                        object2->field_4->items_0[s32(object2->field_C)].address = addressOf(child_0);
                        ++object2->field_C;
                    }
                    else {
                        child_03 = child_0;
                    }
                    leave = false;
                    do {
                        object8 = pointer<Object_17>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -4));
                        object8->field_C = 1;
                        object10 = pointer<Object_17>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -8));
                        object10->field_C = 0;
                        value_C = object2->field_C;
                        child_4 = object2->field_4.get();
                        if (value_C < 3u) {
                            object4 = pointer<Object_17>(at<s32>(child_4, s32(value_C) * 4 + -8));
                            child_42 = object4->field_4.get();
                            object4->field_4.address = child_42->field_8.address;
                        }
                        else {
                            object6 = pointer<Object_17>(at<s32>(child_4, s32(value_C) * 4 + -12));
                            object4 = pointer<Object_17>(at<s32>(child_4, s32(value_C) * 4 + -8));
                            child_42 = object4->field_4.get();
                            object4->field_4.address = child_42->field_8.address;
                            if (object6) {
                                if (object4 != object6->field_8.get()) break;
                                object6->field_8.address = addressOf(child_42);
                                child_42->field_8.address = addressOf(object4);
                                child_0 = child_03;
                                leave = true;
                                break;
                            }
                        }
                        object6 = self;
                    } while (false);
                    if (leave) break;
                    object6->field_4.address = addressOf(child_42);
                    child_42->field_8.address = addressOf(object4);
                    child_0 = child_03;
                    break;
                }
            }
            else if (!child_46 || child_46->field_C != 0) {
                if (child_0 == object15->field_4.get()) {
                    do {
                        value2 = value_C3 - 1;
                        object2->field_C = value2;
                        child_02 = child_44->items_0[s32(value2)].get();
                        object13 = pointer<Object_17>(at<s32>(child_44, s32(value2) * 4 + -4));
                        child_45 = child_02->field_4.get();
                        child_02->field_4.address = child_45->field_8.address;
                        if (!object13) {
                            object13 = self;
                        }
                        else if (child_02 == object13->field_8.get()) {
                            object13->field_8.address = addressOf(child_45);
                            break;
                        }
                        object13->field_4.address = addressOf(child_45);
                    } while (false);
                    child_45->field_8.address = addressOf(child_02);
                    value4 = object2->field_C + 1;
                    if (value4 > object2->field_8) {
                        value5 = value4 + (value4 >> 1);
                        object2->field_8 = value5;
                        object2->field_4.address = addressOf(callVirtual<Object_19*>(g_F8AF18.get(), 2, {object2->field_4, value5 * 4}));
                    }
                    object2->field_4->items_0[s32(object2->field_C)].address = addressOf(child_0);
                    ++object2->field_C;
                }
                else {
                    child_02 = child_0;
                }
                do {
                    object3 = pointer<Object_17>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -4));
                    object3->field_C = 1;
                    object9 = pointer<Object_17>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -8));
                    object9->field_C = 0;
                    value_C2 = object2->field_C;
                    child_43 = object2->field_4.get();
                    if (value_C2 < 3u) {
                        object7 = pointer<Object_17>(at<s32>(child_43, s32(value_C2) * 4 + -8));
                        child_8 = object7->field_8.get();
                        object7->field_8.address = child_8->field_4.address;
                    }
                    else {
                        object5 = pointer<Object_17>(at<s32>(child_43, s32(value_C2) * 4 + -12));
                        object7 = pointer<Object_17>(at<s32>(child_43, s32(value_C2) * 4 + -8));
                        child_8 = object7->field_8.get();
                        object7->field_8.address = child_8->field_4.address;
                        if (object5) {
                            if (object7 == object5->field_4.get()) {
                                object5->field_4.address = addressOf(child_8);
                                break;
                            }
                            object5->field_8.address = addressOf(child_8);
                            break;
                        }
                    }
                    object5 = self;
                    object5->field_4.address = addressOf(child_8);
                } while (false);
                child_8->field_4.address = addressOf(object7);
                child_0 = child_02;
                break;
            }
            object15->field_C = 1;
            child_46->field_C = 1;
            object14 = pointer<Object_17>(at<s32>(object2->field_4, s32(object2->field_C) * 4 + -8));
            object14->field_C = 0;
            object2->field_C -= 2;
            child_0 = object2->field_4->items_0[s32(object2->field_C)].get();
        } while (false);
    }
    self->field_4->field_C = 1;
}

// 94D950
TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94D950(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, Object_20* object) {
    self->field_0 = kTable___TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->field_4.address = 0;
    self->field_8 = 0;
    self->field_C = 0;
    const s32 value_C = object->field_C;
    if (value_C > 0) {
        const s32 value = value_C + (value_C >> 1);
        self->field_8 = value;
        self->field_4.address = addressOf(callVirtual<s32*>(g_F8AF18.get(), 2, {0, value * 4}));
    }
    const s32 value_C2 = object->field_C;
    self->field_C = value_C2;
    if (value_C2 > 0) {
        s32 value2 = 0;
        do {
            self->field_4.get()[value2] = object->field_4.get()[value2];
            ++value2;
        } while (value2 < self->field_C);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_94CF80), "auto_mixed", "function_94CF80", GAME_MEMBER(function_94CF80)},
    {EXE_ROW(fn::shared::fn_94D050), "auto_mixed", "function_94D050", GAME_MEMBER(function_94D050)},
    {EXE_ROW(fn::mixed::function_94D0B0), "auto_mixed", "function_94D0B0", GAME_MEMBER(function_94D0B0)},
    {EXE_ROW(fn::mixed::function_94D0C0), "auto_mixed", "function_94D0C0", GAME_MEMBER(function_94D0C0)},
    {EXE_ROW(fn::mixed::function_94D0D0), "auto_mixed", "function_94D0D0", GAME_MEMBER(function_94D0D0)},
    {EXE_ROW(fn::mixed::function_94D0E0), "auto_mixed", "function_94D0E0", GAME_MEMBER(function_94D0E0)},
    {EXE_ROW(fn::mixed::function_94D0F0), "auto_mixed", "function_94D0F0", GAME_MEMBER(function_94D0F0)},
    {EXE_ROW(fn::shared::fn_94D140), "auto_mixed", "function_94D140", GAME_MEMBER(function_94D140)},
    {EXE_ROW(fn::shared::fn_94D190), "auto_mixed", "function_94D190", GAME_MEMBER(function_94D190)},
    {EXE_ROW(fn::shared::fn_94D280), "auto_mixed", "function_94D280", GAME_MEMBER(function_94D280)},
    {EXE_ROW(fn::shared::fn_94D6A0), "auto_mixed", "function_94D6A0", GAME_MEMBER(function_94D6A0)},
    {EXE_ROW(fn::shared::fn_94D950), "auto_mixed", "function_94D950", GAME_MEMBER(function_94D950)},
};
extern "C" const x32::Fn k3a_0094CF80 = GAME_MEMBER(function_94CF80); extern "C" void k3_0094CF80(x32::Cpu& c) { k3a_0094CF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094D050 = GAME_MEMBER(function_94D050); extern "C" void k3_0094D050(x32::Cpu& c) { k3a_0094D050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094D140 = GAME_MEMBER(function_94D140); extern "C" void k3_0094D140(x32::Cpu& c) { k3a_0094D140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094D190 = GAME_MEMBER(function_94D190); extern "C" void k3_0094D190(x32::Cpu& c) { k3a_0094D190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094D280 = GAME_MEMBER(function_94D280); extern "C" void k3_0094D280(x32::Cpu& c) { k3a_0094D280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094D6A0 = GAME_MEMBER(function_94D6A0); extern "C" void k3_0094D6A0(x32::Cpu& c) { k3a_0094D6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094D950 = GAME_MEMBER(function_94D950); extern "C" void k3_0094D950(x32::Cpu& c) { k3a_0094D950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
